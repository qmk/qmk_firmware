/* Copyright 2020-2027 Sebastiaan Swinkels (C44Supra) & Jack Humbert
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

#include QMK_KEYBOARD_H

const uint8_t music_map[MATRIX_ROWS][MATRIX_COLS] = {
    {24, 25, 26, 27, 28, 29},
    {48, 49, 50, 51, 52, 53},
    {36, 37, 38, 39, 40, 41},
    {12, 13, 14, 15, 16, 17},
    { 0,  1,  2,  9, 10, 11},
    
    {54, 55, 56, 57, 58, 59},
    {42, 43, 44, 45, 46, 47},
    {30, 31, 32, 33, 34, 35},
    {18, 19, 20, 21, 22, 23},
    { 6,  7,  8,  3,  4,  5}
        
};
