#include "mounted_tank.h"
/* Tables of the turret enemies. */
#include "common.h"

EnemyPalettePair mounted_tank_a_stage_palettes[8] __attribute__((aligned(8))) = {
    { 11, 20 }, { 11, 20 }, { 11, 20 }, { 11, 20 }, { 11, 20 },
};

MountedTankSetup mounted_tank_a_setup __attribute__((aligned(16))) = {
    { 0xA200, 0xF800, 0xFA00, 0x0000, 0x0000, 0x0830, 0x0600,
      0x06C0, 0x0540, 0x0540, 0x00C0, 0x0410, 0x0014, 0x0000 },
    0x8000, 1, 1, 7, 16, 2, 2,
    0x0000, 56, 80, { POINTER_SLOT(20) }, { POINTER_SLOT(22) },
    0, 0, 0, 0, 0, 0,
};

EnemyStagePalettes mounted_tank_b_stage_palettes __attribute__((aligned(8))) = {
    { { 11, 20 }, { 11, 20 }, { 11, 20 }, { 10, 21 }, { 11, 20 } },
    { 0 },
};

MountedTankSetup mounted_tank_b_setup __attribute__((aligned(8))) = {
    { 0xA200, 0xFA00, 0xFC00, 0x0000, 0x0000, 0x0620, 0x0480,
      0x0600, 0x0440, 0x0440, 0x0038, 0x0410, 0x0015, 0x0000 },
    0x8000, 1, 1, 7, 16, 2, 2,
    0x0000, 160, 96, { POINTER_SLOT(20) }, { POINTER_SLOT(22) },
    0, 0, 0, 0, 0, 0,
};

MountedTankSmokeChoices mounted_tank_smoke_choices __attribute__((aligned(8))) = {
    { { 0, 1 }, { 2, 3 }, { 4, 5 } }, { 0 },
};

GroundSpriteFrame mounted_tank_smoke_frames[3][4] = {
    { { 0x0000, 0x130B }, { 0x0000, 0x130A }, { 0x0000, 0x1309 }, { 0x0000, 0x1308 } },
    { { 0x0000, 0x130F }, { 0x0000, 0x130E }, { 0x0000, 0x130D }, { 0x0000, 0x130C } },
    { { 0x0000, 0x130F }, { 0x0000, 0x130E }, { 0x0000, 0x130D }, { 0x0000, 0x130C } },
};

MountedTankSmokeSprite mounted_tank_smoke_sprite = {
    0xFA00, 0xFC00, 0x0620, 0x001E,
};
