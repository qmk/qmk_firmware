/* Copyright 2026 Yatharth Sood
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
 
#pragma once

/* Solenoid on A9, driven by the QMK haptic (solenoid) driver */
#define SOLENOID_PIN A9
#define HAPTIC_OFF_IN_LOW_POWER 1

/* Active electromagnetic buzzer on A10 */
#define BUZZER_PIN A10
#define BUZZER_BEEP_DURATION_MS 8
