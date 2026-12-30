/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

// Each entry is a hue, a saturation, and the lightness to use in the light and
// in the dark color scheme.
//
// These were chosen by numerical search to maximize the smallest difference
// (OKLab distance) between any two entries, in both color schemes.  Normal
// color vision has priority; simulated deuteranopia and protanopia count at
// half weight, which is why the entries vary in lightness as well as in hue.
// Every entry has a contrast of at least 3:1 with the slots' backgrounds.
// Near-black and near-white colors were excluded: they look alike at the size
// of a slot, whatever their computed difference.
// Changing a single entry is likely to bring it close to another one.
const PALETTE = [
  [20, 75, 23, 42],
  [20, 75, 50, 72],
  [30, 90, 32, 48],
  [130, 90, 32, 45],
  [160, 90, 20, 51],
  [170, 60, 35, 42],
  [200, 90, 29, 48],
  [210, 60, 50, 42],
  [220, 90, 44, 78],
  [240, 90, 38, 72],
  [270, 75, 32, 54],
  [290, 90, 59, 87],
  [310, 75, 41, 60],
  [320, 75, 26, 42],
  [330, 75, 59, 72],
  [340, 90, 35, 57]
]

// Chosen by search so that the standard configs (those with a directory in
// tests/expectations) all get different palette entries.  Any other config may
// share its color with one of them.  Changing the seed, or the order or number
// of the palette's entries, changes the configs' colors.
const COLOR_SEED = 16173

// 32-bit FNV-1a, with a seed and a final mixing step.
export const hashConfigName = (configName, seed) => {
  let hash = 0x811c9dc5 ^ seed
  for (let i = 0; i < configName.length; ++i) {
    hash = Math.imul(hash ^ configName.charCodeAt(i), 0x01000193)
  }
  return (hash ^ (hash >>> 15)) >>> 0
}

// The config's color in the light and in the dark color scheme.  This depends
// only on the name, so a config has the same color in every run.
export const colorsForConfig = (configName) => {
  const [hue, saturation, light, dark] =
    PALETTE[hashConfigName(configName, COLOR_SEED) % PALETTE.length]
  return {
    light: `hsl(${hue} ${saturation}% ${light}%)`,
    dark: `hsl(${hue} ${saturation}% ${dark}%)`
  }
}
