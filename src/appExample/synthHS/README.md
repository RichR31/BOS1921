# Example: Haptic Studio Ram Synthesis

This example of code show how the BOS1921 integrated circuit can be used
to play haptic. This example is using an already encoded data format coming from
Haptic Studio. You will need access to this other software to generate the data. With
Haptic Studio, you can visualize the waveform before using it in the example.

## Setup:

-	Connect haptic circuit driver board into BOS1921-KIT controller board channel A.
-	Connect piezo in terminal block and insert terminal block into driver board. Positive terminal is OUT+ and negative terminal is OUT-.
-	Connect USB-C cable to PC or battery bank USB port.

## Operating the example code:

- Press the USER button on the controller board to start playing the haptic.
- Press the USER button while haptic is playing to stop it.

## Configuring the waveform:
- Export the ram synthesis waveform from Haptic Studio, by clicking on the "Export" button in the "Ram Synthesizer" tab. See Haptic Studio help pages for more information.
- Paste the exported data in the file application.c in the example code.
- Enter the number of waveform selected.
- Copy paste the default registers of the selected board/actuator on the Home panel to the top of the application.c file.
![defaultReg](../../../resources/defaultReg.png)
- This example code supports continuous play (0 cycle configuration or loop toggle option in Haptic Studio). It should not be used with more than one waveform, as subsequent waveforms will not be played. Micro pump example code should be used instead.

## Important note

If the haptic circuit driver board is connected to the B channel of the BOS1921-KIT controller board, the LED will stay yellow and the example will not be played.
Please make sure to connect it to the A channel.