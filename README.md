# SMART LAB GUARDIAN
## Secure and Automated Laboratory Control System Using LPC2148

---

## PROJECT POSTER

![Smart Lab Guardian Poster](Images/Poster/Smart%20Lab%20Guardian_%20Secure%20Laboratory%20Control%20Poster.png)

---

## PROJECT OVERVIEW

Smart Lab Guardian is an embedded systems project developed using the LPC2148 ARM7 microcontroller. It provides a secure and automated laboratory control system by integrating password-based authentication, Real-Time Clock (RTC), IR remote control and external interrupt functionality.

The system uses a 4×4 matrix keypad for password entry and an LCD to display system messages, time, date and laboratory status.

The TSOP1738 IR receiver receives signals from an IR remote control. The RC5 protocol is used to decode the received commands and control two LEDs.

External interrupts are used to trigger emergency indication and access the RTC configuration menu.

This project demonstrates the integration of multiple embedded peripherals into a single laboratory monitoring and control application.

---

## KEY FEATURES

- Password-based laboratory access.
- 4×4 matrix keypad for password entry.
- LCD interface for displaying system information.
- RTC for maintaining time, date and weekday.
- RTC configuration through an external interrupt.
- TSOP1738 IR receiver for receiving remote signals.
- RC5 protocol decoding for IR remote operation.
- Independent ON/OFF control of two LEDs.
- Emergency indication using an external interrupt.
- Buzzer indication during emergency operation.

---

## HARDWARE COMPONENTS

1. LPC2148 ARM7 Microcontroller
2. 4×4 Matrix Keypad
3. 16×2 LCD Display
4. TSOP1738 IR Receiver
5. IR Remote Control
6. LEDs
7. Buzzer
8. Resistors
9. Connecting Wires

---

## SOFTWARE REQUIREMENTS

- Keil µVision IDE
- Embedded C
- LPC2148 Device Support
- ARM7 Toolchain
- Flash Magic (for programming, if used)

---

## SYSTEM ARCHITECTURE

The LPC2148 acts as the central controller and communicates with the keypad, LCD, RTC, IR receiver, LEDs, buzzer and external interrupt pins.

![System Block Diagram](Images/Block_Diagrams/BlockDiagram.png)

---

## SYSTEM FLOWCHART

The flowchart illustrates the overall operation of the Smart Lab Guardian system, starting from initialization and password authentication to RTC operations, IR remote control and emergency indication.

![System Flowchart](Images/FlowCharts/FlowChart.png)

---

## WORKING PRINCIPLE

1. The LPC2148 microcontroller initializes the LCD, keypad, RTC, IR receiver, LEDs, buzzer and external interrupts.

2. A welcome message is displayed on the LCD.

3. The user enters the password through the 4×4 matrix keypad.

4. The system checks the entered password and displays the corresponding access message.

5. The RTC maintains the current time, date and weekday, which can be displayed on the LCD.

6. The RTC configuration menu can be accessed through EINT1.

7. The TSOP1738 receives IR signals from the remote control.

8. The RC5 module decodes the received remote commands.

9. Based on the decoded command, the system switches LED1 and LED2 ON or OFF.

10. EINT0 triggers the emergency indication routine. The LCD displays an emergency message and the buzzer provides an audible indication.

11. The system continues monitoring inputs and responding to user operations.

---

## HARDWARE IMPLEMENTATION

The hardware setup consists of the LPC2148 development board interfaced with the LCD, keypad, TSOP1738 receiver, LEDs and buzzer.

![Hardware Setup](Images/Hardware/Hardware_Setup.jpeg)

---

## LCD OUTPUTS

### 1. PASSWORD DISPLAY

**Welcome Message**

![Welcome Message](Images/LCD_Outputs/password_display/Welcome_Message.jpeg)

**Password Entry**

![Password Entry](Images/LCD_Outputs/password_display/Password_entry.jpeg)

### 2. RTC DISPLAY

**RTC Menu**

![RTC Menu](Images/LCD_Outputs/RTC_Display/RTC_MENU.jpeg)

**Menu Display**

![Menu Display](Images/LCD_Outputs/RTC_Display/Menu_Display.jpeg)

### 3. LABORATORY ACCESS STATUS

**Lab Accessed**

![Lab Accessed](Images/LCD_Outputs/Lab_Access/Lab_Accessed.jpeg)

**Lab Closed**

![Lab Closed](Images/LCD_Outputs/Lab_Access/Lab_Closed.jpeg)

### 4. EMERGENCY SHUTDOWN INDICATION

![Emergency Indication](Images/LCD_Outputs/Emergency_shutdown/Emergency.jpeg)

### 5. TSOP1738 IR REMOTE OPERATION

**LED 1 ON**

![LED 1 ON](Images/LCD_Outputs/TSOP1738/TSOP-Light1_ON.jpeg)

**LED 1 OFF**

![LED 1 OFF](Images/LCD_Outputs/TSOP1738/TSOP-Light1_OFF.jpeg)

**LED 2 ON**

![LED 2 ON](Images/LCD_Outputs/TSOP1738/TSOP-Light2_ON.jpeg)

**LED 2 OFF**

![LED 2 OFF](Images/LCD_Outputs/TSOP1738/TSOP-Light2_OFF.jpeg)

---

## PIN CONFIGURATION

| Component | LPC2148 Pin |
|---|---|
| TSOP1738 IR Receiver | P0.20 |
| LED1 | P0.4 |
| LED2 | P0.5 |
| Buzzer | P0.6 |
| EINT0 | P0.1 |
| EINT1 | P0.3 |
| Keypad Rows | P1.16 – P1.19 |
| Keypad Columns | P1.20 – P1.23 |

**Note:** LED outputs are active-low in the current implementation.

---

## RC5 REMOTE CONTROL COMMANDS

| Remote Command | Operation |
|---|---|
| Command 1 | LED1 ON |
| Command 2 | LED1 OFF |
| Command 3 | LED2 ON |
| Command 4 | LED2 OFF |

---

## EXTERNAL INTERRUPT FUNCTIONS

| Interrupt | Pin | Function |
|---|---|---|
| EINT0 | P0.1 | Emergency indication |
| EINT1 | P0.3 | RTC configuration menu |

The interrupt service routines set flags, and the main program handles the corresponding operations.

---

## FIRMWARE MODULES

| File | Description |
|---|---|
| main.c | Main program and system coordination |
| rtc.c | RTC initialization and operations |
| rtc_interrupt.c | RTC menu-related functionality |
| eint.c | External interrupt configuration |
| shutdown.c | Emergency indication routine |
| rc5.c | RC5 IR signal decoding |
| kpm.c | Keypad interfacing |
| lcd.c | LCD interfacing |
| delay.c | Delay generation |

---

## REPOSITORY STRUCTURE

```text
SMART-LAB-GUARDIAN/
│
├── Documentation/
│   ├── Applications.txt
│   ├── Hardware_Components.txt
│   ├── Limitations_and_Future_Enhancements.txt
│   ├── Module_Description.txt
│   ├── System_Architecture.txt
│   ├── System_Flowchart.txt
│   ├── System_Overview.txt
│   ├── Testing_and_Verification.txt
│   └── Working_Principle.txt
│
├── Source/
│   ├── main.c
│   ├── rtc.c
│   ├── rtc_interrupt.c
│   ├── eint.c
│   ├── shutdown.c
│   ├── rc5.c
│   ├── kpm.c
│   ├── lcd.c
│   └── delay.c
│
├── Header/
│   ├── rtc.h
│   ├── ext_interrupt.h
│   ├── rc5.h
│   ├── rc5_defines.h
│   ├── kpm.h
│   ├── kpm_defines.h
│   ├── lcd.h
│   ├── lcd_defines.h
│   ├── delay.h
│   ├── rtc_defines.h
│   ├── eint_defines.h
│   ├── defines.h
│   └── types.h
│
├── Images/
│   ├── Block_Diagrams/
│   │   └── BlockDiagram.png
│   │
│   ├── FlowCharts/
│   │   └── FlowChart.png
│   │
│   ├── Hardware/
│   │   └── Hardware_Setup.jpeg
│   │
│   ├── LCD_Outputs/
│   │   ├── Emergency_shutdown/
│   │   │   └── Emergency.jpeg
│   │   ├── Lab_Access/
│   │   │   ├── Lab_Accessed.jpeg
│   │   │   └── Lab_Closed.jpeg
│   │   ├── password_display/
│   │   │   ├── Welcome_Message.jpeg
│   │   │   └── Password_entry.jpeg
│   │   ├── RTC_Display/
│   │   │   ├── Menu_Display.jpeg
│   │   │   └── RTC_MENU.jpeg
│   │   └── TSOP1738/
│   │       ├── TSOP-Light1_OFF.jpeg
│   │       ├── TSOP-Light1_ON.jpeg
│   │       ├── TSOP-Light2_OFF.jpeg
│   │       └── TSOP-Light2_ON.jpeg
│   │
│   └── Poster/
│       └── Smart Lab Guardian_ Secure Laboratory Control Poster.png
│
└── README.md
```

---

## APPLICATIONS

- Laboratory access management demonstrations.
- Embedded security and authentication systems.
- Remote-controlled laboratory equipment indicators.
- RTC-based monitoring applications.
- Microcontroller-based automation projects.
- Embedded systems learning and development.

---

## LIMITATIONS AND FUTURE ENHANCEMENTS

### Limitations

- Password authentication is based on the implemented firmware.
- The current IR remote operation is limited to predefined RC5 commands.
- Emergency operation provides an indication through the LCD and buzzer; it does not independently guarantee physical isolation of laboratory equipment.

### Future Enhancements

- Add RFID or biometric authentication.
- Implement wireless monitoring using Wi-Fi or Bluetooth.
- Add data logging for laboratory access records.
- Integrate actual equipment control with appropriate safety hardware.
- Add remote monitoring through a web or mobile application.

---

## CONCLUSION

The Smart Lab Guardian project demonstrates the integration of password authentication, RTC, keypad, LCD, IR remote control and external interrupts using the LPC2148 ARM7 microcontroller.

The project provides practical experience in Embedded C programming, peripheral interfacing, interrupt handling and modular firmware development.

It serves as a foundation for developing more advanced and secure laboratory automation systems.
