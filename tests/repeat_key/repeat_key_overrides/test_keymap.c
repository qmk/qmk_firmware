// Copyright 2026 Google LLC
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "quantum.h"

const key_override_t alt_slash_override   = ko_make_basic(MOD_BIT(KC_LALT), KC_SLSH, KC_BSLS);
const key_override_t shift_minus_override = ko_make_basic(MOD_MASK_SHIFT, KC_MINS, KC_EQL);

const key_override_t *key_overrides[] = {&alt_slash_override, &shift_minus_override, NULL};
