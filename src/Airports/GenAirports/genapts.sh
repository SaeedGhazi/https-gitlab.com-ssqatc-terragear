#!/bin/bash -x

# SPDX-FileCopyrightText: 2006 Martin Spott
# SPDX-License-Identifier: GPL-2.0-or-later

date

WORKBASE=${HOME}/workdirs
NUDGE="--nudge=20"

# Base Package
#SPAT="--min-lon=-124 --max-lon=-120 --min-lat=36 --max-lat=39"
# World
SPAT=""

APTDAT=${HOME}/live/airfield/v10+/apt.dat

DEM="--dem-path=SRTM2-VFP-3-NE --dem-path=SRTM2-VFP-3-NW \
     --dem-path=SRTM2-VFP-3-SE --dem-path=SRTM2-VFP-3-SW"

GENAPTS=${HOME}/terragear/bin/genapts

#${GENAPTS} --threads --input=${APTDAT} --work=${WORKBASE} ${DEM} ${NUDGE} ${SPAT}
${GENAPTS} --input=${APTDAT} --work=${WORKBASE} ${DEM} ${NUDGE} ${SPAT}

# EOF
