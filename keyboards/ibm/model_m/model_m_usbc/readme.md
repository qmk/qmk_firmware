# IBM Model M USB-C Controller

This is a replacement controller for the IBM Model M 101-key and SSK variants
running with USB-C on a custom PCB, with the STM32F072CBT6 microcontroller,
a MCU common in modern keyboard PCBs. Optionally supports (custom/handwired) LEDs
for status indication, and an onboard buzzer and solenoid.

* Keyboard Maintainer: [Yatharth Sood](https://github.com/yatharthsood00)
* Hardware Supported: STM32F072
* Hardware Availability: [GitHub Repo with Production files](https://github.com/yatharthsood00/model-m-hbb)

Make example for this keyboard (after setting up your build environment):

    make ibm/model_m/model_m_usbc:default

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools)
and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide)
for more information. Brand new to QMK? Start with our
[Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

A schematic, Gerber files and other information about this board is publicly available for those wishing to have
a similar board, or to modify bits of it on
https://github.com/yatharthsood00/model-m-hbb. 

I have derived a lot of this project's work from other already-existing ones, such as
[Jay Maynard's M122-3270 controller](https://github.com/jmaynard/tronguylabs-m122-blackpill)
for some reference around the file structure and prototyping with the Blackpill, 
and nuess0r's [ctrl-M](https://github.com/nuess0r/ctrl-M) provided me with the 101-key matrix.
This doesn't include the credit given to other projects for the PCB design itself,
which you can find in the project's hardware repo provided above.
