/*
 * Arduino Nano Bluetooth Controlled Car
 * 
 * Hardware:
 * - Arduino Nano
 * - HC-05 Bluetooth Module
 * - L298N Motor Driver
 * - 2x BO DC Gear Motors
 * - 18650 Battery (3.7V)
 * 
 * Control Commands:
 * F = Forward
 * B = Backward
 * L = Left (Differential Steering)
 * R = Right (Differential Steering)
 * S = Stop
 */

// ============================================
// 1. LIBRARY INCLUDES
// ============================================
#include <SoftwareSerial.h>

// ============================================
// 2. PIN DEFINITIONS
// ============================================
// L298N Motor Driver Pins
const int ENA = 5;   // PWM pin for Left Motor Speed Control
const int IN1 = 7;   // Left Motor Direction Pin 1
const int IN2 = 8;   // Left Motor Direction Pin 2

const int ENB = 6;   // PWM pin for Right Motor Speed Control
const int IN3 = 9;   // Right Motor Direction Pin 1
const int IN4 = 10;  // Right Motor Direction Pin 2

// HC-05 Bluetooth Pins
const int BT_RX = 2; // Arduino receives from HC-05 TXD
const int BT_TX = 3; // Arduino transmits to HC-05 RXD

// ============================================
// 3. BLUETOOTH CONFIGURATION
// ============================================
SoftwareSerial bluetooth(BT_RX, BT_TX); // RX, TX
const int BLUETOOTH_BAUD = 9600; // Change if HC-05 configured differently

// ============================================
// 4. MOTOR SPEED CONFIGURATION
// ============================================
int motorSpeed = 200; // Range: 0-255 (PWM value)

// ============================================
// 5. SETUP FUNCTION
// ============================================
void setup() {
  // Initialize Hardware Serial for debugging
  Serial.begin(9600);
  Serial.println("=========================");
  Serial.println("Bluetooth Car Initializing...");
  
  // Initialize Bluetooth Serial
  bluetooth.begin(BLUETOOTH_BAUD);
  Serial.print("Bluetooth Baud Rate: ");
  Serial.println(BLUETOOTH_BAUD);
  
  // Configure L298N Motor Driver Pins as OUTPUT
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Set initial motor speed (PWM)
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  
  // Safety: Stop motors on startup
  stopCar();
  
  Serial.println("Bluetooth Car Ready!");
  Serial.println("=========================");
  Serial.println("Waiting for commands...");
  Serial.println();
}

// ============================================
// 6. MAIN LOOP
// ============================================
void loop() {
  // Check if Bluetooth data is available
  if (bluetooth.available() > 0) {
    char command = bluetooth.read(); // Read single character
    
    // Ignore newline and carriage return characters
    if (command == '\n' || command == '\r') {
      return; // Skip processing
    }
    
    // Print received command for debugging
    Serial.print("Command: ");
    Serial.println(command);
    
    // ============================================
    // 7. BLUETOOTH COMMAND PROCESSING
    // ============================================
    switch (command) {
      case 'F':
      case 'f':
        moveForward();
        break;
        
      case 'B':
      case 'b':
        moveBackward();
        break;
        
      case 'L':
      case 'l':
        turnLeft();
        break;
        
      case 'R':
      case 'r':
        turnRight();
        break;
        
      case 'S':
      case 's':
        stopCar();
        break;
        
      default:
        // Invalid command - ignore safely
        Serial.print("Invalid command: ");
        Serial.println(command);
        break;
    }
  }
}

// ============================================
// 8. MOVE FORWARD FUNCTION
// ============================================
void moveForward() {
  Serial.println("Moving Forward");
  
  // Left Motor - Forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  
  // Right Motor - Forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  
  // Apply speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// ============================================
// 9. MOVE BACKWARD FUNCTION
// ============================================
void moveBackward() {
  Serial.println("Moving Backward");
  
  // Left Motor - Reverse
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  
  // Right Motor - Reverse
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  
  // Apply speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// ============================================
// 10. TURN LEFT FUNCTION (Differential Steering)
// ============================================
void turnLeft() {
  Serial.println("Turning Left");
  
  // Left Motor - Reverse
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  
  // Right Motor - Forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  
  // Apply speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// ============================================
// 11. TURN RIGHT FUNCTION (Differential Steering)
// ============================================
void turnRight() {
  Serial.println("Turning Right");
  
  // Left Motor - Forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  
  // Right Motor - Reverse
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  
  // Apply speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// ============================================
// 12. STOP CAR FUNCTION
// ============================================
void stopCar() {
  Serial.println("Stopped");
  
  // Left Motor - Stop
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  
  // Right Motor - Stop
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  
  // Optional: Set speed to 0
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ============================================
// 13. OPTIONAL SPEED CONTROL FUNCTION
// ============================================
void setSpeed(int speed) {
  // Constrain speed to valid PWM range
  motorSpeed = constrain(speed, 0, 255);
  
  // Apply new speed to motors
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  
  Serial.print("Speed set to: ");
  Serial.println(motorSpeed);
}
