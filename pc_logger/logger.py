import serial, requests

PORT = "COM3"                          # <-- your port from Device Manager
URL  = "PASTE_YOUR_WEB_APP_URL_HERE"   # <-- your Apps Script URL

ser = serial.Serial(PORT, 115200, timeout=1)
print("Listening on", PORT)

while True:
    line = ser.readline().decode(errors="ignore").strip()
    parts = line.split(",")
    if len(parts) == 3:
        data = {"id": parts[0], "name": parts[1], "status": parts[2]}
        try:
            requests.post(URL, json=data, timeout=10)
            print("Sent:", data)
        except Exception as e:
            print("Error:", e)