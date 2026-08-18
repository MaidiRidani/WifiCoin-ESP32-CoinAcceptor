const ESP32_IP = "10.255.146.146";


// =====================================================
// STATE KOIN
// =====================================================

// ID koin yang sedang diproses
let processingCoinId = null;


// ID koin yang sudah berhasil diproses Web,
// tetapi belum berhasil di-ACK ke ESP32
let pendingAckCoinId = null;

const COIN_TRANSACTION_KEY =
    "wificoin_coin_transaction";
// ID interval polling ESP32
let coinPollingInterval = null;



// =====================================================
// CEK USER ID AKTIF
// =====================================================

function hasActiveUser() {

    return (
        typeof appState !== "undefined" &&
        appState.userId !== null &&
        appState.userId !== undefined &&
        String(appState.userId).trim() !== ""
    );

}


// =====================================================
// MULAI POLLING KOIN
// =====================================================

function startCoinPolling() {

    // Jangan mulai jika belum ada User ID
    if (!hasActiveUser()) {

        console.warn(
            "Polling ESP32 tidak dimulai: belum ada User ID aktif."
        );

        return;
    }


    // Jangan membuat interval kedua
    if (coinPollingInterval !== null) {

        return;
    }


    console.log(
        `User ID aktif: ${appState.userId}`
    );

    console.log(
        "Memulai polling koin ESP32..."
    );


    // Ambil koin langsung
    pollCoin();


    // Kemudian polling setiap 200 ms
    coinPollingInterval = setInterval(
        pollCoin,
        200
    );

}


// =====================================================
// HENTIKAN POLLING KOIN
// =====================================================

function stopCoinPolling() {

    if (coinPollingInterval !== null) {

        clearInterval(
            coinPollingInterval
        );

        coinPollingInterval = null;

        console.log(
            "Polling koin ESP32 dihentikan."
        );
    }

}


// =====================================================
// POLLING KOIN
// =====================================================

async function pollCoin() {

    // =================================================
    // USER ID WAJIB ADA
    // =================================================

    if (!hasActiveUser()) {

        // Jika tidak ada User ID,
        // pastikan polling dihentikan.
        stopCoinPolling();

        return;
    }


    try {

        // =================================================
        // REQUEST KOIN KE ESP32
        // =================================================

        const response = await fetch(
            `http://${ESP32_IP}/api/coin`
        );


        // =================================================
        // ESP32 TIDAK MERESPONS
        // =================================================

        if (!response.ok) {

            dispatchESP32Status(
                "DISCONNECTED"
            );

            return;
        }


        // =================================================
        // ESP32 BERHASIL DIHUBUNGI
        // =================================================

        dispatchESP32Status(
            "CONNECTED"
        );


        const coin =
            await response.json();


        // =================================================
        // TIDAK ADA KOIN
        // =================================================

        if (
            !coin.id ||
            typeof coin.value !== "number" ||
            coin.value <= 0
        ) {

            return;
        }

        // =================================================
        // CEK PEMILIK KOIN
        // =================================================
        //
        // Koin hanya boleh diproses oleh User ID
        // yang tercatat di ESP32.
        //

        if (
            !coin.user_id ||
            String(coin.user_id).trim() !==
            String(appState.userId).trim()
        ) {

            console.log(
                `[COIN] Koin ${coin.id} bukan milik User ${appState.userId}.`
            );

            console.log(
                `[COIN] Pemilik koin: ${coin.user_id}`
            );

            return;
        }
        const transactionState =
            loadCoinTransactionState();

        if (
            transactionState &&
            transactionState.coinId === coin.id &&
            transactionState.status ===
                "PROCESSED_PENDING_ACK"
        ) {

            console.log(
                `[COIN] ${coin.id} sudah diproses Web sebelumnya.`
            );

            console.log(
                `[COIN] Tidak memproses ulang. Langsung mencoba ACK.`
            );

            pendingAckCoinId =
                coin.id;

            await acknowledgeCoin(
                coin.id
            );

            return;
        }


        // =================================================
        // CEK PENDING ACK
        // =================================================
        //
        // Artinya:
        // Web sudah berhasil memproses koin,
        // tetapi ACK sebelumnya gagal.
        //
        // Karena ESP32 masih menahan koin tersebut
        // dan menolak koin baru, kita hanya perlu
        // mencoba ACK kembali.
        //
        // =================================================

        if (
            pendingAckCoinId === coin.id
        ) {

            console.log(
                `Koin ${coin.id} sudah diproses Web. Mencoba ACK kembali...`
            );

            await acknowledgeCoin(
                coin.id
            );

            return;
        }


        // =================================================
        // CEK APAKAH KOIN SEDANG DIPROSES
        // =================================================
        //
        // Jika bukan pending ACK, tetapi koin yang sama
        // masih sedang diproses oleh Web, jangan proses
        // transaksi kedua kali.
        //

        if (
            processingCoinId === coin.id
        ) {

            return;
        }


        // =================================================
        // MULAI PROSES KOIN
        // =================================================

        processingCoinId =
            coin.id;


        console.log(
            `Koin diterima: ${coin.id} - Rp${coin.value}`
        );


        try {

            // =================================================
            // PROSES KOIN DI WEB
            // =================================================
            //
            // processCoin() harus mengembalikan:
            //
            // true  = berhasil
            // false = gagal
            //

            const success =
                await processCoin(
                    coin.id,
                    coin.value
                );


            // =================================================
            // PROSES GAGAL
            // =================================================

            if (!success) {

                console.warn(
                    `Proses koin gagal: ${coin.id}`
                );

                processingCoinId =
                    null;

                return;
            }


            // =================================================
            // PROSES WEB BERHASIL
            // =================================================

            console.log(
                `Koin berhasil diproses Web: ${coin.id}`
            );

            // =================================================
            // TANDAI PENDING ACK DI MEMORY
            // =================================================

            pendingAckCoinId =
                coin.id;


            // =================================================
            // SIMPAN STATUS TRANSAKSI SEBELUM ACK
            // =================================================

            saveCoinTransactionState({

                coinId:
                    coin.id,

                userId:
                    appState.userId,

                value:
                    coin.value,

                status:
                    "PROCESSED_PENDING_ACK",

                timestamp:
                    Date.now()

            });


            // =================================================
            // KIRIM ACK
            // =================================================

            await acknowledgeCoin(
                coin.id
            );


        } catch (error) {

            console.error(
                `Error saat memproses koin ${coin.id}:`,
                error
            );

            processingCoinId =
                null;
        }


    } catch (error) {

        console.error(
            "ESP32 tidak terhubung:",
            error
        );

        dispatchESP32Status(
            "DISCONNECTED"
        );

    }

}


// =====================================================
// PROSES KOIN DI WEB
// =====================================================
//
// Fungsi ini menghubungkan sistem ESP32 dengan
// sistem User ID / saldo waktu Web.
//
// coinId = ID unik koin dari ESP32
// value  = nominal koin
//
// Return:
// true  = berhasil diproses
// false = gagal
//

async function processCoin(
    coinId,
    value
) {

    // =================================================
    // USER ID WAJIB ADA
    // =================================================

    if (!hasActiveUser()) {

        console.warn(
            "Koin tidak diproses karena belum ada User ID aktif."
        );

        return false;
    }


    // =================================================
    // CEK CONFIG
    // =================================================

    if (
        typeof config === "undefined" ||
        !config.supportedCoins
    ) {

        console.error(
            "Config supportedCoins belum tersedia."
        );

        return false;
    }


    // =================================================
    // CARI NOMINAL KOIN
    // =================================================

    const coin =
        config.supportedCoins.find(
            item =>
                item.value === value
        );


    if (!coin) {

        console.error(
            `Nominal koin tidak dikenal: Rp${value}`
        );

        return false;
    }


    // =================================================
    // RESET CLEANUP USER
    // =================================================

    appState.cleanupAt =
        null;


    // =================================================
    // SIMPAN KOIN TERAKHIR
    // =================================================

    appState.lastCoin =
        value;


    updateLastCoin(
        value,
        coin.minutes
    );


    // =================================================
    // TAMBAHKAN WAKTU
    // =================================================

    if (
        !appState.internetActive
    ) {

        setStatus(
            "ready"
        );
    }


    if (
        appState.internetActive &&
        appState.expiresAt
    ) {

        appState.expiresAt +=
            coin.minutes *
            60 *
            1000;

    } else {

        addMinutes(
            coin.minutes
        );

    }


    // =================================================
    // UPDATE STATISTIK
    // =================================================

    appState.totalCoin =
        (appState.totalCoin || 0) +
        value;


    appState.totalMinutes =
        (appState.totalMinutes || 0) +
        coin.minutes;


    appState.txCount =
        (appState.txCount || 0) +
        1;


    // =================================================
    // SIMPAN LOG TRANSAKSI
    // =================================================

    const txKey =
        "wificoin_transactions";


    const txLog =
        JSON.parse(
            localStorage.getItem(
                txKey
            ) || "[]"
        );


    txLog.push({

        userId:
            appState.userId,

        coinId:
            coinId,

        value:
            value,

        minutes:
            coin.minutes,

        timestamp:
            Date.now()

    });


    // Batasi 200 transaksi terakhir
    if (
        txLog.length > 200
    ) {

        txLog.splice(
            0,
            txLog.length - 200
        );

    }


    localStorage.setItem(
        txKey,
        JSON.stringify(
            txLog
        )
    );


    // =================================================
    // UPDATE UI
    // =================================================

    updateStartButton();


    // =================================================
    // SIMPAN DATA USER
    // =================================================

    saveUser();


    // =================================================
    // LOG
    // =================================================

    console.log(
        `User ${appState.userId} menerima Rp${value}`
    );

    console.log(
        `Coin ID: ${coinId}`
    );

    console.log(
        `+${coin.minutes} menit`
    );

    // =================================================
    // BERHASIL
    // =================================================

    return true;

}



function saveCoinTransactionState(data) {

    localStorage.setItem(
        COIN_TRANSACTION_KEY,
        JSON.stringify(data)
    );

}

function loadCoinTransactionState() {

    const data =
        localStorage.getItem(
            COIN_TRANSACTION_KEY
        );

    if (!data) {
        return null;
    }

    try {

        return JSON.parse(data);

    } catch (error) {

        console.error(
            "Data coin transaction rusak:",
            error
        );

        localStorage.removeItem(
            COIN_TRANSACTION_KEY
        );

        return null;
    }

}

function clearCoinTransactionState() {

    localStorage.removeItem(
        COIN_TRANSACTION_KEY
    );

}
// =====================================================
// ACK KOIN KE ESP32
// =====================================================

async function acknowledgeCoin(
    coinId
) {

    try {

        console.log(
            `Mengirim ACK untuk koin: ${coinId}`
        );


        const response =
            await fetch(
                `http://${ESP32_IP}/api/coin/ack?id=${encodeURIComponent(coinId)}`
            );


        // =================================================
        // REQUEST GAGAL
        // =================================================

        if (!response.ok) {

            console.warn(
                `Request ACK gagal untuk koin: ${coinId}`
            );

            // pendingAckCoinId TETAP dipertahankan.
            //
            // Karena transaksi Web sudah berhasil,
            // nanti polling berikutnya akan mencoba ACK lagi.

            return false;
        }


        const result =
            await response.json();


        // =================================================
        // ACK BERHASIL
        // =================================================

        if (
            result.success === true &&
            result.removed === true
        ) {

            console.log(
                `Koin ${coinId} berhasil dihapus dari antrean ESP32`
            );


            console.log(
                `Sisa antrean ESP32: ${result.queue}`
            );


            // Koin benar-benar selesai
            pendingAckCoinId =
                null;


            processingCoinId =
                null;

            clearCoinTransactionState();


            return true;
        }


        // =================================================
        // ACK DITOLAK
        // =================================================

        console.warn(
            `ACK ditolak untuk koin ${coinId}:`,
            result.message || result
        );


        // Jangan hapus pendingAckCoinId.
        // Kita masih menganggap transaksi tersebut
        // belum selesai di sisi ESP32.

        return false;


    } catch (error) {

        console.error(
            `Gagal mengirim ACK untuk koin ${coinId}:`,
            error
        );


        // Jangan hapus pendingAckCoinId.
        // Polling berikutnya akan mencoba lagi.

        return false;
    }

}


// =====================================================
// STATUS ESP32
// =====================================================

function dispatchESP32Status(
    status
) {

    const event =
        new CustomEvent(
            "esp32StatusChanged",
            {
                detail: {

                    status:
                        status,

                    ip:
                        ESP32_IP,

                    connected:
                        status ===
                        "CONNECTED"

                }
            }
        );


    window.dispatchEvent(
        event
    );

}


// =====================================================
// DETEKSI USER ID AKTIF
// =====================================================
//
// Fungsi ini digunakan jika User ID berubah
// setelah generate atau load.
//
// Contoh:
// generate User ID
//      ↓
// appState.userId terisi
//      ↓
// startCoinPolling()
//
// load User ID
//      ↓
// appState.userId terisi
//      ↓
// startCoinPolling()
//

function checkUserAndStartCoinPolling() {

    if (
        hasActiveUser()
    ) {

        startCoinPolling();

    } else {

        stopCoinPolling();

    }

}


// =====================================================
// EVENT USER ID AKTIF
// =====================================================
//
// Bagian ini memungkinkan file User ID kamu
// memberitahu API bahwa User ID sudah dibuat
// atau sudah berhasil di-load.
//

window.addEventListener(
    "userIdActivated",
    () => {

        console.log(
            `User ID aktif: ${appState.userId}`
        );

        processingCoinId = null;
        pendingAckCoinId = null;
        // Cek koin yang mungkin sudah tertahan
        startTemporaryCoinPolling();

        console.log(
            "User ID aktif. Menunggu akses mesin."
        );

    }
);


// =====================================================
// EVENT USER ID DIHAPUS / TIDAK AKTIF
// =====================================================

window.addEventListener(
    "userIdDeactivated",
    () => {

        stopCoinPolling();


        processingCoinId =
            null;

        pendingAckCoinId =
            null;


        console.log(
            "User ID tidak aktif. Polling ESP32 dihentikan."
        );

    }
);


// =====================================================
// CEK USER ID SAAT API DIMUAT
// =====================================================
//
// Jika API dimuat setelah appState.userId sudah
// tersedia, polling langsung dimulai.
//

if (
    typeof appState !== "undefined"
) {

    checkUserAndStartCoinPolling();

}

async function requestCoinMachineAccess(userId) {

    if (!userId) {

        console.error(
            "User ID tidak tersedia."
        );

        return {
            success: false,
            active: false,
            active_user: null
        };
    }


    try {

        const url =
            `http://${ESP32_IP}/api/coin/access?id=${encodeURIComponent(userId)}&gate=OPEN`;


        console.log(
            "=== REQUEST AKSES MESIN ==="
        );

        console.log(
            "User ID:",
            userId
        );

        console.log(
            "Gate:",
            "OPEN"
        );

        console.log(
            "URL:",
            url
        );


        const response =
            await fetch(url);

        console.log(
            "[ACCESS] HTTP Status:",
            response.status
        );

        const responseText =
            await response.text();

        console.log(
            "[ACCESS] RAW RESPONSE:",
            responseText
        );

        console.log(
            "HTTP Status:",
            response.status
        );


        if (!response.ok) {

            console.error(
                "ESP32 memberikan HTTP error:",
                response.status
            );

            return {
                success: false,
                active: false,
                active_user: null
            };
        }


        const result =
            JSON.parse(responseText);

        console.log(
            "[ACCESS] JSON RESPONSE:",
            result
        );


        console.log(
            "Response ESP32:",
            result
        );


        // =========================================
        // AKSES DITERIMA
        // =========================================

        if (result.success === true) {

            console.log(
                "AKSES MESIN DITERIMA"
            );

            return result;
        }


        // =========================================
        // MESIN SEDANG DIGUNAKAN
        // =========================================

        if (
            result.success === false &&
            result.active === true
        ) {

            console.warn(
                "AKSES MESIN DITOLAK: MESIN SEDANG DIGUNAKAN"
            );

            console.warn(
                "User aktif:",
                result.active_user
            );

            console.warn(
                "Pesan:",
                result.message
            );


            return result;
        }


        // =========================================
        // AKSES DITOLAK
        // =========================================

        console.warn(
            "AKSES MESIN DITOLAK"
        );


        return result;


    } catch (error) {

        console.error(
            "Gagal menghubungi ESP32:",
            error
        );


        return {
            success: false,
            active: false,
            active_user: null,
            networkError: true
        };
    }
}


// =====================================================
// SELESAI MENGGUNAKAN MESIN KOIN
// =====================================================

// =====================================================
// FINISH COIN MACHINE ACCESS
// =====================================================

async function finishCoinMachineAccess(userId) {

    console.log(
        "======================================"
    );

    console.log(
        "[FINISH] Function dipanggil"
    );

    console.log(
        "[FINISH] User ID:",
        userId
    );

    if (!userId) {

        console.error(
            "[FINISH] GAGAL: User ID tidak tersedia."
        );

        return false;
    }


    // =================================================
    // BUAT URL
    // =================================================

    const url =
        `http://${ESP32_IP}/api/coin/access/finish?id=${encodeURIComponent(userId)}`;


    console.log(
        "[FINISH] Sending request to ESP32:",
        url
    );


    // =================================================
    // KIRIM REQUEST
    // =================================================

    try {

        const response =
            await fetch(
                url,
                {
                    method: "GET",
                    cache: "no-store"
                }
            );


        // =================================================
        // RESPONSE HTTP
        // =================================================

        console.log(
            "[FINISH] ESP32 response status:",
            response.status
        );

        console.log(
            "[FINISH] ESP32 response OK:",
            response.ok
        );


        // =================================================
        // BACA RESPONSE
        // =================================================

        const responseText =
            await response.text();


        console.log(
            "[FINISH] ESP32 response body:",
            responseText
        );


        // =================================================
        // HTTP ERROR
        // =================================================

        if (!response.ok) {

            console.error(
                `[FINISH] HTTP request gagal: ${response.status}`
            );

            return false;
        }


        // =================================================
        // PARSE JSON
        // =================================================

        let result;

        try {

            result =
                JSON.parse(
                    responseText
                );

        } catch (error) {

            console.error(
                "[FINISH] Response ESP32 bukan JSON."
            );

            return false;
        }


        console.log(
            "[FINISH] Parsed response:",
            result
        );


        // =================================================
        // CEK SUCCESS
        // =================================================

        if (
            result.success === true
        ) {

            console.log(
                `[FINISH] User ${userId} berhasil menyelesaikan penggunaan mesin.`
            );

            console.log(
                "[FINISH] ESP32 mengkonfirmasi FINISH."
            );

            return true;
        }


        // =================================================
        // ESP32 MENOLAK
        // =================================================

        console.warn(
            `[FINISH] ESP32 menolak FINISH untuk User ${userId}`
        );

        console.warn(
            "[FINISH] Message:",
            result.message || result
        );

        return false;


    } catch (error) {

        // =================================================
        // NETWORK / FETCH ERROR
        // =================================================

        console.error(
            "[FINISH] REQUEST KE ESP32 GAGAL"
        );

        console.error(
            "[FINISH] Error:",
            error
        );

        console.error(
            "[FINISH] Kemungkinan:",
            "ESP32 tidak dapat dijangkau, CORS, jaringan, atau endpoint tidak dapat diakses."
        );

        return false;
    }

}


// faris

class WifiCoinAPI {
    constructor() {
        this.ws = null;
        this.reconnectTimeout = null;
        this.isConnected = false;
    }

    init() {
        if (!config || !config.api || !config.api.wsUrl) {
            console.error("Config not loaded or wsUrl missing");
            return;
        }
        this.connect();
    }

    connect() {
        // Automatically replace 'localhost' with the actual IP/hostname the user is visiting
        let wsUrl = config.api.wsUrl;
        if (wsUrl.includes("localhost")) {
            wsUrl = wsUrl.replace("localhost", window.location.hostname);
        }

        console.log(`Connecting to WebSocket: ${wsUrl}`);
        this.ws = new WebSocket(wsUrl);

        this.ws.onopen = () => {
            console.log("WebSocket connected");
            this.isConnected = true;
            this.dispatchStatus("CONNECTED");

            // Clear reconnect timeout if it exists
            if (this.reconnectTimeout) {
                clearTimeout(this.reconnectTimeout);
                this.reconnectTimeout = null;
            }
        };

        this.ws.onclose = () => {
            console.log("WebSocket disconnected");
            this.isConnected = false;
            this.dispatchStatus("DISCONNECTED");
            this.scheduleReconnect();
        };

        this.ws.onerror = (error) => {
            console.error("WebSocket error:", error);
            this.ws.close(); // Force close to trigger reconnect
        };

        this.ws.onmessage = (event) => {

            try {

                const data =
                    JSON.parse(event.data);

                console.log(
                    "WebSocket data:",
                    data
                );

            } catch (err) {

                console.error(
                    "Failed to parse WebSocket message:",
                    err
                );

            }

        };
    }

    scheduleReconnect() {
        if (!this.reconnectTimeout) {
            console.log("Scheduling reconnect in 3 seconds...");
            this.reconnectTimeout = setTimeout(() => {
                this.connect();
            }, 3000);
        }
    }

    dispatchStatus(status) {
        const event = new CustomEvent("wsStatusChanged", { detail: { status } });
        window.dispatchEvent(event);
    }

    dispatchCoinEvent(value) {
        const event = new CustomEvent("coinInserted", { detail: { value } });
        window.dispatchEvent(event);
    }
}

// Create a global instance
window.wifiCoinApi = new WifiCoinAPI();



let temporaryCoinPollingInterval = null;
let temporaryCoinPollingTimeout = null;

function startTemporaryCoinPolling() {

    // Hentikan sesi sementara sebelumnya
    if (temporaryCoinPollingInterval !== null) {
        clearInterval(temporaryCoinPollingInterval);
        temporaryCoinPollingInterval = null;
    }

    if (temporaryCoinPollingTimeout !== null) {
        clearTimeout(temporaryCoinPollingTimeout);
        temporaryCoinPollingTimeout = null;
    }

    if (!hasActiveUser()) {
        return;
    }

    console.log(
        `[COIN] Cek antrean tertahan untuk User ${appState.userId}`
    );

    // Cek langsung
    pollCoin();

    // Cek cepat selama 3 detik
    temporaryCoinPollingInterval =
        setInterval(
            pollCoin,
            200
        );

    temporaryCoinPollingTimeout =
        setTimeout(
            () => {

                clearInterval(
                    temporaryCoinPollingInterval
                );

                temporaryCoinPollingInterval =
                    null;

                temporaryCoinPollingTimeout =
                    null;

                console.log(
                    "[COIN] Cek otomatis selesai."
                );

            },
            3000
        );
}
// =====================================================
// ESP32 HEARTBEAT
// =====================================================

let esp32HeartbeatInterval = null;

async function checkESP32Heartbeat() {

    const controller = new AbortController();

    const timeout = setTimeout(() => {
        controller.abort();
    }, 2000);

    try {

        const response = await fetch(
            `http://${ESP32_IP}/api/coin`,
            {
                method: "GET",
                cache: "no-store",
                signal: controller.signal
            }
        );

        if (response.ok) {

            dispatchESP32Status("CONNECTED");

        } else {

            dispatchESP32Status("DISCONNECTED");

        }

    } catch (error) {

        console.log(
            "[ESP32] Heartbeat gagal:",
            error.name
        );

        dispatchESP32Status("DISCONNECTED");

    } finally {

        clearTimeout(timeout);

    }
}


// =====================================================
// MULAI ESP32 HEARTBEAT
// =====================================================

function startESP32Heartbeat() {

    // Jangan membuat interval ganda
    if (esp32HeartbeatInterval !== null) {
        return;
    }

    console.log(
        "[ESP32] Memulai heartbeat..."
    );

    // Cek langsung
    checkESP32Heartbeat();

    // Cek setiap 3 detik
    esp32HeartbeatInterval =
        setInterval(
            checkESP32Heartbeat,
            3000
        );

}