# ESP32 Bottle Detector with Google Gemini API

This project uses an ESP32-CAM to capture images and send them to the Google Gemini API to detect if a plastic bottle is present.

## Project Structure

- `test_api.py`: A Python script to test the API key and detection logic from your computer.
- `esp32_cam_bottle_detector.ino`: The Arduino firmware for the ESP32-CAM.

## Prerequisites

1.  **Hardware**: ESP32-CAM module (AI-Thinker model recommended) + FTDI programmer.
2.  **Software**:
    -   Arduino IDE with ESP32 board support installed.
    -   Python 3.x (for testing).

## Setup Instructions

### 1. Test the API (Optional but Recommended)

Before uploading code to the ESP32, verify your API key works.

1.  Install Python dependencies:
    ```bash
    pip install requests
    ```
2.  Find or take a picture of a bottle (e.g., `bottle.jpg`).
3.  Run the test script:
    ```bash
    python test_api.py bottle.jpg
    ```
    You should see `Result: BOTTLE DETECTED`.

### 2. Configure ESP32 Firmware

1.  Open `esp32_cam_bottle_detector.ino` in Arduino IDE.
2.  Update the Wi-Fi credentials:
    ```cpp
    const char* ssid = "YOUR_WIFI_SSID";
    const char* password = "YOUR_WIFI_PASSWORD";
    ```
3.  (Optional) If you are not using the AI-Thinker model, adjust the pin definitions.

### 3. Upload to ESP32-CAM

1.  Select Board: `AI Thinker ESP32-CAM`.
2.  Connect GPIO 0 to GND to enter flash mode.
3.  Upload the code.
4.  Disconnect GPIO 0 from GND and press the Reset button.

### 4. Usage

1.  Open the Serial Monitor (baud rate 115200).
2.  Wait for "WiFi connected".
3.  Type `c` in the Serial Monitor and press Enter to capture an image.
4.  The ESP32 will send the image to Gemini and print the result:
    -   `RESULT: 1 (BOTTLE DETECTED)`
    -   `RESULT: 0 (NO BOTTLE)`
