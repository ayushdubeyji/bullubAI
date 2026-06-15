call C:\esp\v6.0.1\esp-idf\export.bat
python -m esptool -p COM12 -b 460800 --before default_reset --after hard_reset --chip esp32s3 write_flash --flash_mode dio --flash_freq 40m --flash_size 4MB 0x0 build/bootloader/bootloader.bin 0x8000 build/partition_table/partition-table.bin 0x10000 "..\assets (2).bin" 0x110000 build/xiaozhi.bin
