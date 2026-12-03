# Reaction Time Tester
 
A Real Life reaction time test built on an Arduino Mega(this was the only arduino I had around, can also use UNO). After a random delay a buzzer beeps, and you press the button as fast as you can. The LCD shows your reaction time in milliseconds, a message, and your best time.
 
## How it works
 
1. The screen shows **"Press to start"**.
2. Press the button. The screen shows **"Get ready..."** and waits a random 2–6 seconds.
3. The buzzer **beeps**, and the timer starts.
4. Press the button as fast as you can.
5. Your time appears in milliseconds with a message, then your best time. After 5 seconds the screen goes back to the start screen.
 
- Press before the beep and you get **"Too soon!"**.
- Take longer than 3 seconds and you get **"Too slow!"**.
 
| Time | Message |
|---|---|
| < 150 ms | Superhuman! |
| < 200 ms | Lightning fast! |
| < 250 ms | Great reflexes! |
| < 300 ms | Nice! |
| < 400 ms | Not bad |
| < 600 ms | Bit slow... |
| 600 ms+ | Wake up! :) |

## Things I found hard
Since I was not using the proper button, this button does the "button bounce" (when 1 press registers as 2 or more presses) I fixed that by adding a delay after a press to make sure that doesn't happen 
 
## Hardware
 
- Arduino Mega 2560
- 16x2 LCD with an HW-61 I2C backpack
- Buzzer 
- Push button
- Jumper wires
- Breadboard
 
## Wiring
 
| Part | Pin | Mega |
|---|---|---|
| LCD (HW-61) | GND | GND |
| | VCC | 5V |
| | SDA | Pin 20 |
| | SCL | Pin 21 |
| Button | one leg | Pin 2 |
| | other leg (diagonal) | GND |
| Buzzer | + | Pin 8 |
| | −  | GND |
 
I left the A0 pin as it is but activated as it reads electrical noise and i'm using that for true randomness
 
## Setup
 
1. Install the **LiquidCrystal I2C** library by Frank de Brabander from the Arduino Library Manager.
2. Open `reactime/reactime.ino` in the Arduino IDE.
3. Check the settings at the top of the sketch:
   - `LCD_ADDR`: `0x27` on most HW-61 boards. Use `0x3F` if an I2C scanner shows that address.
   - `BUZZER_ACTIVE`: `true` for an active buzzer, which beeps on its own when connected to 5V. `false` for a passive buzzer, which needs a tone.
4. Select **Arduino Mega or Mega 2560** as the board and upload.
 
## Settings
 
| Setting | Default | What it does |
|---|---|---|
| `MIN_WAIT_MS` / `MAX_WAIT_MS` | 2000 / 6000 | Random wait range before the beep |
| `BEEP_MS` | 150 | Beep length |
| `TIMEOUT_MS` | 3000 | Time before "Too slow!" |
| `RESULT_MS` | 5000 | How long the result stays on screen |
 
## Circuit Diagram

![Circuit Diagram](image.png)


## Demo Video

https://github.com/user-attachments/assets/ab4a2b23-ca04-428a-8af4-f41764759cca



## AI Disclosure
As I've never seen the button bounce yet I had used AI to Diagnose it and help me optimise the code to overcome that



Made by [Shesanth M](https://github.com/myxghty)
