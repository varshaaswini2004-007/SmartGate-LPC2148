# SmartGate – Authorized Visitor Management System with Password-Protected RTC Configuration

<p align="center">
  <strong>ARM7 LPC2148 | Embedded C | Keil µVision | Proteus</strong>
</p>

---

## 1. Project Overview

SmartGate is an embedded-based authorized visitor management system developed using the ARM7 LPC2148 microcontroller. The system provides controlled visitor access through ID verification, password authentication and Real-Time Clock (RTC) functionality.

It records visitor entry and exit information and displays relevant details through an LCD interface.

## 2. Project Objectives

- Implement secure visitor identification and authorization.
- Maintain visitor entry and exit records.
- Provide password-protected RTC configuration.
- Display visitor information through an LCD.
- Develop a reliable embedded-based access management system.

## 3. Hardware Requirements

| S.No | Component | Description |
|---|---|---|
| 1 | LPC2148 | ARM7 microcontroller |
| 2 | LCD Display | Displays visitor information and system status |
| 3 | Matrix Keypad | Visitor ID and password input |
| 4 | RTC Module | Maintains real-time date and time |
| 5 | Push Buttons | Entry, exit and control operations |
| 6 | Power Supply | Provides required operating voltage |
| 7 | Connecting Wires | Hardware interfacing |

## 4. Software Requirements

| S.No | Software / Tool | Purpose |
|---|---|---|
| 1 | Keil µVision IDE | Embedded C programming and compilation |
| 2 | Proteus Design Suite | Circuit design and simulation |
| 3 | Embedded C | Firmware development |
| 4 | ARM7 LPC2148 | Target microcontroller |

## 5. System Architecture

The LPC2148 acts as the central processing unit and interfaces with the LCD, keypad, RTC and push buttons.

| Module | Function |
|---|---|
| LPC2148 | Main controller and processing |
| Keypad | Accepts visitor ID and password |
| LCD | Displays system messages and visitor details |
| RTC | Maintains date and time |
| Push Buttons | Controls visitor entry and exit operations |

## 6. Working Principle

1. **Initialization:** Initialize LCD, GPIO, keypad and RTC.
2. **Visitor Identification:** Enter a four-digit visitor ID through the keypad.
3. **Authentication:** Verify the entered ID against the predefined visitor database.
4. **Entry Operation:** Record the visitor's entry time after authorization.
5. **Exit Operation:** Record the visitor's exit time.
6. **Duration Calculation:** Calculate the visitor's total stay duration.
7. **RTC Configuration:** Allow time configuration through password authentication.
8. **LCD Display:** Display visitor details and system status.

## 7. Software Development

The firmware is developed using Embedded C in Keil µVision IDE.

| Software Module | Description |
|---|---|
| GPIO Configuration | Configures input and output pins |
| LCD Interfacing | Displays visitor information |
| Keypad Interfacing | Reads visitor ID and password |
| RTC Communication | Reads and configures real-time clock |
| Authentication | Validates visitor identification |
| Entry/Exit Management | Records visitor entry and exit information |

## 8. Simulation and Testing

The compiled HEX file generated using Keil µVision is loaded into the LPC2148 microcontroller model in Proteus.

The simulation is used to verify circuit connections and observe the system's functional behavior.

## 9. Applications

- Corporate offices
- Educational institutions
- Residential buildings
- Restricted access areas
- Visitor reception systems

## 10. Future Enhancements

- RFID-based visitor identification.
- Biometric authentication.
- Database integration for visitor records.
- PC-based visitor monitoring.
- Wireless notifications.

## 11. Conclusion

SmartGate provides an embedded-based solution for visitor identification and entry/exit management using the ARM7 LPC2148 microcontroller. The integration of keypad, LCD and RTC functionality supports secure and organized visitor management.


