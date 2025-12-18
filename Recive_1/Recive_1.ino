#include <SoftwareSerial.h>
// software serial #1: RX = digital pin 10, TX = digital pin 11

SoftwareSerial portOne(10, 11);

int led = 2;
int IR = 3;

//=========== Board_Name ============

String Board_Name = "A";

//=============================
void setup() {
  Serial.begin(9600);
  portOne.begin(9600);

  pinMode(led, OUTPUT);
  pinMode(IR, INPUT);
}

// BOARD A

void loop() {

  // char buffer[20] = "";
  // if (Serial.available() > 0) {
  //   Serial.readBytesUntil('\n', buffer, 20);

  //   if (check(buffer)) {
  //     //portOne.print("1:");
  //     portOne.println(buffer);
  //   }
  // }

  check();
  Serial2_send();
  IR_control();
}



//// Fun==== RECIVE ==============================================


void check() {
  portOne.listen();

  String rsv = Recive();
  if (rsv != "") {
    if (rsv.substring(0, 1) == "H") {
      char** dvrs = Devide(rsv);
      // String bn=
      if (String(dvrs[0]) == Board_Name) {
        control(dvrs[1]);
      } else {
        portOne.println(rsv);
      }
    }
  }
}

String Recive() {
  char buffer[20] = "";
  if (Serial.available() > 0) {
    Serial.readBytesUntil('\n', buffer, 20);
  }
  return buffer;
}


char** Devide(String rv) {
  int s_v = rv.indexOf('#');
  int s_p = rv.indexOf('*');
  int e_v = rv.indexOf('&');

  String BN = rv.substring(s_v + 1, s_p);
  String CNT = rv.substring(s_p + 1, e_v);

  // Dynamically allocate memory for the strings
  char* str1 = strdup(BN.c_str());
  char* str2 = strdup(CNT.c_str());

  // Dynamically allocate memory for the array of strings
  char** array = (char**)malloc(2 * sizeof(char*));

  // Assign the strings to the array
  array[0] = str1;
  array[1] = str2;

  return array;
}



//// Fun==== SEND ==============================================
void Send(String BN, String CMD) {
  Serial.println("R#" + BN + "*" + CMD + "&");
}


void Serial2_send() {
  portOne.listen();
  char buffer[20] = "";
  if (portOne.available() > 0) {
    portOne.readBytesUntil('\n', buffer, 20);
    Serial.println(buffer);
  }
}


//// Part==== Light Control ==============================================

void control(String cnt) {
  if (cnt == "L1") {
    digitalWrite(led, 1);
  }
  if (cnt == "L0") {
    digitalWrite(led, 0);
  }
}

//// Part==== Sensor Control ==============================================

void IR_control() {
  if (!digitalRead(IR)) {

    Send(Board_Name, "IR_Work");
  }
}