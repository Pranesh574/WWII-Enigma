# ESP32 3-Rotor Mini Enigma Machine

A functional **3-Rotor Enigma cipher simulator** built for the **ESP32** and simulated in **Wokwi**. Use three potentiometers to dial in the starting rotor positions, type messages over the Serial Monitor, and watch live rotor stepping and encrypted output on an SSD1306 OLED display.

- **Live Wokwi Simulation:** [Open Project on Wokwi](https://wokwi.com/projects/484276959830897665)

## Features
- **Classic 3-Rotor Architecture:** Uses authentic Rotor I, II, and III wirings, notch positions (`Q`, `E`, `V`), and Reflector B.
- **Reciprocal Encryption:** Because of the reflector, encrypting and decrypting use the exact same process—reset the rotors to the same starting positions and feed in the ciphertext to recover the original message.
- **Analog Rotor Tuning:** Three potentiometers let you dial in the starting offsets (`A`–`Z`) for each rotor before encoding.
- **Live OLED Display:** Shows current rotor positions (`Pos: X Y Z`) and the latest character substitution (`A -> G`).
- **Non-Letter Passthrough:** Spaces and punctuation pass through untouched without stepping the rotors.

## Hardware / Wokwi Components
- **ESP32 DevKit C v4**
- **SSD1306 OLED Display (128×64, I²C address `0x3C`)**
- **3× Potentiometers** (Rotor I, Rotor II, Rotor III starting positions)

## Pin Wiring
| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| SSD1306 OLED | `VCC` / `GND` | `3V3` / `GND` |
| SSD1306 OLED | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` |
| Potentiometer 1 (Rotor I) | `SIG` | `GPIO 34` |
| Potentiometer 2 (Rotor II) | `SIG` | `GPIO 35` |
| Potentiometer 3 (Rotor III) | `SIG` | `GPIO 32` |
| All Potentiometers | `VCC` / `GND` | `3V3` / `GND` |

## Required Libraries
Install these via the **Wokwi Library Manager** (or Arduino IDE Library Manager):
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## How to Run (Wokwi)
1. Open the live simulation directly at [wokwi.com/projects/484276959830897665](https://wokwi.com/projects/484276959830897665) (or fork it to save your own copy).
2. Confirm `Adafruit GFX Library` and `Adafruit SSD1306` are present in the Library Manager.
3. Start the simulation and open the **Serial Monitor** at **115200 baud**.

## Usage
1. **Set Starting Key:** Adjust the three potentiometers to choose the starting rotor letters (`A`–`Z`).
2. **Encrypt:** Type any `A–Z` text into the Serial Monitor and press Enter.
3. **Reset / Sync:** Send `!` in the Serial Monitor to reset the rotors back to the current potentiometer positions.
4. **Decrypt:** Dial the exact same starting positions (or send `!` without moving the pots) and enter the ciphertext to recover the original plaintext.

### Quick Symmetry Test
1. Turn all three potentiometers to `A` (`0`).
2. Type `HELLO` → note the ciphertext output.
3. Send `!` to reset rotors back to `A A A`.
4. Type the ciphertext → output returns `HELLO`.

## Project Files
- `sketch.ino` — ESP32 firmware with forward/backward rotor mapping, reflector logic, stepping, and OLED rendering.
- `diagram.json` — Complete Wokwi circuit schematic and wiring.

## Future Upgrade Ideas
- **Plugboard (Steckerbrett):** Add a 26-entry swap array before and after the rotors.
