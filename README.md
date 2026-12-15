# 🔢 Mechanical Seven Segment Display

A **mechanical seven segment display** built with an **Arduino UNO**, a
**PCA9685 16-channel servo controller** and **7 SG90 servo motors**.
Instead of LEDs, each segment is a paper-covered cardboard strip that is
physically rotated by a servo. When a segment faces the viewer it is part of
the digit, and when it turns away it is hidden. The display counts from
**0 to 9** automatically.

> Full project report (components, working, problems and solutions):
> [`docs/Mechanical_Seven_Segment_Display_Project_Report.pdf`](docs/Mechanical_Seven_Segment_Display_Project_Report.pdf)

## ✨ Features

- Shows digits **0–9** in a repeating sequence
- Controls 7 servos over just **two wires (I2C)** using the PCA9685
- Uses only the built-in **Wire** library, so no extra library is needed
- Moves only the servos whose state changes, one at a time, to keep current low
- Keeps the servo signal on so the segments are held firmly in place
- Per-servo `showAngle` / `hideAngle` arrays make calibration easy
- Starts automatically on power-up, with no computer or Serial Monitor needed
- Low cost: cardboard, paper, foam board and common electronics

## 🧰 Components

| No. | Component | Qty | Purpose |
|-----|-----------|-----|---------|
| 1 | Arduino UNO | 1 | Main controller |
| 2 | PCA9685 16-channel servo controller | 1 | Generates PWM for the servos over I2C |
| 3 | SG90 servo motor | 7 | Rotates each segment |
| 4 | 3.7V battery + battery holder | 1 | Powers the servos |
| 5 | Cardboard strips 8 cm x 2 cm, covered with white paper | 7 | The seven segments |
| 6 | Cardboard sheet 15 cm x 22 cm + black chart paper | 1 | Base with black background |
| 7 | Foam board | 1 | Strong support for the servos |
| 8 | Jumper wires, USB cable | - | Connections and power for the Arduino |

## 🔌 Circuit Connections

**PCA9685 to Arduino UNO**

| PCA9685 pin | Connected to |
|-------------|--------------|
| VCC | Arduino 5V |
| GND | Arduino GND |
| SDA | Arduino A4 |
| SCL | Arduino A5 |
| V+ | Battery positive (+) |

**Servos to PCA9685**

| Segment | Position | PCA9685 channel |
|---------|----------|-----------------|
| A | Top | 0 |
| B | Top right | 1 |
| C | Bottom right | 2 |
| D | Bottom | 3 |
| E | Bottom left | 4 |
| F | Top left | 5 |
| G | Middle | 6 |

The battery negative (−) goes to the PCA9685 GND, and this GND must be
**common with the Arduino GND**.

### ⚠️ Power notes

- Seven servos draw more current than a USB port can safely give, so power them from a separate battery through the PCA9685 **V+** terminal.
- SG90 servos are rated for about **4.8–6 V**. Keep the V+ supply within the rating of your servos. Do **not** connect two Li-ion cells in series (about 7.4 V) to an SG90.
- Always connect the grounds together, or the servos will behave randomly.

## 🧠 How It Works

```
 aaa
f   b
 ggg
e   c
 ddd
```

| Digit | a | b | c | d | e | f | g |
|-------|---|---|---|---|---|---|---|
| 0 | 1 | 1 | 1 | 1 | 1 | 1 | 0 |
| 1 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| 2 | 1 | 1 | 0 | 1 | 1 | 0 | 1 |
| 3 | 1 | 1 | 1 | 1 | 0 | 0 | 1 |
| 4 | 0 | 1 | 1 | 0 | 0 | 1 | 1 |
| 5 | 1 | 0 | 1 | 1 | 0 | 1 | 1 |
| 6 | 1 | 0 | 1 | 1 | 1 | 1 | 1 |
| 7 | 1 | 1 | 1 | 0 | 0 | 0 | 0 |
| 8 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 9 | 1 | 1 | 1 | 1 | 0 | 1 | 1 |

(1 = segment shown, 0 = hidden)

- The PCA9685 is set to **50 Hz** (20 ms period). An angle from −90° to +90° is converted to a pulse value from **150 to 600**.
- Every segment is **shown at 0°** (middle). To hide a segment, segments a, b, c turn to **+90°** and segments d, e, f, g turn to **−90°**.
- `showDigit()` compares the new digit with the current one and moves only the servos that need to change.
- The Arduino talks to the PCA9685 over I2C at address `0x40`.

### Main functions

| Function | Job |
|----------|-----|
| `pcaInit()` | Wakes up the PCA9685 and sets 50 Hz |
| `setPWM()` | Sends on/off timing of one channel |
| `moveServo()` | Converts an angle to a pulse and moves a servo |
| `showDigit()` | Moves only the servos that must change |
| `loop()` | Counts from 0 to 9 automatically |

## 🚀 How to Run

1. Build the display and wire it as shown above.
2. Open `mechanical_seven_segment_display/mechanical_seven_segment_display.ino` in the **Arduino IDE**.
3. Select **Board: Arduino UNO** and the correct port, then click **Upload**.
4. Connect the servo battery. The display starts counting from 0 to 9.

> Keep the `.ino` file inside a folder with the same name (as in this repo), otherwise the Arduino IDE will complain.

## 🎛️ Calibration

If a segment moves the wrong way or does not line up, edit the arrays at the top of the sketch:

```cpp
int showAngle[7] = { 0,  0,  0,  0,   0,   0,   0 };
int hideAngle[7] = { 90, 90, 90, -90, -90, -90, -90 };
```

Change the hide angle of that servo between `+90` and `-90`, or fine-tune the values, then upload again.

## 🛠️ Problems Faced and Solutions

| Problem | Cause | Solution |
|---------|-------|----------|
| Servos only buzzed and did not move properly | Weak power supply, all servos drawing current together | Separate battery for the servos, and move servos one by one |
| Arduino restarted when servos moved | Voltage drop from high servo current | Separate supply with common ground |
| Some segments moved the wrong way | Servo horns fixed in different directions | Adjusted show/hide angle of each servo |
| Segments sagged when the servo signal stopped | Servo was released and could not hold the paper | Keep the servo signal on all the time |
| Adafruit library not found | Library folder problem | Used the Wire library directly |

## 🔮 Future Scope

- Ultrasonic sensor so the digit changes with the distance of your hand
- Multi-digit display to make a mechanical clock or counter
- Keypad or Bluetooth module to choose the digit
- 3D printed or acrylic segments for better looks and durability

## 🙏 Credits

Idea inspired by the Eazytronic tutorial *"How to Make Mechanical Seven Segment Display Using Servo Motor and Arduino UNO"* on YouTube.

## 📄 License

MIT License. See [LICENSE](LICENSE).

## 👤 Author

**Faisal** – [GitHub](https://github.com/faisal3233)
