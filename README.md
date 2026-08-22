# Bluetooth Controlled Car

## 📌 Project Overview

The **Bluetooth Controlled Car** is a simple Arduino-based robotic vehicle that can be controlled wirelessly from a smartphone using an **HC-05 Bluetooth module**.

An **Arduino Nano** receives movement commands through Bluetooth and controls two DC gear motors through an **L298N motor driver**. The car can move **forward, backward, left, right, and stop**.

This project is suitable for beginners learning Arduino, motor control, Bluetooth communication, and basic robotics. Similar Arduino Nano + HC-05 + L298N implementations use single-character commands sent from a phone to control motor direction.

---

## 🎯 Project Objectives

- Learn basic Arduino programming
- Understand DC motor control
- Learn how an L298N motor driver works
- Communicate between a smartphone and Arduino using HC-05
- Build a basic Bluetooth-controlled robot car
- Understand forward, reverse, left, right, and stop commands

---

## 🧰 Components Required

| Component | Qty |
|---|---:|
| Jumper Wires M-M | 1 |
| Screw Set | 1 |
| USB Charging Cable | 1 |
| Arduino Nano | 1 |
| Connecting Wires | 1 |
| Car Chassis with Wheels | 1 |
| BO DC Gear Motors | 2 |
| HC-05 Bluetooth Module | 1 |
| Breadboard | 1 |
| 18650 Battery Holder | 1 |
| L298N Motor Driver Module | 1 |
| 18650 Battery 3.7V | 1 |
| Power Switch ON/OFF | 1 |

---

## ⚙️ How It Works

The system follows this sequence:

```text
Smartphone
    │
    │ Bluetooth
    ▼
 HC-05 Module
    │
    │ Serial Commands
    ▼
 Arduino Nano
    │
    │ Motor Control Signals
    ▼
 L298N Motor Driver
    │
    ├── Left Motor
    │
    └── Right Motor
```

The smartphone sends a command through Bluetooth. The HC-05 receives the command and passes it to the Arduino Nano. The Arduino interprets the command and controls the L298N, which drives the two DC motors.

---

## 🎮 Basic Control Commands

| Command | Action |
|---|---|
| `F` | Forward |
| `B` | Backward |
| `L` | Left |
| `R` | Right |
| `S` | Stop |

These command mappings are commonly used in Arduino Bluetooth car projects.

---

## 🔋 Power System

The project uses a **3.7V 18650 Li-ion battery** with a battery holder.

> ⚠️ **Important:** Check the voltage and current requirements of the particular BO motors and L298N module before powering the complete vehicle. A single 3.7V cell may not provide sufficient voltage for some motor/chassis combinations.

Keep the Arduino, HC-05, and motor-driver grounds connected together.

For better motor performance, the battery and motor-driver supply should be selected according to the actual motor voltage/current requirements.

---

## 📱 Bluetooth Control

The HC-05 communicates with the Arduino using serial communication.

Typical HC-05 modules use **9600 baud** for normal communication, although the actual baud rate should be verified if the module has previously been configured differently.

The phone must:

1. Enable Bluetooth.
2. Search for the HC-05.
3. Pair with the module.
4. Open a compatible Bluetooth controller application.
5. Send movement commands.

> **Note:** HC-05 uses Bluetooth Classic and is generally intended for Android-style serial Bluetooth control; ordinary iOS apps do not provide the same access to HC-05 serial connections.

---

## 🧠 Learning Outcomes

After completing this project, you should understand:

- Arduino Nano digital I/O
- Serial communication
- Bluetooth communication
- H-bridge motor control
- DC motor direction control
- Robot-car mechanical assembly
- Smartphone-to-microcontroller communication
- Basic embedded-system troubleshooting

---

## 🛠️ Software Requirements

- Arduino IDE
- Arduino Nano board package
- USB driver appropriate for the Nano's USB-serial chip
- Bluetooth controller application for Android

No external Arduino library is required for a basic HC-05 serial-control implementation.

---

## 🔧 Project Development Flow

```text
1. Assemble chassis
        ↓
2. Install DC motors
        ↓
3. Mount Arduino Nano
        ↓
4. Connect L298N motor driver
        ↓
5. Connect HC-05
        ↓
6. Connect battery holder and switch
        ↓
7. Upload Arduino program
        ↓
8. Pair HC-05 with phone
        ↓
9. Test Forward / Backward
        ↓
10. Test Left / Right / Stop
```

---

## ⚠️ Important Safety Notes

- Do not short-circuit the 18650 battery.
- Use a suitable protected/quality Li-ion cell and holder.
- Verify polarity before powering the circuit.
- Do not connect the battery directly to Arduino I/O pins.
- Ensure the motor-driver ground and Arduino ground are common.
- Motors can generate electrical noise and voltage spikes, so unexpected Arduino resets may require improved power distribution and filtering.
- Disconnect the battery while changing wiring.

---

## 🧪 Testing Checklist

- [ ] Arduino Nano powers on
- [ ] L298N receives motor power
- [ ] HC-05 powers on
- [ ] HC-05 pairs with phone
- [ ] Bluetooth commands are received
- [ ] Left motor works
- [ ] Right motor works
- [ ] Forward movement works
- [ ] Reverse movement works
- [ ] Left turn works
- [ ] Right turn works
- [ ] Stop command works
- [ ] Power switch works correctly

---

## 🚀 Possible Improvements

Once the basic car works, the project can be upgraded with:

- PWM speed control
- Smartphone joystick control
- Headlights
- Buzzer
- Battery-voltage monitoring
- Obstacle avoidance using ultrasonic sensors
- Line-following capability
- ESP32-based Wi-Fi/Bluetooth control
- Custom Android controller
- Autonomous driving

---

## 📂 Recommended Project Files

```text
Bluetooth-Controlled-Car/
│
├── README.md
├── SETUP.md
├── WIRING.md
├── Bluetooth_Car.ino
└── index.html
```

`README.md` explains the project, `SETUP.md` covers software and installation, `WIRING.md` documents the hardware connections, and `Bluetooth_Car.ino` contains the Arduino program.

---

## ✅ Expected Result

After successful assembly and programming, the car should respond to commands received from the smartphone over Bluetooth and move in the selected direction.

**Final result:**

> 📱 Smartphone → HC-05 → Arduino Nano → L298N → DC Motors → 🚗 Movement
