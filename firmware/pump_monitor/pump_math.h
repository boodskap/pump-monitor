// Works out what the pump is doing from the current in one of its wires.
// It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace pump {

// Effective (RMS) current in mA from raw readings of the clamp. The clamp's signal rides on a
// steady voltage, which is taken off. The readings must cover whole mains cycles.
// maPerStep: how many mA in the wire move the reading by one step.
class RmsMeter {
 public:
  void add(uint16_t reading) {
    sum_ += reading;
    squares_ += static_cast<uint32_t>(reading) * reading;
    count_++;
  }
  uint32_t milliamps(float maPerStep) const {
    if (count_ == 0) return 0;
    const double mean = static_cast<double>(sum_) / count_;
    const double variance = static_cast<double>(squares_) / count_ - mean * mean;
    return variance <= 0 ? 0 : static_cast<uint32_t>(sqrt(variance) * maPerStep + 0.5);
  }
  // The steady voltage that the signal rides on, in steps of the reading
  uint32_t middle() const { return count_ ? static_cast<uint32_t>(sum_ / count_) : 0; }

 private:
  uint64_t sum_ = 0, squares_ = 0;
  uint32_t count_ = 0;
};

// Tells whether the clamp's readings can be trusted. The steady voltage must be near half of the
// supply. When it is not, a wire is wrong or loose and a running pump could read as stopped.
class Trust {
 public:
  // Returns true if there is something new to tell. The first look counts at once. After that it
  // takes three in a row to change, because the inrush of a starting motor can upset one look.
  bool look(uint32_t middle, uint32_t lowest, uint32_t highest) {
    good_ = middle >= lowest && middle <= highest;
    if (good_ != fault_) {
      opposite_ = 0;
      first_ = false;
      return false;
    }
    if (!first_ && ++opposite_ < 3) return false;
    first_ = false;
    opposite_ = 0;
    fault_ = !good_;
    return true;
  }
  bool good() const { return good_; }  // this look
  bool fault() const { return fault_; }

 private:
  bool good_ = false, fault_ = false, first_ = true;
  uint8_t opposite_ = 0;
};

struct Limits {
  uint32_t runningMa = 300;     // above this the motor is on
  uint32_t normalMa = 0;        // current when pumping water; 0: not taught yet, so no dry warning
  uint8_t dryPercent = 80;      // running dry when below this share of normalMa
  uint32_t maxRunS = 3600;      // left on when it runs longer than this
  uint32_t settleS = 30;        // after the start: the inrush, and the pipe filling up
  uint32_t dryDelayS = 20;      // low for this long before it counts, so a dip is no alarm
};

// Follows the pump from one look at the current to the next.
class Watch {
 public:
  // nowS: seconds since power-up. Returns true if there is something new to tell.
  bool look(uint32_t nowS, uint32_t ma, const Limits& limits) {
    const bool on = ma >= limits.runningMa;
    if (!on) {
      const bool changed = running_;
      if (running_) lastRunS_ = nowS - startedS_;
      running_ = settled_ = dry_ = leftOn_ = low_ = false;
      return changed;
    }
    bool changed = false;
    if (!running_) {
      running_ = changed = true;
      startedS_ = nowS;
    }
    const uint32_t ranS = nowS - startedS_;

    // Tell the current once it is steady: the first report of a run only has the inrush.
    if (!settled_ && ranS >= limits.settleS) settled_ = changed = true;

    const bool low = limits.normalMa > 0 && ma < static_cast<uint64_t>(limits.normalMa) * limits.dryPercent / 100;
    if (ranS < limits.settleS || !low) {
      low_ = false;
    } else if (!low_) {
      low_ = true;
      lowSinceS_ = nowS;
    }
    // Once dry, it stays dry until the current has recovered or the pump stops.
    const bool dry = low_ && (dry_ || nowS - lowSinceS_ >= limits.dryDelayS);
    changed |= dry != dry_;
    dry_ = dry;

    const bool leftOn = ranS >= limits.maxRunS;
    changed |= leftOn != leftOn_;
    leftOn_ = leftOn;
    return changed;
  }

  bool running() const { return running_; }
  bool dry() const { return dry_; }
  bool leftOn() const { return leftOn_; }
  // The run that is going on, or else the last one.
  uint32_t runS(uint32_t nowS) const { return running_ ? nowS - startedS_ : lastRunS_; }

 private:
  bool running_ = false, settled_ = false, dry_ = false, leftOn_ = false, low_ = false;
  uint32_t startedS_ = 0, lowSinceS_ = 0, lastRunS_ = 0;
};

}  // namespace pump
