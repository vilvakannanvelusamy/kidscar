Wiring details are mentioned below about the project :
1. Final Wiring Diagram
ESP32 → BTS7960 Connections

ESP32 Pin	BTS7960 Pin	Purpose
VIN (6.5 V from battery/adapter)	VCC logic (BTS7960, if needed)	Power logic side (some boards take 5 V from here)
GND	GND	Common ground between ESP32 and BTS7960
GPIO18	RPWM	Motor forward PWM signal
GPIO19	LPWM	Motor reverse PWM signal
GPIO22	L_EN	Enable left H-bridge
GPIO23	R_EN	Enable right H-bridge
3.3 V	BTS7960 logic VCC (if required)	Logic-level supply
Motor +	BTS7960 OUT1	Motor terminal 1
Motor –	BTS7960 OUT2	Motor terminal 2
Battery +	BTS7960 VCC (power stage)	Motor power input
Battery –	BTS7960 GND	Motor power ground

Important:

BTS7960 VCC (motor power) must be directly from battery (not via ESP32 VIN).

All grounds must be tied together (ESP32, BTS7960, battery).

2. Operational Checklist
✅ Step A – Logic test without motor

Connect only ESP32 + BTS7960 logic pins.

Send forward and reverse commands from Bluetooth app.

Check RPWM / LPWM pins with a multimeter (voltage should change).

✅ Step B – Motor power connection (only if troubleshooting)

Connect BTS7960 motor power from battery.

Keep ESP32 powered separately if needed.

✅ Step C – Full test

Power ESP32 and BTS7960 together (shared GND).

Run Bluetooth control and verify motor rotates forward and reverse.

3. Mobile App Control Flow
Open Bluetooth app (e.g., Serial Bluetooth Terminal).

Pair phone with ESP32 (BT_Motor or your custom name).

Send:

"F" → Forward

"R" → Reverse

"S" → Stop

