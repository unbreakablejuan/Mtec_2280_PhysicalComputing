This is a physical control interface for a Unity game I built for my Game Development class. Instead of using a keyboard and mouse, the player aims and fires an in-game cannon with real hardware. The interface focuses on physical UI elements and uses physical feedback for in-game events. Lit buttons signal when an action is available, and fans reproduce the game's wind.

**How do you use it?**

- Turn the large wheel to adjust the cannon's angle.
- Press the two metal buttons to move left and right.
- Press the red interact button when it blinks, which means an item in the game can be interacted with.
- Press the top red fire button once it lights up, which means the cannon is loaded and ready.
- Feel the two fans blow from the direction the in-game wind is coming from. The wind is tracked by the movement of the clouds and pushes the shell in real time, so the player can compensate when aiming.

**How is it working technically?**

Unity and an ESP32 communicate over serial. The ESP32 reads the inputs (2 potentiometers and 4 buttons) and sends them to Unity. Unity sends state back for the outputs: the button LEDs (the interact button blinks, the fire button lights when loaded) and two PWM fans, whose speed follows the game's wind. The buttons have integrated LEDs.

The large wheel connects to a potentiometer through a custom 3D-printed gear mechanism. It creates a decoupling point for the potentiometer, so the wheel can keep spinning without shearing the printed drive gear.

**Challenges and design changes**

During early fan testing I shorted a fan and the ESP32 board, which destroyed both. The replacement ESP32 had a different board width, so it no longer fit the breadboard layout and I lost access to a whole side of pins. Servos were part of the original design, but I cut them from the final build because the feedback they provided was redundant. With fewer usable pins and very little breadboard space, I prioritized the inputs, the button LEDs, and the fans, which carry the core gameplay feedback.


![[D3D8878F-9E82-41D2-B07A-7E356B345890_1_105_c.jpeg]]

![[627679B1-FAA7-46CE-A0D5-77A06AD0AA87_1_105_c.jpeg]]

![[382CD65A-24DD-4C66-A1CC-02C9D007B4ED_1_105_c.jpeg]]