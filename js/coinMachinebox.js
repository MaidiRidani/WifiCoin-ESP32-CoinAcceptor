

// ========================================
// KONFIGURASI
// ========================================

const COIN_MACHINE_DURATION = 60;


// ========================================
// STATE
// ========================================

let coinMachineActive = false;

let coinMachineRemainingSeconds =
    COIN_MACHINE_DURATION;

let coinMachineTimer = null;

let coinMachineBusyModal = null;

let coinBusyUserId = null;

let coinBusyCloseButton = null;

// ========================================
// AUTO CLOSE MESIN SAAT PAGE REFRESH
// ========================================

window.addEventListener(
    "beforeunload",
    () => {

        // Hanya lakukan jika user memang
        // sedang menggunakan mesin
        if (!coinMachineActive) {
            return;
        }

        // User ID wajib tersedia
        if (
            typeof appState === "undefined" ||
            !appState.userId
        ) {
            return;
        }

        const url =
            `http://${ESP32_IP}/api/coin/access/finish?id=${encodeURIComponent(appState.userId)}`;

        console.log(
            "[REFRESH] Menutup akses mesin:",
            appState.userId
        );

        fetch(
            url,
            {
                method: "GET",
                keepalive: true,
                cache: "no-store"
            }
        );

    }
);

// ========================================
// ELEMENT
// ========================================

let coinAccessButton = null;

let coinMachineModal = null;

let coinMachineUserId = null;

let coinMachineCountdown = null;

let coinMachineFinishButton = null;

let coinMachineRemainingTime = null;

let coinMachineLastCoin = null;

let coinMachineLastCoinMinutes = null;
let coinMachineSyncTimer = null;


// ========================================
// INIT
// ========================================

function initCoinMachineBox() {

    coinAccessButton =
        document.getElementById(
            "coinAccessButton"
        );

    coinMachineRemainingTime =
        document.getElementById(
            "coinMachineRemainingTime"
        );

    coinMachineLastCoin =
        document.getElementById(
            "coinMachineLastCoin"
        );

    coinMachineLastCoinMinutes =
        document.getElementById(
            "coinMachineLastCoinMinutes"
        );

    coinMachineModal =
        document.getElementById(
            "coinMachineModal"
        );

    coinMachineUserId =
        document.getElementById(
            "coinMachineUserId"
        );

    coinMachineCountdown =
        document.getElementById(
            "coinMachineCountdown"
        );

    coinMachineFinishButton =
        document.getElementById(
            "coinMachineFinishButton"
        );

    coinMachineBusyModal =
        document.getElementById(
            "coinMachineBusyModal"
        );

    coinBusyUserId =
        document.getElementById(
            "coinBusyUserId"
        );

    coinBusyCloseButton =
        document.getElementById(
            "coinBusyCloseButton"
        );


    // Pastikan element tersedia
    if (
        !coinAccessButton ||
        !coinMachineModal ||
        !coinMachineUserId ||
        !coinMachineCountdown ||
        !coinMachineFinishButton
    ) {

        console.warn(
            "Coin Machine Box: element HTML belum lengkap."
        );

        return;
    }


    if (coinBusyCloseButton) {

        coinBusyCloseButton.addEventListener(
            "click",
            closeCoinMachineBusyModal
        );

    }

    // ====================================
    // BUTTON GUNAKAN MESIN
    // ====================================

    coinAccessButton.addEventListener(
        "click",
        openCoinMachine
    );


    // ====================================
    // BUTTON SELESAI
    // ====================================

    coinMachineFinishButton.addEventListener(
        "click",
        () => {

            console.log(
                "[FINISH BUTTON] Tombol SELESAI ditekan."
            );

            finishCoinMachine(false);

        }
    );


    // ====================================
    // TAMPILAN AWAL
    // ====================================

    updateCoinMachineCountdown();

}


function showCoinMachineBusyModal(userId) {

    if (!coinMachineBusyModal) {

        return;
    }


    if (coinBusyUserId) {

        coinBusyUserId.textContent =
            userId || "-";

    }


    coinMachineBusyModal.classList.remove(
        "hidden"
    );

}


function closeCoinMachineBusyModal() {

    if (!coinMachineBusyModal) {

        return;
    }


    coinMachineBusyModal.classList.add(
        "hidden"
    );

}

// ========================================
// CEK USER ID
// ========================================

function hasCoinMachineUser() {

    return (
        typeof appState !== "undefined" &&
        appState.userId &&
        String(
            appState.userId
        ).trim() !== ""
    );

}


// ========================================
// COUNTDOWN
// ========================================

function startCoinMachineCountdown() {

    // Hapus timer sebelumnya
    if (coinMachineTimer !== null) {

        clearInterval(
            coinMachineTimer
        );

    }


    coinMachineTimer =
        setInterval(
            () => {

                coinMachineRemainingSeconds--;


                updateCoinMachineCountdown();


                // ----------------------------
                // Waktu habis
                // ----------------------------

                if (
                    coinMachineRemainingSeconds <= 0
                ) {

                    finishCoinMachine(
                        true
                    );

                }

            },
            1000
        );

}


// ========================================
// UPDATE COUNTDOWN
// ========================================

function updateCoinMachineCountdown() {

    if (!coinMachineCountdown) {

        return;
    }


    const minutes =
        Math.floor(
            coinMachineRemainingSeconds / 60
        );


    const seconds =
        coinMachineRemainingSeconds % 60;


    coinMachineCountdown.textContent =

        `${String(minutes).padStart(2, "0")}:${String(seconds).padStart(2, "0")}`;

}

function updateCoinMachineAccountInfo() {

    // =========================================
    // SISA WAKTU INTERNET
    // =========================================

    const mainTimer =
        document.getElementById(
            "timer"
        );

    if (
        coinMachineRemainingTime &&
        mainTimer
    ) {

        coinMachineRemainingTime.textContent =
            mainTimer.textContent;

    }


    // =========================================
    // KOIN TERAKHIR
    // =========================================

    const mainLastCoin =
        document.getElementById(
            "lastCoin"
        );

    const mainLastCoinMinutes =
        document.getElementById(
            "lastCoinMinutes"
        );


    if (
        coinMachineLastCoin &&
        mainLastCoin
    ) {

        coinMachineLastCoin.textContent =
            mainLastCoin.textContent;

    }


    if (
        coinMachineLastCoinMinutes &&
        mainLastCoinMinutes
    ) {

        coinMachineLastCoinMinutes.textContent =
            mainLastCoinMinutes.textContent;

    }

}

// ========================================
// SINKRONISASI DATA HALAMAN UTAMA
// KE MODAL MESIN KOIN
// ========================================

function syncCoinMachineAccountInfo() {

    if (!coinMachineModal) {
        return;
    }

    // ====================================
    // SISA WAKTU INTERNET
    // ====================================

    const mainTimer =
        document.getElementById("timer");

    const modalTimer =
        document.getElementById(
            "coinMachineRemainingTime"
        );

    if (
        mainTimer &&
        modalTimer
    ) {

        modalTimer.textContent =
            mainTimer.textContent;
    }


    // ====================================
    // KOIN TERAKHIR
    // ====================================

    const mainLastCoin =
        document.getElementById("lastCoin");

    const modalLastCoin =
        document.getElementById(
            "coinMachineLastCoin"
        );

    if (
        mainLastCoin &&
        modalLastCoin
    ) {

        modalLastCoin.textContent =
            mainLastCoin.textContent;
    }


    // ====================================
    // MENIT KOIN TERAKHIR
    // ====================================

    const mainLastCoinMinutes =
        document.getElementById(
            "lastCoinMinutes"
        );

    const modalLastCoinMinutes =
        document.getElementById(
            "coinMachineLastCoinMinutes"
        );

    if (
        mainLastCoinMinutes &&
        modalLastCoinMinutes
    ) {

        modalLastCoinMinutes.textContent =
            mainLastCoinMinutes.textContent;
    }

}

// ========================================
// MULAI SINKRONISASI
// ========================================

function startCoinMachineAccountSync() {

    // Jangan membuat interval ganda
    if (
        coinMachineSyncTimer !== null
    ) {

        return;
    }


    // Sinkronisasi langsung
    syncCoinMachineAccountInfo();


    // Sinkronisasi setiap 200 ms
    coinMachineSyncTimer =
        setInterval(
            syncCoinMachineAccountInfo,
            200
        );

}



// ========================================
// HENTIKAN SINKRONISASI
// ========================================

function stopCoinMachineAccountSync() {

    if (
        coinMachineSyncTimer !== null
    ) {

        clearInterval(
            coinMachineSyncTimer
        );

        coinMachineSyncTimer = null;
    }

}

// ========================================
// SELESAI
// ========================================
async function finishCoinMachine(
    timeout = false
) {

    console.log(
        "[FINISH] finishCoinMachine dipanggil. timeout =",
        timeout
    );

    if (!coinMachineActive) {

        console.warn(
            "[FINISH] Sesi mesin tidak aktif."
        );

        return;
    }

    if (!coinMachineActive) {

        return;
    }


    // ========================================
    // USER ID AKTIF
    // ========================================

    const userId =
        appState.userId;


    // ========================================
    // JIKA SELESAI MANUAL
    // ========================================

    if (!timeout) {

        const success =
            await finishCoinMachineAccess(
                userId
            );


        // ------------------------------------
        // ESP32 MENOLAK
        // ------------------------------------

        if (!success) {

            alert(
                "Gagal memberi tahu ESP32 bahwa penggunaan mesin telah selesai."
            );

            return;
        }

    }


    // ========================================
    // HENTIKAN COUNTDOWN
    // ========================================

    if (coinMachineTimer !== null) {

        clearInterval(
            coinMachineTimer
        );

        coinMachineTimer = null;

    }


    // ========================================
    // RESET STATE
    // ========================================

    coinMachineActive = false;

    coinMachineRemainingSeconds =
        COIN_MACHINE_DURATION;


    // ========================================
    // TUTUP POPUP
    // ========================================

    coinMachineModal.classList.add(
        "hidden"
    );

    // ========================================
    // HENTIKAN SINKRONISASI
    // ========================================

    stopCoinMachineAccountSync();

    // ========================================
    // HENTIKAN SINKRONISASI
    // ========================================

    stopCoinMachineAccountSync();


    // ========================================
    // AKTIFKAN KEMBALI BUTTON
    // ========================================

    if (coinAccessButton) {

        coinAccessButton.disabled = false;

    }


    // ========================================
    // LOG
    // ========================================

    if (timeout) {

        console.log(
            `Sesi mesin User ${userId} berakhir karena timeout.`
        );

    } else {

        console.log(
            `User ${userId} selesai menggunakan mesin.`
        );

    }


    updateCoinMachineCountdown();

}


// ========================================
// DOM READY
// ========================================

document.addEventListener(
    "DOMContentLoaded",
    initCoinMachineBox
);


async function openCoinMachine() {

    // ========================================
    // USER ID WAJIB ADA
    // ========================================

    if (!hasCoinMachineUser()) {

        alert(
            "Silakan generate atau load User ID terlebih dahulu."
        );

        return;
    }


    // ========================================
    // JANGAN BUKA DUA KALI
    // ========================================

    if (coinMachineActive) {

        return;
    }


    const result =
        await requestCoinMachineAccess(
            appState.userId
        );


    // ========================================
    // MESIN SEDANG DIGUNAKAN USER LAIN
    // ========================================

    if (
        result.success === false &&
        result.active === true
    ) {

        showCoinMachineBusyModal(
            result.active_user
        );

        return;
    }


    // ========================================
    // AKSES GAGAL
    // ========================================
    console.log("ini result succes" + result.success);
    if (
        result.success !== true
    ) {

        if (result.networkError) {

            alert(
                "Tidak dapat menghubungi mesin koingg."
            );

        } else {

            alert(
                result.message ||
                "Mesin koin tidak dapat digunakan saat ini."
            );

        }

        return;
    }


    // ========================================
    // ESP32 MEMBERIKAN AKSES
    // ========================================

    coinMachineActive = true;

    coinMachineRemainingSeconds =
        COIN_MACHINE_DURATION;

    startCoinPolling();


    // ========================================
    // TAMPILKAN USER ID
    // ========================================

    coinMachineUserId.textContent =
        appState.userId;


    // ========================================
    // UPDATE COUNTDOWN
    // ========================================

    updateCoinMachineCountdown();


    // ========================================
    // TAMPILKAN POPUP
    // ========================================
    updateCoinMachineAccountInfo();
    coinMachineModal.classList.remove(
        "hidden"
    );
    startCoinMachineAccountSync();


    // ========================================
    // DISABLE BUTTON
    // ========================================

    coinAccessButton.disabled = true;


    // ========================================
    // MULAI COUNTDOWN
    // ========================================

    startCoinMachineCountdown();


    console.log(
        `Mesin digunakan oleh User ID: ${appState.userId}`
    );

}


