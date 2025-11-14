# Example: Button App

This code example demonstrates how to use the BOS1921 IC to create a automotive grade button application.
The automotive grade button has health monitoring features such as open and short circuit detection. BosMonitor event
are generated when such errors are detected.

## Setup:

- Connect haptic circuit driver board into BOS1921-KIT controller board.
- Connect piezo in terminal block and insert terminal block into driver board. Positive terminal is OUT+ and negative
  terminal is OUT-.
- Connect USB-C cable to PC or battery bank USB port.

## Operating the example code:

- Design the button profile configuration with Boréas Haptic Studio and export the button profile in this project. See
  buttonConfig.c file.
- Copy paste the default registers of the selected board/actuator on the Home panel to the top of the application.c file.
![defaultReg](../../../resources/defaultReg.png)
- At start of application.c file, a button will be instantiated for every slot card connected to the BOS1921-KIT
  controller board.
- Press the button to trigger the haptic feedback as you experimented with the Boréas Haptic Studio.
- If you unplug the button from the slot card, the haptic feedback will stop and a BosMonitor open circuit event will be
  generated within a few milliseconds.
- Replug the button to the slot card to resume the button operation.

## Important note

The designer must also configure an additional parameter which is not part of the button profile. This is the
HAPTIC_BUTTON_FORCE_CEILING_LEAKAGE_IN_MICROVOLT.
This parameter is used by the sensing algorithm for determining when to leak some force over time. This is necessary for
piezos that build up voltage slowly after the click event. We call also this piezo creep effect. We found that the slow
piezo creep effect can be mitigated by setting a leakage windows of ~30% of the press threshold. For example, the button
with press voltage of 4.2V should have a ceiling leakage of 1.2V.

