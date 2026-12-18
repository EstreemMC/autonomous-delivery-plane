# Autonomous Delivery Plane

A foam RC fixed-wing plane designed to deliver packages, built as an independent project by **Eshaan Savanur** and **Prasham Yadothare**.

> **Independent project:** We started this plane in the summer before 11th grade, on our own time, and we did not follow class guidelines when building it. We later decided to use it for our **Capstone** class to get industry expert review, so we documented the work alongside our progress and submitted that documentation for the class. The full capstone journal is available on request.

## Photos (original design)

These photos are from our original design. The video demos show the updated design.

![The original plane](images/built-plane.jpg)
*The original plane, built entirely from foam and balsa.*

![CAD model, rear view](images/cad-model-rear.jpg)
*CAD model of the original airframe (rear view).*

![CAD model, front view](images/cad-model-front.jpg)
*CAD model of the original airframe (front view).*

![Motor housing](images/motor-housing.jpg)
*Original motor housing built into the wing.*

![Tail servos](images/tail-servos.jpg)
*Tail section with servos and control rods.*

![Electronics](images/electronics.jpg)
*Battery, speed controller and wiring during assembly.*

## The idea

Package delivery by road means traffic, emissions and labor. Drones can't fly the distances trucks cover, so we went with a fixed-wing plane, which is more efficient over long ranges and easy to scale into a fleet. Ours is battery powered, made of foam so a crash is a repair and not a rebuild, and built around a floor drop-shutter that releases the package, with a parachute to land it within a target radius.

## Design
The base design was inspired by the Mighty Mini Guinea from Flite Test, and we bought the foam board for it from them. Through our iterations and requirements, the design changed heavily from that starting point: we hollowed out the inner body to make room for electronics, changed the foil shape (curved edges to improve durability), completely changed the motor housing and positions, revised the nose so the electronics are easier to access, deleted the landing gear to save weight, and added ballast to adjust the center of gravity.

- **Airframe:** 2-motor, 4-channel fixed wing built entirely from foam and balsa, wings included, with no carbon fiber. Our capstone documentation discusses carbon fiber options, but the plane we actually built used none.
- **Payload:** up to 5 kg through a drop shutter built into the floor, with a parachute to keep drops within about a 25 m radius.
- **Power:** 11.1V 4000 mAh LiPo, dual thrusters.
- **Navigation:** GPS and IMU navigation are not implemented yet, but the design leaves room for them. Right now the plane flies autonomously by direct transmission: scripts running on a PC send the control commands to the ESP32 PPM transmitter. We evaluated Pixhawk/ArduPilot and Arduino Q controllers for an onboard version.
- **Limits we designed to:** 400 ft altitude (FAA small-aircraft limit), 30 km/h wind, 3 m maximum wingspan.
- **Modularity:** engine pods and the payload bay swap out easily to cut repair time.

## Testing (from our capstone journal)

| Test | Result |
|---|---|
| Dual-thruster current draw / endurance | 45–60 minutes (single thruster: about 2 hours) |
| Control surface range of motion | Right aileron 30°, left aileron 20°, rudder 25°. We used this to find and fix the asymmetry. |
| Package drop test | Started at 15 m, raised in 5 m steps to find the structural failure point |
| Load test plan | 0 to 10 lb in 5 steps |

What the testing told us: the servo linkages needed re-calibrating to match the aileron travel, battery life needs airfoil optimization, and the packaging needed more protection than the airframe did, which is why we added a parachute and foam inserts.

## Code in this repo

The control link we used for hands-on testing:

- [`src/esp32_ppm_controller.cpp`](src/esp32_ppm_controller.cpp) runs on an ESP32 and turns serial keystrokes into a 6-channel **PPM** signal on pin 3 (20 ms frame). `W/S` set pitch, `A/D` roll, `N/M` yaw, `Q/E` raise and lower throttle in steps. A space bar recenters the control surfaces but leaves throttle alone, and the output is smoothed so the servos don't snap.
- [`src/keyboard_sender.py`](src/keyboard_sender.py) runs on the laptop. It listens for key presses with `pynput` and sends them to the ESP32 over serial at 115200 baud (set `SERIAL_PORT` to your port). Press **Esc** to quit.

## How it was documented

The capstone journal records the whole process: problem research, patents, requirements, a life cycle analysis, decision matrices, CAD and mechanical drawings, the bill of materials (about $580 in the final plan, with a $300 prototype material cost estimate), testing, expert feedback and the design reviews. Mentors included Ramana Cherukuri (robotics) and Noel Moldvai (financial and investment advice).

## Status and next steps

- Improve efficiency with airfoil optimization.
- Equalize control surface travel and tighten the turning radius.
- Move to modular construction for faster repairs.
