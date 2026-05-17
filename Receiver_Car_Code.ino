#include <WiFi.h>
#include <esp_now.h>

// -------- MOTOR PINS --------
#define IN11 19
#define IN12 18
#define IN13 5
#define IN14 17
#define EN1A 33
#define EN1B 25

#define IN21 12
#define IN22 14
#define IN23 27
#define IN24 26
#define EN2A 32
#define EN2B 21

// -------- SETTINGS --------
#define Center 1900
#define Buffer 250

bool invert = true;   // 🔥 SET true to fix reverse movement

// -------- DATA STRUCTURE --------
typedef struct {
  int LX;
  int LY;
  int RX;
  int RY;
  bool button;
} Data;

Data d;

// -------- CALLBACK --------
void onReceive(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  memcpy(&d, incomingData, sizeof(d));

  Serial.print("📡 RX -> ");
  Serial.print("RX:");
  Serial.print(d.RX);
  Serial.print(" RY:");
  Serial.print(d.RY);
  Serial.print(" LY:");
  Serial.print(d.LY);
  Serial.println();
}

// -------- SETUP --------
void setup() {
  Serial.begin(115200);

  pinMode(IN11, OUTPUT); pinMode(IN12, OUTPUT);
  pinMode(IN13, OUTPUT); pinMode(IN14, OUTPUT);
  pinMode(EN1A, OUTPUT); pinMode(EN1B, OUTPUT);

  pinMode(IN21, OUTPUT); pinMode(IN22, OUTPUT);
  pinMode(IN23, OUTPUT); pinMode(IN24, OUTPUT);
  pinMode(EN2A, OUTPUT); pinMode(EN2B, OUTPUT);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  Serial.println("🚗 Mecanum Ready");
}

// -------- LOOP --------
void loop() {

  int x = d.RX - Center;  // Forward/Backward
  int y = d.RY - Center;  // Left/Right
  int rot = d.LY - Center; // Rotation

  int speedX = map(abs(x), 0, 2048, 0, 255);
  int speedY = map(abs(y), 0, 2048, 0, 255);
  int speedR = map(abs(rot), 0, 2048, 0, 255);

  speedX = constrain(speedX, 0, 255);
  speedY = constrain(speedY, 0, 255);
  speedR = constrain(speedR, 0, 255);

  // -------- ROTATION --------
  if (rot > Buffer) {
    RotateRight(speedR);
  }
  else if (rot < -Buffer) {
    RotateLeft(speedR);
  }

  // -------- DIAGONALS --------
  else if (x > Buffer && y > Buffer) {
    TopRight(max(speedX, speedY));
  }
  else if (x > Buffer && y < -Buffer) {
    TopLeft(max(speedX, speedY));
  }
  else if (x < -Buffer && y > Buffer) {
    BottomRight(max(speedX, speedY));
  }
  else if (x < -Buffer && y < -Buffer) {
    BottomLeft(max(speedX, speedY));
  }

  // -------- STRAIGHT --------
  else if (x > Buffer) {
    Forward(speedX);
  }
  else if (x < -Buffer) {
    Backward(speedX);
  }
  else if (y > Buffer) {
    MoveRight(speedY);
  }
  else if (y < -Buffer) {
    MoveLeft(speedY);
  }

  else {
    Stop();
  }

  delay(40);
}

// -------- MOVEMENT FUNCTIONS --------

void Forward(int s) {
  setMotor(HIGH,LOW, HIGH,LOW, HIGH,LOW, HIGH,LOW, s);
  Serial.println("Forward");
}

void Backward(int s) {
  setMotor(LOW,HIGH, LOW,HIGH, LOW,HIGH, LOW,HIGH, s);
  Serial.println("Backward");
}

void MoveRight(int s) {
  setMotor(HIGH,LOW, LOW,HIGH, LOW,HIGH, HIGH,LOW, s);
  Serial.println("Right");
}

void MoveLeft(int s) {
  setMotor(LOW,HIGH, HIGH,LOW, HIGH,LOW, LOW,HIGH, s);
  Serial.println("Left");
}

void RotateRight(int s) {
  setMotor(HIGH,LOW, HIGH,LOW, LOW,HIGH, LOW,HIGH, s);
  Serial.println("Rotate Right");
}

void RotateLeft(int s) {
  setMotor(LOW,HIGH, LOW,HIGH, HIGH,LOW, HIGH,LOW, s);
  Serial.println("Rotate Left");
}

void TopRight(int s) {
  setMotor(HIGH,LOW, LOW,LOW, LOW,LOW, HIGH,LOW, s);
  Serial.println("Top Right");
}

void TopLeft(int s) {
  setMotor(LOW,LOW, HIGH,LOW, HIGH,LOW, LOW,LOW, s);
  Serial.println("Top Left");
}

void BottomRight(int s) {
  setMotor(LOW,LOW, LOW,HIGH, LOW,HIGH, LOW,LOW, s);
  Serial.println("Bottom Right");
}

void BottomLeft(int s) {
  setMotor(LOW,HIGH, LOW,LOW, LOW,LOW, LOW,HIGH, s);
  Serial.println("Bottom Left");
}

void Stop() {
  setMotor(LOW,LOW,LOW,LOW,LOW,LOW,LOW,LOW,0);
  Serial.println("Stop");
}

// -------- MOTOR DRIVER HELPER --------
void setMotor(int a1,int a2,int b1,int b2,int c1,int c2,int d1,int d2,int sp) {

  if (invert) {
    a1 = !a1; a2 = !a2;
    b1 = !b1; b2 = !b2;
    c1 = !c1; c2 = !c2;
    d1 = !d1; d2 = !d2;
  }

  digitalWrite(IN11,a1); digitalWrite(IN12,a2);
  digitalWrite(IN13,b1); digitalWrite(IN14,b2);

  digitalWrite(IN21,c1); digitalWrite(IN22,c2);
  digitalWrite(IN23,d1); digitalWrite(IN24,d2);

  analogWrite(EN1A, sp);
  analogWrite(EN1B, sp);
  analogWrite(EN2A, sp);
  analogWrite(EN2B, sp);
}