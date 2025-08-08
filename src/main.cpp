#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Motor driver pins (BTS7960 example)
#define RPWM 18
#define LPWM 19
#define R_EN 23
#define L_EN 22

// PWM settings
const int PWM_FREQ = 5000;
const int PWM_RES = 8; // 0–255
const int RPWM_CH = 0;
const int LPWM_CH = 1;

// ---------- Motor control functions ----------
void forwardMotor(int speed) {
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);
  ledcWrite(RPWM_CH, speed);
  ledcWrite(LPWM_CH, 0);
}

void reverseMotor(int speed) {
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);
  ledcWrite(RPWM_CH, 0);
  ledcWrite(LPWM_CH, speed);
}

void stopMotor() {
  ledcWrite(RPWM_CH, 0);
  ledcWrite(LPWM_CH, 0);
  digitalWrite(R_EN, LOW);
  digitalWrite(L_EN, LOW);
}
// ---------------------------------------------

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_Motor"); // Bluetooth device name
  Serial.println("Bluetooth device is ready to pair");

  // Motor driver pin modes
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);

  // PWM setup
  ledcSetup(RPWM_CH, PWM_FREQ, PWM_RES);
  ledcSetup(LPWM_CH, PWM_FREQ, PWM_RES);
  ledcAttachPin(RPWM, RPWM_CH);
  ledcAttachPin(LPWM, LPWM_CH);

  stopMotor(); // Ensure motor is stopped at startup
}

void loop() {
  if (SerialBT.available()) {
    char cmd = SerialBT.read();
    Serial.print("Received: ");
    Serial.println(cmd);

    if (cmd == 'F') {
      forwardMotor(200); // Speed: 0–255
    }
    else if (cmd == 'R') {
      reverseMotor(200);
    }
    else if (cmd == 'S') {
      stopMotor();
    }
  }
}
