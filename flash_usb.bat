cd .pio\build\xiao-esp32s3
pio pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 write_flash 0x10000 firmware.bin
pio pkg exec -p tool-esptoolpy -- esptool.py --chip esp32s3 erase_region 0xe000 0x2000
