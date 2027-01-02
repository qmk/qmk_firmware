# Proposal: power saving for wired QMK keyboards

Eric Molitor (@emolitor) · 28 December 2026 · For discussion with the QMK maintainers. It goes with the draft pull request for the first part and can be left out of a merge.

We propose an opt-in feature, `POWER_SAVING_ENABLE`, that lets the MCU sleep between two matrix scans and use less power while the computer sleeps. This proposal covers the three chips we have tested: the STM32F103, the STM32F411 and the RP2040. We also ran the part for the awake keyboard on an AT32F405 at 8 kHz polling. It saved 14% there, because most of that board's current does not come from the core.

On one-key test boards, a working prototype cut the current in USB suspend from 13.7 to 3.5 mA on an STM32F103, from 9.5 to 2.3 mA on an STM32F411, and from 20.7 to 1.8 mA on an RP2040. Awake, it saved about half on the STM32F103 and the RP2040. On the STM32F411 it saved between half and three quarters, because the current without the feature depends on the build (section 3). On the RP2040, most of this needs a change in ChibiOS first; without it, the awake saving is 12%.

While it saves power, the keyboard scans about once per USB poll: 1,000 times a second at 1 kHz polling, about 8,000 times at 8 kHz. The cost, by calculation, is up to two scan intervals of extra key latency, which is 2 ms at 1 kHz.

**What we need from you:** whether you want this in QMK core, and answers to the five questions in section 6. If you do, we would send it to `develop` as a series of small pull requests, each with its own test results.

### What this pull request contains

Only the first part, the sleep between two scans while the keyboard is awake (PR 1 in section 5):

* the wait at the end of the main loop, with a scan interval that follows `USB_POLLING_INTERVAL_MS`
* the settings `POWER_SAVING_SCAN_INTERVAL_US` and `POWER_SAVING_IDLE_DELAY`, and the callbacks `power_saving_allowed_kb()` and `power_saving_allowed_user()`
* a slower system tick on the generic STM32F103 board while the feature is on
* [documentation](features/power_saving) and 10 unit tests

It changes no USB, clock, matrix, split or suspend code. On the generic STM32F103 board the slower tick also applies during a suspend; we have not measured its effect there. On the STM32F411 it adds 112 bytes to the firmware. With the feature off, the image is byte-identical to plain `develop`, checked on the STM32F411 with raw HID enabled.

The rest of this document covers the whole plan. These parts apply to this pull request:

* "While the keyboard is awake" in section 2
* the "This pull request" column and the text about it in section 3
* the rows on key latency, encoders, high-speed USB, the system tick and the software backlight in section 4

The rest describes later parts.

**Still missing before we would ask for a merge:** current on the STM32F103 and the RP2040 with exactly this code, the key latency, and a keyboard with a full-size matrix.

## 1. The problem

On all three chips, a QMK keyboard keeps its core or its clocks running when there is nothing to do.

* **Awake:** the main loop in `quantum/main.c` starts its next pass at once. QMK already sets `CORTEX_ENABLE_WFI_IDLE`, but that only helps when ChibiOS reaches its idle thread, and the main loop leaves it almost no time.
* **Suspended:** `suspend_power_down()` waits 17 ms between scans, so the core does sleep. The PLL and all clocks keep running, though. USB allows a suspended device 2.5 mA; our STM32F411 board draws 9.5 mA, our STM32F103 board 13.7 mA and our RP2040 board 20.7 mA.

Lower current matters most on laptops, tablets and phones, on hubs with little power to share, and for computers left asleep for days.

## 2. The proposal

```
Today     | pass | pass | pass | pass | pass | pass | pass | pass |
Proposed  | pass | sleep ....... | pass | sleep ....... | pass |
          |<------- 1 ms ------->|
```

### While the keyboard is awake

At the end of each pass, the main loop waits until one scan interval has gone by since the pass began. It blocks in ChibiOS, and the kernel's idle thread puts the core to sleep. A pass that takes longer than the interval is not followed by a wait.

**The default interval follows the USB polling interval that the firmware is built with**, as you suggested. A report leaves the keyboard only when the computer polls it, so more than one scan per poll brings little. The default is 1 ms at 1 kHz polling and, in a later part, 125 µs at 8 kHz. It is fixed at build time, so it does not change when a high-speed keyboard is plugged into a full-speed port. With a polling interval of 2 ms or more, the keyboard scans every 2 ms, because debouncing, encoders and short key presses need it. With a pointing device on a split keyboard (`SPLIT_POINTING_ENABLE`) it stays at 1 ms, and a longer interval does not build.

At high speed there would also be an idle delay of 1 second by default. While keys are in use, the main loop runs without pauses, as it does today. The 125 µs interval applies after a second without input.

### While the computer sleeps

The keyboard still scans about every 17 ms, but a resume now ends the wait at once. Between two scans the PLL of the system clock stops and the chip runs from a slower clock. The STM32F103 and the RP2040 use their crystal, at 8 MHz instead of 72 and at 12 MHz instead of 125. The STM32F411 uses its internal oscillator, at 16 MHz instead of 96, and stops the crystal too. While only the end of the suspend can come from the computer, the RP2040 also stops the PLL of its USB controller and slows down to 3 MHz. The RP2040 part needs a change in ChibiOS first (section 4). Full speed is restored before the next scan.

The main loop, with the matrix scan and the LED and keyboard code it calls, therefore always runs at full speed. Interrupt handlers, timer callbacks, other threads and peripherals such as PWM get the lower clock between two scans. Code that cannot accept this can forbid it with a callback.

### Two optional additions

* **A shorter scan while no key is down:** one read with all rows (or columns) selected, and a full scan only if it finds a key. Keyboards with direct pins, a custom matrix or their own read functions keep the full scan.
* **A suspend message for split keyboards:** the second half then scans every 5 ms instead of at the normal interval. Its clocks stay up, so a split keyboard saves less in suspend.

### What users and keyboard authors see

```
POWER_SAVING_ENABLE = yes            # rules.mk
"features": { "power_saving": true }  // or keyboard.json
```

| Setting or callback | Default | Purpose | In this pull request |
|---|---|---|---|
| `POWER_SAVING_SCAN_INTERVAL_US` | USB polling interval, at most 2,000 | Time from one main loop pass to the next, in microseconds | Yes, for full speed USB |
| `POWER_SAVING_IDLE_DELAY` | 0, or 1,000 ms at high speed USB | Stay at full speed for this long after the last input | Yes, always 0 by default |
| `power_saving_allowed_kb()`, `_user()` | return true | Lets code forbid sleeping, or low clocks in suspend | Yes, for the sleep |
| `POWER_SAVING_FULL_MATRIX_SCAN` | not defined | Turns off the shorter scan, for matrices that cannot select all lines at once | No |

**With the feature off, none of this code is compiled in.** For the whole prototype, we rebased the prototype onto `develop` of 26 December and compared builds of the default onekey keymap. The STM32F103 and STM32F411 images were byte-identical to plain `develop`. In the RP2040 image, only the order of some linker stubs differed.

## 3. Results so far

### STM32F103

Measured with a Nordic PPK2 on an STM32F103 "Blue Pill" at 3.3 V, running `handwired/onekey/bluepill` and connected to a Mac at full speed:

| Whole board | Off | On | Change |
|---|---:|---:|---:|
| Awake, no key pressed | 20.3 mA | 10.8 mA | −47% |
| USB suspend, with low clocks | 13.7 mA | 3.5 mA | −74% |

The board's own LED and regulator take 1.65 mA of each figure. In suspend, the chip itself draws only about 1.9 mA, which is within the USB limit of 2.5 mA for suspended devices. The whole board, at 3.5 mA, does not comply yet.

With the feature on, the same board passed these tests. The key presses were simulated by the firmware.

* 20 of 20 resumes by the computer, and 20 of 20 wake-ups by a key.
* 12 of 12 keys pressed in the first six scans of a suspend made the computer resume the keyboard, the earliest after 34 ms.
* 100 suspends of 0 to 60 ms, with raw HID data sent right after each: 0 of 2,000 reports wrong or lost.

### STM32F411

Measured on an STM32F411 "Black Pill" running `handwired/onekey/blackpill_f411`, with the PPK2 on the USB supply wire at 4.5 V. These figures are from `develop` of 26 December with its own ChibiOS 21.11.5:

| Whole board | Feature off | This pull request | Whole prototype |
|---|---:|---:|---:|
| Awake, no key pressed, `default` keymap | 37.8 mA | 11.0 mA (−71%) | 10.0 mA (−74%) |
| USB suspend, test keymap with a vendor USB class | 9.5 mA | 9.4 mA | 2.3 mA (−76%) |

**The awake current without the feature depends on the build.** About two thirds of each pass on this board is a short busy wait in the matrix scan. How much current this wait takes depends on where the linker happens to place its loop in flash. Moving only this one function gave 21.3, 30.3 and 37.2 mA with otherwise identical code and the same scan rate. Our test keymap draws 21.4 mA on `develop` and 30.6 mA on our development branch, which is where the 30.5 mA in the first version of this proposal came from. With the feature on, the core hardly ever runs that loop, and all builds drew 10.0 to 11.0 mA. The saving is therefore between half and three quarters.

We have not checked whether the "Off" figures of the STM32F103 and the RP2040 depend on the build in the same way.

With this pull request, the board scanned 1,000 times a second, and 0 of 3,000 raw HID reports were wrong or lost. The median round trip stayed at 2.0 ms, and 99% took up to 3.0 ms instead of 2.0. It also passed 20 of 20 resumes by the computer and 10 of 10 wake-ups by a simulated key. Only the keyboard was suspended for this; the computer stayed awake.

The rest of this section is about the whole prototype. With it, the whole board draws less than 2.5 mA in suspend and complies with the USB limit for suspended devices. With the feature off, it does not.

While its clocks are low, the USB controller of this chip does not report a USB reset by the computer. The firmware therefore checks the D+ data line every 6 ms during that time, and restores the clocks when a reset begins.

It passed these tests, on `develop` as well as on our development branch, with simulated key presses:

* 20 of 20 resumes by the computer, and 20 of 20 wake-ups by a key.
* 12 of 12 wake-ups for keys pressed in the first six scans of a suspend, the earliest after 35 ms.
* 100 suspends of 0 to 60 ms, with raw HID data sent right after each: 0 of 2,000 reports wrong or lost.
* 60 of 60 USB resets during a suspend: the computer found the keyboard again each time.

**A QMK bug found on the way.** On `develop`, with or without this feature, the first raw HID report after a suspend is usually lost, and an older one is handled again instead ([#26659](https://github.com/qmk/qmk_firmware/issues/26659)). On this board that happened after 14 of 14 suspends. Our prototype contains a fix, and with it the count was 0 of 14. We have proposed a simpler fix for `develop` in [#26660](https://github.com/qmk/qmk_firmware/pull/26660). It is not part of this pull request. On this board, 40 of 40 suspends lost no report with it.

**A ChibiOS bug found on the way.** In the current development version of ChibiOS, the USB driver of this chip can report a wake-up right after a suspend begins, so the keyboard does not stay suspended. The fix is open as [ChibiOS pull request #940](https://github.com/chibios-upstream/chibios/pull/940). ChibiOS 21.11.5, which QMK uses, does not have this bug: the figures above were measured without the fix. From reading the code, the next 21.11 release would have it.

### RP2040

Measured in the same way on an RP2040 board running `handwired/onekey/rp2040`, with the PPK2 on the USB supply wire at 4.5 V:

| Whole board | Off | On | Change |
|---|---:|---:|---:|
| Awake, no key pressed | 23.8 mA | 12.2 mA | −49% |
| USB suspend, with low clocks | 20.7 mA | 1.8 mA | −91% |

Awake, the main loop scans about 985 times a second instead of 17,250. Waiting alone saves only 12% (20.9 mA), because the clocks of the chip use far more than its core. So the chip enters its `SLEEP` state in each wait, which stops the clocks of all unused peripherals. The clock speeds do not change, and the chip waits for DMA transfers to end first. The main loop then waits 92% of the time. This needs the same ChibiOS change as the low clocks. In suspend, the whole board draws less than 2.5 mA and complies with the USB limit for suspended devices. With the current QMK code, it does not.

With the feature on, the board passed the same kind of tests:

* 12 of 12 resumes by the computer. The main loop ran again after 0.5 to 1.7 ms, against 1.9 to 16.5 ms with the feature off.
* 10 of 10 wake-ups by a key, and 12 of 12 for keys pressed in the first six scans of a suspend, the earliest after 35 ms.
* 150 suspends of 0 to 60 ms, with raw HID data sent right after each: 0 of 3,000 reports wrong or lost.

### AT32F405 at 8 kHz polling

To test the link to the polling rate, we ran the part for the awake keyboard on an AT32F405 board with a high-speed USB port. The build was `develop`, our prototype and the open AT32F402/F405 pull request [#25215](https://github.com/qmk/qmk_firmware/pull/25215). The computer polled every 125 µs in all rows; we only changed the scan interval. PPK2 on the USB supply wire at 4.5 V, whole board, no key pressed:

| Scan interval | Scans per second | Time asleep | Current | Change |
|---|---:|---:|---:|---:|
| Feature switched off at run time | 63,700 | 0% | 69.7 mA |  |
| 125 µs (default at 8 kHz) | 8,330 | 83% | 59.9 mA | −14% |
| 250 µs | 4,000 | 92% | 58.7 mA | −16% |
| 500 µs | 2,000 | 96% | 58.1 mA | −17% |
| 1 ms | 1,000 | 98% | 57.9 mA | −17% |
| 2 ms | 500 | 99% | 57.7 mA | −17% |

The first row is the same firmware, with sleeping forbidden by the callback. A build without the feature makes only about 23,650 passes a second, because it always scans the full matrix. We did not measure its current, so the saving against today's firmware may differ.

* **The interval matters little.** Scanning at 8 kHz keeps more than 80% of what a 1 ms interval saves. Going from 1 to 2 ms adds only 0.2 mA, and the chip then already sleeps 99% of the time, so a longer interval would save almost nothing more.
* **Most of the current is not the core's.** About 58 mA remain while the chip is asleep 98% of the time. That includes the high-speed USB hardware, the running clocks and the board's LEDs.
* **We saw no effect on USB data.** 0 of 18,000 raw HID reports were wrong or lost, and the median round trip was 0.4 ms at every setting (4.2 ms at most).
* **Suspend** works at high speed: 20 of 20 resumes by the computer and 20 of 20 wake-ups by a simulated key. The board then draws 39 mA with the feature on or off, because there is no low-clock code for this chip yet.
* **Not tested on this board:** real key presses and their latency, the idle delay while typing, a hub, and a computer that really sleeps.

### How far these results reach

* **Close to a best case.** The test boards have one key and no LEDs driven by QMK. A full matrix, RGB effects or a display keep the core awake for longer, and the LEDs' own current does not change. We have not measured a complete keyboard yet.
* **Few tests with a sleeping computer.** For the suspend tests and suspend currents above, and for all STM32F103 measurements, the firmware used a vendor USB class, so that a tool could suspend just that device. It did not work as a keyboard then, and the computer itself stayed awake. The awake figures of the STM32F411 and the AT32F405, and the raw HID test of the AT32F405, were taken as a normal keyboard. As a normal keyboard, only the RP2040 has been through real sleeps: five on one Mac, from 3 seconds to 10 minutes. A key press ended two of them and the Mac the other three, all without a USB reset. We could not measure the current then.
* **Partly not stock QMK.** The STM32F103 and RP2040 tests ran on our development branch, which has a newer ChibiOS and several USB suspend fixes that are not in `develop`. The STM32F411 tests ran on `develop` and its ChibiOS 21.11.5. The AT32F405 tests did too, plus #25215 with one change: it uses the debug pins A13 and A14 as inputs, which locks out a debugger. Both included the raw HID fix of our prototype, except for the tests of this pull request alone.
* **Builds.** With the feature on, this pull request builds without warnings on `develop` for 15 boards: the one-key versions of 14 boards with STM32 (F0, F1, F3, F4, G0, G4, H7 and L4), RP2040, AT32 and other Arm chips, and `crkbd/rev4_0`. We only compiled these, apart from the STM32F411.
* **The RP2040 part of the prototype is not ready for `develop`.** It does not compile there yet for keyboards with the vendor WS2812 driver or the full-duplex vendor driver for split keyboards, because our development branch has other versions of these drivers. This pull request does not contain that code.

## 4. Costs and open points

| Topic | What we know |
|---|---|
| **Key latency** | We expect a key press to be reported up to two scan intervals later, or three on the second half of a split keyboard: 2 or 3 ms at 1 kHz polling. This is calculated, not measured. With an idle delay, only the first key after a pause is affected. |
| **Fast encoders** | Encoders that are read in the main loop are read once per scan interval. Very fast ones may miss steps; an idle delay helps. |
| **High-speed USB** | `develop` has no setting that tells a build it runs at high speed. Our development branch has one, `USB_HIGH_SPEED_ENABLE`, and the defaults of 125 µs and a 1 second idle delay depend on it. Without it, a high-speed keyboard gets 1 ms and no idle delay, and has to set both itself. The interval is also rounded to the system tick, and ChibiOS cannot sleep for less than two ticks. At QMK's default tick of 100 kHz, 125 µs becomes 120 µs. Many keyboards use 10 kHz, where 200 µs is the shortest interval: our STM32F411 board then scanned 5,000 times a second. |
| **System tick of the STM32F103** | It wakes the core 100,000 times a second at QMK's default. With the feature on, the generic F103 board uses 1,000 Hz, so ChibiOS sleeps and timeouts have a resolution of 1 ms. F103 keyboards on another board definition have to set this themselves. The STM32F411 and the RP2040 have no periodic tick and need no change. |
| **When the clocks stay up** | With PS/2, the UART driver, the sleep LED, `NO_SUSPEND_POWER_DOWN` or a circular SPI buffer for WS2812 LEDs. On the RP2040 also when the second core is in use. On the STM32F103 also with WS2812 LEDs driven by PWM, without a crystal of at least 8 MHz, or with a system tick other than 1,000 Hz. On the STM32F411 also with WS2812 LEDs driven by PWM, with an RTC or a PLL setup that our code does not handle, or with USB on the high-speed controller. A keyboard's own PWM code is not detected: `steelseries/prime` would need the callback, or its LED could flicker in suspend. |
| **Low clocks on the STM32F411** | The internal oscillator is less exact than a crystal: on our board, timers ran about 1.5% slow during a suspend. At 2.3 mA there is little room below the limit, so a keyboard with more parts on it may still exceed 2.5 mA. We tested USB resets with the board connected directly to a Mac, not through a hub, where a reset can be as short as 10 ms. |
| **Low clocks on the RP2040** | They need a change in ChibiOS that has not been proposed there yet. Restoring the system clock takes 0.10 to 0.16 ms on average. The PLL of the USB controller stays on if the RTC is in use, and for about 0.1 s after a key has asked the computer to wake up: without it, the chip cannot see that the suspend has ended. |
| **Split keyboards** | The suspend message changes the split protocol while the feature is on, so both halves must be flashed. It has unit tests, but has never run on a real pair. |
| **Software backlight** | The `software` backlight driver needs a main loop that never sleeps. Builds that use both stop with an error. |
| **Not covered** | Battery and wireless operation, deep sleep modes, and LEDs that draw current while dark. The sleep between scans is generic ChibiOS code, but we make no claims for chips other than these three, apart from the AT32F405 results above. On the MIMXRT1062 and the GD32VF103 the build stops with an error, because their idle thread cannot sleep. On AVR the setting has no effect. The STM32F411 code also applies to the STM32F401, F405 and F407, where we have only compiled it. Boards with `NO_USB_STARTUP_CHECK`, which includes all Bluetooth ones, do not get the suspend part. |

## 5. Plan

The prototype adds about 2,800 lines. Some 1,100 of these are unit tests, and almost 500 are a test keymap that we would leave out unless you want it. We would split the rest so that each part can be reviewed and tested on its own. This pull request is number 1:

| PR | Contents | What we would show with it |
|---|---|---|
| 1 | **Sleep between scans.** Main loop wait, scan interval that follows `USB_POLLING_INTERVAL_MS`, settings, callback, slower tick on the generic F103 board, documentation, unit tests | Current and key latency on all three chips, on stock `develop`, with a full-size matrix |
| 2 | **Suspend wait.** A resume ends the wait at once, instead of after up to 17 ms | Resume and key wake-up as a normal keyboard, with a computer that really sleeps |
| 3 | **STM32F103 low clocks** in suspend | The suspend tests again with QMK's ChibiOS, whose wake-up code differs from the one we tested, and with a computer that ignores the wake-up |
| 4 | **STM32F411 low clocks** in suspend | The same as for PR 3, plus USB resets through a hub. The STM32F401, F405 and F407 stay out until each has been tested |
| 5 | **RP2040 clocks:** `SLEEP` state in each wait, low clocks in suspend | The suspend tests and current again on the merged ChibiOS code. This has to wait until the ChibiOS part is accepted and QMK uses a version that has it |
| 6 | **Split suspend message** (optional) | Tests and current on a real split pair. We would drop it if the saving is small |
| 7 | **Shorter scan while no key is down** (optional) | Current on a full-size matrix. We would drop it if the saving is not worth the extra code in `quantum/matrix.c` |

**What depends on what.** PR 1 stands alone. It should give most of the awake savings on the STM32F103 and the STM32F411, but only about 12% on the RP2040 until PR 5. Except where section 3 says so, our figures come from the whole prototype. PR 2 saves no current by itself; it is where PRs 3 to 5 lower the clocks, and PR 6 uses its suspend check. PR 7 needs only PR 1.

**Timing.** PR 1 is realistic for the February 2027 breaking changes cycle only if we agree on the direction early in January: `develop` closes to new PRs on 31 January, and the last day for merges is 14 February. Otherwise we would aim for the next cycle. PR 1 does not touch the USB code, so it has the right default at full speed only. The high-speed default needs a setting that tells the build about it (question 4). That would be a separate change after #25215. PR 2 changes the same files as our open bug fixes [#26609](https://github.com/qmk/qmk_firmware/pull/26609), [#26610](https://github.com/qmk/qmk_firmware/pull/26610), [#26612](https://github.com/qmk/qmk_firmware/pull/26612) and [#26660](https://github.com/qmk/qmk_firmware/pull/26660), so those should come first.

## 6. Questions for you

1. **Do you want this in core:** all of it, only the sleep between scans (PR 1), or none of it?
2. **Is the main loop the right place?** We call one function after `housekeeping_task()`, so keyboards that replace `main()` do not get the feature.
3. **Where should the clock changes live?** The STM32 code sets clock, tick and USB registers from `platforms/chibios`. That avoids waiting for a ChibiOS release. The alternative is to add it to ChibiOS first, as planned for the RP2040.
4. **How should a build know that it polls at 8 kHz?** At high speed, the polling interval in the USB descriptor is an exponent: a value of n means 2<sup>n−1</sup> × 125 µs. With #25215 as it is, `USB_POLLING_INTERVAL_MS = 1` therefore means 125 µs instead of 1 ms, and 10 means 64 ms. We suggest a setting like our `USB_HIGH_SPEED_ENABLE`, with a separate polling interval in microseconds.
5. **Are the tests listed for PR 1 enough** to merge it, or do you want to see anything else?

The other parts of the prototype are not public yet. We can publish that branch if you would like to look at them first.
