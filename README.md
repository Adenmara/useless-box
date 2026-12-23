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

## Power

To save Power, the ESP goes to deep sleep, when the switch is turned off. Using IO5 to give power to the motors only when needed also saves a few miliamps.

### Standby
- Standby Power of my ESP32 Dev Module is around 1.7 mA, when in deep sleep
    - resistor for Power LED soldered off to save power
- Motors draw about 2 - 3 mA per motor, when **NOT** switched off via MOSFET
    - switching them off via MOSFET reduces it to 0 mA, so only ESP32 Power remains

### Working
- Motors **not** moving: around 60 - 70 mA
- Motors moving: up to around 700 mA (according to my measurements)
