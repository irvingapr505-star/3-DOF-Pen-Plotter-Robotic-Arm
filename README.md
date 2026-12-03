# 3-DOF RRR Robotic Arm

**A low-cost, 3D-printed articulated robot for programmable motion and automated geometric drawing, developed using SolidWorks, AVR microcontrollers and Arduino.**

Designed and developed by **Irving Alejandro Pérez Roque**, Mexico, in 2026. This second-generation prototype (V2) was originally developed as a paid commission for a group of university students. Following completion of the project, the original developer is making the design and its technical documentation available as an open-source engineering project, with the CAD files and final Arduino firmware to be published separately.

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

The completed prototype uses digital servomotors instead of stepper motors. Metal couplings, brass inserts and a ballasted base make the structure easier to assemble and help avoid problems with wear and stability. The final program reproduces sampled joint-angle trajectories for a square and a triangle, rather than relying on manually guessed angles at a few vertices.

## Technical specifications

| Parameter | Completed V2 prototype |
| --- | --- |
| Architecture | RRR, 3 revolute degrees of freedom |
| Actuators | 3 × DS3225MG digital servomotors |
| Advertised torque | 25 kgf·cm per servo under specified supply conditions |
| Base rotation | Up to 180° as documented |
| Link lengths | Approximately 150 mm each in earlier development notes; verify effective pivot-to-pivot dimensions in CAD |
| Controller | ATmega328P-based PCB with CH340C USB-to-serial interface |
| Main power supply | 12 V DC, 3 A nominal |
| Servo supply | LM2596 HW-411 buck module, adjusted to approximately 7 V |
| Structure | PLA+, orange, black and gray |
| Printer | Bambu Lab A1 |
| Fasteners | M3 metric screws, knurled brass inserts and metal servo couplings |
| Joint support | Bearing-supported side plates where required |
| End effector | Adjustable pen/marker holder |
| Drawing task | Square and equilateral triangle; nominal target side length 100 mm |
| Final motion data | 189 square samples and 126 triangle samples, each containing three joint angles |
| Nominal tracing duration | 15 s for the square; 10 s for the triangle |
| Control | Precomputed CAD trajectories, timed playback using Arduino Servo library |

The actuator torque is an advertised rating, not a measured robot payload. The 100 mm figure dimension is a design target, not a measured drawing result. Quantitative accuracy, repeatability, payload and impact resistance have not been established.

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

The following schematics and layout document the existing board used in the prototype. The board was reused for this build; its design credit and any separate licensing should be verified before distributing editable PCB files.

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

### USB programming interface

The PCB uses a USB Type-B connector and CH340C USB-to-serial interface to communicate with a computer running Arduino IDE. The USB cable is used for uploading firmware to the ATmega328P and is not intended to supply the three servo motors. The existing board has supply-selection switches; follow its silkscreen and schematic, and avoid enabling incompatible power sources simultaneously. The servo supply and logic power arrangements must share an appropriate ground reference.

<p align="center"><img src="images/imagen(1).webp" alt="USB Type-B cable connected to the control PCB" width="420"></p>
<p align="center"><em>Actual USB programming connection on the control board, with screw-terminal wiring and the printed electronics enclosure visible.</em></p>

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

The assignments are confirmed in the final Arduino sketch. For reliable power delivery, size the DC-DC stage for simultaneous servo peak currents, not just the nominal supply current. The current rating of the upstream supply does not override the current and thermal limits of the buck converter. Use suitably rated conversion hardware and verify temperatures and voltage under load.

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

### Preliminary angle estimation and calibration

The first programming attempts involved manually estimating joint positions, recording candidate angles at the vertices of a square and checking the movement of the physical arm by trial and error. The handwritten notes below contain candidate angles, joint rotation directions and reference-pose sketches. They show an early calibration experiment, not the final servo commands. Some of the recorded reference angles exceed the available servo-command range because different angular origins and directions were being investigated.

<p align="center"><img src="images/imagen.webp" alt="Handwritten preliminary joint angle estimates and calibration sketches" width="490"></p>
<p align="center"><em>Original notebook page: preliminary waypoint estimates for the square, with alternative angle references and calibration sketches.</em></p>

This approach was time-consuming and did not guarantee straight edges. Moving between a small number of independently estimated joint positions can produce a curved tool-tip path even when the endpoints are correct. The final approach therefore relied on the mechanical assembly and motion analysis in SolidWorks.

### SolidWorks-based angle extraction

The CAD-assisted method uses the geometry of the actual mechanism and assembly mates to determine the three joint angles along the drawing path. The first two screenshots show the assembly and drawing sketch used to establish the relationship between the tool position and the joint angles.

<p align="center"><img src="images/v2-solidworks-point-mate.png" alt="SolidWorks assembly and drawing point mate" width="900"></p>
<p align="center"><em>Assembly constraints used to position the drawing tool at a sketch reference.</em></p>
<p align="center"><img src="images/v2-solidworks-top-view.png" alt="SolidWorks drawing sketch viewed from above" width="900"></p>
<p align="center"><em>Top view of the robot and its drawing geometry.</em></p>

1. Model the printed components, actuator shafts, joint pivots and pen tip using their physical dimensions.
2. Assemble the robot in SolidWorks and allow rotation about the three joint axes. Check component interference and achievable joint travel.
3. Sketch the square or triangle on the intended drawing plane and establish the tool-tip reference point.
4. Use assembly constraints and a Path Mate to guide the tool-tip reference along the sketch. Run a motion study to obtain successive configurations of the entire arm.
5. Generate angular-displacement plots for the three revolute joints, using consistent references and a continuous elbow configuration. Each point along the path corresponds to a set of three angles.
6. Export the sampled angular data to Excel for organization and conversion into absolute CAD angles. Check direction, offsets, sample alignment and mechanical limits before transferring the data to Arduino.
7. Store the processed samples in the firmware and reproduce them in time order. Test the trajectory first with clearance above the drawing surface, then adjust the marker height and verify the drawing on paper.

<p align="center"><img src="images/imagen(2).webp" alt="SolidWorks motion study with three angular displacement versus time plots for the square" width="950"></p>
<p align="center"><em>Original SolidWorks motion-study capture showing the square trajectory and the angular displacement of the three axes as functions of time.</em></p>

The curves demonstrate why the axes must move together: the angular displacement of each joint varies as the tool follows the geometric path. The final firmware uses precomputed absolute joint-angle samples. Its execution times are specified in the sketch and are not necessarily identical to the time scale visible in the CAD simulation.

### CAD-to-servo angle conversion

The final sketch confirms the following calibration for this particular physical assembly, where the CAD values are expressed in degrees after rounding:

| Joint | Conversion to servo command | Rest command |
| --- | --- | ---: |
| Base (D3) | Servo angle = CAD angle | 0° |
| Shoulder / first arm (D5) | Servo angle = CAD angle | 0° |
| Elbow / second arm (D6) | Servo angle = 120° − CAD angle | 120° |

The elbow requires a reversed angular relationship and a 120° offset. This accounts for the relationship between the CAD reference and the actual servo installation. The firmware clamps the resulting commands to the interval 0–180°. These conversions are specific to this assembly and must be checked whenever the servo horns, reference poses or mechanical geometry are changed.

The analytical inverse-kinematics equations above provide the mathematical background, but the final program does not solve them in real time. It replays the joint configurations obtained from CAD.

## Firmware and programming

### Preliminary program

<p align="center"><img src="images/v2-arduino-triangle-code.png" alt="Preliminary Arduino IDE sketch during trial-and-error position calibration" width="900"></p>
<p align="center"><em>Early Arduino IDE test during the trial-and-error phase. This screenshot is historical development evidence, not the final firmware.</em></p>

The preliminary sketches used manually chosen servo angles and delays to investigate positions and movement directions. The final implementation replaced this approach with synchronized playback of the CAD-derived trajectories. The preliminary program is intentionally not reproduced as source code here.

### Final Arduino firmware

The final sketch, `Brazo_RRR_Cuadrado_y_Triangulo(1).ino`, uses the Arduino `Servo.h` library and AVR program-memory utilities. It contains six arrays: three for the square and three for the triangle, one array per joint in each figure. Values are stored as signed 16-bit integers in tenths of a degree in flash memory using `PROGMEM`. The 945 individual angle values occupy 1,890 bytes of trajectory storage, excluding other program data. This avoids keeping the complete trajectory tables in the ATmega328P's limited SRAM. During playback the program reads and rounds each sample to whole degrees before issuing servo commands.

| Trajectory parameter | Square | Triangle |
| --- | ---: | ---: |
| Number of synchronized three-angle samples | 189 | 126 |
| Configured drawing duration | 15,000 ms | 10,000 ms |
| Nominal interval between samples | 79.79 ms | 80.00 ms |
| Base CAD angle range | 70.3°–110.3° | 72.2°–107.8° |
| Shoulder CAD angle range | 59.6°–71.8° | 59.6°–67.0° |
| Elbow CAD angle range (before conversion) | 76.2°–119.6° | 88.5°–119.6° |

These ranges are calculated from the stored trajectory data, not measured joint positions. The first and last samples are not numerically identical for either figure; geometric closure and dimensional accuracy should be assessed from physical drawings rather than assumed from the array names.

### Execution sequence

1. Turn on the status LED on D13, attach the three servos and command the rest position (0°, 0°, 120°). Wait 2 seconds.
2. Move all three joints together from rest to the first square sample. The preparation routine uses linear joint-space interpolation, a nominal maximum joint command rate of 25°/s and 20 ms update steps. Wait 500 ms for settling.
3. Reproduce the square trajectory over 15 seconds. All three target angles for each sample are issued together using the same elapsed-time reference. Wait 500 ms, then return to rest using the interpolated transition.
4. Remain at rest for 3 seconds.
5. Move to the triangle starting position, wait 500 ms, and reproduce the triangle trajectory over 10 seconds. Wait 500 ms and return to rest.
6. Turn off the status LED. The sequence runs once in `setup()`; `loop()` does not repeat the motion. The servos remain attached and receive holding commands.

The 15 s and 10 s settings refer only to trajectory playback, not to the full execution including preparation, pauses and return movements. The program schedules each sample relative to the drawing start time; there is no independent Cartesian feedback or real-time inverse-kinematics solver. The servos have their own internal position control, but the microcontroller does not measure actual tool-tip accuracy. The 0–180° software limits are not a substitute for checking physical clearance or adding collision protection.

The complete original sketch will be published separately in the `Firmware/` folder. No preliminary or reconstructed source-code segment is included in this README.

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

The construction workflow uses a Bambu Lab A1 printer, calipers for checking component dimensions, suitable tools for installing brass inserts, Allen keys for M3 screws, basic cutting and finishing tools, and electronic assembly and measurement equipment. The actual parts and manufacturing process are shown in the photographs above.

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

## Repository contents

| Directory / file | Intended contents | Status |
| --- | --- | --- |
| `README.md` | Project overview and engineering documentation | Included |
| `images/` | Original extracted photographs, CAD views and diagrams | Included |
| `CAD/` | SolidWorks part and assembly files; neutral exports where available | Planned |
| `STL/` | Printable component exports | Planned, subject to availability |
| `Firmware/` | Arduino source and trajectory data where available | Planned |
| `Documentation/` | Technical reports, PDF documentation and design notes | Planned |

The CAD and final Arduino sketch are intended to be uploaded separately by the developer. The firmware will be provided as a standalone `.ino` file, not embedded in the README. Editable CAD, original Excel trajectory spreadsheets and video files are not included in this documentation update. Demonstration links will be added at the beginning of the README when available.

## Future improvements

- Size the servo regulator and wiring for peak loads and electrically isolate disturbances from the controller supply.
- Test signal integrity and shorten or organize servo wiring; add appropriate protection and decoupling after measurements.
- Calibrate the tool-tip coordinate frame and measure position error and repeatability on a known grid.
- Refine the existing synchronized, time-based trajectory playback with acceleration-limited transitions, finer command resolution and verified drawing-path closure.
- Add mechanical travel checks, collision detection or current monitoring, and a suitable emergency stop.
- Investigate bearing support, link stiffness, marker compliance and ballast retention before increasing speed or tool load.

## References and credits

The primary records are the V2 technical report (*Robot Angular RRR 3 Grado de Libertad*), the original final Arduino sketch and the developer’s supplementary calibration notes, PCB photograph and SolidWorks motion-study capture. Photographs, CAD screenshots and technical figures retain their original appearance. The control PCB is a previously developed design reused in this project; the robotic-arm design is credited separately.

Additional references cited in the original report:

- [CH340 IC overview — Components101](https://components101.com/ics/ch340-ic-pinout-datasheet-equivalent-circuit-specs)
- [Arduino servo tutorial — Maker Guides](https://www.makerguides.com/es/servo-arduino-tutorial-es/)
- [ATmega328P Arduino implementation — Circuit Rocks](https://learn.circuit.rocks/making-an-arduino-on-a-breadboard-using-the-atmega328pu)
- [DS3225 servo reference — Teknomovo](https://teknomovo.com.mx/producto/servomotor-ds3225-180-25kg-cm/)
- [Accuracy, precision and tolerance in 3D printing — Formlabs](https://formlabs.com/es/blog/understanding-accuracy-precision-tolerance-in-3d-printing/)

<details>
<summary>Institutional marks reproduced in the original V2 report</summary>

These marks are included as historical document references only, not as evidence of institutional endorsement or as material covered by the project's open-source license.

| FIME | UANL |
| :---: | :---: |
| <img src="images/v2-fime-logo.png" alt="FIME logo" width="200"> | <img src="images/v2-uanl-logo.png" alt="UANL logo" width="200"> |

</details>

## Authorship and licensing

**Original robotic-arm project designer and developer:** Irving Alejandro Pérez Roque.

This robotic arm was originally designed and built by the author as a paid commission for a group of university students. The author carried out the mechanical design, manufacturing, assembly, electronics integration, motion planning and programming. After completion and delivery of the commission, the author decided to release the project as open-source hardware and software so that others can study, reproduce and improve the design. The existing control PCB and third-party reference material are credited separately. Client names and student identification numbers are not included.

The applicable license terms for the author’s CAD, documentation and firmware will be specified with their release; the repository license should identify which files it covers. Third-party schematics, reference images, software and institutional marks are not automatically covered by a project license. The original developer's attribution should be retained in accordance with the applicable license.
