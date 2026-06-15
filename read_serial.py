import serial
import time
import sys

try:
    ser = serial.Serial('COM12', 115200, timeout=1)
    print("Opened COM12")
    end_time = time.time() + 15
    with open("serial_log.txt", "w", encoding="utf-8") as f:
        while time.time() < end_time:
            line = ser.readline()
            if line:
                decoded = line.decode('utf-8', errors='ignore')
                print(decoded, end='')
                f.write(decoded)
                f.flush()
    ser.close()
    print("\nClosed COM12")
except Exception as e:
    print(f"Error: {e}")
