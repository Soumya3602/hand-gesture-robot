#include <esp_now.h>
#include <WiFi.h>

/* -------- MOTOR PINS -------- */
#define IN1 26
#define IN2 27
#define IN3 25
#define IN4 33
#define ENA 14
#define ENB 32

/* -------- STRUCT -------- */
typedef struct struct_message {
  float r;
  float p;
} struct_message;

struct_message myData;

/* -------- MOTOR FUNCTIONS -------- */
void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("ACTION → STOP");
}

void forward(int speedVal) {
  Serial.print("ACTION → FORWARD | Speed: ");
  Serial.println(speedVal);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
}

void backward(int speedVal) {
  Serial.print("ACTION → BACKWARD | Speed: ");
  Serial.println(speedVal);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
}

void leftTurn(int speedVal) {
  Serial.print("ACTION → LEFT | Speed: ");
  Serial.println(speedVal);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
}

void rightTurn(int speedVal) {
  Serial.print("ACTION → RIGHT | Speed: ");
  Serial.println(speedVal);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedVal);
  analogWrite(ENB, speedVal);
}

/* -------- ESP-NOW CALLBACK -------- */
void OnDataRecv(const esp_now_recv_info *info,
                const uint8_t *incomingData,
                int len) {

  memcpy(&myData, incomingData, sizeof(myData));

  float roll  = myData.r;
  float pitch = myData.p;

  Serial.print("DATA → Roll: ");
  Serial.print(roll);
  Serial.print(" | Pitch: ");
  Serial.println(pitch);

  int speedVal = 170;
  int TH = 15;

  if (pitch > TH) {
    forward(speedVal);
  }
  else if (pitch < -TH) {
    backward(speedVal);
  }
  else if (roll > TH) {
    rightTurn(speedVal);
  }
  else if (roll < -TH) {
    leftTurn(speedVal);
  }
  else {
    stopMotors();
  }

  Serial.println("-----------------------------");
}

/* -------- SETUP -------- */
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW INIT FAILED");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("RECEIVER READY");
}

/* -------- LOOP -------- */
void loop() {}
