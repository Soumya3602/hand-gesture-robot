#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>

/* -------- MPU6050 -------- */
#define MPU_ADDR 0x68
int16_t AcX, AcY, AcZ;
float roll, pitch;

/* -------- RECEIVER MAC (CHANGE THIS) -------- */
uint8_t receiverMac[] = {0x88, 0x57, 0x21, 0x78, 0x97, 0xcc};

/* -------- DATA STRUCT -------- */
typedef struct struct_message {
  float roll;
  float pitch;
} struct_message;

struct_message myData;

/* -------- ESP-NOW SEND CALLBACK (NEW FORMAT) -------- */
void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("📤 SEND STATUS → ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "SUCCESS" : "FAILED");
}

/* -------- READ MPU6050 -------- */
void readMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  if (Wire.available() == 6) {
    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();

    pitch = atan2(AcY, AcZ) * 57.3;
    roll  = atan2(AcX, AcZ) * 57.3;
  } else {
    Serial.println("❌ MPU6050 READ ERROR");
  }
}

/* -------- SETUP -------- */
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("🟢 SENDER STARTED");

  /* I2C */
  Wire.begin(21, 22);

  /* Wake MPU6050 */
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  Serial.println("✅ MPU6050 READY");

  /* WiFi */
  WiFi.mode(WIFI_STA);
  Serial.print("📡 SENDER MAC → ");
  Serial.println(WiFi.macAddress());

  /* ESP-NOW */
  if (esp_now_init() != ESP_OK) {
    Serial.println("❌ ESP-NOW INIT FAILED");
    return;
  }
  Serial.println("✅ ESP-NOW INIT OK");

  esp_now_register_send_cb(OnDataSent);

  /* Add Receiver */
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ FAILED TO ADD RECEIVER");
    return;
  }
  Serial.println("✅ RECEIVER ADDED");
}

/* -------- LOOP -------- */
void loop() {
  readMPU();

  Serial.print("📊 Roll: ");
  Serial.print(roll);
  Serial.print(" | Pitch: ");
  Serial.println(pitch);

  myData.roll = roll;
  myData.pitch = pitch;

  Serial.println("📤 SENDING DATA...");

  esp_err_t result = esp_now_send(receiverMac,
                                 (uint8_t *)&myData,
                                 sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("✅ SEND REQUEST OK");
  } else {
    Serial.println("❌ SEND REQUEST ERROR");
  }

  Serial.println("--------------------------------");
  delay(300);
}
