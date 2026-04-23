#!/bin/sh

# Copyright (C) 2026 Alexander Mishurov
# SPDX-License-Identifier: BSD-3-Clause

set -e

magick convert \
  -density 384 \
  -background none \
  qtimeseriescharts.svg \
  -define icon:auto-resize=256,128,64,48,32,16 \
  qtimeseriescharts.ico
