/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

import { hashConfigName } from './config-color.js'

// The number of cells along each side of a figure.  The left and right halves
// mirror each other, and share the middle column.
const IDENTICON_SIZE = 5

const HALF_COLUMNS = Math.ceil(IDENTICON_SIZE / 2)

// Chosen by search so that the figures of the standard configs (those with a
// directory in tests/expectations) are neither sparse nor nearly full, and
// differ from each other in as many cells as possible.
const IDENTICON_SEED = 33685

// SVG path data for the config's figure, in units of one cell.  This depends
// only on the name, so a config has the same figure in every run.
export const identiconForConfig = (configName) => {
  const bits = hashConfigName(configName, IDENTICON_SEED)
  let path = ''
  for (let row = 0; row < IDENTICON_SIZE; ++row) {
    for (let column = 0; column < IDENTICON_SIZE; ++column) {
      const half = Math.min(column, IDENTICON_SIZE - 1 - column)
      if ((bits >>> (row * HALF_COLUMNS + half)) & 1) {
        path += `M${column} ${row}h1v1h-1z`
      }
    }
  }
  return path
}
