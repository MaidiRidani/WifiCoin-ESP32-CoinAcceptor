import asyncio
import websockets
import json
import logging

logging.basicConfig(level=logging.INFO)

connected_clients = set()

async def handler(websocket):
    logging.info(f"Client connected: {websocket.remote_address}")
    connected_clients.add(websocket)
    try:
        async for message in websocket:
            logging.info(f"Received message from client: {message}")
    except websockets.exceptions.ConnectionClosedError:
        pass
    finally:
        logging.info(f"Client disconnected: {websocket.remote_address}")
        connected_clients.remove(websocket)

async def console_input():
    loop = asyncio.get_running_loop()
    print("========================================")
    print("ESP32 Simulator Started.")
    print("Type a coin value (e.g., 100, 200, 500, 1000) and press Enter to simulate a coin insertion.")
    print("========================================")
    while True:
        try:
            line = await loop.run_in_executor(None, input)
            value = int(line.strip())
            payload = json.dumps({"type": "coin", "value": value})
            if connected_clients:
                print(f"Broadcasting: {payload}")
                websockets.broadcast(connected_clients, payload)
            else:
                print("No clients connected. Message not sent.")
        except ValueError:
            print("Invalid input. Please enter a number like 100, 200, 500, or 1000.")
        except Exception as e:
            print(f"Error: {e}")

async def main():
    async with websockets.serve(handler, "0.0.0.0", 8081):
        print("WebSocket Server running on ws://0.0.0.0:8081")
        await console_input()

if __name__ == "__main__":
    asyncio.run(main())
