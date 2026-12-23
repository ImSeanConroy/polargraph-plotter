# Polargraph Plotter

A polargraph pen plotter driven by an Arduino, controlled from a small Flask server over USB serial.

- `firmware/` – Arduino sketches
- `server/` – Python (Flask) server that sends commands to the Arduino

## Getting Started

### Prerequisites

- An Arduino board and a USB cable
- [Arduino IDE](https://www.arduino.cc/en/software) (or `arduino-cli`)
- Python 3.9+

### 1. Clone the repo

```bash
git clone git@github.com:ImSeanConroy/polargraph-plotter.git
cd polargraph-plotter
```

### 2. Upload the firmware to the Arduino

1. Plug the Arduino in over USB.
2. Open `firmware/blink/blink.ino` in the Arduino IDE.
3. Select your board under **Tools → Board** and its port under **Tools → Port**.
4. Click **Upload**.

Close the Arduino IDE's Serial Monitor before starting the server: only one program can hold the serial port at a time.

### 3. Create the Python environment

```bash
cd server
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

### 4. Start the server

Set `PORT` near the top of `server/app.py` to your Arduino's serial port (find it with `ls /dev/cu.*` on macOS, or under **Tools → Port** in the Arduino IDE), then:

```bash
python app.py
```

The server runs at `http://localhost:5000`. Try it:

```bash
curl -X POST http://localhost:5000/led/on
curl -X POST http://localhost:5000/led/blink
curl -X POST http://localhost:5000/led/off
```

When you're done, stop the server with `Ctrl+C` and leave the environment with `deactivate`. Next time, just `cd server && source .venv/bin/activate && python app.py`.
