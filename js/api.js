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
                const data = JSON.parse(event.data);
                console.log("Received data:", data);
                
                if (data.type === "coin" && typeof data.value === "number") {
                    this.dispatchCoinEvent(data.value);
                }
            } catch (err) {
                console.error("Failed to parse WebSocket message:", err);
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
