# Power Saving

Lets the MCU sleep between two scans of the matrix. Without this feature the main loop of QMK never pauses, and the MCU always draws its full operating current.

The keyboard then scans its matrix once every millisecond, or every two milliseconds if the computer polls it less often than that (see [Scan Interval](#scan-interval)). Together with the debouncing a key press is reported up to two scan intervals later than without this feature, or three on the secondary half of a split keyboard: two or three milliseconds in the usual case.

## Usage

Add the following to your `keyboard.json`:

```json
{
    "features": {
        "power_saving": true
    }
}
```

or to your `rules.mk`:

```make
POWER_SAVING_ENABLE = yes
```

The feature works on Arm MCUs. On AVR it can be enabled, but has no effect. It cannot be used on the MIMXRT1062 and the GD32VF103, nor together with the `software` backlight driver.

How much it saves depends on the MCU: only its core sleeps, while its clocks and peripherals keep running. It does not lower the clocks while the computer sleeps, so the current then stays about the same.

## Configuration

|`config.h`                     |`keyboard.json`                |Default                      |Description                                                                                   |
|-------------------------------|-------------------------------|-----------------------------|----------------------------------------------------------------------------------------------|
|`POWER_SAVING_SCAN_INTERVAL_US`|`power_saving.scan_interval_us`|[See below](#scan-interval)  |The time from the start of one pass of the main loop to the next, in microseconds (125-100000)|
|`POWER_SAVING_IDLE_DELAY`      |`power_saving.idle_delay`      |`0`                          |The time without input before the keyboard starts to sleep, in milliseconds                   |

With `POWER_SAVING_IDLE_DELAY` set to `0` the keyboard sleeps between all scans, also while keys are held down. With any other value it runs at full speed while it is in use, and for that long after the last input.

### Scan Interval {#scan-interval}

A report leaves the keyboard only when the computer polls it, so more than one scan per poll brings little. The default therefore follows the polling rate:

|`USB_POLLING_INTERVAL_MS`|Default scan interval                         |
|-------------------------|----------------------------------------------|
|`1` or unset             |`1000`                                        |
|more than `1`            |`2000`, or `1000` with `SPLIT_POINTING_ENABLE`|

With slow polling the keyboard therefore scans more often than the computer polls it, and at `2000` a key press can miss a poll it would have reached at `1000`. Set the interval yourself if you prefer the shorter delay.

QMK does not know whether a keyboard uses high speed USB, where the computer can poll it every 125 microseconds. Set the interval of such a keyboard to `125` to scan it that often.

The interval is rounded down to a whole number of [system ticks](#system-tick), but to one at least. Unless the tick is periodic, the MCU also cannot sleep for less than two ticks. Many keyboards set `CH_CFG_ST_FREQUENCY` to `10000` in their `chconf.h`: they scan about every 200 microseconds at best. For a shorter interval use a frequency of `100000`, the default of QMK.

Everything in the main loop runs once per scan interval, including tapping terms, animations and HID idle reports. An interval of more than a few milliseconds is noticeable, and key presses shorter than about two intervals can be missed. With a pointing device on a split keyboard (`SPLIT_POINTING_ENABLE`) the interval must not be more than `1000`.

Encoders are read once per pass of the main loop too. If a fast encoder misses steps, use a shorter scan interval, or set an idle delay: only the first steps after a pause are then read at the lower rate. On a split keyboard with an encoder on the secondary half this also needs `SPLIT_ACTIVITY_ENABLE`, because that half learns of the activity from the primary one.

## System Tick {#system-tick}

On some MCUs, such as the STM32F103, the system tick is periodic. It wakes the MCU 100,000 times per second at the default frequency, which leaves little of the savings. The `STM32_F103_STM32DUINO` board lowers the frequency by itself when this feature is enabled, which gives timeouts a resolution of one millisecond. Other keyboards with a periodic tick have to do this themselves. The tick is periodic if `CH_CFG_ST_TIMEDELTA` is `0` in the `chconf.h` of your keyboard, or in that of its board in `platforms/chibios/boards/<board>/configs`. Add the frequency to the `chconf.h` in your keyboard folder, before the `#include_next`, or create the file if there is none:

```c
#pragma once

#define CH_CFG_ST_FREQUENCY 1000

#include_next <chconf.h>
```

## Callbacks

Keyboard or user code which needs a main loop that never sleeps can forbid it for as long as necessary:

```c
bool power_saving_allowed_user(void) {
    return !my_animation_is_running;
}
```

The keyboard level function is `power_saving_allowed_kb()`, which should call `power_saving_allowed_user()`:

```c
bool power_saving_allowed_kb(void) {
    return power_saving_allowed_user() && !my_sensor_is_busy;
}
```
