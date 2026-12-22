import threading
import time

import serial
from flask import Flask, jsonify

PORT = "/dev/cu.usbmodem11301"

app = Flask(__name__)
lock = threading.Lock()


def send(command):
    with lock:
        arduino.reset_input_buffer()
        arduino.write((command + "\n").encode())
        return arduino.readline().decode().strip()


@app.post("/led/<state>")
def led(state):
    if state not in ("on", "off", "blink"):
        return jsonify(error="use on, off or blink"), 400
    reply = send(state.upper())
    if reply != "ok":
        return jsonify(error="no reply from Arduino"), 504
    return jsonify(led=state)


if __name__ == "__main__":
    arduino = serial.Serial(PORT, 115200, timeout=2)
    time.sleep(2)        # opening the port resets the Arduino, so let it boot
    app.run(port=5000)   # don't add debug=True: it opens the port twice
