## Brief

Build a custom control board for my Unity game.

### Game Description

An artillery firing game intended for two players. As it sits right now it is a one player game.

Current WIP Screen Shot.
![[Pasted image 20261116110637.png]]

The current prototype uses WASD + Space to control the launch angle and power.

## Rough Sketch

![[64DEBAA8-E1C9-4F4B-A512-0E86DFDCF522_4_5005_c.jpeg|700]]

## Tech Brief

An ESP32-S3 connects to Unity over a Serial RX/TX connection. It sends player input to Unity, and it receives in-game information so the controller can give physical feedback about the state of the game.

### MVP

In priority order, highest first:

1. **Player input:** 1 or 2 potentiometers for player input control.
2. **Fire button:** an SPST button for the fire mechanism.
3. **Cannon overlay:** a physical overlay on the game screen with a cannon that moves from 0 to 90 degrees, mapped to the player's launch angle control (servo).
4. **Wind indicator:** a "stereo" wind effect that shows how the wind will affect the projectile's trajectory, plus a physically rotating windsock that also shows the wind (2 PWM controlled fans + 1 servo).
5. **LED matrix board:** a Waveshare LED matrix board for additional game info.

## Timeline

**Week 1: Serial link and inputs**
- Define the serial message format both directions (what Unity sends, what the ESP32 sends).
- Pots and fire button on the ESP32, read in Unity, replacing WASD + Space.
- Cannon servo moving 0 to 90 degrees from the angle value.
- Milestone: I can play the game with the physical pots and button.

**Week 2: Feedback outputs**
- Unity sends wind value, 2 PWM fans respond to it.
- Windsock servo follows the wind.
- LED matrix showing game info.
- Milestone: every part works on the bench, even if loose on a breadboard.

**Week 3: Build and integrate**
- Power plan: servos and fans on their own supply, common ground with the ESP32.
- Enclosure, screen overlay for the cannon, fan and windsock mounting.
- Move from breadboard to a final wiring layout.
- Milestone: full controller running the full game end to end.

**Final stretch (Dec 7 to 15): Polish and buffer**
- Calibrate servo ranges and wind strength so it reads clearly.
- Fix whatever broke in testing, rehearse the demo.
- Finish documentation and photos.

## Stretch Goals

- Gearing, to get around the limited rotation range of a potentiometer.
- A custom laser cut acrylic panel to show the moving components.

## Assignment Specific Questions

**What skills and techniques do you already know in order to complete the project?**
- Serial communication
- 3D printing
- Digital design software

**What skills and techniques do you need to research and learn? (Include your independent technical research challenge here.)**
- Gearing
- Unity serial output

**Include at least 3 links to precedent research (other projects with technical, conceptual, or aesthetic overlap), with brief descriptions explaining how these precedents relate to and differ from your own project.**

See Inspiration below.

## Inspiration

I have always had an affinity for purpose-built controllers.

**Steel Battalion** - A custom control board meant to increase player immersion 

[![r/todayilearned - TIL that the controller which was included with the Xbox game "Steel Battalion" features two full-sized joysticks, three foot-pedals, a dial, a lever, multiple lights, forty buttons, and is three feet long.](https://external-preview.redd.it/til-that-the-controller-which-was-included-with-the-xbox-v0-jRn06rlgU0B_fi2MxStXad3Fi6oFJOjynFUsb8CCdGQ.jpeg?width=640&crop=smart&auto=webp&s=dfead95f9a714ea03e6cc6bd1f733d6b326dbf4d)](https://www.svg.com/113674/untold-story-insane-game-controller-ever-made/)

**Any sim racing rig (Fanatec, Moza)** 

![ClubSport Racing Wheel F1® (18 Nm)](https://assets.fanatec.com/image/upload/c_fill,q_auto,h_1024,w_1024,f_auto/products/Bundles/Racing-Wheels/CS_RW_F1/cs_rw_f1-02.webp)
