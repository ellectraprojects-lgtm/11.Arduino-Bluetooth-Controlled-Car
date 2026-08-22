# Bluetooth Controlled Car — Wiring Guide

## 1. Wiring Overview

The project uses:

- Arduino Nano
- HC-05 Bluetooth Module
- L298N Motor Driver
- 2 × BO DC Gear Motors
- 18650 Battery Holder
- Power Switch

### System Connection

```text
                  ┌─────────────────┐
                  │   Smartphone    │
                  └────────┬────────┘
                           │ Bluetooth
                           ▼
                    ┌─────────────┐
                    │    HC-05    │
                    └──────┬──────┘
                           │ Serial
                           ▼
                    ┌─────────────┐
                    │ Arduino Nano│
                    └──────┬──────┘
                           │
                    Motor Control
                           │
                           ▼
                    ┌─────────────┐
                    │    L298N    │
                    │Motor Driver │
                    └─────┬───┬───┘
                          │   │
                       Motor  Motor
```

---

# 2. Arduino Nano → L298N

Use the following pin assignment in the Arduino code.

| Arduino Nano | L298N | Function |
|---|---|---|
| D7 | IN1 | Left motor direction 1 |
| D8 | IN2 | Left motor direction 2 |
| D9 | IN3 | Right motor direction 1 |
| D10 | IN4 | Right motor direction 2 |
| D5 | ENA | Left motor speed/PWM |
| D6 | ENB | Right motor speed/PWM |
| GND | GND | Common ground |

### Important

If using PWM speed control:

- Remove the **ENA jumper** from the L298N.
- Remove the **ENB jumper** from the L298N.
- Connect ENA to Arduino **D5**.
- Connect ENB to Arduino **D6**.

If you want full-speed operation only, the ENA/ENB jumpers can remain installed and the Arduino PWM connections are not required.

---

# 3. L298N → Motors

Connect the two DC gear motors as follows.

### Left Motor

```text
L298N OUT1 → Left Motor wire 1
L298N OUT2 → Left Motor wire 2
```

### Right Motor

```text
L298N OUT3 → Right Motor wire 1
L298N OUT4 → Right Motor wire 2
```

If one motor rotates in the opposite direction from what is expected, swap the two wires of that motor.

---

# 4. HC-05 → Arduino Nano

Use SoftwareSerial so that USB serial communication remains available for debugging.

| HC-05 | Arduino Nano | Function |
|---|---|---|
| VCC | 5V* | Power |
| GND | GND | Ground |
| TXD | D2 | HC-05 → Arduino RX |
| RXD | D3 through voltage divider | Arduino TX → HC-05 RX |

Recommended software serial configuration:

```text
Arduino D2 = RX
Arduino D3 = TX
```

### HC-05 Serial Flow

```text
HC-05 TXD ───────────────► Arduino D2 (RX)

Arduino D3 (TX) ──┬──────► HC-05 RXD
                  │
             Voltage
             Divider
```

---

# 5. HC-05 RX Voltage Protection

The HC-05's RX input is a 3.3V logic input on many breakout boards. To protect it when using the Arduino Nano's 5V TX signal, use a voltage divider.

Example:

```text
Arduino D3
   │
  1 kΩ
   │
   ├──────────────► HC-05 RXD
   │
  2 kΩ
   │
  GND
```

This reduces the Arduino's approximately 5V TX signal to approximately 3.3V.

> Check the documentation of your specific HC-05 breakout board. Some boards include onboard level shifting, but you should not assume this without verification.

---

# 6. Battery → L298N

The battery must power the motor side of the L298N.

Basic connection:

```text
18650 Battery
     │
     ▼
Power Switch
     │
     ├────────────► L298N +12V / VS
     │
     └────────────► L298N GND
```

The actual battery voltage and motor voltage must be compatible with the motors and L298N module.

### Important Battery Note

The listed project contains:

```text
1 × 3.7V 18650 Battery
```

A single 3.7V nominal cell may be insufficient for some BO motors, particularly when used through an L298N because the L298N has a substantial voltage drop.

**Do not increase the battery voltage simply to make the car faster.** Select the motor supply based on the motor's rated voltage and current requirements.

---

# 7. Common Ground

All control electronics must share a common ground.

```text
Arduino GND
     │
     ├──────── HC-05 GND
     │
     └──────── L298N GND
```

A missing common ground can cause unreliable Bluetooth or motor-control behavior.

---

# 8. Arduino Nano Power

During programming, power the Nano through USB.

For standalone operation, use an appropriate regulated supply connected to the Nano's power input according to the board's specifications.

Do **not** connect the raw motor supply directly to an Arduino I/O pin.

A good practice is to keep the motor-current path separate from sensitive logic connections while maintaining a common ground.

---

# 9. Complete Pin Map

### Arduino Nano

| Pin | Connected To | Purpose |
|---|---|---|
| D2 | HC-05 TXD | Bluetooth RX |
| D3 | HC-05 RXD via divider | Bluetooth TX |
| D5 | L298N ENA | Left motor PWM |
| D6 | L298N ENB | Right motor PWM |
| D7 | L298N IN1 | Left motor direction |
| D8 | L298N IN2 | Left motor direction |
| D9 | L298N IN3 | Right motor direction |
| D10 | L298N IN4 | Right motor direction |
| GND | HC-05 + L298N | Common ground |
| 5V | HC-05* | Logic power |

---

# 10. Motor Direction Logic

The L298N uses two input signals for each motor.

### Left Motor

| IN1 | IN2 | Motor |
|---|---|---|
| LOW | LOW | Stop |
| HIGH | LOW | Direction 1 |
| LOW | HIGH | Direction 2 |
| HIGH | HIGH | Brake/stop |

### Right Motor

| IN3 | IN4 | Motor |
|---|---|---|
| LOW | LOW | Stop |
| HIGH | LOW | Direction 1 |
| LOW | HIGH | Direction 2 |
| HIGH | HIGH | Brake/stop |

The actual physical direction depends on the motor polarity and how the motors are mounted.

---

# 11. Bluetooth Command Mapping

The Arduino program should use the following commands:

| Character | Car Action |
|---|---|
| `F` | Forward |
| `B` | Backward |
| `L` | Left |
| `R` | Right |
| `S` | Stop |

### Forward

```text
Left Motor  → Forward
Right Motor → Forward
```

### Backward

```text
Left Motor  → Reverse
Right Motor → Reverse
```

### Left

```text
Left Motor  → Reverse/Stop
Right Motor → Forward
```

### Right

```text
Left Motor  → Forward
Right Motor → Reverse/Stop
```

### Stop

```text
Left Motor  → Stop
Right Motor → Stop
```

---

# 12. Complete Wiring Diagram

```text
                         SMARTPHONE
                             │
                         Bluetooth
                             │
                             ▼
                        ┌─────────┐
                        │  HC-05  │
                        └─────────┘
                         │  │  │
                    TX ──┘  │  └── RX
                         │  │
                         ▼  ▼
                       D2   D3
                         \   /
                       ┌─────────┐
                       │ Arduino │
                       │  Nano   │
                       └────┬────┘
                            │
              ┌─────────────┼──────────────┐
              │             │              │
             D7-D10        D5/D6          GND
              │             │              │
              ▼             ▼              │
        ┌──────────────────────────┐       │
        │          L298N           │◄──────┘
        │                          │
        │ IN1 IN2 IN3 IN4         │
        │ ENA       ENB           │
        │                          │
        │ OUT1 OUT2   OUT3 OUT4   │
        └───┬────┬─────┬────┬─────┘
            │    │     │    │
            ▼    ▼     ▼    ▼
          LEFT MOTOR   RIGHT MOTOR

Battery
  │
  ▼
Switch
  │
  ├──────────► L298N VS/+12V
  │
  └──────────► L298N GND
```

---

# 13. Wiring Checklist

- [ ] Arduino Nano connected to L298N GND
- [ ] HC-05 GND connected to common GND
- [ ] HC-05 TXD connected to Nano D2
- [ ] HC-05 RXD connected through suitable level shifting/divider to D3
- [ ] L298N IN1 connected to D7
- [ ] L298N IN2 connected to D8
- [ ] L298N IN3 connected to D9
- [ ] L298N IN4 connected to D10
- [ ] L298N ENA connected to D5 if PWM is used
- [ ] L298N ENB connected to D6 if PWM is used
- [ ] Left motor connected to OUT1/OUT2
- [ ] Right motor connected to OUT3/OUT4
- [ ] Battery polarity checked
- [ ] Power switch installed in the battery positive path
- [ ] Motor supply voltage verified
- [ ] No short circuits present

---

# 14. First Power-Up Procedure

Do not immediately test the car at full power.

Follow this sequence:

```text
1. Disconnect battery
        ↓
2. Check every connection
        ↓
3. Upload Arduino program through USB
        ↓
4. Disconnect USB if required
        ↓
5. Lift the wheels off the ground
        ↓
6. Connect battery
        ↓
7. Turn ON power switch
        ↓
8. Pair HC-05
        ↓
9. Send STOP
        ↓
10. Test Forward
        ↓
11. Test Reverse
        ↓
12. Test Left / Right
```

Keeping the wheels off the ground during the first motor test reduces the risk of unexpected movement.

---

# 15. Troubleshooting

## Motor Runs in the Wrong Direction

Swap the two wires of that motor:

```text
OUT1 ↔ OUT2
```

or

```text
OUT3 ↔ OUT4
```

Do this with power disconnected.

---

## Both Motors Run in Opposite Directions

Check the motor polarity and the forward/reverse logic in the Arduino program.

---

## HC-05 Connects but Commands Do Nothing

Check:

```text
HC-05 TXD → Nano D2
Nano D3 → HC-05 RXD
```

Also confirm that the baud rate in the Arduino program matches the HC-05 configuration.

---

## Arduino Resets When Motors Start

Check the power system first:

- Battery current capability
- Motor supply voltage
- Common ground
- Loose connections
- Motor-driver wiring
- Electrical noise from motors

Avoid powering the motors from the Arduino's 5V pin.

---

## ⚠️ Final Safety Check

The **18650 battery is a high-energy Li-ion cell**. Never short its terminals, reverse its polarity, physically damage it, or charge it with an unsuitable charger.

Before connecting the battery, verify the complete power path with a multimeter and confirm that the motor supply is appropriate for the actual motors being used.
