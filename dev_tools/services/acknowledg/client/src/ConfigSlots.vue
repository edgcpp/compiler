<!--
Part of the EDG Compiler Project, under the Apache License v2.0 with LLVM
Exceptions.
See https://edgcpp.org/LICENSE.txt for license information.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
-->

<script setup>
  // One slot per config of the run, always in the run's order, so a config
  // has the same position everywhere.  Slots of configs in the diff group show
  // a tile with the config's color and identicon; the others show a dot.
  //
  // The variants are:
  // - "columns": evenly spaced slots, wrapping onto more rows if necessary,
  //   that name their config in a tooltip.  Instances of the same width line
  //   up, so each config keeps its column down the list of tests.
  // - "list": one line per config, showing its name.
  // - "icon": a small grid for use inside a button, with plain squares as its
  //   slots are too small for identicons.  It is hidden from assistive
  //   technology, so the button must have its own label.
  import { computed, inject } from 'vue'

  import { colorsForConfig } from './config-color.js'

  const props = defineProps({
    // All configs of the run.
    configs: { type: Array, required: true },
    // The configs in the diff group.
    groupConfigs: { type: Array, required: true },
    variant: { type: String, default: 'columns' }
  })

  // Three rows fit the height of the heading's text.  Runs with many configs
  // use more, to keep the icon about twice as wide as it is high.
  const MIN_ICON_ROWS = 3
  // Longer lists continue in another column.
  const MAX_LIST_ROWS = 16

  const MAX_SLOTS_PER_ROW = 12

  const gridStyle = computed(() => {
    const count = props.configs.length
    if (props.variant === 'columns') {
      const columns = Math.min(count, MAX_SLOTS_PER_ROW)
      return { gridTemplateColumns: `repeat(${columns}, minmax(0, 1fr))` }
    }
    if (props.variant === 'icon') {
      const rows = Math.max(MIN_ICON_ROWS, Math.ceil(Math.sqrt(count / 2)))
      const columns = Math.ceil(count / rows)
      return { gridTemplateColumns: `repeat(${columns}, minmax(6px, 1fr))` }
    }
    if (props.variant === 'list') {
      const rows = Math.min(count, MAX_LIST_ROWS)
      return { gridTemplateRows: `repeat(${rows}, auto)` }
    }
    return undefined
  })

  // The image that has the tiles of all configs, see config-sheet.js.
  const configSheetUrl = inject('configSheetUrl')
  const rootStyle = computed(() => ({
    ...gridStyle.value,
    '--config-sheet': `url("${configSheetUrl.value}")`
  }))

  const slotStyle = (name, index) => {
    if (props.variant !== 'icon') {
      return { '--config-index': index }
    }
    const colors = colorsForConfig(name)
    return {
      '--config-color-light': colors.light,
      '--config-color-dark': colors.dark
    }
  }

  const slots = computed(() => {
    const groupConfigs = new Set(props.groupConfigs)
    return props.configs.map((name, index) => {
      const inGroup = groupConfigs.has(name)
      return {
        name,
        inGroup,
        title: inGroup ? name : `${name} (not in this group)`,
        style: inGroup ? slotStyle(name, index) : undefined
      }
    })
  })
</script>

<template>
  <span role="list"
        class="config-slots"
        :class="props.variant"
        :style="rootStyle"
        :aria-hidden="props.variant === 'icon' ? 'true' : undefined"
        aria-label="Configs">
    <span v-for="slot in slots"
          :key="slot.name"
          role="listitem"
          class="config-slot"
          :class="{ 'in-group': slot.inGroup }"
          :style="slot.style"
          :title="props.variant === 'icon' ? undefined : slot.title"
          :aria-label="slot.title">
      <span class="config-swatch"></span>
      <span v-if="props.variant === 'list'">{{ slot.name }}</span>
    </span>
  </span>
</template>

<style scoped>
  .config-slots {
    display: grid;
  }
  .config-slot {
    display: flex;
    align-items: center;
    justify-content: center;
    min-width: 0;
  }
  .config-swatch {
    flex: none;
    box-sizing: border-box;
    width: 5px;
    height: 5px;
    margin: 7px;
    border-radius: 3px;
  }
  /* A tile of the image described in config-sheet.js. */
  .in-group .config-swatch {
    width: 19px;
    height: 19px;
    margin: 0;
    border-radius: 2px;
    background-image: var(--config-sheet);
    background-position-x: calc(var(--config-index) * -20px);
  }
  .columns {
    row-gap: 5px;
  }
  .list {
    grid-auto-flow: column;
    gap: 3px 16px;
    font-family: monospace;
    font-size: 12px;
    white-space: nowrap;
  }
  .list .config-slot {
    justify-content: flex-start;
    gap: 8px;
  }
  .list .in-group {
    font-weight: bold;
  }
  .icon {
    gap: 2px;
    min-width: 14px;
  }
  .icon .config-swatch,
  .icon .in-group .config-swatch {
    width: 100%;
    height: 6px;
    margin: 0;
    border: 1px solid;
    border-radius: 1px;
    background-image: none;
  }
  @media (prefers-color-scheme: light) {
    .config-slot {
      color: #666666;
    }
    .in-group {
      color: black;
    }
    .config-swatch {
      background-color: #909090;
    }
    .icon .config-swatch {
      background-color: transparent;
      border-color: #a0a0a0;
    }
    .in-group .config-swatch {
      background-color: transparent;
    }
    .icon .in-group .config-swatch {
      background-color: var(--config-color-light);
      border-color: transparent;
    }
  }
  @media (prefers-color-scheme: dark) {
    .config-slot {
      color: #9a9a9a;
    }
    .in-group {
      color: white;
    }
    .config-swatch {
      background-color: #808080;
    }
    .icon .config-swatch {
      background-color: transparent;
      border-color: #707070;
    }
    .in-group .config-swatch {
      background-color: transparent;
      background-position-y: -20px;
    }
    .icon .in-group .config-swatch {
      background-color: var(--config-color-dark);
      border-color: transparent;
    }
  }
</style>
