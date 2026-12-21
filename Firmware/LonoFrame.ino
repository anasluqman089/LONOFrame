#include <Arduino.h>
#include <FFat.h>
#include <SPI.h>
#include <USB.h>
#include <USBMSC.h>

#include "esp_partition.h"
#include "esp_sleep.h"

// XIAO ESP32-S3 Plus pin mapping
static constexpr gpio_num_t PIN_PWR = GPIO_NUM_1;
static constexpr gpio_num_t PIN_EPD_RST = GPIO_NUM_2;
static constexpr gpio_num_t PIN_EPD_BUSY = GPIO_NUM_3;
static constexpr gpio_num_t PIN_EPD_DC = GPIO_NUM_4;
static constexpr gpio_num_t PIN_EPD_CS = GPIO_NUM_5;
static constexpr gpio_num_t PIN_EPD_SCK = GPIO_NUM_6;
static constexpr gpio_num_t PIN_EPD_DIN = GPIO_NUM_43;
static constexpr gpio_num_t PIN_BTN_NEXT = GPIO_NUM_8;
static constexpr gpio_num_t PIN_MODE = GPIO_NUM_9;

static constexpr uint32_t EPD_WIDTH = 400;
static constexpr uint32_t EPD_HEIGHT = 600;
static constexpr uint32_t EPD_DATA_SIZE = EPD_WIDTH * EPD_HEIGHT / 2;
static constexpr uint32_t MAX_IMAGES = 10;
static constexpr uint64_t SLEEP_MICROSECONDS = 12ULL * 60ULL * 60ULL * 1000000ULL;

USBMSC usbMsc;
const esp_partition_t *storagePartition = nullptr;
RTC_DATA_ATTR uint32_t rtcImageIndex = 0;

static void epdCommand(uint8_t command) {
  digitalWrite(PIN_EPD_DC, LOW);
  digitalWrite(PIN_EPD_CS, LOW);
  SPI.transfer(command);
  digitalWrite(PIN_EPD_CS, HIGH);
}

static void epdData(uint8_t data) {
  digitalWrite(PIN_EPD_DC, HIGH);
  digitalWrite(PIN_EPD_CS, LOW);
  SPI.transfer(data);
  digitalWrite(PIN_EPD_CS, HIGH);
}

static void epdWaitBusy(uint32_t timeoutMs = 60000) {
  uint32_t start = millis();
  while (digitalRead(PIN_EPD_BUSY) == LOW) {
    if (millis() - start >= timeoutMs) {
      Serial.println("EPD busy timeout");
      return;
    }
    delay(10);
  }
  delay(100);
}

static void epdReset() {
  digitalWrite(PIN_EPD_RST, HIGH);
  delay(200);
  digitalWrite(PIN_EPD_RST, LOW);
  delay(20);
  digitalWrite(PIN_EPD_RST, HIGH);
  delay(200);
}

static void epdInit() {
  epdReset();
  epdWaitBusy();
  delay(30);

  epdCommand(0xAA);
  for (uint8_t value : {0x49, 0x55, 0x20, 0x08, 0x09, 0x18}) epdData(value);

  epdCommand(0x01);
  epdData(0x3F);

  epdCommand(0x00);
  epdData(0x5F);
  epdData(0x69);

  epdCommand(0x05);
  for (uint8_t value : {0x40, 0x1F, 0x1F, 0x2C}) epdData(value);

  epdCommand(0x08);
  for (uint8_t value : {0x6F, 0x1F, 0x1F, 0x22}) epdData(value);

  epdCommand(0x06);
  for (uint8_t value : {0x6F, 0x1F, 0x17, 0x17}) epdData(value);

  epdCommand(0x03);
  for (uint8_t value : {0x00, 0x54, 0x00, 0x44}) epdData(value);

  epdCommand(0x60);
  epdData(0x02);
  epdData(0x00);

  epdCommand(0x30);
  epdData(0x08);

  epdCommand(0x50);
  epdData(0x3F);

  epdCommand(0x61);
  epdData(0x01);
  epdData(0x90);
  epdData(0x02);
  epdData(0x58);

  epdCommand(0xE3);
  epdData(0x2F);

  epdCommand(0x84);
  epdData(0x01);
  epdWaitBusy();
}

static void epdRefresh() {
  epdCommand(0x04);
  epdWaitBusy();
  delay(200);

  epdCommand(0x06);
  for (uint8_t value : {0x6F, 0x1F, 0x16, 0x29}) epdData(value);
  delay(200);

  epdCommand(0x12);
  epdData(0x00);
  epdWaitBusy();

  epdCommand(0x02);
  epdData(0x00);
  epdWaitBusy();
}

static void epdSleep() {
  epdCommand(0x07);
  epdData(0xA5);
  delay(100);
}

static void enterDeepSleep() {
  digitalWrite(PIN_PWR, LOW);
  esp_sleep_enable_timer_wakeup(SLEEP_MICROSECONDS);
  esp_sleep_enable_ext1_wakeup((1ULL << PIN_BTN_NEXT), ESP_EXT1_WAKEUP_ALL_LOW);
  esp_deep_sleep_start();
}

static bool endsWithUpperCaseEPD(const String &name) {
  String upper = name;
  upper.toUpperCase();
  return upper.endsWith(".EPD");
}

static void sortImageNames(String names[], uint32_t count) {
  for (uint32_t i = 1; i < count; i++) {
    String value = names[i];
    int32_t j = i - 1;
    while (j >= 0 && names[j] > value) {
      names[j + 1] = names[j];
      j--;
    }
    names[j + 1] = value;
  }
}

static uint32_t findImages(String names[], uint32_t capacity) {
  if (!FFat.begin(false, "/ffat")) {
    return 0;
  }

  File root = FFat.open("/");
  if (!root) {
    return 0;
  }

  uint32_t count = 0;
  File file = root.openNextFile();
  while (file && count < capacity) {
    if (!file.isDirectory()) {
      String name = file.name();
      if (endsWithUpperCaseEPD(name)) {
        names[count++] = name;
      }
    }
    file = root.openNextFile();
  }
  root.close();
  sortImageNames(names, count);
  return count;
}

static bool displayImage(const String &path) {
  File image = FFat.open(path, "r");
  if (!image) {
    Serial.printf("Cannot open %s\n", path.c_str());
    return false;
  }
  if (image.size() != EPD_DATA_SIZE) {
    Serial.printf("Invalid image size: %u (expected %u)\n",
                  static_cast<uint32_t>(image.size()), EPD_DATA_SIZE);
    image.close();
    return false;
  }

  epdInit();
  epdCommand(0x10);

  uint8_t buffer[512];
  uint32_t remaining = EPD_DATA_SIZE;
  while (remaining > 0) {
    uint32_t chunk = min<uint32_t>(remaining, sizeof(buffer));
    int32_t read = image.read(buffer, chunk);
    if (read != static_cast<int32_t>(chunk)) {
      image.close();
      return false;
    }
    for (uint32_t i = 0; i < chunk; i++) epdData(buffer[i]);
    remaining -= chunk;
  }

  image.close();
  epdRefresh();
  epdSleep();
  return true;
}

static int32_t mscRead(uint32_t lba, uint32_t offset, void *buffer, uint32_t bufsize) {
  if (!storagePartition || (lba * 512ULL + offset + bufsize) > storagePartition->size) return -1;
  esp_err_t err = esp_partition_read(storagePartition, lba * 512ULL + offset, buffer, bufsize);
  return err == ESP_OK ? static_cast<int32_t>(bufsize) : -1;
}

static int32_t mscWrite(uint32_t lba, uint32_t offset, uint8_t *buffer, uint32_t bufsize) {
  if (!storagePartition || (lba * 512ULL + offset + bufsize) > storagePartition->size) return -1;
  esp_err_t err = esp_partition_write(storagePartition, lba * 512ULL + offset, buffer, bufsize);
  return err == ESP_OK ? static_cast<int32_t>(bufsize) : -1;
}

static bool mscStartStop(uint8_t, bool, bool) {
  return true;
}

static void enterUsbMassStorage() {
  digitalWrite(PIN_PWR, LOW);
  storagePartition = esp_partition_find_first(
    ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT, "ffat");
  if (!storagePartition) Serial.println("FAT partition 'ffat' not found");

  usbMsc.vendorID("LONO");
  usbMsc.productID("LonoFrame");
  usbMsc.productRevision("1.0");
  usbMsc.onRead(mscRead);
  usbMsc.onWrite(mscWrite);
  usbMsc.onStartStop(mscStartStop);
  usbMsc.mediaPresent(storagePartition != nullptr);
  usbMsc.isWritable(storagePartition != nullptr);
  if (storagePartition) usbMsc.begin(storagePartition->size / 512, 512);
  USB.begin();
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PWR, OUTPUT);
  digitalWrite(PIN_PWR, LOW);
  pinMode(PIN_MODE, INPUT);
  pinMode(PIN_BTN_NEXT, INPUT_PULLUP);
  pinMode(PIN_EPD_RST, OUTPUT);
  pinMode(PIN_EPD_BUSY, INPUT);
  pinMode(PIN_EPD_DC, OUTPUT);
  pinMode(PIN_EPD_CS, OUTPUT);
  digitalWrite(PIN_EPD_CS, HIGH);
  digitalWrite(PIN_EPD_RST, LOW);

  SPI.begin(PIN_EPD_SCK, -1, PIN_EPD_DIN, PIN_EPD_CS);
  SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));

  if (digitalRead(PIN_MODE) == HIGH) {
    enterUsbMassStorage();
    return;
  }

  esp_sleep_wakeup_cause_t wakeup = esp_sleep_get_wakeup_cause();
  if (wakeup == ESP_SLEEP_WAKEUP_TIMER || wakeup == ESP_SLEEP_WAKEUP_EXT1) rtcImageIndex++;

  digitalWrite(PIN_PWR, HIGH);
  delay(50);

  String names[MAX_IMAGES];
  uint32_t imageCount = findImages(names, MAX_IMAGES);
  if (imageCount == 0) {
    Serial.println("No .EPD images found in the FAT partition");
  } else {
    rtcImageIndex %= imageCount;
    Serial.printf("Displaying %s (%u of %u)\n",
                  names[rtcImageIndex].c_str(), rtcImageIndex + 1, imageCount);
    displayImage(names[rtcImageIndex]);
  }

  SPI.end();
  enterDeepSleep();
}

void loop() {
  if (digitalRead(PIN_MODE) == HIGH) delay(100);
  else enterDeepSleep();
}