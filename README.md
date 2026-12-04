# passive-lipo-balancer-nano

A proof-of-technology passive LiPo cell balancer based on Arduino Nano.

This project monitors individual battery cell voltages and performs passive balancing by selectively discharging cells through resistors. It is intended for educational, research, and hobby robotics applications.

The firmware currently focuses on two practical operating modes:

- **Storage Mode**: Automatically discharges all cells to a storage voltage of approximately **3.8 V per cell**.
- **Balance Mode**: Discharges higher-voltage cells until all cells match the voltage of the lowest cell in the pack.

The goal of this project is to provide a simple and easy-to-understand platform for learning battery management and cell balancing techniques.

## Features

- Individual cell voltage monitoring
- Passive balancing using discharge resistors
- Storage Mode (~3.8 V/cell)
- Balance Mode (equalize all cells to the lowest cell voltage)
- Arduino Nano (ATmega328P) based design
- Simple and low-cost hardware implementation
- Open-source hardware and firmware
- Suitable for Li-ion and LiPo battery packs

## Hardware

### Main Components

- Arduino Nano (ATmega328P)
- Cell voltage sensing circuits
- Photorelays for discharge control
- Discharge resistors
- Battery balance connector
- Status OLED (optional)

### Circuit Architecture

The Arduino Nano can be powered from USB at any time. When JP1 is installed, the Cell2+ node (approximately 7.4–8.4 V) is additionally connected to the Nano VIN pin, allowing standalone operation from the battery pack. USB power remains available regardless of the JP1 setting.

Cell voltages are measured through resistor dividers, while individual cells are balanced by switching dedicated Photorelays-resistor discharge paths.

```mermaid
flowchart LR

    USB["USB 5 V"]

    Battery["2S / 3S LiPo Pack"]
    Cell2["Cell2+<br/>(≈7.4–8.4 V)"]

    JP1["JP1"]

    subgraph Nano["Arduino Nano"]
        USB5V["USB Power Input"]
        VIN["VIN"]

        MCU["ATmega328P"]

        ADC["ADC Inputs<br/>A0-A2"]

        CTRL["Balancing Outputs<br/>D2-D4"]

        I2C["I²C"]
    end

    subgraph Sense["Voltage Sensing"]
        V1["Cell1 Divider"]
        V2["Cell1+Cell2 Divider"]
        V3["Cell1+Cell2+Cell3 Divider"]
    end

    subgraph Balance["Passive Balancing"]
        B1["Cell1<br/>33Ω + Photorelays"]
        B2["Cell2<br/>33Ω + Photorelays"]
        B3["Cell3<br/>33Ω + Photorelays"]
    end

    OLED["OLED Display"]
    SW["Mode Switch"]

    USB --> USB5V

    Cell2 --> JP1
    JP1 --> VIN

    Battery --> V1
    Battery --> V2
    Battery --> V3

    V1 --> ADC
    V2 --> ADC
    V3 --> ADC

    CTRL --> B1
    CTRL --> B2
    CTRL --> B3

    I2C <--> OLED
    SW --> MCU
```

### Control Flow

```mermaid
flowchart TD

    START([Loop Start])

    OFF["Turn All Discharge Photorelays OFF"]

    MEASURE["Measure A0, A1, A2"]

    CALC["Calculate Individual Cell Voltages<br/><br/>Cell1 = A0<br/>Cell2 = A1 - A0<br/>Cell3 = A2 - A1"]

    DISPLAY["Update Serial Output<br/>and OLED Display"]

    MODE{"Mode Switch"}

    STORAGE["Storage_discharge()"]

    BALANCE["Balance_discharge()"]

    WAIT["Wait Until 20 ms Cycle Elapses"]

    START --> OFF
    OFF --> MEASURE
    MEASURE --> CALC
    CALC --> DISPLAY
    DISPLAY --> MODE

    MODE -->|HIGH| STORAGE
    MODE -->|LOW| BALANCE

    STORAGE --> WAIT
    BALANCE --> WAIT

    WAIT --> START
```

### Cell Voltage Reconstruction
```mermaid
flowchart LR

    A0["ADC A0<br/>Cell1"]
    A1["ADC A1<br/>Cell1 + Cell2"]
    A2["ADC A2<br/>Cell1 + Cell2 + Cell3"]

    C1["Cell1 Voltage"]
    C2["Cell2 Voltage"]
    C3["Cell3 Voltage"]

    A0 -->|"Direct"| C1

    A1 -->|"A1 - A0"| C2

    A2 -->|"A2 - A1"| C3
```

### BOM
[PartsCabi.net](https://partscabi.net/list/e6f96d02-e6a8-4c4d-9230-7bf2f09aacb4)

## Operating Modes

### Storage Mode

Storage Mode is intended for preparing LiPo battery packs for long-term storage.

The balancer discharges cells until each cell reaches approximately **3.8 V**, which is commonly considered a suitable storage voltage for LiPo batteries.

### Balance Mode

Balance Mode reduces voltage differences between cells.

The firmware identifies the cell with the lowest voltage and selectively discharges higher-voltage cells until all cells reach approximately the same voltage.

## Safety Notice

This project works directly with rechargeable lithium-based batteries.

Improper handling of Li-ion or LiPo batteries may result in overheating, fire, property damage, or personal injury.

Always:

- Verify connections before powering the circuit
- Use appropriate fuses and wiring
- Monitor batteries during testing
- Never leave batteries unattended while charging or balancing

The author assumes no responsibility for any damage, injury, or loss resulting from the use of this project.

## Project Status

⚠️ This is an experimental proof-of-technology project.

The hardware and firmware are under active development and should not be considered a certified battery management system (BMS).

## Contributing

Contributions, bug reports, and suggestions are welcome.

Feel free to open an issue or submit a pull request.

## License

This project is licensed under the MIT License.

See the `LICENSE` file for details.
