


void setup() {
  Serial.begin(9600);
}



void (*FUN_array[10])(){
  Ligth_control, connection
};
int FUN_interval[] = { 100, 0 };
unsigned long FUN_timer[] = { millis(), millis() };


void loop() {
  for (int i = 0; i < 2; i++) {
    if ((millis() - FUN_timer[i]) >= FUN_interval[i]) {
      FUN_array[i]();
      FUN_timer[i] = millis();
    }
  }
}

//// Fun==== RECIVE ==============================================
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
  Serial.println("H#" + BN + "*" + CMD + "&");
}


//// Fun==== CONNECTION ==============================================

void connection() {
  // Send("A", "TC");
  // Send("B", "TC");

  String RV = Recive();
  if (RV != "") {
    if (RV.substring(0, 1)!="H") {
      Serial.println(RV);
    }
  }
}


//// Part==== Light Control ==============================================

int la = 0, lb = 0;
int sa = 0, sb = 0;
void Ligth_control() {
  if (digitalRead(15)) {
    if (sa == 0) {
      if (la == 0) {
        Send("A", "L1");

        la = 1;
      } else {
        Send("A", "L0");
        la = 0;
      }
      sa = 1;
    }
  } else {
    sa = 0;
  }

  if (digitalRead(13)) {
    if (sb == 0) {
      if (lb == 0) {
        Send("B", "L1");
        lb = 1;
      } else {
        Send("B", "L0");
        lb = 0;
      }
      sb = 1;
    }
  } else {
    sb = 0;
  }
}