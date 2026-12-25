// Solar pump monitor: Seeed XIAO nRF52840 + Wio-SX1262 + SCT-013-030 current clamp.
// Looks at the motor's current every few seconds and reports at once when the pump starts,
// stops, runs dry or is left on. Sleeping, radio, LoRaWAN and settings are in sensor_node.h,
// which every sensor product shares.
#include "pump_math.h"
#include "sensor_node.h"

// D0, the only analog pin that is free. The radio board has a 10 k resistor to 3V3 and a button on
// it, so the XIAO's D0 pin must be cut before the two boards are joined. See the README.
constexpr uint8_t PIN_CLAMP = A0;
// The chip reads up to 3.0 V in 4096 steps
constexpr float MV_PER_STEP = 3000.0f / 4096.0f;

pump::Watch watch;
pump::Trust trust;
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

pump::RmsMeter readClamp() {
  pump::RmsMeter meter;
  const uint32_t start = micros();
  // 200 readings in 100 ms: 5 whole cycles at 50 Hz, 6 at 60 Hz
  for (uint32_t i = 0; i < 200; i++) {
    while (micros() - start < i * 500) {}
    meter.add(analogRead(PIN_CLAMP));
  }
  return meter;
}

void look() {
  const pump::RmsMeter clamp = readClamp();
  if (trust.look(clamp.middle(), MIDDLE_MIN_MV / MV_PER_STEP, MIDDLE_MAX_MV / MV_PER_STEP)) {
    untold = true;
    Serial.print(trust.fault() ? "Clamp wiring fault. Its middle voltage should be about 1650 mV, but is " : "Clamp wiring is good again: ");
    Serial.print(clamp.middle() * MV_PER_STEP, 0);
    Serial.println(" mV");
  }
  if (trust.fault()) watch = pump::Watch();  // what the pump did meanwhile is not known
  if (trust.fault() || !trust.good()) return;

  pump::Limits limits;
  limits.runningMa = RUNNING_MA;
  limits.normalMa = setting(sensorlink::kNormalMa);
  limits.dryPercent = setting(sensorlink::kDryPercent);
  limits.maxRunS = setting(sensorlink::kMaxRunMin) * 60;
  lastMa = static_cast<uint32_t>(clamp.milliamps(MV_PER_STEP * CLAMP_MA_PER_MV) / CLAMP_TURNS + 0.5f);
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
  delay(1500);           // the 1 uF capacitor fills up through 470 k
}

void measure(sensorlink::Report& report, float) {
  look();
  // With a fault, say nothing about the pump: "off" would look as if all were well.
  if (trust.fault()) {
    report.values.add(sensorlink::kSensorFault, 1);
    return;
  }
  // The receiver shows the first one large. The alarms come next, so that they are not the
  // ones left behind when a slow LoRaWAN link has little room.
  report.values.add(sensorlink::kRunning, watch.running());
  report.values.add(sensorlink::kRunningDry, watch.dry());
  report.values.add(sensorlink::kLeftOn, watch.leftOn());
  report.values.add(sensorlink::kSensorFault, 0);
  report.values.add(sensorlink::kCurrent, watch.running() ? lastMa : 0);
  report.values.add(sensorlink::kRunTime, (watch.runS(nowSeconds()) + 30) / 60);
}

void setup() { beginNode(); }
void loop() { runNode(); }
