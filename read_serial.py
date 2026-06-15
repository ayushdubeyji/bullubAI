import serial
import time
import sys

try:
    ser = serial.Serial('COM3', 115200, timeout=1)
    print("Opened COM3")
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
    print("\nClosed COM3")
except Exception as e:
    print(f"Error: {e}")
