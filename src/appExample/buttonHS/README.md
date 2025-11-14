# Example: Button App

This code example demonstrates how to use the BOS1921 IC to create a button application.


## Setup:

-	Connect haptic circuit driver board into BOS1921-KIT controller board channel A.
-	Connect piezo in terminal block and insert terminal block into driver board. Positive terminal is OUT+ and negative terminal is OUT-.
-	Connect USB-C cable to PC or battery bank USB port.

## Operating the example code:

- Use the piezo as a button.
- At start of application.c file, button configuration is set. It is possible to change the default simple to multiple level.
- Copy paste the button configuration from Haptic Studio to the top of the application.c file.
![btnExport](../../../resources/btnExport.png)
- Copy paste the default registers of the selected board/actuator on the Home panel to the top of the application.c file.
![defaultReg](../../../resources/defaultReg.png)

## Important note

If the haptic circuit driver board is connected to the B channel of the BOS1921-KIT controller board, the LED will stay yellow and the example will not be played.
Please make sure to connect it to the A channel.

