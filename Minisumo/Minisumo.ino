//Motores
int const pwmL = 11;
int const motorL1 = 10;
int const motorL2 = 9;
int const pwmR = 6;
int const motorR1 = 7;
int const motorR2 = 8;

//Pulsador
int const pushBottom = 5;

//Módulo
int const module = 2;

//Sensores Infrarrojos
int const irUR = A1;
int const irUL = A3;

//Sensores Distancia
int const largeL = A6;
int const largeR = A5;

//byte
byte ul = 0, ur = 0, dl = 0, dr = 0, l = 0, r = 0;
byte largeSensors = l + r;
byte irSensors = ul + ur;
byte sensors = irSensors + largeSensors;

//Variables
int strategy = 0;
String last_m = "";
String last_s = "";
bool s1 = 0;


void setup() {
  Serial.begin(9600);

  pinMode(pwmR, 1);
  pinMode(motorR1, 1);
  pinMode(motorR2, 1);
  pinMode(pwmL, 1);
  pinMode(motorL1, 1);
  pinMode(motorL2, 1);

  pinMode(module, 0);

  pinMode(irUR, 0);
  pinMode(irUL, 0);

  pinMode(largeR, 0);
  pinMode(largeL, 0);

  //test();
  //delay(5000);
}

void loop() {

  int lineUL = analogRead(irUL);
  int lineUR = analogRead(irUR);

  int frontL = analogRead(largeL);
  int frontR = analogRead(largeR);

  Serial.print(lineUL);
  Serial.print(" - ");
  Serial.print(lineUR);
  Serial.print(" //  ");
  Serial.print(frontL);
  Serial.print(" - ");
  Serial.print(frontR);
  Serial.print(" //  ");
  Serial.println(strategy);
  
  switch (strategy){
    case 0:
      Serial.println(strategy);
      break;
    case 1:
      Serial.println(strategy);
      
      battle();
      break;
    case 2:
      Serial.println(strategy);
      break;
    case 3:
      Serial.println(strategy);
      break;
  }

  if (digitalRead(pushBottom) == 1) {strategy++; delay(300);}
  if (strategy > 3) {strategy = 0;}
  
  //if (digitalRead(module) == 1) {rounds();}     MODULO
} 

void rounds() {
  switch (strategy){
    case 0:
      Serial.println(strategy);
      battle();
      break;
    case 1:
      Serial.println(strategy);
      t_right(0, 255, 500);
      battle();
      break;
    case 2:
      Serial.println(strategy);
      t_go(255, 255, 100);
      t_left(255, 0, 250);
      battle();
      break;
    case 3:
      Serial.println(strategy);
      battle();
      break;
  }
}


void battle() {
  while (true) {
    int lineUL = analogRead(irUL);
    int lineUR = analogRead(irUR);

    int frontL = analogRead(largeL);
    int frontR = analogRead(largeR);

    if (lineUL < 50) {ul = B00001000;}
    else {ul = B00000000;}
    if (lineUR < 50) {ur = B00000100;}
    else {ur = B00000000;}
    if (frontL > 135) {l = B00000010;} 
    else {l = B00000000;}
    if (frontR > 135) {r = B00000001;} 
    else {r = B00000000;}
    
    largeSensors = l + r;
    irSensors = ul + ur;
    sensors = irSensors + largeSensors;

    
    if (sensors == B00000000){
      t_back(255, 255, 250);
      t_left(0, 255, 250);
      find();
      break;
      }
    else if (sensors == B00000001){
      t_back(255, 255, 250);
      t_left(0, 255, 250);
      find();
      break;
      }
    else if (sensors == B00000010){
      t_back(255, 255, 250);
      t_left(0, 255, 250);
      find();
      break;
      }
    else if (sensors == B00000011){
      t_back(255, 255, 250);
      t_left(0, 255, 250);
      find();
      break;
    }
    else if (sensors == B00001111){
      go(255, 255);
      break;
    }

    else {
      find();
    }
    
  }
}

void find() {  
  
  while (largeSensors != B00000011) {
    if (irSensors == B00001000) {
      left(0, 255);
      if (l == B00000010) {
        last_s = "left";
        go(255, 255);
      }
      else if (r == B00000001) {
        last_s = "right";
        right(255, 0);
      }
      else if (last_s == "right") {
        right(255, 0);
      }
      else if (last_s == "left") {
        left(0, 255);
      }
    }
    else if (irSensors == B00000100) {
      right(255, 0);
      if (r == B00000001) {
        last_s = "right";
        go(255, 255);
      }
      else if (l == B00000010) {
        last_s = "left";
        left(0, 255);
      }
      else if (last_s == "left") {
        left(0, 255);
      }
      else if (last_s == "right") {
        right(255, 0);
      }
    }
    else if (irSensors == B00000000) {
      left(0, 255);
      if (l == B00000010) {
        last_s = "left";
        go(255, 255);
      }
      else if (r == B00000001) {
        last_s = "right";
        right(255, 0);
      }
      else if (last_s == "right") {
        right(255, 0);
      }
      else if (last_s == "left") {
        left(0, 255);
      }
    }
    else if (largeSensors == B00000000) {
      right(255, 0);
      if (r == B00000001) {
        last_s = "right";
        go(255, 255);
      }
      else if (l == B00000010) {
        last_s = "left";
        left(0, 255);
      }
      else if (last_s == "left") {
        left(0, 255);
      }
      else if (last_s == "right") {
        right(255, 0);
      }
    }
    break;
  }
}  

void go(byte speedL, byte speedR) {
    digitalWrite(motorL1, 1);
    digitalWrite(motorL2, 0);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 1);
    digitalWrite(motorR2, 0);
    analogWrite(pwmR, speedR);
}

void back(byte speedL, byte speedR) {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 1);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 1);
    analogWrite(pwmR, speedR);
}

void left(byte speedL, byte speedR) {
    digitalWrite(motorL1, 1);
    digitalWrite(motorL2, 0);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 1);
    analogWrite(pwmR, speedR);
}

void right(byte speedL, byte speedR) {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 1);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 1);
    digitalWrite(motorR2, 0);
    analogWrite(pwmR, speedR);
}

void stop() {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 0);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 0);
}

void t_go(byte speedL, byte speedR, int T) {
    digitalWrite(motorL1, 1);
    digitalWrite(motorL2, 0);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 1);
    digitalWrite(motorR2, 0);
    analogWrite(pwmR, speedR);
    delay(T);
}

void t_back(byte speedL, byte speedR, int T) {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 1);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 1);
    analogWrite(pwmR, speedR);
    delay(T);
}

void t_left(byte speedL, byte speedR, int T) {
    digitalWrite(motorL1, 1);
    digitalWrite(motorL2, 0);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 1);
    analogWrite(pwmR, speedR);
    delay(T);
}

void t_right(byte speedL, byte speedR, int T) {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 1);
    analogWrite(pwmL, speedL);
    digitalWrite(motorR1, 1);
    digitalWrite(motorR2, 0);
    analogWrite(pwmR, speedR);
    delay(T);
}

void t_stop(int T) {
    digitalWrite(motorL1, 0);
    digitalWrite(motorL2, 0);
    digitalWrite(motorR1, 0);
    digitalWrite(motorR2, 0);
    delay(T);
}

void test() {
  while (1) {
    t_go(255, 50, 1000);
    t_stop(1000);
    t_back(255, 0, 1000);
    t_stop(1000);
    t_left(0, 50, 1000);
    t_stop(1000);
    t_right(255, 0, 1000);
    t_stop(1000);
  }
}
