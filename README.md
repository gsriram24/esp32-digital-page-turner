# ESP32 Bluetooth Page Turner

A wireless page turner for digital sheet music using an ESP32 microcontroller. This device simulates keyboard arrow keys over Bluetooth, allowing hands-free page turns while playing an instrument.

## Features

-   Bluetooth connectivity to computers, tablets, and phones
-   Two-button control for next and previous page
-   Visual feedback via LED:
    -   Quick blink when page is turned
    -   Slow blink when not connected
    -   Off when connected and idle
-   Debounced button inputs for reliable operation
-   Low latency response for timely page turns

## Hardware Requirements

-   ESP32 Development Board (NodeMCU-32S or similar)
-   2 × Push Buttons
-   Jumper wires for connections
-   USB cable for programming

## Wiring Instructions

1. Next Page Button:

    - Connect one terminal to D4
    - Connect other terminal to GND

2. Previous Page Button:
    - Connect one terminal to D13
    - Connect other terminal to GND

The built-in LED is used for status indication.

## Software Setup

1. Install PlatformIO in VS Code
2. Clone/download this repository
3. Open the project in VS Code with PlatformIO
4. Connect your ESP32 via USB
5. Upload the code using PlatformIO

## Usage

1. Power on the ESP32 (via USB or battery)
2. Enable Bluetooth on your device
3. Look for "ESP32 BLE Keyboard" in Bluetooth settings
4. Pair with the device
5. Open your sheet music app
6. Press buttons to turn pages:
    - Right button (D4): Next page
    - Left button (D13): Previous page

## Compatible Apps

Works with any app that accepts keyboard input, including:

-   forScore
-   Newzik
-   MobileSheets
-   Any PDF reader
-   Any presentation software

## LED Status Indicators

-   Fast blink: Button pressed (page turn)
-   Slow blink: Not connected to Bluetooth
-   Off: Connected and ready

## Troubleshooting

-   If buttons seem unresponsive, check your wiring
-   If LED blinks slowly, check Bluetooth connection
-   If double-triggering occurs, please report an issue

## Development

Built using:

-   PlatformIO
-   ESP32 Arduino framework
-   ESP32 BLE Keyboard library

## License

Open source - feel free to modify and improve!
