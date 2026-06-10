#!/bin/bash
# Script to extract MobileGlues logs from the Android device
echo "Extracting MobileGlues logs..."
adb pull /sdcard/MG/latest.log ./mg_latest.log
if [ $? -eq 0 ]; then
    echo "Log extracted successfully: mg_latest.log"
else
    echo "Error: Failed to extract log. Is the device connected?"
fi
