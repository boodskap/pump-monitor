# Pump Monitor

A small solar monitor for a home water pump that you can print and build yourself. A clamp around one insulated wire senses the motor's current. The monitor reports by LoRa when the pump starts or stops, and warns when it runs dry or is left on. It uses a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway.

![The monitor on its wall shelf, beside the current clamp](docs/images/unit_and_clamp.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!CAUTION]
> **Mains voltage can kill.** The clamp goes inside or beside the pump's switch box, so have a licensed electrician fit it, with the supply switched off at the breaker and tested. Read [Mains safety](#mains-safety) first.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

## What it does

- **Running dry.** You teach it the pump's normal current once. When the current stays well below that, it warns, usually within a minute.
- **Left on.** It warns when the pump runs longer than you allow, 60 minutes at first.
- **Started and stopped.** It looks at the current every 10 seconds and reports a change at once.
- **Runs on sunlight.** A 68 × 37 mm solar panel on top charges a 500 mAh lithium battery inside. The unit is about 74 × 46 mm and 53 mm high, on a wall shelf that tilts the panel to shed rain.
- **Two ways to report.** It uses a LoRaWAN gateway or the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass its reports on to [Boodskap](https://boodskap.io), an IoT platform. You can switch later without opening it.

It only watches. It **does not switch the pump off**, and it does not replace a dry-run preventer, an overload relay or a fuse.

```mermaid
flowchart LR
  P[Pump supply wire] -. clamp .-> M[Pump monitor]
  M -- LoRa --> R[Home receiver]
  M -- or LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[Mains safety](#mains-safety) · [How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly-and-mounting) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits](#limits-and-cautions) · [Packaging](#packaging)

## Mains safety

Nothing in this design connects to the mains. The clamp only closes around the outside of a wire. The danger is in reaching that wire.

- **Use an electrician.** Switch the supply off at the breaker, keep it from being switched on again, and test that the wire is dead.
- **Clamp an insulated wire only.** Never strip, cut or join a mains wire for this, and never clamp bare metal.
- **Keep the clamp's lead away from mains wires and terminals.** Its thin insulation is not made to touch them. Give it its own insulating sleeve and its own cable entry, and tie it down.
- **Leave the box closed.** The clamp must fit with the cover on and without squeezing any wire. If it does not fit, do not use it there.
- **Buy the right clamp.** SCT-013-**030** has its load resistor inside. The SCT-013-**000** has none, and its open lead can reach a dangerous voltage.
- **Switch the pump's supply off before you open the monitor or plug in USB.** If the clamp or its lead were ever damaged, the electronics could become live.
- **Keep the solar unit outside the switch box**, and at least an arm's length from open water.

## How it fits together

![Cutaway of the pump monitor on its wall shelf, with its clamp round the supply wire in the pump's switch box](docs/images/cutaway.png)

![Exploded view of the pump monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the switch box is only an example.

## Parts and cost

About **₹2,460** in parts, plus about ₹485 for the case and assembly materials, before delivery and the electrician. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) serves many sensors and is bought once. These are Indian shop prices with GST, seen in December 2026, so check them before you order.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,458** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| SCT-013-030 current clamp, 30 A / 1 V ([ElectronicsComp](https://electronicscomp.com/sct-013-030-30a-non-invasive-ac-current-sensor-clamp-sensor), ₹375 + GST) | 1 | 443 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| Prototype board 30 × 25 mm, 2-pin screw terminal, 470 kΩ (2), 10 kΩ, 1 µF ceramic capacitor | | 40 (est.) |
| **Case and assembly** | | **485 (est.)** |
| ASA filament, about 135 g | | 145 |
| M2.5 screws: 14 mm pan head (3, tray), 10 mm pan head (4, hood), 14 mm countersunk with a hex socket (4, shelf), 12 mm countersunk with nuts (4) | | 90 |
| Neutral-cure silicone, foam tape and pad, insulating tape, cable ties, insulating sleeve, thin wire, wall plugs and screws | | 250 |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) holds everything for one unit, and [the STEP file](hardware/pump_monitor.step) is there for changes in CAD.

| File | Copies | What it is |
|---|---|---|
| `base`, `hood`, `tray`, `sunshade`, `wire_sleeve` | 1 each | The housing, shared with our other sensors |
| `spacer_print_4` | 4 | Air gap under the sunshade, print solid |
| `wall_shelf` | 1 | Holds the unit on a wall, with the panel facing the sky. **6 walls, 50% infill** |
| `flat_bracket_optional` | 1 | In place of the shelf, screwed to a flat surface. It is 8 mm thick, so fix the unit to it with four M2.5 × 14 mm countersunk screws. **6 walls, 50% infill** |

Use ASA, a 0.4 mm nozzle, 0.2 mm layers, 4 walls and 30 to 40% infill. The shelf and the flat bracket carry the whole unit, so give them 6 walls and 50%.

**Strength is only simulated.** In a simulation at 60 °C, a typical ASA print held a brief 100 N push or pull on the case (about 10 kg) with a margin of at least 2: 2.6 for the wall shelf and 2.1 for the flat bracket, printed with 6 walls and 50% infill. A poorly bonded print of either could break at less than 100 N. No print was tested, and the simulation is for a unit screwed to a flat wall. It leaves out the screws and wall plugs. In the same kind of simulation, the flat bracket held only by bands round a pipe failed when it was twisted. Don't mount the unit where it could fall on someone, and don't use it as a handle.

> **Printed a shelf or bracket from files downloaded before 25 December 2026, 22:00 India time?** Do not use it. The first shelf had only two wall screws and thin sides, and the first flat bracket was 5 mm thick. Both were too weak in a simulation.
>
> **Printed the hood before 23:00 that day?** It is 3 mm lower. It still fits a hand-wired unit if it closes without pressing on the boards, but it does not fit over the circuit board.

## Wiring

This is for a unit wired by hand. The [circuit board](#circuit-board) below replaces most of it. Also as [a PDF](docs/wiring_diagram.pdf) for printing.

![Pump monitor wiring diagram with every part named](docs/images/pump_monitor_wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end, and 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end, and panel − | GND |
| Battery + and −, through the plug | XIAO BAT+ and BAT− pads |
| XIAO 3V3 | Midpoint, through 470 kΩ |
| Midpoint | GND, through the other 470 kΩ, with the 1 µF capacitor beside it |
| Midpoint | Screw terminal, first pin |
| Screw terminal, second pin | XIAO D0, through 10 kΩ. **Cut this pin first**, see below |
| Clamp's two signal wires | Screw terminal, either way round |

Cut the 3.5 mm plug off the clamp's lead, so that no metal can be touched outside the case. Before you cut, find the two signal wires with a meter: they go to the plug's tip and sleeve.

The radio uses D1 to D5 and D8 to D10. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

### Cut pin D0 before you join the two boards

The Wio-SX1262 radio board has a 10 kΩ resistor from D0 to 3V3, and a small button from D0 to GND. If the XIAO's D0 pin enters the radio board, the clamp's signal is pulled up to the supply and **the current reads wrong**. So do this first:

1. With the XIAO's USB socket at the top, D0 is the first pin on the left. Cut that pin off flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that one pin out instead.
2. Solder the wire from the 10 kΩ resistor to D0 on the XIAO itself.
3. Join the boards. With no battery, no USB and no clamp connected, measure between D0 and 3V3 with a meter. It must **not** show about 10 kΩ.

If this goes wrong, the monitor is meant to notice: it reports `sensor_fault` in place of the pump's readings. This has been tested on a computer only.

## Circuit board

The pictures of the board are [at the top of this page](#pump-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. No mains voltage comes to it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/pump_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

It is 52 × 40 mm with two copper layers and fits on the tray, under the hood of 25 December 2026, 23:00 or later. The files are in [`hardware/pcb`](hardware/pcb): the KiCad project, a 3D model, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files, parts list, placement list, [schematic](hardware/pcb/fabrication/pump_monitor_schematic.pdf) and [assembly drawing](hardware/pcb/fabrication/pump_monitor_assembly_drawing.pdf).

**Surge protection.** A chip (U3, USBLC6-2SC6) sits right at the clamp's plug. It is meant to take static and the spikes that distant lightning puts on the cable. It does not help against a direct or near strike, and the hand wiring does not have it.

**Ordering.** Upload `pump_monitor_gerbers.zip`: 2 layers, 1.6 mm thick, lead-free finish. The board maker can fit the small parts. Check the part numbers and the direction of the diodes and the transistor in the maker's preview. The sockets and the two radio boards are soldered by hand.

| Socket | What goes in |
|---|---|
| `BATTERY`, JST PH 2-pin | The cell, only after its polarity has been checked with a meter |
| `SOLAR`, JST XH 2-pin | The panel, + and − as printed on the board |
| `HEAT SW`, JST XH 3-pin | The heat switch, on the two outer pins |
| `CLAMP`, JST XH 4-pin | The clamp's two signal wires, on the outer pins `A` and `B`, either way round. The two middle pins stay empty |

**Putting it together.** Finish all soldering before the battery goes into the case.

1. Solder the small parts, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO. Lower the XIAO onto the board with the wires through the two inner holes, + and − as marked. Check that nothing touches underneath, then solder its 14 pins and the two wires, and cut them short. **Pin D0 is not cut here**: the board does not join it to the radio board.
3. Solder two rows of 7 pins for the Wio-SX1262 board. It goes on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut the pins underneath to 2 mm or less. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. First power it from USB alone, without the battery, and load the program. Then unplug USB, check the battery's plus and minus with a meter, and plug the battery in.
6. Unplug the battery again. Stick insulating (Kapton) tape over the heads of the tray's steel screws, because two of them sit close under the radio boards' pins and could short them. Lay the board on 2.5 mm foam tape that does not conduct.
7. Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then keeps the board down. The pad should touch the hood's roof lightly: the gap is 5.7 mm in the 3D model, so measure yours and take foam 1 to 1.5 mm thicker. Use no cable ties for the board, because the tray's slots can't hold it, and no screws, because the battery is right below.

Not confirmed yet: the exact heights of the two radio boards and their pins. Measure yours before you solder. In the pictures the radio boards are simplified. For a product to sell, the next step would be one board with its own certified radio module.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/pump_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

Use the latest program on the receiver too, so that it knows the pump's readings and the fault warning.

## Assembly and mounting

Do steps 1 to 6 on the table, away from the mains.

1. With the circuit board, build it [as above](#circuit-board) and skip the D0 cut. Wired by hand, [cut pin D0 and check it with a meter](#cut-pin-d0-before-you-join-the-two-boards). Finish all the soldering before the battery goes into the case. If you have to change the plug on the cell, cut and join one wire at a time, so that the two never touch.
2. Bring the clamp's lead up through the base and tie a knot or a cable tie inside it, so that a pull does not reach the terminal. Seal the hole with silicone. The circuit board goes on the tray with foam tape and a foam pad, [as above](#circuit-board). Wired by hand, tie the radio to the tray through the two slots beside it. Stick the clamp board down with foam tape that does not conduct, and put a soft foam pad on top that lightly touches the hood's roof. Don't put a cable tie over the battery: the cell needs room to swell.
3. Tape the battery to the base with the heat switch touching it, and leave it unplugged. Screw the tray over them with the three **14 mm** screws. Shorter ones barely grip, and the boards could shift onto the battery. Then connect the clamp's two wires.
4. Stick the LoRa antenna flat inside the hood's long wall.
5. Screw the sunshade to the hood, bond in the panel, and seal its edge, the wire sleeve and the screws.
6. **Check the battery's plus and minus with a meter** against the plug's other half before you plug it in. JST plugs are sold with either wire order, and the wrong one can destroy the board or overheat the cell. Then plug it in and close the hood with four screws. Check that the receiver hears it and does not show **Sensor needs checking**.
7. Lead the clamp's cable through the shelf and screw the unit onto it from below, with the four **M2.5 × 14 mm** countersunk screws and the short arm of a 1.5 mm hex key. Then fix the shelf to a sunny wall near the switch box, with four 4 mm screws and a long screwdriver. Do not hang the shelf or the flat bracket by straps or hose clamps alone: on a round pole they could twist loose or break. Use the slots only for a second hold beside the screws. For a pole, first fix a flat board firmly to it, and screw the shelf to the board. The clamp's lead is about 1 m long. If the sun is further away, lengthen it by up to about 5 m with a twisted pair or shielded cable, joined inside its own small insulated box and kept apart from mains cables.
8. Tie the lead to the slots at the foot of the shelf. Let it hang in a loop first, so that rain drips off.
9. **Electrician:** with the supply off and tested, close the clamp around **one** insulated live wire that feeds the pump. It goes on the supply side of the starter or capacitor box, so that all of the motor's current passes through it. Around live and neutral together it reads nothing. On a three-phase pump, any one phase will do.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there. Give it a name.
2. **Teach it the normal current.** Run the pump with water flowing for at least two minutes. Open the card's settings, press **Use the reading of now** beside *Current when pumping normally*, and save. Until you do this, there is no dry warning.
3. Set *Longest normal run* to a little more than it takes to fill your tank.

| Setting | At first | Meaning |
|---|---|---|
| `normal_ma` | 0 | Current with water flowing, in mA. 0 turns the dry warning off |
| `dry_percent` | 80 | It counts as dry below this share of the normal current |
| `max_run_min` | 60 | Minutes before it counts as left on |
| `period_s` | 900 | Seconds between regular reports. Changes do not wait for these |

It reports:

| Name | Meaning |
|---|---|
| `running` | The motor is on, above 0.3 A |
| `running_dry` | Below the dry limit for 20 seconds, not counting the first 30 seconds of a run |
| `left_on` | On for longer than allowed |
| `sensor_fault` | The clamp's wiring is wrong or broken: the steady voltage it rides on is not near half of the supply. The pump's readings are left out until it is good again. It cannot notice every fault, such as a clamp that is not closed or a loose clamp wire |
| `current_ma` | Current in mA, or 0 when off |
| `run_time_min` | Length of this run, or of the last one |
| `battery_mv`, `charging`, `battery_low` | Its battery |

The receiver shows the warnings on its display and web page. For a message on your phone, send the readings on to Boodskap and make a rule there.

### How sure is the dry warning?

A pump without water usually draws less current, but **how much less differs a lot**. Many small single-phase motors draw a good part of their current even without a load, and the current also changes with your mains voltage. So test yours: note the current with water flowing, and compare it when the pump has lost its water, if that can be done briefly without harming it. Then set `dry_percent` between the two. If the two are close together, this method does not suit that pump. Use a flow or level sensor for it.

### Settings over USB

**Switch the pump's supply off first.** Then open the hood, connect USB, and open the Arduino IDE's Serial Monitor with line ending "New Line". Type `help` for the commands and `show` for the settings.

## Using a LoRaWAN gateway

The home receiver is not a LoRaWAN gateway. You need one in range, and a network server such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Type `show` over USB to see the DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4.
2. Type these, and close the Serial Monitor:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
3. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.

Settings go to the monitor as downlinks on port 1. It takes them after its next report.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"normal_ma": 5000, "dry_percent": 75}` | `00 09 90 4E 0A 96 01` | Dry below 3.75 A |
| `{"max_run_min": 90}` | `00 0B B4 01` | Left on after 90 minutes |
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between regular reports |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

On LoRaWAN, reports are limited to about 30 seconds of sending a day. Warnings may pass that limit a few times, but after many starts and stops a report can be late.

## Limits and cautions

- **Not a protection device.** Reports can get lost and batteries run down. It cannot stop the pump.
- **Current range.** About 0.3 to 25 A, measured to within a few percent at best. That suits home pumps from about 0.25 to 3 HP. Above that, use a larger clamp and change `CLAMP_MA_PER_MV` in `config.h`.
- **A power cut looks like a stopped pump.**
- **Battery life** has not been measured. The estimate is about 4 mAh a day, or roughly three months without sun, with pin D0 cut as described, or with the circuit board.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch stops solar charging above 40 °C, but not charging by USB.
- **Dark pump rooms.** The panel needs daylight. Without it, expect to charge by USB about every three months, with the pump's supply off.
- **Rain.** The case is meant to shed rain but is not sealed. Keep it upright.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Selling these units would need equipment type approval and safety testing.

## Packaging

![The open box from above, with the water pump monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 220 x 130 x 175 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/pump_monitor`](firmware/pump_monitor) | The program. `pump_monitor.ino` and `pump_math.h` are about pumps. `sensor_node.h` and `sensor_link.h` are shared and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files. `pcb` has the circuit board. `source` has the design files behind them, and `picture.json` for the pictures above |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
