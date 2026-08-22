# Bluetooth Controlled Car — Setup Guide

## 1. Project Requirements

### Hardware

- Arduino Nano
- HC-05 Bluetooth Module
- L298N Motor Driver
- 2 × BO DC Gear Motors
- Car Chassis with Wheels
- 18650 Battery Holder
- 18650 3.7V Battery
- Power Switch
- Breadboard
- Jumper Wires
- USB Cable

---

## 2. Install Arduino IDE

Download and install the **Arduino IDE** on your computer.

After installation:

1. Open Arduino IDE.
2. Connect the Arduino Nano using the USB cable.
3. Wait for the computer to detect the board.
4. Open **Tools → Board**.
5. Select:

```text
Arduino AVR Boards
    → Arduino Nano
```

---

## 3. Select the Processor

Some Arduino Nano boards use the older ATmega328P bootloader.

Go to:

```text
Tools → Processor
```

Try:

```text
ATmega328P
```

If uploading fails with a programmer/bootloader error, try:

```text
ATmega328P (Old Bootloader)
```

Then upload the program again.

---

## 4. Select the COM Port

Connect the Arduino Nano to the computer.

Go to:

```text
Tools → Port
```

Select the COM port corresponding to your Arduino Nano.

Example:

```text
COM3
COM4
COM5
```

If no port appears, check the USB cable and the USB-serial driver used by your particular Nano.

---

## 5. Required Libraries

For the basic Bluetooth-controlled car program, **no external Arduino library is required**.

The program can use the Arduino's built-in serial communication functionality.

Typical functions include:

```cpp
Serial.begin();
Serial.available();
Serial.read();
```

---

## 6. Prepare the Arduino Code

Create a new Arduino sketch:

```text
File → New Sketch
```

Save it as:

```text
Bluetooth_Car
```

The project folder can contain:

```text
Bluetooth-Controlled-Car/
│
├── README.md
├── SETUP.md
├── WIRING.md
├── Bluetooth_Car.ino
└── index.html
```

---

## 7. Upload the Program

Before uploading:

1. Connect the Arduino Nano to the PC.
2. Disconnect motor power if necessary during initial programming.
3. Select the correct board.
4. Select the correct processor.
5. Select the correct COM port.
6. Click **Verify**.
7. Click **Upload**.

You should see:

```text
Done uploading.
```

---

## 8. HC-05 Bluetooth Setup

Power the HC-05 from the Arduino circuit according to the wiring diagram.

The HC-05 should normally show a blinking status LED before pairing.

On an Android phone:

1. Open Bluetooth settings.
2. Turn Bluetooth ON.
3. Search for nearby devices.
4. Select the HC-05.
5. Enter the pairing PIN if requested.

Common HC-05 pairing PINs are:

```text
1234
```

or

```text
0000
```

The exact PIN can vary depending on the module configuration.

---

## 9. Install a Bluetooth Controller App

Use an Android Bluetooth serial/controller application capable of sending characters to the HC-05.

Configure buttons such as:

| Button | Character |
|---|---|
| Forward | `F` |
| Backward | `B` |
| Left | `L` |
| Right | `R` |
| Stop | `S` |

The application should send the character when the corresponding button is pressed.

---

## 10. Test Bluetooth Communication First

Before testing the motors, verify that the HC-05 communicates correctly with the Arduino.

Open:

```text
Tools → Serial Monitor
```

Use the baud rate configured in the Arduino program.

Send a test command such as:

```text
F
```

Then verify that the Arduino receives it.

This helps separate Bluetooth problems from motor-driver problems.

---

## 11. Motor Testing

After Bluetooth communication is confirmed:

1. Turn OFF the power switch.
2. Check all motor-driver wiring.
3. Confirm common ground.
4. Connect the motor power supply.
5. Turn ON the switch.
6. Send:

```text
F
```

The car should move forward.

Then test:

```text
B
L
R
S
```

---

## 12. Direction Correction

If the car moves backward when the `F` command is sent, do not immediately change the software.

First check the motor polarity.

You can reverse the two wires of the affected motor.

For example:

```text
Motor + → Motor -
Motor - → Motor +
```

Do this only with the power disconnected.

---

## 13. Important Power Check

The supplied component list contains a **single 3.7V 18650 battery**.

Before final assembly, verify the required operating voltage of the motors and L298N setup. The L298N has a significant voltage drop, so a single 3.7V cell may not provide enough voltage for reliable motor operation.

If the motors are weak, stalling, or the Arduino resets when they start, investigate the motor supply and current capability rather than assuming the code is faulty.

---

## 14. Recommended First-Power Procedure

Use this sequence:

```text
USB Connected
      ↓
Upload Arduino Code
      ↓
Disconnect USB
      ↓
Check Wiring
      ↓
Check Battery Polarity
      ↓
Power ON
      ↓
Pair HC-05
      ↓
Send STOP
      ↓
Test Forward
      ↓
Test Reverse
      ↓
Test Left / Right
```

---

## 15. Troubleshooting

### Arduino Not Detected

Check:

- USB cable
- COM port
- USB-serial driver
- Arduino Nano board selection
- Processor selection

Try:

```text
ATmega328P
```

and, if required:

```text
ATmega328P (Old Bootloader)
```

---

### HC-05 Not Appearing

Check:

- HC-05 power
- VCC and GND
- Bluetooth status LED
- Phone Bluetooth settings

Restart the HC-05 and search again.

---

### Bluetooth Connected but Car Does Not Move

Check:

- Arduino program
- HC-05 serial wiring
- L298N connections
- Motor power supply
- Common GND
- Motor connections
- Command characters

---

### One Motor Runs, Other Does Not

Check:

- Motor wires
- L298N output terminals
- Motor-driver input pins
- Arduino control pins
- Motor-driver enable pins

---

### Arduino Resets When Motors Start

This is commonly a power/noise problem.

Check:

- Battery current capability
- Motor supply voltage
- Ground connections
- Loose wires
- Motor-driver wiring
- Voltage drop under motor load

Keep the motor supply and logic supply arrangement appropriate for the actual hardware.

---

## 16. Final Verification

Before closing the project enclosure, confirm:

- [ ] Arduino code uploads successfully
- [ ] HC-05 powers on
- [ ] Phone pairs with HC-05
- [ ] `F` moves forward
- [ ] `B` moves backward
- [ ] `L` turns left
- [ ] `R` turns right
- [ ] `S` stops the car
- [ ] Both motors operate correctly
- [ ] Battery polarity is correct
- [ ] Power switch works
- [ ] No wires become excessively hot
- [ ] Motors receive the correct supply voltage

---

## 17. Final Project Test

The completed system should operate as:

```text
Android Phone
      │
      │ Bluetooth
      ▼
    HC-05
      │
      │ Serial
      ▼
 Arduino Nano
      │
      │ Control Signals
      ▼
    L298N
    │    │
    ▼    ▼
 Motor  Motor
    │    │
    └─ Car ─┘
```

Once all five movement commands work reliably, the Bluetooth-controlled car is ready for demonstration.
