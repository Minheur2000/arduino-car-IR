# IR car
This repo gives you all you need to build and control the car from the 4th Robobox, with the IR remote and receiver from the 5th box.

## Circuit diagram
You'll need to build the following circuit :

![Image at circuit/circuit.png](circuit/circuit.png)

### **Important notes**:
* The *L293D* has a little hole to state its direction. Imagine that the hole is where the *L293D* is written.
* The IR receiver in the diagram has not the same pins (pins aren't in the same order) as the one given in the box. 
  * GND goes to the GND pin
  * VCC is the one the box tells you to plug in the 5V
  * DATA is the one you actually get the data (*ironically*) : it goes on the A5 in our case.
  * With the captor led-looking thing towards you, the box's captor has the pins like this (left to right): data, GND and Vcc
* Colors aren't respected
* You should find a way to respect the diagram with your breadboards yourself.

### Modifications
You can find a **.cddx** file [here](circuit/circuit-diagram.cddx). You can import it into the [Circuit Diagram](https://www.circuit-diagram.org/) website I used to create it.

## Uploading the code
This project was made with **CLion**. For the optimal upload conditions, install **CLion** (and a C / C++ compiler if not already done) with the **PlatformIO** extension (which should be bundled so already installed). Finally, you will need to install the **PlatformIO Core** on your computer, plus **udev rules** if you need them.

Once set up, you can connect your Arduino Nano V3.0 (sent with the first box) and click **Upload** in the __PlatformIO tab__ in your editor.

## Controlling the car
You can use these buttons to control the car:
* `2` to go forward
* `8` to go backwards
* `4` to go left
* `6` to go right
