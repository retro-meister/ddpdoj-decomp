#ifndef DDPDOJ_PAD_VIBRATION_H
#define DDPDOJ_PAD_VIBRATION_H

#include "types.h"

void vibration_stop_all(void);
void vibration_stop_pad1(void);
void vibration_stop_pad2(void);
void vibration_start_pad1(s16 power, s16 frames);
void vibration_start_pad2(s16 power, s16 frames);
void vibration_start_active_pad(s16 power, s16 frames);
void vibration_suspend(void);
void vibration_resume(void);
void vibration_update(void);

#endif
