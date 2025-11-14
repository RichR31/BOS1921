# Example: Haptic Studio Fifo simplified example

This example of code show how the BOS1921 integrated circuit can be used to play haptic using the FIFO mode. This 
simplified example creates a waveform from an exported hex string in Haptic Studio and plays it in a loop.

## Setup:

- Connect haptic circuit driver board into BOS1921-KIT controller board channel A.
- Connect piezo in terminal block and insert terminal block into driver board. Positive terminal is OUT+ and negative terminal is OUT-.
- Connect USB-C cable to PC or battery bank USB port.

## Configuring the waveform:
- Export the FIFO waveform from Haptic Studio, by clicking on the "Export" button in the "FIFO" tab. See Haptic Studio help pages for more information.
- Paste the exported data in the file main.c in the example code.
  ![hsExportPlayback.png](../../../resources/hsExportPlayback.png)