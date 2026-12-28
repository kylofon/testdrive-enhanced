#pragma once
/* AMIGA dashboards: the Amiga cockpit as a layer over the enhanced view (enh_amiga_dash.c). */
#include "../amiga/abridge.h"
#include "../mem.h"

/* At stage start: the cockpit of the car being driven. False if the Amiga disk lacks it (then the DOS one). */
bool amiga_dash_begin(void);
void amiga_dash_end(void);
bool amiga_dash_active(void);
/* The cockpit over rows 0..199, ARGB (alpha 0 = the road view shows), recomposed from the game's state. */
const u32 *amiga_dash_layer(void);

/* For the ending (enh_amiga_ending.c), while active: the palette of the dash and the parts drawn over the window
 * (hood, roof, post, mirror frame, in drawing order; NULL if the car has none). */
#define AMIGA_DASH_TOP   117                 /* the first row of the dash (the palette split) */
#define AMIGA_DASH_PARTS 4
const u16 *amiga_dash_palette(void);
const AmigaImage *amiga_dash_part(int i);
