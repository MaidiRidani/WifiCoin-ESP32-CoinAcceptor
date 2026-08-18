/*
=================================
TIMER
=================================
*/

let timerInterval = null;

/*
=================================
FORMAT TIME
=================================
*/

function formatTime(seconds) {

    const hours = Math.floor(
        seconds / 3600
    );

    const minutes = Math.floor(
        (seconds % 3600) / 60
    );

    const secs = seconds % 60;

    return `${String(hours).padStart(2, "0")}:${String(minutes).padStart(2, "0")}:${String(secs).padStart(2, "0")}`;

}

/*
=================================
UPDATE DISPLAY
=================================
*/

function updateTimerDisplay() {

    const timerElement =
        document.getElementById("timer");

    if (!timerElement) return;

    timerElement.textContent =
        formatTime(
            appState.remainingSeconds
        );

}

/*
=================================
START TIMER
=================================
*/

function startTimer() {

    if (timerInterval) return;

    timerInterval = setInterval(() => {

        if (
            !appState.internetActive ||
            !appState.expiresAt
        ) {

            return;

        }

        appState.remainingSeconds =

            Math.max(

                0,

                Math.floor(

                    (
                        appState.expiresAt -
                        Date.now()
                    ) / 1000

                )

            );

        updateTimerDisplay();

        if (
            appState.remainingSeconds <= 0
        ) {

            stopTimer();

            appState.internetActive =
                false;

            appState.expiresAt =
                null;

            setStatus(
                "expired"
            );

            saveUser();

            updateStartButton();

        }

    }, 1000);

}

/*
=================================
STOP TIMER
=================================
*/

function stopTimer() {

    clearInterval(timerInterval);

    timerInterval = null;

}

/*
=================================
ADD TIME
=================================
*/

function addMinutes(minutes) {

    appState.remainingSeconds +=
        minutes * 60;

    updateTimerDisplay();

}

/*
=================================
SET TIME
=================================
*/

function setTime(seconds) {

    appState.remainingSeconds =
        seconds;

    updateTimerDisplay();

}

/*
=================================
RESET TIME
=================================
*/

function resetTime() {

    appState.remainingSeconds = 0;

    updateTimerDisplay();

}