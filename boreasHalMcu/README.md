# BoreasHalMcu

BoreasHalMcu project list the driver interfaces and HAL (Hardware Abstraction Layer) interfaces needed for Boréas stack. This project was created to be hardware independant to ease Boréas stack integration.

## <U>Project Structure</u>

### Header files
Inside the include folder, you will find all the public definition of the different interfaces.<br>
In drivers folder, these are the generic APIs of low level drivers. You will need to provide your implementations. Examples can be provided if need be.<br>
Inside HAL folder, these are the higher level APIs of the drivers mentionned earlier. Your implementations will use the HAL interface.

### Source files
Inside the src folder, you will find the implementation of the HAL. These files will need your driver implementations.

## <U>Dependencies</u>
You will need the mcuPeripheralDefOption.h to declare your peripheral configurations (such as nunmber of SPI, etc.).
You will need halDef.h to redirect on your HAL implementations. This file will point to where the differtent structs are defined (i2cHal, gpioHal, etc.)

## Example
Example implementations are provided in the *example/hal* folder. You can use these as a starting point for your own implementations. You will need to privide your own driver implementations for the different functions implemented for each HAL. Let's take for eaxmple the gpioHal interface. You will need to provide the definition the following functions:
```c
static const Gpio gpioDriverDef =
    {
        gpioHalSet,
        gpioHalGet,
        gpioHalRegisterISR,
        gpioHalUnregisterISR
    };
```
These functions are already declared in `gpioExample.c` file. You will need to provide the implementation of these functions based on your hardware.

```c	
bool gpioHalSet(const Gpio* gpio, GpioState newState)
{
    // Your implementation here
}
```	