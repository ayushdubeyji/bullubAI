import serial
import time

try:
    ser = serial.Serial('COM12', 115200, timeout=1)
    
    # Reset into app
    ser.setDTR(False)
    ser.setRTS(True)
    time.sleep(0.1)
    ser.setDTR(False)
    ser.setRTS(False)
    
    print("Reset board. Reading logs...")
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
