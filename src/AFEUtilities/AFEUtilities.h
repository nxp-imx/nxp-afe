/*----------------------------------------------------------------------------
    Copyright 2020-2022, 2024 NXP
    SPDX-License-Identifier: BSD-3-Clause
----------------------------------------------------------------------------*/
#include <alsa/asoundlib.h>
#include <signal.h>
#ifndef _AFE_UTILITIES_
#define _AFE_UTILITIES_

extern bool tuned;
extern bool rate_shift_enable;

typedef enum {
	MACHINE_UNKNOWN = 0,
	MACHINE_IMX8M,
	MACHINE_IMX93EVK11,
	MACHINE_IMX93QSB,
	MACHINE_IMX95EVK19,
	MACHINE_IMX95EVK15,
	MACHINE_IMX91EVK11,
	MACHINE_IMX91QSB,
} MachineInfo;

int rateShiftControl(int val);
MachineInfo getMachineInfo();

#endif
