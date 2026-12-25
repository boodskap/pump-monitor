"""Pump monitor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
b = Board("pump_monitor", "Pump monitor board", version="0.2",
          outline=[(-17.9, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20)],
          notes=["Pins as in pump_monitor.ino: D0 reads the clamp, which rides on half of the 3.3 V supply. D6 and D7 are free.",
                 "The clamp is an SCT-013-030, 30 A / 1 V, with its load resistor inside. No mains voltage comes to this board."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="CLAMP_ADC", d6=None, d7=None)
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
# The clamp's lead has a 4-pin plug, so that it can't go into the panel's or the heat switch's socket
B = "Current clamp, held at half of the supply"
b.jst("J4", "XH", 4, "CLAMP", {1: "CLAMP_SIG", 2: None, 3: None, 4: "CLAMP_MID"}, (-11.5, -8.0), 0, {1: "A", 4: "B"}, B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "CLAMP_SIG", 2: "GND", 3: "CLAMP_MID", 4: "CLAMP_MID", 5: None, 6: "CLAMP_SIG"}, (-9.4, -2.1), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R2", "470k", {1: "+3V3", 2: "CLAMP_MID"}, (3.5, -4.0), 90, block=B)
b.res("R3", "470k", {1: "CLAMP_MID", 2: "GND"}, (3.5, -9.0), 90, block=B)
b.cap("C3", "1uF", {1: "CLAMP_MID", 2: "GND"}, (7.0, -9.0), 90, "0805", "X7R 16 V", B)
b.res("R4", "10k", {1: "CLAMP_SIG", 2: "CLAMP_ADC"}, (-7.8, 2.0), 0, block=B)
b.radio_caps(c10u=(28.5, -5.0), c100n=(24.6, -9.2), rot10=90)
run(b)
