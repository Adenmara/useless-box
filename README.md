# useless-box by Adenmara

## Background

- Mechanics based on [**CyberBrick Useless Box**](https://makerworld.com/en/models/3353688-useless-box-cyberbrick-useless-box#profileId-3811970) by [海苔眉毛](https://makerworld.com/en/@hhpp)
- Instead of Bambu Controllers works with an ESP32
- Can be either used with 4 AA / AAA Batteries or a 5 V power supply

## Used Hardware

- ESP32 Dev Module
- Miuzei 9G Servomotors
- BC547 NPN Transistor
- FQP27P06 P-MOSFET

## Pins

### Motors
- IO4: Head / Top Cover:
- IO16: Paw
- IO5: Enable Motors (to drive NPN + PMOS to switch off power of the motors in sleep mode)

### Switch
- IO2: Wakeup ESP and Trigger Animation