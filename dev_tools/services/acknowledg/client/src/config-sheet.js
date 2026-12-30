/*
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
*/

import { colorsForConfig } from './config-color.js'
import { identiconForConfig } from './config-identicon.js'

// The tiles of a run's configs, drawn once into a single image that every slot
// shows a part of.  A review can show thousands of tiles, so this is a lot
// cheaper than having elements for each tile's figure.
//
// Tiles are in the run's order from left to right, for the light color scheme
// in the first row and for the dark one in the second.  ConfigSlots.vue relies
// on this layout and on these sizes:  A tile is 19 pixels wide and high, with
// a margin of 2 pixels around the 5x5 cells of 3 pixels each, and tiles are 20
// pixels apart so that they can't bleed into each other.
const TILE_SIZE = 19
const TILE_PITCH = 20

const tile = (x, y, color, figureColor, figure) =>
  `<g transform="translate(${x} ${y})">` +
  `<rect width="${TILE_SIZE}" height="${TILE_SIZE}" fill="${color}"/>` +
  `<path transform="translate(2 2) scale(3)" fill="${figureColor}" ` +
  `d="${figure}"/></g>`

// Return an object URL for the image, which the caller must revoke.
//
// This is an SVG image rather than a canvas, as browsers' fingerprinting
// protections can garble what is read back from a canvas.
export const createConfigSheet = (configs) => {
  const tiles = configs.map((configName, index) => {
    const x = index * TILE_PITCH
    const colors = colorsForConfig(configName)
    const figure = identiconForConfig(configName)
    return tile(x, 0, colors.light, 'rgba(255,255,255,.85)', figure) +
      tile(x, TILE_PITCH, colors.dark, 'rgba(0,0,0,.75)', figure)
  })
  const svg =
    `<svg xmlns="http://www.w3.org/2000/svg" ` +
    `width="${configs.length * TILE_PITCH}" height="${2 * TILE_PITCH}" ` +
    `shape-rendering="crispEdges">${tiles.join('')}</svg>`
  return URL.createObjectURL(new Blob([svg], { type: 'image/svg+xml' }))
}
