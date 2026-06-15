import serial
import time

try:
    ser = serial.Serial()
    ser.port = 'COM12'
    ser.baudrate = 115200
    ser.dtr = False
    ser.rts = False
    ser.open()
    
    print("Reading logs...")
    end_time = time.time() + 15
    with open("serial_log.txt", "w", encoding="utf-8") as f:
        while time.time() < end_time:
            line = ser.readline()
            if line:
                decoded = line.decode('utf-8', errors='ignore')
                f.write(decoded)
                f.flush()
    ser.close()
    print("Done")
except Exception as e:
    print(f"Error: {e}")
