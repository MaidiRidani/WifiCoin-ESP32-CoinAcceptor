let config = {};

/*
=================================
LOAD CONFIG
=================================
*/

const appState = {

    userId: null,

    remainingSeconds: 0,

    expiresAt: null,

    cleanupAt: null,

    internetActive: false,

    lastCoin: null,

    status: "expired",

    totalCoin: 0,

    totalMinutes: 0,

    txCount: 0,

    createdAt: null

};

async function loadConfig() {

    try {

        const response = await fetch("data/config.json");

        config = await response.json();

        initializeApp();

    } catch (error) {

        console.error(
            "Gagal memuat config:",
            error
        );

    }

}

/*
=================================
INIT APP
=================================
*/

function initializeApp() {

    cleanupExpiredUsers();

    setAppTitle();

    setDefaultUser();

    renderCoins();

    renderInfoCard();

    updateTimerDisplay();

    updateStartButton();

    if (window.wifiCoinApi) {
        window.wifiCoinApi.init();
        window.addEventListener("coinInserted", (e) => {
            console.log("WebSocket event received coin:", e.detail.value);
            processCoin(e.detail.value);
        });
    }

}

/*
=================================
APP TITLE
=================================
*/

function setAppTitle() {

    document.title = config.appName;

}

/*
=================================
DEFAULT USER
=================================
*/

function setDefaultUser() {

    const userIdElement =
        document.getElementById("userId");

    if (userIdElement) {

        userIdElement.textContent =
            appState.userId;

    }

    updateTimerDisplay();

}

function setStatus(status) {

    appState.status = status;

    switch (status) {

        case "ready":

            updateStatus(
                "🟢 SIAP DIGUNAKAN"
            );

            break;

        case "active":

            updateStatus(
                "🔵 INTERNET AKTIF"
            );

            break;

        case "expired":

            updateStatus(
                "🔴 WAKTU HABIS"
            );

            break;

    }

    updateStartButton();

}

/*
=================================
SAVE USER
=================================
*/

function saveUser() {

    if (!appState.userId) return;

    const userData = {

        userId:
            appState.userId,

        remainingSeconds:
            appState.remainingSeconds,

        expiresAt:
            appState.expiresAt,

        internetActive:
            appState.internetActive,

        lastCoin:
            appState.lastCoin,

        cleanupAt:
            appState.cleanupAt,

        status:
            appState.status,

        totalCoin:
            appState.totalCoin,

        totalMinutes:
            appState.totalMinutes,

        txCount:
            appState.txCount,

        createdAt:
            appState.createdAt

    };

    localStorage.setItem(

        appState.userId,

        JSON.stringify(
            userData
        )

    );

}

/*
=================================
LOAD USER
=================================
*/

function loadUser(userId) {

    const data =
        localStorage.getItem(
            userId
        );

    if (!data) {

        alert(
            "ID tidak ditemukan"
        );

        return false;

    }

    const user =
        JSON.parse(data);

    appState.userId =
        user.userId;

    appState.expiresAt =
        user.expiresAt;

    appState.cleanupAt =
        user.cleanupAt;

    appState.totalCoin = user.totalCoin || 0;
    appState.totalMinutes = user.totalMinutes || 0;
    appState.txCount = user.txCount || 0;
    appState.createdAt = user.createdAt || null;

    if (

        user.expiresAt &&

        user.expiresAt >
        Date.now()

    ) {

        appState.internetActive =
            true;

        appState.expiresAt =
            user.expiresAt;

        appState.remainingSeconds =

            Math.floor(

                (
                    user.expiresAt -
                    Date.now()
                ) / 1000

            );

        setStatus(
            "active"
        );

        startTimer();

    }
    else if (

        user.remainingSeconds > 0

    ) {

        appState.internetActive =
            false;

        appState.expiresAt =
            null;

        appState.remainingSeconds =
            user.remainingSeconds;

        setStatus(
            "ready"
        );

    }
    else {

        appState.internetActive =
            false;

        appState.expiresAt =
            null;

        appState.remainingSeconds =
            0;

        setStatus(
            "expired"
        );

    }

    appState.lastCoin =
        user.lastCoin;

    document.getElementById(
        "userId"
    ).textContent =
        user.userId;

    updateTimerDisplay();

    if (
        appState.lastCoin
    ) {

        const coin =
            config.supportedCoins.find(
                c =>
                    c.value ===
                    appState.lastCoin
            );

        if (coin) {

            updateLastCoin(

                coin.value,

                coin.minutes

            );

        }

    }

    return true;

}

/*
=================================
Buat ID
=================================
*/
function generateUserId() {

    const letters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    let userId;

    do {

        let prefix = "";

        for (
            let i = 0;
            i < 3;
            i++
        ) {

            prefix += letters.charAt(

                Math.floor(
                    Math.random() *
                    letters.length
                )

            );

        }

        const number = Math.floor(

            100 +
            Math.random() * 900

        );

        userId =
            prefix + number;

    }

    while (
        localStorage.getItem(
            userId
        )
    );

    return userId;

}
function setupIdButtons() {


    const submitBtn =
    document.getElementById(
        "submitIdBtn"
    );
    const generateBtn =
        document.getElementById(
            "generateIdBtn"
        );

    const loadBtn =
        document.getElementById(
            "loadIdBtn"
        );

    const startupModal =
        document.getElementById(
            "startupModal"
        );

    const loadModal =
        document.getElementById(
            "loadIdModal"
        );

    submitBtn.addEventListener(
    "click",
    () => {

        const userId =
            document
                .getElementById(
                    "existingId"
                )
                .value
                .trim()
                .toUpperCase();

        if (
            loadUser(userId)
        ) {

            document
                .getElementById(
                    "loadIdModal"
                )
                .classList.add(
                    "hidden"
                );

        }

    }
);

    generateBtn.addEventListener(
        "click",
        () => {

            const id =
                generateUserId();

            appState.userId = id;
            appState.totalCoin = 0;
            appState.totalMinutes = 0;
            appState.txCount = 0;
            appState.createdAt = Date.now();
            saveUser();

            document.getElementById(
                "userId"
            ).textContent = id;

            startupModal.classList.add(
                "hidden"
            );

            setStatus(
                "expired"
            );
            saveUser();

        }
    );

    loadBtn.addEventListener(
        "click",
        () => {

            startupModal.classList.add(
                "hidden"
            );

            loadModal.classList.remove(
                "hidden"
            );

        }
    );

}


/*
=================================
COIN LIST
=================================
*/

function renderCoins() {

    const container =
        document.getElementById(
            "coinContainer"
        );

    if (!container) return;

    container.innerHTML = "";

    // config.supportedCoins.forEach(
    //     coin => {

    //         const card =
    //             document.createElement("div");

    //         card.className =
    //             "coin-card";

    //         card.innerHTML = `
            
    //             <img
    //                 src="${coin.image}"
    //                 alt="Rp${coin.value}"
    //             >

    //             <h3>
    //                 Rp${coin.value}
    //             </h3>

    //             <span>
    //                 +${coin.minutes} Menit
    //             </span>

    //         `;

    //         container.appendChild(card);

    //     }
    // );

        config.supportedCoins.forEach(
        coin => {

            const card =
                document.createElement("div");

            card.className =
                "coin-card";

            card.addEventListener(
                "click",
                () => {

                    processCoin(
                        coin.value
                    );

                }
            );

            card.innerHTML = `
            
                <img
                    src="${coin.image}"
                    alt="Rp${coin.value}"
                >

                <h3>
                    Rp${coin.value}
                </h3>

                <span>
                    +${coin.minutes} Menit
                </span>

            `;

            container.appendChild(card);

        }
    );

}

/*
=================================
INFO CARD
=================================
*/

function renderInfoCard() {

    const infoCard =
        document.querySelector(
            ".info-content"
        );

    if (!infoCard) return;

    const lines =
        config.infoCard.description
            .map(
                item => `<div>${item}</div>`
            )
            .join("");

    infoCard.innerHTML = `

        <img
            src="${config.infoCard.icon}"
            alt="Coin Stack"
        >

        <div>

            <h3>
                ${config.infoCard.title}
            </h3>

            <p>
                ${lines}
            </p>

        </div>

    `;

}

/*
=================================
START BUTTON
=================================
*/

function setupStartButton() {

    const button =
        document.getElementById(
            "startButton"
        );

    if (!button) return;

    button.addEventListener(
        "click",
        startInternet
    );

}

/*
=================================
DOM READY
=================================
*/

document.addEventListener(
    "DOMContentLoaded",
    async () => {

        await loadConfig();

        setupStartButton();

        setupIdButtons();

    }
);


function processCoin(value) {
    if (!appState.userId) {

    alert(
        "Silakan generate ID terlebih dahulu"
    );

    return;

}
    const coin =
        config.supportedCoins.find(
            item => item.value === value
        );

    if (!coin) {

        console.error(
            "Koin tidak dikenal"
        );

        return;

    }
    appState.cleanupAt = null;

    appState.lastCoin = value;
    updateLastCoin(
    value,
    coin.minutes
);
    if (
        !appState.internetActive
    ) {

        setStatus("ready");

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

    // Update cumulative stats
    appState.totalCoin = (appState.totalCoin || 0) + value;
    appState.totalMinutes = (appState.totalMinutes || 0) + coin.minutes;
    appState.txCount = (appState.txCount || 0) + 1;

    // Save transaction log entry to a central localStorage key
    const txKey = "wificoin_transactions";
    const txLog = JSON.parse(localStorage.getItem(txKey) || "[]");
    txLog.push({
        userId: appState.userId,
        value: value,
        minutes: coin.minutes,
        timestamp: Date.now()
    });
    // Cap log at 200 most recent entries to avoid bloating storage
    if (txLog.length > 200) txLog.splice(0, txLog.length - 200);
    localStorage.setItem(txKey, JSON.stringify(txLog));

    updateStartButton();
    saveUser();

    console.log(
        `Rp${value} diterima`
    );

    console.log(
        `+${coin.minutes} menit`
    );

}


function updateLastCoin(value, minutes) {

    const coinElement =
        document.getElementById("lastCoin");

    const minutesElement =
        document.getElementById("lastCoinMinutes");

    if (coinElement) {

        coinElement.textContent =
            `Rp${value}`;
    }

    if (minutesElement) {

        minutesElement.textContent =
            `+${minutes} Menit`;
    }
}
function updateStatus(text) {

    const statusElement =
        document.getElementById(
            "systemStatus"
        );

    if (!statusElement) return;

    statusElement.textContent =
        text;

}

function startInternet() {  
    if (
        appState.remainingSeconds <= 0
    ) {
        appState.cleanupAt =
            Date.now() +
            (60 * 60 * 1000);
        setStatus("expired");
        saveUser();
        return;

    }
    if (!appState.expiresAt) {

    appState.expiresAt =

        Date.now() +

        (appState.remainingSeconds * 1000);

    }

    appState.internetActive = true;

    startTimer();

    setStatus("active");
    saveUser();

    updateStartButton();

}

function updateStartButton() {

    const button =
        document.getElementById(
            "startButton"
        );

    if (!button) return;

    const text =
        button.querySelector("span");

    if (
        appState.internetActive
    ) {

        button.disabled = true;

        text.textContent =
            "INTERNET AKTIF";

        return;

    }

    if (
        appState.remainingSeconds <= 0
    ) {

        button.disabled = true;

        text.textContent =
            "MASUKKAN KOIN";

        return;

    }

    button.disabled = false;

    text.textContent =
        "MULAI INTERNET";

}


function cleanupExpiredUsers() {

    const now =
        Date.now();

    Object.keys(localStorage)

        .forEach(key => {

            if (
                key === "lastUserId"
            ) return;

            try {

                const user =

                    JSON.parse(

                        localStorage.getItem(
                            key
                        )

                    );

                if (
                    !user.cleanupAt
                ) return;

                if (
                    now >
                    user.cleanupAt
                ) {

                    localStorage.removeItem(
                        key
                    );

                    console.log(
                        `User ${key} dihapus`
                    );

                }

            } catch {

            }

        });

}