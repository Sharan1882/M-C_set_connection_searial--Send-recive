
Master–Slave Serial Communication System (Arduino)
=================================================

Overview
--------
This project implements a master–slave communication system using Arduino boards
and serial communication. The Master sends control commands to multiple Slave
boards, and slaves respond with sensor or status information.

Communication Protocol
----------------------
Message format:
H#<BoardName>*<Command>&   (Master to Slave)
R#<BoardName>*<Response>&  (Slave to Master)

Example:
H#A*L1&        -> Turn ON light on Board A
H#B*L0&        -> Turn OFF light on Board B
R#A*IR_Work&   -> IR sensor triggered on Board A

System Architecture
-------------------
Master Board:
- Sends control commands
- Receives slave responses
- Uses millis() based scheduling
- Handles multiple functions using function pointers

Slave Board:
- Receives commands from master
- Controls LED output
- Reads IR sensor
- Sends sensor status to master
- Forwards messages not addressed to it

Master Code – Key Functions
---------------------------
Send(BN, CMD)      : Sends formatted command
Recive()           : Reads serial data
Devide()           : Splits message into board name and command
Ligth_control()    : Button-based light control
connection()       : Handles incoming serial messages

Slave Code – Key Functions
--------------------------
check()            : Validates and routes messages
control()          : Executes commands (L1, L0)
IR_control()       : Sends IR sensor status
Serial2_send()     : Forwards messages via SoftwareSerial

Hardware Connections
--------------------
Slave Board:
- LED       -> Digital Pin 2
- IR Sensor -> Digital Pin 3
- SoftwareSerial RX -> Pin 10
- SoftwareSerial TX -> Pin 11

Master Board:
- Control buttons -> Pins 15 and 13
- Serial via USB

Notes
-----
- Message length limited to 20 characters
- Dynamic memory used in Devide() function
- Suitable for small distributed control systems

Applications
------------
- Multi-node lighting control
- Sensor–actuator networks
- IoT and SCADA prototypes
