# Ashura · Mark 2

A radio-controlled mini sumo robot built around an ESP32-C3 SuperMini, a TB6612FNG motor driver and a Bluetooth gamepad. The mechanical assembly shows how the motor mounts, battery cover and front armor fit around the base.

**[Guía en español](wiki/Home.md) · [STEP assembly](mechanical/Ashura-STEP.zip) · [Firmware](firmware/Mark2.1_UltimateAshura) · [Board history](wiki/Evolucion.md)**

> [!WARNING]
> **Do not fabricate or power the archived 2.1 and 2.2 boards.** KiCad reports contact between the 11.1 V supply and ground at the battery connector in both layouts. The files preserve the original fault for review.

<p align="center"><img src="wiki/images/ashura.png" alt="Ashura chassis with rear wheels and sloped front armor" width="360"></p>

## What changed in later designs

The battery routing fault persisted from 2.1 to 2.2. The same fault is absent from the later Black Spartan PCB2 and TITAN 8.4 reference layouts. The latter uses an XT30 connector, a 3 A resettable fuse and two probe points. It still has an open ground-zone finding.

| Files | What to inspect |
| --- | --- |
| [CAD and selected meshes](mechanical) | STEP AP214 assembly, DXF armor and STL parts |
| [Revision 2.1](hardware/rev-2.1) and [revision 2.2](hardware/rev-2.2) | KiCad sources and separate electrical checks |
| [Controller sketch](firmware/Mark2.1_UltimateAshura/Mark2.1_UltimateAshura.ino) | Trigger input, differential steering and braking |

The firmware has no verified stop on link loss. Review the [control notes](wiki/Control.md) before bench work.

**Marco Güereca** · Next in the series · [Mark 3 Black Spartan](https://github.com/marcoguereca/Black-Spartan-MiniSumo)
