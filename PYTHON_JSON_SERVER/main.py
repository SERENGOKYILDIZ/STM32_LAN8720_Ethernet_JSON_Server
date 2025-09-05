import socket
import json
import time

HOST = "192.168.0.50"
PORT = 5000

def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((HOST, PORT))
        while True:
            s.sendall(b"/DATA")
            data = s.recv(1024)
            if data:
                try:
                    sensor_data = json.loads(data.decode())
                    print("JSON Received:", sensor_data)
                except json.JSONDecodeError:
                    print("JSON could not be parsed:", data.decode())
            time.sleep(2)

if __name__ == "__main__":
    main()
