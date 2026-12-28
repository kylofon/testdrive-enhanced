#pragma once
/* AMIGA: the dealership ending with the Amiga's pictures (enh_amiga_ending.c). */
#include "../mem.h"

/* After the last stage: the dealership seen from the Amiga cockpit of the car being driven, then the note. Ends
 * the enhanced view (enh_stage_end) and leaves the EGA screen black. False, with nothing changed on the screen,
 * if the Amiga features or files it needs aren't there: then the DOS ending is to be shown. */
bool amiga_ending(void);
