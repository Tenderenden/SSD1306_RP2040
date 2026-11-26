# SSD1306 OLED Driver
This is small driver written in C for monochrome screens with SSD1306 controller.

# Build
To build the project navigate to main directory and use cmake:
```
cmake -B build -G Ninja
```
And then: 
```
cmake --build build
```
After that you should be able to find the library as `libssd1306_lib.a` in `build` directory and compiled examples inside `build/example/` directory.

**Note**: If you want to build only library without examples pass `BUILD_EXAMPLES=OFF` flag to first cmake command like:  
`cmake -DBUILD_EXAMPLES=OFF -B build -G Ninja`

# Examples
## RP2040
This example was built and tested on [RP2040 Zero](https://www.waveshare.com/wiki/RP2040-Zero) board.
It has led "heartbeat" to indicate working, and UART connection that could receive some commads for testing purpouses.  
![Waveshare RP2040-Zero](/doc/img/rp2040-zero.jpg)

### Pinout
|Pin|Function|Description|
|-|-|-|
| `GND` | `GND` | Ground for screen and test LED |
| `3V3` | `VCC` | VCC for screen |
| `P0` | `UART TX` | UART Tx to send messages to host |
| `P1` | `UART RX` | UART Rx to receive test screen commands |
| `P3` | `LED` | Output pin for LED "heartbeat" |
| `P4` | `SDA` | I2C SDA line for screen |
| `P5` | `SCK` | I2C SCK line for screen |

### Test UART commands
|Command|Description|
|-|-|
|`c`| Clear screen |
|`p x y state` | Set `state` to pixel `x`,`y` |
|`g x y`| Get state of `x`, `y` pixel |