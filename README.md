# 3-DOF RRR Robotic Arm

**A low-cost, 3D-printed articulated robot for programmable motion and automated geometric drawing, developed using SolidWorks, AVR microcontrollers and Arduino.**

Designed and developed by **Irving Alejandro Pérez Roque**, Mexico. The project evolved from a stepper-driven prototype to a servo-driven drawing robot (V2), followed by a proposed third-generation redesign (V3) in November 2026.

<!-- Add YouTube demonstration links here when available. -->

| Assembled V2 prototype | SolidWorks assembly in drawing position |
| :---: | :---: |
| <img src="images/v2-assembled-prototype.png" alt="assembled prototype" width="330"> | <img src="images/v2-cad-drawing-pose.png" alt="cad drawing pose" width="330"> |

## Contents

- [Background](#background)
- [Applications](#applications)
- [Project overview](#project-overview)
- [Technical specifications](#technical-specifications)
- [Mechanical design](#mechanical-design)
- [Electronics and control](#electronics-and-control)
- [Kinematics and trajectory planning](#kinematics-and-trajectory-planning)
- [Firmware and programming](#firmware-and-programming)
- [Manufacturing and assembly](#manufacturing-and-assembly)
- [Development and testing](#development-and-testing)
- [V3 redesign](#v3-redesign)
- [Repository contents](#repository-contents)
- [Future improvements](#future-improvements)
- [References and credits](#references-and-credits)
- [Authorship and licensing](#authorship-and-licensing)

## Background

An articulated robot is a mechanism that uses rotating joints to position a tool in space. An RRR robot has three revolute joints: in this design, a vertical rotating base, a shoulder and an elbow. Together, these joints allow the tip of a pen or marker to move through a three-dimensional workspace. Three degrees of freedom provide position control within the reachable workspace, but do not provide independent control of every possible tool orientation.

Unlike Cartesian plotters, the arm does not translate directly along X, Y and Z axes. A straight line on paper generally requires coordinated, nonlinear changes in all three joint angles. This makes the project a useful demonstration of robotic kinematics and computer-aided motion planning.

| General articulated-robot reference | V2 extended configuration |
| :---: | :---: |
| <img src="images/v2-rrr-joint-reference.gif" alt="rrr joint reference" width="330"> | <img src="images/v2-cad-extended-pose.png" alt="cad extended pose" width="330"> |

## Applications

- Automated drawing and marking of geometric patterns on flat surfaces.
- Educational demonstrations of forward and inverse kinematics, servo control and trajectory generation.
- Experimental platform for lightweight tool positioning, such as a probe or a compatible marker holder. Other tools require mechanical and control adaptations.

The prototype is intended for educational and experimental use; it is not an industrial robot or a validated precision measuring instrument.

## Project overview

The design combines FDM-printed structural components, three digital servomotors, metal shaft adapters, metric screws and brass threaded inserts. A weighted base improves stability, while an adjustable tool holder allows a pen or marker to be installed at the end of the second link. The electronics are housed separately in a ventilated printed enclosure.

The major development objective was to replace manually guessed joint angles with a CAD-assisted method: build the assembly in SolidWorks, define the desired drawing, determine the angles needed to place the tool at selected points, and transfer those angles into Arduino firmware.

| Generation | Development status | Main changes |
| --- | --- | --- |
| V1 | Earlier prototype, described retrospectively | Stepper motors; manual angle tuning; electrical noise, weight and printed-part wear were reported. |
| V2 | Built and tested | Digital servos, metal couplings, threaded inserts, circular steel-ballasted base, custom ATmega328P board and CAD-derived motion. |
| V3 | Redesign proposal, November 2026 | Revised base, Arduino Nano screw-terminal shield, marker, revised link geometry and planned motion-study data export. |

## Technical specifications

| Parameter | V2 documented build | V3 proposed design |
| --- | --- | --- |
| Architecture | RRR, 3 DOF | RRR, 3 DOF |
| Actuators | 3 × DS3225MG digital servos | 3 × DS3225MG digital servos |
| Advertised torque | 25 kgf·cm per servo under specified conditions | Same nominal rating |
| Base rotation | Up to 180° reported | Revolute base |
| Link lengths | Approximately 150 mm each in earlier development notes; verify effective joint-to-joint lengths in CAD | First link approximately 160 mm, second similar |
| Controller | ATmega328P-based board with CH340C | Arduino Nano V3 + screw-terminal shield |
| Main supply | 12 V, 3 A | 12 V, 10 A |
| Servo rail | LM2596 HW-411, adjusted to approximately 7 V | LM2596 HW-411, approximately 6.8–7 V proposed |
| Structure | PLA+, orange/black/gray | PLA, red/white/black proposed |
| Manufacturing | Bambu Lab A1 | Bambu Lab A1 |
| Fasteners | M3 screws and brass inserts | M3 screws and brass inserts, 25T metal horns |
| Tool | Pen or marker | Marker with screw adjustment |
| Drawing targets | Preprogrammed geometric shapes | 100 mm square and equilateral triangle |
| Impact requirement | No measured qualification reported | 100 mm drop specified as a requirement, not verified |

Servo torque is an advertised actuator rating, not the usable payload of the assembled robot. No measured repeatability, positioning error, payload or impact-test result is available in the documentation.

## Mechanical design

### Weighted base and rotating platform

The V2 circular base incorporates four internal compartments filled with steel balls. A bottom cover retains the ballast. Increasing the mass near the ground helps resist tipping as the links move away from the base. A spacer supports the upper rounded-square mounting plate, on which the vertical base servo is mounted.

| Base cavity and threaded inserts | Steel-ball ballast | CAD view of the underside |
| :---: | :---: | :---: |
| <img src="images/v2-base-inserts.png" alt="base inserts" width="250"> | <img src="images/v2-steel-ballast.png" alt="steel ballast" width="250"> | <img src="images/v2-cad-base-underside.png" alt="cad base underside" width="250"> |

The first actuator rotates the upper mechanism. A circular four-hole adapter connects the printed structure to a metal servo coupling instead of transmitting torque through a printed spline directly. This avoids relying on a plastic-to-metal shaft fit that may loosen or wear over time. Side plates support the movable assembly.

| Rotating base and support | Shoulder servo mounting |
| :---: | :---: |
| <img src="images/v2-cad-base-joint.png" alt="cad base joint" width="330"> | <img src="images/v2-cad-shoulder.png" alt="cad shoulder" width="330"> |

### Shoulder and elbow

The shoulder servo is mounted horizontally and moves the first arm segment. The third servo, located at the end of that segment, moves the second link. The printed links contain openings that reduce material and moving mass. V2 includes bearing-supported side plates at locations where additional support is needed, reducing the load borne exclusively by the servo output shaft.

<p align="center"><img src="images/v2-cad-elbow.png" alt="cad elbow" width="470"></p>
<p align="center"><em>CAD detail of the elbow joint and its supporting structure.</em></p>

### End effector

The second link terminates in a holder designed for a pen or marker. Threaded inserts and lateral screws allow the tool to be centered, tightened and replaced. Tool insertion depth affects the effective tip geometry, and must be set before calibrating the drawing plane. The holder is passive; no independent wrist or tool orientation actuator is documented.

| Drawing configuration | Extended configuration |
| :---: | :---: |
| <img src="images/v2-cad-drawing-pose.png" alt="cad drawing pose" width="330"> | <img src="images/v2-cad-extended-pose.png" alt="cad extended pose" width="330"> |

## Electronics and control

### Actuators and power supply

Each DS3225MG servo includes internal position-control electronics and has power, ground and signal connections. The controller sends variable-width control pulses to request angular positions. The 12 V source is reduced to approximately 7 V for servo power in V2; the control signal is separate from this power rail.

| Digital servomotor | Metal coupling hardware | 12 V supply and actuators |
| :---: | :---: | :---: |
| <img src="images/v2-servo.png" alt="servo" width="250"> | <img src="images/v2-servo-horns.png" alt="servo horns" width="250"> | <img src="images/v2-power-supply-and-servos.png" alt="power supply and servos" width="250"> |

```mermaid
flowchart TD
    A[12 V DC power supply] --> B[DC-DC step-down regulator]
    B --> C[Servo power rail]
    C --> D[Base servo]
    C --> E[Shoulder servo]
    C --> F[Elbow servo]
    A --> G[Controller power circuit]
    G --> H[ATmega328P controller]
    I[Computer / Arduino IDE] --> J[CH340C USB serial]
    J --> H
    H -->|D3 signal| D
    H -->|D5 signal| E
    H -->|D6 signal| F
    H --> K[D13 status LED]
```

This is a functional overview, not a complete wiring schematic. A common ground reference is necessary between the controller and servos. Verify the board's supply-selection switches and regulator input limits before connecting USB or external power. Never connect the 12 V supply directly to a servo or a 5 V logic pin.

### ATmega328P control PCB (V2)

The V2 report describes a reused, previously developed KiCad board rather than a newly designed PCB for this specific robot. It contains the ATmega328P microcontroller, clock oscillator, capacitors, a 1 MΩ resistor, 5 V regulation, power and pin-13 LEDs, screw terminals, a CH340C USB-to-serial circuit, USB Type-B connector, reset button and two power-selection switches. Screw terminals improve mechanical retention and simplify wiring changes compared with loose Dupont leads.

The following schematics and layout document the board used in the prototype. They are reproduced as reference material and are not represented as a newly authored PCB design for this repository.

<p align="center"><img src="images/v2-schematic-mcu-connectors.png" alt="schematic mcu connectors" width="700"></p>
<p align="center"><em>Microcontroller and connector sections of the original schematic.</em></p>
<p align="center"><img src="images/v2-schematic-usb.png" alt="schematic usb" width="700"></p>
<p align="center"><em>CH340C USB communication circuit.</em></p>
<p align="center"><img src="images/v2-schematic-power.png" alt="schematic power" width="520"></p>
<p align="center"><em>Power supply unit schematic.</em></p>
<p align="center"><img src="images/v2-pcb-layout.png" alt="pcb layout" width="850"></p>
<p align="center"><em>KiCad PCB layout.</em></p>
| PCB installed in the control enclosure | Enclosure with cable access |
| :---: | :---: |
| <img src="images/v2-pcb-installed.png" alt="pcb installed" width="330"> | <img src="images/v2-printed-control-enclosure.png" alt="printed control enclosure" width="330"> |

### Electronics enclosure

The separate printed housing includes a removable lid, ventilation slots and openings for the USB port, power cable and outgoing servo wiring. The enclosure reduces incidental contact with the board and organizes the wiring; it is not a certified electrical safety enclosure.

| Enclosure CAD model | Printed enclosure |
| :---: | :---: |
| <img src="images/v2-cad-control-enclosure.png" alt="cad control enclosure" width="330"> | <img src="images/v2-printed-control-enclosure.png" alt="printed control enclosure" width="330"> |

### Signal assignment

| Function | Arduino pin |
| --- | --- |
| Base rotation | D3 |
| Shoulder / first link | D5 |
| Elbow / second link | D6 |
| Program status LED | D13 |

The assignments are visible in the original Arduino IDE screenshot. For reliable power delivery, size the DC-DC stage for simultaneous servo peak currents, not just the nominal supply current. A 10 A upstream supply does not turn a small LM2596 module into a 10 A regulator. Use suitably rated conversion hardware and verify temperatures and voltage under load.

## Kinematics and trajectory planning

### Mathematical background

The inverse-kinematics problem determines the joint angles required to reach a specified point. For a simplified RRR mechanism, assume the shoulder pivot is centered above the base axis, the two links have lengths $L_1$ and $L_2$, and the target $(x,y,z)$ is expressed in the base coordinate frame. Let $h$ be shoulder height. The following equations expand the geometric method described in the project report; they are an idealized reference, not a claim that the firmware solves these equations in real time.

$$r=\sqrt{x^2+y^2},\qquad z_s=z-h$$

$$q_1=\operatorname{atan2}(y,x)$$

$$D=\frac{r^2+z_s^2-L_1^2-L_2^2}{2L_1L_2}$$

$$q_3=\operatorname{atan2}(\pm\sqrt{1-D^2},D)$$

$$q_2=\operatorname{atan2}(z_s,r)-\operatorname{atan2}(L_2\sin q_3,L_1+L_2\cos q_3)$$

A solution requires $|D|\leq1$ and must respect physical joint limits. The two signs represent alternative elbow configurations. Real geometry, servo horn orientation, marker offset and mechanical interference can restrict the reachable workspace. The shoulder angle here is measured from the horizontal; the elbow angle is relative to the first link. These mathematical references need not match the zero positions of the physical servos.

For a 100 mm equilateral triangle, one possible local drawing-plane coordinate set is $(0,0)$, $(100,0)$ and $(50,86.603)$ mm. For a square, the vertices are $(0,0)$, $(100,0)$, $(100,100)$ and $(0,100)$ mm. Translate the local coordinates into the robot workspace before generating angles. These are illustrative target coordinates, not measured drawing results.

### SolidWorks-based angle extraction

The practical method used in V2 relies on assembly geometry and mates rather than repeated physical trial and error. The screenshots below show a tool reference being constrained to a sketch point and the geometry viewed from above.

<p align="center"><img src="images/v2-solidworks-point-mate.png" alt="solidworks point mate" width="900"></p>
<p align="center"><em>Coincident mate between the marker reference and a selected sketch point.</em></p>
<p align="center"><img src="images/v2-solidworks-top-view.png" alt="solidworks top view" width="900"></p>
<p align="center"><em>Top view of the assembly and drawing sketch used for motion planning.</em></p>

1. Model the printed parts and actual actuator geometry, including servo shafts and tool tip.
2. Assemble the mechanism with revolute motion at the three joint axes. Check the possible range of motion and collisions.
3. Create a sketch on the intended drawing plane representing the required shape.
4. Define reference points along each edge, not only the vertices. Constrain the tool reference to each point using suitable assembly mates. A path mate and motion study can be used for continuous sampling instead of manually repositioning each point.
5. Measure the rotation of each joint relative to a defined reference pose. Maintain the same elbow configuration along the path to avoid sudden jumps.
6. For the motion-study workflow, export angle-versus-time data to Excel. Align timestamps, account for angle direction and offsets, and convert data into servo commands.
7. Verify that the commanded angles remain within each servo's calibrated travel. Load the sequence into the microcontroller, test above the drawing surface, then adjust the marker height and test on paper.

The servo command may be represented as $a_i=a_{0,i}+s_i(q_i-q_{ref,i})$, with angles expressed in degrees, a calibrated offset $a_{0,i}$ and direction $s_i$ of +1 or -1. Do not assume that the numerical zero in CAD is the electrical zero of the servo.

The motion-study approach was carried forward into the V3 proposal, which explicitly calls for exporting the angular displacement data to Excel and converting it into Arduino code. No full angle spreadsheet is included here. Interpolating between sparse joint-space waypoints does not guarantee a straight Cartesian line; closer samples along the sketch are preferable.

## Firmware and programming

The V2 controller was programmed in Arduino IDE using `Servo.h`. The program attaches one servo object to each output, initializes the joints, moves the tool through precomputed angular positions and changes the status LED to indicate execution. The servos internally regulate their positions, but the Arduino does not measure actual Cartesian tool position or correct drawing errors using external feedback.

<p align="center"><img src="images/v2-arduino-triangle-code.png" alt="arduino triangle code" width="900"></p>
<p align="center"><em>Original triangle-program screenshot in Arduino IDE.</em></p>

The visible original code uses an initial command of (0°, 0°, 120°), followed by a first waypoint of (109°, 60°, 4°), with delays between joint commands. These numbers belong to the particular assembly and program shown; they are not universal calibration constants.

The excerpt below reproduces the visible setup and first waypoint only, not a complete drawing program:

```cpp
#include <Servo.h>
Servo servoBase;
Servo servoBrazo1;
Servo servoBrazo2;

void setup() {
  servoBase.attach(3);
  servoBrazo1.attach(5);
  servoBrazo2.attach(6);
  pinMode(13, OUTPUT);
  digitalWrite(13, HIGH);
  servoBase.write(0);
  servoBrazo1.write(0);
  servoBrazo2.write(120);
  delay(2000);
  servoBase.write(109);
  delay(500);
  servoBrazo1.write(60);
  delay(500);
  servoBrazo2.write(4);
  delay(2000);
}
void loop() {}
```

The final sketch should coordinate all joints using the same timing reference, include safe approach and departure poses and avoid abrupt motions. The excerpt is historical evidence, not a tested standalone motion sequence for another assembly. Check joint limits and clearances before applying power. The complete source code may be added to the repository separately.

## Manufacturing and assembly

### 3D-printing parameters (V2)

| Parameter | Documented setting |
| --- | --- |
| Printer | Bambu Lab A1 |
| Material | PLA Plus |
| Infill | 25% |
| Wall loops | 2 |
| Design allowance for moving parts | 0.10 mm |
| Design allowance for fixed parts | 0.05 mm |
| Brass insert outside diameter | 4.6 mm |
| Nominal insert hole diameter | 4.5 mm |
| Colors | Orange, black and gray |

These allowances are design references, not a measured printer tolerance or guaranteed fit. The original report does not specify nozzle diameter, layer height, temperatures, infill pattern or part orientations. Determine those settings using the actual filament and geometry. The orange/black/gray palette was selected for the October Halloween season.

| Printing a structural component | Printed base and arm components | Parts and removed support material |
| :---: | :---: | :---: |
| <img src="images/v2-printing-base.png" alt="printing base" width="250"> | <img src="images/v2-printed-components.png" alt="printed components" width="250"> | <img src="images/v2-parts-and-supports.png" alt="parts and supports" width="250"> |

### Tools and hardware

The documented workshop includes the Bambu Lab A1, filament dryer, soldering kit, heat-insert tools, calipers and ruler, Allen keys, hand drill, multimeter and oscilloscope, as well as basic cutting and finishing tools.

| Bambu Lab A1 workshop | Filament and storage | Assembly and electronics tools |
| :---: | :---: | :---: |
| <img src="images/v3-workshop-printer.png" alt="workshop printer" width="250"> | <img src="images/v3-workshop-filament.png" alt="workshop filament" width="250"> | <img src="images/v3-workshop-tools.png" alt="workshop tools" width="250"> |

### Assembly sequence

1. **CAD preparation:** measure real components with calipers, create individual models and verify the complete virtual assembly.
2. **Print preparation:** export the required parts as STL or 3MF, slice them and fabricate the base, covers, joint brackets, arm links, tool holder and electronics housing.
3. **Post-processing:** remove supports, inspect holes and fit surfaces, finish them as needed and install the knurled brass inserts using a suitable heated tool.
4. **Base assembly:** add ballast to the internal cavities, secure the bottom cover, and fit the spacer and upper mounting plate. Prevent loose steel balls from escaping into electronics.
5. **Install actuators:** fit the base servo, shoulder servo and elbow servo in their brackets. Attach the metal servo horns and adapters with screws. On V2, install the documented bearing-supported plates where required. Align mechanical references before tightening horns.
6. **Assemble links:** connect the arm segments to their actuators; check free motion, mechanical stops and cable clearance. Fit the marker and its adjustment screws.
7. **Electronics:** mount the controller and converter inside the control housing, route the cables and connect each servo's signal, power and ground. Verify supply polarity and voltage before connecting the board or motors.
8. **Programming:** load a calibration sketch or safe position sequence and establish the relationship between CAD angles and servo commands. Transfer the planned drawing sequence.
9. **Testing:** initially move without paper contact and at reduced speed. Check for collisions, supply voltage drops and unwanted vibrations. Adjust the tool and test the intended drawing.

| Insert installation and base | Ballast installation | Assembled robot |
| :---: | :---: | :---: |
| <img src="images/v2-base-inserts.png" alt="base inserts" width="250"> | <img src="images/v2-steel-ballast.png" alt="steel ballast" width="250"> | <img src="images/v2-assembled-prototype.png" alt="assembled prototype" width="250"> |

## Development and testing

The first design used stepper motors, which introduced driver-noise issues, heavier components, slower motion and more complex programming. Some printed parts broke under load or wore where they engaged motor shafts directly. V2 addressed several of these issues by changing the actuator technology and using metal couplings and removable fasteners. The prototype was constructed and tested, and the drawing program was developed with CAD assistance.

Two issues were reported during V2 tests:

- **Servo vibration and high-frequency noise:** longer cables were associated with more noticeable vibration and noise, both during movement and while holding a position. Electromagnetic interference was proposed as one possible cause, but it was not experimentally established. Power integrity, grounding, cable routing and signal quality should also be investigated.
- **Supply disturbances during collisions:** when the arm struck an obstacle or its own structure, the 12 V / 3 A supply and controller experienced significant voltage disturbances, including apparent resets or brief outages. The report describes subsequent program operation, but does not establish reliable fault recovery. A collision must not be considered a normal operating condition.

No measured dimensional accuracy, endurance cycle count, drop-test result or quantitative drawing repeatability is reported. The robot has no independent position verification or documented collision protection. Keep hands clear of moving joints and isolate power before mechanical adjustments.

## V3 redesign

V3 was proposed in November 2026 to reuse the successful V2 motion-planning method while simplifying mechanical and electronic assembly. The proposal specifies a rounded rectangular base with four ballast cavities, a bottom cover with M3 fasteners, four cylindrical supports, and a smaller upper servo-mounting plate. The text proposes plaster ballast; earlier design notes also considered steel balls. The final material is not verified. The first arm segment is approximately 160 mm long and the second is similar. The design proposes using internal servo support rather than separate external bearings, although the introduction discusses improving bearing support; this is a design decision to verify against the final CAD.

The controller is intended to be an Arduino Nano with a screw-terminal shield, powered from a 12 V / 10 A supply through appropriate conversion stages. The proposed servo regulator is an LM2596 HW-411 adjusted to approximately 6.8–7 V, subject to current-capacity verification. The pen is replaced with a marker to make small vibrations less visible in the drawn lines. The enclosure will provide ventilation, access to USB and wiring, and a screw-fastened lid.

| Purchased component in proposal | Quantity |
| --- | ---: |
| Arduino Nano V3 + screw-terminal shield | 1 |
| Switching power supply, 12 V / 10 A | 1 |
| Metal 25T servo horn set | 1 |
| DS3225MG servos | 3 |
| M3 knurled inserts, listed as 5.7 × 6 mm | As needed |
| M3 screws, 4–50 mm lengths | As needed |
| PLA filament, red/black/white | As needed |
| AWG 22 wire and micro-USB cable | As needed |

The proposed missing-material budget was MXN 1,577, excluding hardware and consumables already available. This is a historical estimate, not a current purchase quotation or the cost of the completed V2.

V3 objectives include drawing a 100 mm square and a 100 mm equilateral triangle consistently, and a specified 100 mm drop requirement. These are design targets; the provided proposal does not establish final build completion or test compliance.

<p align="center"><img src="images/v3-rrr-reference.png" alt="rrr reference" width="340"></p>
<p align="center"><em>General three-joint robot illustration from the V3 proposal (reference, not a V3 CAD rendering).</em></p>

## Repository contents

| Directory / file | Intended contents | Status |
| --- | --- | --- |
| `README.md` | Project overview and engineering documentation | Included |
| `images/` | Original extracted photographs, CAD views and diagrams | Included |
| `CAD/` | SolidWorks part and assembly files; neutral exports where available | Planned |
| `STL/` | Printable component exports | Planned, subject to availability |
| `Firmware/` | Arduino source and trajectory data where available | Planned |
| `Documentation/` | Technical reports, PDF documentation and design notes | Planned |

The CAD and firmware are intended to be released separately; this documentation package does not contain editable CAD, complete source code, Excel trajectory data or original videos. Demonstration links can be added at the beginning of the README.

## Future improvements

- Size the servo regulator and wiring for peak loads and electrically isolate disturbances from the controller supply.
- Test signal integrity and shorten or organize servo wiring; add appropriate protection and decoupling after measurements.
- Calibrate the tool-tip coordinate frame and measure position error and repeatability on a known grid.
- Implement synchronized, time-based trajectory playback with controlled speed and acceleration.
- Add mechanical travel checks, collision detection or current monitoring, and a suitable emergency stop.
- Investigate bearing support, link stiffness, marker compliance and ballast retention before increasing speed or tool load.

## References and credits

The primary records are the V2 technical report (*Robot Angular RRR 3 Grado de Libertad*) and the November 2026 V3 proposal (*Propuesta de Proyecto: Brazo Robótico de 3 Grados de Libertad*). The photographs, CAD screenshots and technical figures retain their original source appearance. The V2 report identifies the control PCB as a previously developed design; no independent ownership of that board is asserted here.

Additional references cited in the original report:

- [CH340 IC overview — Components101](https://components101.com/ics/ch340-ic-pinout-datasheet-equivalent-circuit-specs)
- [Arduino servo tutorial — Maker Guides](https://www.makerguides.com/es/servo-arduino-tutorial-es/)
- [ATmega328P Arduino implementation — Circuit Rocks](https://learn.circuit.rocks/making-an-arduino-on-a-breadboard-using-the-atmega328pu)
- [DS3225 servo reference — Teknomovo](https://teknomovo.com.mx/producto/servomotor-ds3225-180-25kg-cm/)
- [Accuracy, precision and tolerance in 3D printing — Formlabs](https://formlabs.com/es/blog/understanding-accuracy-precision-tolerance-in-3d-printing/)

<details>
<summary>Supplementary source images — institutional and assignment references</summary>

The following images were embedded in the original documents. They are included for completeness of the source-image archive, not as original engineering designs or evidence of institutional endorsement. Institutional marks, assignment excerpts and third-party illustrations retain their respective rights; verify permission before public redistribution.

| Assignment excerpt 1 | Assignment excerpt 2 |
| :---: | :---: |
| <img src="images/v3-class-reference-1.png" alt="class reference 1" width="330"> | <img src="images/v3-class-reference-2.png" alt="class reference 2" width="330"> |

| Assignment excerpt 3 | Assignment excerpt 4 |
| :---: | :---: |
| <img src="images/v3-class-reference-3.png" alt="class reference 3" width="330"> | <img src="images/v3-class-reference-4.png" alt="class reference 4" width="330"> |

| FIME mark in V2 report | UANL mark in V2 report |
| :---: | :---: |
| <img src="images/v2-fime-logo.png" alt="fime logo" width="200"> | <img src="images/v2-uanl-logo.png" alt="uanl logo" width="200"> |

| FIME mark in V3 proposal | UANL mark in V3 proposal |
| :---: | :---: |
| <img src="images/v3-fime-logo.jpg" alt="fime logo" width="160"> | <img src="images/v3-uanl-logo.jpg" alt="uanl logo" width="160"> |

<p align="center"><img src="images/v3-campus-reference.png" alt="campus reference" width="650"></p>
<p align="center"><em>Campus reference photograph from the proposal.</em></p>

</details>

## Authorship and licensing

**Original robotic-arm project designer and developer:** Irving Alejandro Pérez Roque.

This project was developed independently as a commissioned engineering build, including mechanical design, manufacture, assembly, control integration and programming. The reused PCB and third-party reference materials are identified separately. No client names or student identification numbers are included in this public-facing documentation.

Licensing terms for the author's CAD, documentation and firmware will be specified with their release. Third-party schematics, reference images, software and institutional marks are not automatically covered by a project license. The original developer's attribution should be retained in accordance with the applicable license.
