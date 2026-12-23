/* Widescreen for this title: picks the display aspect, pins the race HUD to the
 * edges of the wide frame and keeps the pause screen wide. The world needs no
 * culling change: the game already submits geometry past both sides of 4:3. */
#include "mod_plugins.h"

#include <string.h>

#define PLUGIN "scus-94350.widescreen"

/* The race HUD is a fixed array of textured quads (POLY_FT4) in the boot
 * executable's data, one copy per display buffer. Elements that are not listed
 * (position number, start lights, messages) stay centred. */
#define QUAD_SIZE 0x28u
static const struct { uint32_t first, end; int edge; } hud[] = {
    { 0x8007A0A4u, 0x8007A0F4u, -1 },  /* speed label */
    { 0x8007A0F4u, 0x8007A144u,  1 },  /* laps label */
    { 0x8007A144u, 0x8007A194u, -1 },  /* points label */
    { 0x8007A194u, 0x8007A1E4u,  1 },  /* cars left label */
    { 0x8007A284u, 0x8007A3C4u, -1 },  /* speed and unit */
    { 0x8007A3C4u, 0x8007A464u,  1 },  /* cars left */
    { 0x8007A464u, 0x8007A554u, -1 },  /* points */
    { 0x8007A554u, 0x8007A6E4u,  1 },  /* laps */
    { 0x8007A6E4u, 0x8007A824u,  1 },  /* damage diagram */
    { 0x8007A824u, 0x8007AA04u, -1 },  /* lap time */
    { 0x8007AA04u, 0x8007ABE4u,  1 },  /* fastest lap */
    { 0x8007AE14u, 0x8007AE64u, -1 },  /* lap time label */
    { 0x8007AE64u, 0x8007AEB4u,  1 },  /* fastest lap label */
};

/* The pause screen is one function that loops over the frozen race image. With
 * no 3D drawn, the scene detector would drop to 4:3 and cut the HUD, so the
 * top of that loop reports that the race is still on screen. */
#define PAUSE_LOOP      0x80043968u
#define PAUSE_LOOP_WORD 0x3C058008u
#define PAUSE_VBLANKS   4u
static uint32_t vblanks, pause_vblank;
static int paused;

static void pause_loop(struct CPUState* cpu, uint32_t address) {
    (void)cpu;
    (void)address;
    paused = 1;
    pause_vblank = vblanks;
}

static int retained_scene(void) {
    return paused && vblanks - pause_vblank <= PAUSE_VBLANKS
        ? PSX_MOD_SCENE_HOLD : PSX_MOD_SCENE_RELEASE;
}

static void session_reset(void) {
    paused = 0;
    psx_mod_set_retained_scene_predicate(NULL);
}

static void activate(void) {
    char aspect[8];
    int ultra = psx_mod_current_option_value("aspect", aspect, sizeof aspect) &&
                strcmp(aspect, "21:9") == 0;
    (void)psx_mod_set_fixed_display_aspect(ultra ? 21u : 16u, 9u);
    psx_mod_set_retained_scene_predicate(retained_scene);
}

static void vblank(void) {
    ++vblanks;
    for (unsigned i = 0; i < sizeof hud / sizeof hud[0]; ++i)
        for (uint32_t quad = hud[i].first; quad < hud[i].end; quad += QUAD_SIZE)
            /* Another module may own this memory outside a race. */
            if (psx_mod_read_byte(quad + 3) == 9 &&
                (psx_mod_read_byte(quad + 7) & 0xFCu) == 0x2Cu)
                psx_mod_tag_hud_primitive(quad, hud[i].edge);
}

PSX_MOD_CONSTRUCTOR(register_widescreen) {
    (void)psx_mod_register_session_reset_plugin(PLUGIN, session_reset);
    (void)psx_mod_register_activation_plugin(PLUGIN, activate);
    (void)psx_mod_register_vblank_plugin(PLUGIN, vblank);
    (void)psx_mod_register_instruction_plugin(PLUGIN, PAUSE_LOOP, PAUSE_LOOP_WORD, pause_loop);
}
