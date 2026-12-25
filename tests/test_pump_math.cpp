// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/pump_monitor/pump_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

// What the clamp gives for a current, as the chip reads it: 200 readings in 100 ms
static uint32_t measured(double amps, double hz, double phase, double middle = 2253) {
  const double maPerStep = 3000.0 / 4096 * 30;
  pump::RmsMeter meter;
  for (int i = 0; i < 200; i++) {
    double v = middle + amps * 1000 / maPerStep * std::sqrt(2.0) * std::sin(2 * M_PI * hz * i * 0.0005 + phase);
    v = v < 0 ? 0 : (v > 4095 ? 4095 : v);
    meter.add(static_cast<uint16_t>(v + 0.5));
  }
  return meter.milliamps(static_cast<float>(maPerStep));
}
static bool near(uint32_t a, uint32_t b, uint32_t by) { return a + by >= b && a <= b + by; }

static void testCurrent() {
  CHECK(pump::RmsMeter().milliamps(1) == 0);
  CHECK(measured(0, 50, 0) == 0);
  for (double phase = 0; phase < 6.3; phase += 0.7) {
    CHECK(near(measured(5, 50, phase), 5000, 20));
    CHECK(near(measured(5, 60, phase), 5000, 20));
    CHECK(near(measured(25, 50, phase), 25000, 100));
    CHECK(near(measured(5, 50, phase, 2048), 5000, 20));  // the middle may drift
    CHECK(measured(60, 50, phase) > 25000);               // inrush: cut off, but still "on"
  }
}

// Runs the watch every 10 s from a time on; returns how many changes it told.
static int run(pump::Watch& w, uint32_t& t, uint32_t seconds, uint32_t ma, const pump::Limits& l) {
  int changes = 0;
  for (const uint32_t end = t + seconds; t < end; t += 10) changes += w.look(t, ma, l);
  return changes;
}

static void testWatch() {
  pump::Limits l;
  l.normalMa = 5000;
  uint32_t t = 1000;
  pump::Watch w;
  CHECK(run(w, t, 600, 30, l) == 0 && !w.running());
  // A normal run
  CHECK(w.look(t, 24000, l) && w.running());
  t += 10;
  CHECK(run(w, t, 20, 4900, l) == 0);
  CHECK(run(w, t, 10, 4900, l) == 1);  // the steady current, told once
  CHECK(run(w, t, 1160, 4900, l) == 0 && !w.dry() && !w.leftOn());
  CHECK(w.look(t, 0, l) && !w.running() && w.runS(t) == 1200);
  CHECK(w.runS(t + 5000) == 1200);

  // The well runs dry in the middle of a run, then recovers
  t += 100;
  run(w, t, 300, 5000, l);
  CHECK(run(w, t, 20, 3500, l) == 0 && !w.dry());
  CHECK(run(w, t, 20, 3500, l) == 1 && w.dry() && w.running());
  CHECK(run(w, t, 300, 3500, l) == 0 && w.dry());
  CHECK(run(w, t, 10, 5000, l) == 1 && !w.dry());
  // A short dip is no alarm
  CHECK(run(w, t, 10, 3500, l) == 0);
  CHECK(run(w, t, 100, 5000, l) == 0 && !w.dry());
  // Stopping ends every alarm
  run(w, t, 100, 3500, l);
  CHECK(w.dry() && w.look(t, 0, l) && !w.dry() && !w.running());

  // Dry from the start: told within a minute
  t += 1000;
  const uint32_t start = t;
  while (!w.dry() && t < start + 300) { w.look(t, 3000, l); t += 10; }
  CHECK(w.dry() && t - start <= 60);
  w.look(t, 0, l);

  // Not taught: no dry warning, but left on still works, once
  l.normalMa = 0;
  t += 1000;
  CHECK(run(w, t, 3600, 3000, l) == 2 && !w.dry() && !w.leftOn());
  CHECK(run(w, t, 3600, 3000, l) == 1 && w.leftOn() && !w.dry());
  // Allowing a longer run takes the warning back
  l.maxRunS = 4 * 3600;
  CHECK(run(w, t, 10, 3000, l) == 1 && !w.leftOn() && w.running());
}

int main() {
  testCurrent();
  testWatch();
  std::printf(failures ? "%d checks failed\n" : "Pump logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
