import serial
import time
from pynput import keyboard

SERIAL_PORT = 'COM6' # Adjusted to your verified port
BAUD_RATE = 115200

try:
    esp32 = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)
    time.sleep(2) 
    print(f"Connected to ESP32 on {SERIAL_PORT}")
    print("Controls Active. Press ESC to exit.")
except Exception as e:
    print(f"Error: {e}")
    exit()

active_keys = set()

def send_commands():
    if not active_keys:
        esp32.write(b' ') # Send space to center stick channels
        return

    for key in active_keys:
        try:
            esp32.write(key.encode('utf-8'))
        except Exception:
            pass

def on_press(key):
    try:
        char = key.char.lower()
        if char in ['w', 's', 'a', 'd', 'q', 'e', 'n', 'm']:
            if char not in active_keys:
                active_keys.add(char)
            # Continuously send while pressed to ensure ESP32 catches incremental keys
            send_commands()
    except AttributeError:
        if key == keyboard.Key.esc:
            return False

def on_release(key):
    try:
        char = key.char.lower()
        if char in active_keys:
            active_keys.remove(char)
            send_commands()
    except AttributeError:
        pass

with keyboard.Listener(on_press=on_press, on_release=on_release) as listener:
    listener.join()

esp32.close()