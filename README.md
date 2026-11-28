# Miso — ESP32 Virtual Cat

![Miso purring in the app](assets/miso-actual-cat.jpg)

Cover uses the actual app drawing with an added name bubble and purring text.

A little orange cat on your local Wi-Fi. Hover your hand over an IR sensor to
pet Miso, or press a button to feed it.

The ESP32 hosts the whole animated page. After uploading, you can power the
board from USB or a suitable power bank and turn off your laptop.
Open its local IP from a phone or computer on the same Wi-Fi.

## Parts needed

- **1 ESP32 development board** — the Wi-Fi controller that runs the cat page.
- **1 IR obstacle detection sensor module** — active-LOW output and compatible with 3.3 V, to detect your hand.
- **1 momentary pushbutton** — to feed Miso.
- **Jumper wires** — male-to-male, male-to-female or female-to-female to suit your connections.
- **USB data cable** — to upload the program from a computer.
- **USB power source** — a laptop, USB supply or suitable power bank.
- **Phone or computer with a browser**, connected to the same Wi-Fi.

Optional parts are a **breadboard** and a **ZS-1057 screw-terminal expansion board** for easier wiring. The button uses the ESP32's internal pull-up resistor.

## Features

- Animated cat, petting hearts and feeding animation.
- One pet per hand approach and one meal per button press.
- Live counters synchronized across browsers.
- Counts saved to flash every ten seconds while changes are pending.
- Wi-Fi setup portal, with saved network settings reused.
- No Python bridge or cloud service required during operation.

## Hardware and wiring

Use a classic ESP32 development board, a 3.3 V-compatible active-LOW IR obstacle
sensor, a momentary button and jumper wires. A ZS-1057 terminal adapter and
breadboard are optional.

Disconnect power before wiring.

| Part | ESP32 connection |
| --- | --- |
| Sensor VCC | 3V3 |
| Sensor GND | GND |
| Sensor OUT | GPIO27 / P27 |
| Button contact A | GPIO25 / P25 |
| Button contact B | GND |

Use two button legs that connect only while pressed. Verify with a multimeter
if needed. Some legs on four-leg switches are permanently joined internally.
Use separate breadboard contact groups for GPIO25 and GND.
The button uses INPUT_PULLUP and needs no connection to VCC.
GPIO18 and GPIO26 are unused. A servo and red LED are not required.

## Install and upload

1. Install [Arduino IDE](https://www.arduino.cc/en/software/).
2. In Boards Manager, install **esp32 by Espressif Systems**.
   See the [official installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
3. In Library Manager, install **WiFiManager by tzapu**.
4. Open **Virtual_Cat/Virtual_Cat.ino**. Keep cat_page.h in the same folder.
5. Select **Tools > Board > esp32 > ESP32 Dev Module** for a classic ESP32.
6. Connect a USB data cable and select the board's port.
7. Click **Verify**, then **Upload**. Close any other serial-port listener first.
8. If it stays at Connecting, hold BOOT until writing starts, then release.
9. Open Serial Monitor at **115200 baud**.

Tested with ESP32 board package **4.0.0**, WiFiManager **2.0.17**, and a classic
ESP32-D0WD-V3. Other ESP32 variants may need different GPIO assignments.

Uploading replaces the program on the board. Save previous projects first.

## Wi-Fi setup

The sketch reuses network settings already stored on the ESP32.

If setup is required:

1. Join **Miso-Cat-Setup**, password **misocat25**.
2. Stay connected when your phone/laptop reports no internet.
3. Open **http://192.168.4.1** and choose **Configure WiFi**.
4. Select your 2.4 GHz home network and enter its password.
5. Reconnect your phone/laptop to your normal Wi-Fi.

The portal restarts after three minutes if setup is incomplete.

After connection, Serial Monitor prints an address like:

    CAT PAGE: http://192.168.1.57

Use the address printed by **your board**. It depends on your router and can
change. The setup address 192.168.4.1 is used during pairing.

Home Wi-Fi credentials remain on the ESP32. This repository contains no home
Wi-Fi password. The default setup-network password can be changed in the sketch.

## Play

- Hover your hand near the IR sensor to pet Miso.
- Move away before petting again.
- Press and release the GPIO25 button to feed it.
- Keep the page open for live animations.
- Counts continue updating when the browser is closed.
- Counts are periodically saved; sudden power loss may lose the last ten seconds.

## Edit the page

Edit Virtual_Cat/index.html, then regenerate its embedded copy:

    python tools/embed_page.py

Recompile and upload after changing the page.
Python is only needed for this optional editing step.
The included cat_page.h means you can upload without installing Python.

## Files

    README.md
    .gitignore
    Virtual_Cat/
        Virtual_Cat.ino
        cat_page.h
        index.html
    tools/
        embed_page.py

## Troubleshooting

- **No USB port:** use a known USB data cable and try another USB port.
- **Page unavailable:** check power, the current IP in Serial Monitor, and that
  your phone/computer can reach the ESP32. Guest Wi-Fi may isolate devices.
- **Sensor always triggered:** adjust the trimmer and avoid direct sunlight or
  reflective surfaces immediately in front of it.
- **Button does nothing:** verify the contact pair and GPIO25/GND connections.
- **HTML edits missing:** regenerate cat_page.h, upload again, then reload.
- **Power bank turns off:** use one that stays on at the ESP32's relatively low load.

## Upload this project to GitHub

1. Extract this ZIP.
2. Create a GitHub repository, for example **esp32-miso-cat**.
3. Choose **uploading an existing file** or **Add file > Upload files**.
4. Upload the extracted folder's contents, preserving both subfolders.
   README.md should be at the repository root.
5. Commit the files.

Or run these commands from the extracted folder:

    git init
    git add .
    git commit -m "Add ESP32 virtual cat"
    git branch -M main
    git remote add origin https://github.com/YOUR-USERNAME/esp32-miso-cat.git
    git push -u origin main

Replace the example URL with your repository's URL.
GitHub stores the source. The working cat page is hosted on your ESP32's local IP.

## Privacy

The cat application's browser requests go only to /api/state on your ESP32.
There are no analytics scripts, remote fonts, tracking pixels or external app APIs.
Pet/feed counts stay on the ESP32 and are sent to browsers that open its local page.
Your local IP is visible to devices on your own network.
The repository contains no home network password or personal IP address.
The setup-network password is a default included in the source.
Uploading the project to GitHub shares its source and this cover image with GitHub
and, for a public repository, anyone who views it. GitHub receives ordinary
connection information such as your public IP when you use its website.


