/* AMIGA: the dealership ending (td 0x1CF76, src/amiga/game/screens.c) in place of the DOS one (0x38EB), drawn from
 * the Amiga disk's pictures and the state of the DOS game:
 *   - rows 0..116: pics/EndGame and over it the car's hood, roof, post and mirror, all in the picture's palette;
 *   - rows 117..199: the car's Amiga dashboard (enh_amiga_dash.c), in its own palette;
 *   - after 5 s or a key: the `note` of pics/EndGame.Shp, copied with its colour 0 ("Nice job. Keep the car..."). */
#include "enh_amiga_ending.h"

#include <string.h>

#include "../amiga/abridge.h"
#include "../amiga_opts.h"
#include "../game/game.h"
#include "../host.h"
#include "../platform/gfx.h"
#include "../platform/input.h"
#include "enh_amiga_dash.h"
#include "enhanced.h"

#define NOTE_DELAY_NS 5000000000ull          /* 300 vertical blanks */

static u32 image[320 * 200];
static bool changed;

static bool compose(u32 *xrgb)
{
    if (changed) memcpy(xrgb, image, sizeof image);
    bool c = changed;
    changed = false;
    return c;
}

/* A shape at its own place (x rounded down to a word, as blit_shape_word), in the palette of each row's half. */
static void put(const AmigaImage *s, const u16 *top, const u16 *dash, int y_end, bool opaque)
{
    if (!s) return;
    for (int j = 0; j < s->h; j++) {
        int y = s->y + j;
        if (y < 0 || y >= y_end) continue;
        const u16 *pal = y < AMIGA_DASH_TOP ? top : dash;
        for (int i = 0; i < s->w; i++) {
            int x = (s->x & ~15) + i;
            u8 v = s->idx[j * s->w + i];
            if (x < 0 || x >= 320 || (!v && !opaque)) continue;
            image[y * 320 + x] = amiga_rgb(pal[v & 31]);
        }
    }
}

/* What wait_fire_button (0x1F70) takes: fire or a character key. */
static bool pressed(void)
{
    u16 ax = input_poll_drive();
    return (u8)ax == 0xFF || (u8)(ax >> 8) == 0xFF || (ax & 0x10);
}

static void wait_release(void)
{
    do host_pump(); while (input_poll_drive() & 0x10);
}

bool amiga_ending(void)
{
    if (DSW(DS_demo_mode) != 0 || !(amiga.dashboards || amiga.menu) || !amiga_ready()) return false;
    const AmigaPicture *scene = amiga_picture("pics/EndGame");
    const AmigaImage *note = amiga_image("pics/EndGame.Shp", "note", NULL);
    if (!scene || scene->w < 320 || scene->h < AMIGA_DASH_TOP || !note) return false;
    if (!amiga_dash_active() && !amiga_dash_begin()) return false;

    const u32 *dash = amiga_dash_layer();
    const u16 *dash_pal = amiga_dash_palette();
    for (int y = 0; y < AMIGA_DASH_TOP; y++)
        for (int x = 0; x < 320; x++) image[y * 320 + x] = amiga_rgb(scene->palette[scene->index[y * scene->w + x] & 31]);
    for (int i = AMIGA_DASH_TOP * 320; i < 200 * 320; i++) image[i] = dash[i] & 0xFFFFFF;
    for (int i = 0; i < AMIGA_DASH_PARTS; i++) put(amiga_dash_part(i), scene->palette, dash_pal, AMIGA_DASH_TOP, false);

    /* From here on nothing of the DOS game's picture is presented until the EGA screen has been cleared. */
    host_save_frame_source();
    host_set_frame_source(compose, 320, 200);
    host_set_frame_sharp(true);
    changed = true;
    host_present_now();

    wait_release();                                       /* the fire key may still be down from the drive */
    uint64_t until = host_time_ns() + NOTE_DELAY_NS;
    while (host_time_ns() < until && !pressed()) host_pump();

    put(note, scene->palette, dash_pal, 200, true);
    changed = true;
    host_present_now();
    wait_release();
    while (!pressed()) host_pump();

    enh_stage_end();                                      /* also frees the dashboard */
    gfx_select_target(gfx_screen_desc());
    gfx_clear_screen(0);
    host_restore_frame_source();
    host_present_now();
    return true;
}
