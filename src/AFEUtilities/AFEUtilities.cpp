// Copyright 2020-2022, 2024 NXP
// SPDX-License-Identifier: BSD-3-Clause
#include "AFEUtilities.h"
#include <stdlib.h>

bool tuned = false;
bool rate_shift_enable = false;

int rateShiftControl(int val)
{
	snd_ctl_t *ctl;
	snd_ctl_elem_id_t *id;
	snd_ctl_elem_value_t *value;
    int err;

	/* hw:CARD=Loopback */
    if ((err = snd_ctl_open(&ctl, "hw:CARD=Loopback", SND_CTL_NONBLOCK)) < 0)
    {
        printf("[rateShiftControl]: Unable to open control device; %s\n", snd_strerror(err));
        exit(EXIT_FAILURE);
    }
	snd_ctl_elem_id_alloca(&id);
	snd_ctl_elem_value_alloca(&value);

	snd_ctl_elem_id_set_interface(id, SND_CTL_ELEM_IFACE_PCM);
	snd_ctl_elem_id_set_name(id, "PCM Rate Shift 100000");
	snd_ctl_elem_id_set_device(id, 0);
	snd_ctl_elem_id_set_subdevice(id, 1);

	snd_ctl_elem_value_set_id(value, id);

	snd_ctl_elem_value_set_integer(value, 0, val);
	if ((err = snd_ctl_elem_write(ctl, value)) < 0)
	{
		printf("[rateShiftControl]: Unable to write value to element; %s\n", snd_strerror(err));
		exit(EXIT_FAILURE);
	}

	snd_ctl_close(ctl);
	return 0;
}

MachineInfo getMachineInfo() {
	MachineInfo machine = MACHINE_UNKNOWN;
	char buf[64] = {0};
	FILE* fileptr;

	fileptr = fopen("/sys/devices/soc0/machine", "rb");
	if (fileptr == NULL)
		return MACHINE_UNKNOWN;
	else if (fread(buf, sizeof(char), sizeof(buf), fileptr)) {
		if (strstr(buf, "i.MX8M"))
			machine = MACHINE_IMX8M;
		else if (strstr(buf, "i.MX93 11"))
			machine = MACHINE_IMX93EVK11;
		else if (strstr(buf, "i.MX93 9"))
			machine = MACHINE_IMX93QSB;
		else if (strstr(buf, "i.MX95 19"))
			machine = MACHINE_IMX95EVK19;
		else if (strstr(buf, "i.MX95 15"))
			machine = MACHINE_IMX95EVK15;
		else if (strstr(buf, "i.MX91 11"))
			machine = MACHINE_IMX91EVK11;
		else if (strstr(buf, "i.MX91 9"))
			machine = MACHINE_IMX91QSB;
	}
	fclose(fileptr);
	return machine;
}