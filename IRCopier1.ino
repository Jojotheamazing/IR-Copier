#define RAW_BUFFER_LENGTH 300
#define NO_LED_FEEDBACK_CODE

#include <Arduino.h>
#include <IRremote.hpp>
#include <Preferences.h>

constexpr uint8_t IR_RX = 3;
constexpr uint8_t IR_TX = 4;
constexpr uint8_t LED_PIN = 10;

constexpr uint8_t BUTTON_COUNT = 5;
constexpr uint8_t BUTTON_PINS[BUTTON_COUNT] = { 0, 1, 5, 6, 7 };

constexpr unsigned long HOLD_TIME = 3000;
constexpr unsigned long LEARN_TIMEOUT = 15000;
constexpr unsigned long DEBOUNCE_MS = 35;

constexpr size_t MAX_TIMINGS = RAW_BUFFER_LENGTH - 1;
constexpr uint8_t CARRIER_KHZ = 38;

Preferences storage;

struct IRCommand {
  uint16_t length;
  uint16_t timings[MAX_TIMINGS];
};

IRCommand commands[BUTTON_COUNT] = {};

struct ButtonState {
  bool lastReading = HIGH;
  bool stableState = HIGH;
  bool holdHandled = false;
  unsigned long changedAt = 0;
  unsigned long pressedAt = 0;
};

ButtonState buttons[BUTTON_COUNT];

int learningButton = -1;
unsigned long learningStarted = 0;

void flashLED(int count, int onTime, int offTime) {
  for (int i = 0; i < count; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(onTime);
    digitalWrite(LED_PIN, LOW);
    delay(offTime);
  }
}

void commandKey(int index, char *key, size_t size) {
  snprintf(key, size, "button%d", index + 1);
}

void loadCommands() {
  for (int i = 0; i < BUTTON_COUNT; i++) {
    char key[12];
    commandKey(i, key, sizeof(key));

    if (storage.getBytesLength(key) == sizeof(IRCommand)) {
      storage.getBytes(key, &commands[i], sizeof(IRCommand));

      if (commands[i].length > MAX_TIMINGS) {
        commands[i].length = 0;
      }
    }
  }
}

void sendCommand(int index) {
  IRCommand &command = commands[index];

  if (command.length == 0) {
    Serial.println("Button has no saved command.");
    flashLED(5, 60, 60);
    return;
  }

  IrReceiver.stop();
  digitalWrite(LED_PIN, HIGH);

  IrSender.sendRaw(
    command.timings,
    command.length,
    CARRIER_KHZ);

  digitalWrite(LED_PIN, LOW);
  delay(100);
  IrReceiver.start();

  Serial.printf("Sent button %d\n", index + 1);
}

void startLearning(int index) {
  learningButton = index;
  learningStarted = millis();

  IrReceiver.resume();

  Serial.printf(
    "Learning button %d. Release button and press TV remote key.\n",
    index + 1);
}

void processLearning() {
  if (learningButton < 0) {
    return;
  }

  if (millis() - learningStarted >= LEARN_TIMEOUT) {
    learningButton = -1;
    digitalWrite(LED_PIN, LOW);
    Serial.println("Learning timed out.");
    flashLED(5, 60, 60);
    return;
  }

  digitalWrite(LED_PIN, (millis() / 250) % 2);

  if (!IrReceiver.decode()) {
    return;
  }

  auto flags = IrReceiver.decodedIRData.flags;
  auto rawLength = IrReceiver.irparams.rawlen;

  if ((flags & IRDATA_FLAGS_WAS_OVERFLOW) || (flags & IRDATA_FLAGS_IS_REPEAT) || rawLength < 4 || rawLength - 1 > MAX_TIMINGS) {
    IrReceiver.resume();
    return;
  }

  IRCommand captured = {};
  captured.length = rawLength - 1;

  bool valid = true;

  // Skip the initial gap before the IR frame.
  for (size_t i = 1; i < rawLength; i++) {
    uint32_t duration =
      uint32_t(IrReceiver.irparams.rawbuf[i]) * MICROS_PER_TICK;

    if (duration > UINT16_MAX || duration == 0) {
      valid = false;
      break;
    }

    captured.timings[i - 1] = uint16_t(duration);
  }

  IrReceiver.resume();

  if (!valid) {
    Serial.println("Signal too long. Try another command.");
    return;
  }

  int index = learningButton;
  char key[12];
  commandKey(index, key, sizeof(key));

  size_t written = storage.putBytes(
    key, &captured, sizeof(captured));

  learningButton = -1;
  digitalWrite(LED_PIN, LOW);

  if (written == sizeof(captured)) {
    commands[index] = captured;
    Serial.printf("Saved button %d\n", index + 1);
    flashLED(3, 150, 150);
  } else {
    Serial.println("Flash storage failed.");
    flashLED(5, 60, 60);
  }
}

void processButton(int index) {
  ButtonState &button = buttons[index];
  bool reading = digitalRead(BUTTON_PINS[index]);
  unsigned long now = millis();

  if (reading != button.lastReading) {
    button.lastReading = reading;
    button.changedAt = now;
  }

  if (now - button.changedAt >= DEBOUNCE_MS && reading != button.stableState) {
    button.stableState = reading;

    if (reading == LOW) {
      button.pressedAt = now;
      button.holdHandled = false;
    } else {
      if (!button.holdHandled && learningButton < 0) {
        sendCommand(index);
      }
    }
  }

  if (button.stableState == LOW && !button.holdHandled && now - button.pressedAt >= HOLD_TIME) {
    button.holdHandled = true;
    startLearning(index);
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Hello world!");
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  for (int i = 0; i < BUTTON_COUNT; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  storage.begin("irremote", false);
  loadCommands();

  IrSender.begin(IR_TX);
  IrReceiver.begin(IR_RX, DISABLE_LED_FEEDBACK);

  flashLED(2, 200, 150);
  Serial.println("IR remote ready.");
}

void loop() {
  for (int i = 0; i < BUTTON_COUNT; i++) {
    processButton(i);
  }

  if (learningButton >= 0) {
    processLearning();
  } else if (IrReceiver.decode()) {
    IrReceiver.resume();
  }
  
  delay(1);
}