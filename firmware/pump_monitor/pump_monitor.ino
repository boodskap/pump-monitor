// Solar pump monitor: Seeed XIAO nRF52840 + Wio-SX1262 + SCT-013-030 current clamp.
// Looks at the motor's current every few seconds and reports at once when the pump starts,
// stops, runs dry or is left on. Sleeping, radio, LoRaWAN and settings are in sensor_node.h,
// which every sensor product shares.
#include "pump_math.h"
#include "sensor_node.h"

constexpr uint8_t PIN_CLAMP = A0;  // D0, the only analog pin that the radio leaves free

pump::Watch watch;
uint32_t lastMa = 0;
bool untold = false;  // something changed that no report has told yet

// Seconds since power-up. millis() starts again after 49 days, so the seconds are counted here.
uint32_t nowSeconds() {
  static uint32_t seconds = 0, countedMs = 0;
  const uint32_t whole = (millis() - countedMs) / 1000;
  seconds += whole;
  countedMs += whole * 1000;
  return seconds;
}

uint32_t measureMilliamps() {
  pump::RmsMeter meter;
  const uint32_t start = micros();
  // 200 readings in 100 ms: 5 whole cycles at 50 Hz, 6 at 60 Hz
  for (uint32_t i = 0; i < 200; i++) {
    while (micros() - start < i * 500) {}
    meter.add(analogRead(PIN_CLAMP));
  }
  // 3.0 V reference, 12 bits
  const float ma = meter.milliamps(3000.0f / 4096.0f * CLAMP_MA_PER_MV);
  return static_cast<uint32_t>(ma / CLAMP_TURNS + 0.5f);
}

void look() {
  pump::Limits limits;
  limits.runningMa = RUNNING_MA;
  limits.normalMa = setting(sensorlink::kNormalMa);
  limits.dryPercent = setting(sensorlink::kDryPercent);
  limits.maxRunS = setting(sensorlink::kMaxRunMin) * 60;
  lastMa = measureMilliamps();
  if (watch.look(nowSeconds(), lastMa, limits)) untold = true;
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps. It also sees to it that a
// receiver that does not answer is not called too often.
bool reportNow() {
  look();
  return untold;
}

void reported(bool delivered) {
  if (delivered) untold = false;
}

void prepareSensor() {
  pinMode(PIN_CLAMP, INPUT);
  analogSampleTime(10);  // microseconds: the 10 k resistor before the pin needs more than the usual 3
}

void measure(sensorlink::Report& report, float) {
  look();
  // The receiver shows the first one large. The two alarms come next, so that they are not the
  // ones left behind when a slow LoRaWAN link has little room.
  report.values.add(sensorlink::kRunning, watch.running());
  report.values.add(sensorlink::kRunningDry, watch.dry());
  report.values.add(sensorlink::kLeftOn, watch.leftOn());
  report.values.add(sensorlink::kCurrent, watch.running() ? lastMa : 0);
  report.values.add(sensorlink::kRunTime, (watch.runS(nowSeconds()) + 30) / 60);
}

void setup() { beginNode(); }
void loop() { runNode(); }
