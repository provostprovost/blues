#include "ui_screens.h"
#include "hal_adapter.h"
#include "blues_harmony.h"
#include "../gen/pixelart_assets.h"

static const char *NOTE_NAMES[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
static const char *GROOVE_NAMES[NUM_DRUM_PATTERNS] = {
    "12/8 SLOW", "TX SHUFFLE", "CHI SWING", "ROCK BLUES", "2ND LINE", "MEMPHIS SOUL", "RHUMBA BLUES", "BOOGIE WOOGIE",
    "PURDIE SHUF", "TRAIN BEAT", "BO DIDDLEY", "JAZZ SHUFFLE", "GOSPEL SWING", "DELTA STOMP",
    "POCKET FUNK", "NOLA FUNK", "BLUES FUNK", "SLOW NEOFUNK", "COUNTRY TWANG", "SWAMP ROCK",
    /* 2.4 grooves */
    "LATIN ROCK", "BOSSA BLUES", "BOOM-BAP", "REGGAE DROP", "HALFTIME HVY", "AFROBEAT",
    /* the classic (pre-2.3) beats */
    "CL 12/8", "CL SHUFFLE", "CL STRAIGHT 8", "CL STRAIGHT 16", "CL FUNK 16", "CL FUNK SHUF", "CL TRAIN",
    "CL RHUMBA", "CL STOMP", "CL JAZZ RIDE"
};
static const char *ALGO_NAMES[NUM_KEYS_INSTRUMENTS] = {
    "RHODES FM", "BRIGHT EP", "WURLI 200A", "B3 CLEAN", "B3 DIRTY", "CLAVINET",
    "ARCHTOP GTR", "BLUES HORNS", "HONKY-TONK", "TREMOLO EP", "RESONATOR", "LESLIE ORGAN",
    "ACCORDION", "VIBRAPHONE", "FARFISA", "MELLOTRON", "CP-70 GRAND", "HARMONIUM",
    "REAL GRAND", "STUDIO GRAND", "VINTAGE GRAND", "JAZZ GRAND", "TONEWHEEL B3", "GOSPEL B3", "BALLAD B3"
};
static const char *DRUM_NAMES[NUM_DRUM_KITS] = {
    "STUDIO", "BRUSH", "RETRO 808", "STAX TIGHT", "CHI ROOM", "DRY VINT", "JAZZ CLUB", "BLUES ROCK",
    "CR-78 ANLG", "NOLA PERC", "LINN GATE", "LOFI BOX", "REAL KIT"
};
static const char *LEAD_NAMES[NUM_LEAD_INSTRUMENTS] = {
    "BLUES GTR", "HARP", "ALTO SAX", "TENOR SAX", "BARI SAX", "MUTED TRPT", "HORN SECT", "JAZZ FLUTE",
    "WHISTLE", "MOOG LEAD", "WARM JAZZ", "FUZZ OCTAVE", "PERC ORGAN", "ROCK B3", "TALK-BOX",
    "SLIDE GTR", "WAH GUITAR", "TELE TWANG", "FIDDLE", "BANJO", "WAVEFOLDER", "HARD SYNC",
    "SID CHIP", "STEELPAN", "THEREMIN", "REAL TENOR", "REAL GUITAR", "REAL GTR OD"
};
static const char *LEAD_FX_NAMES[NUM_LEAD_FX] = {
    "OFF", "OVERDRIVE", "FUZZ", "COMPRESSOR", "CHORUS", "FLANGER", "PHASER", "UNI-VIBE", "TREMOLO", "VIBRATO",
    "ROTARY", "AUTO-WAH", "SLAPBACK", "DELAY", "SPRING REVERB", "LO-FI"
};
static const char *LEAD_PLAY_BADGES[NUM_LEAD_PLAY_STYLES] = { "", " [GLD]", " [BND]", " [OCT]" };
static const char *LEAD_PLAY_NAMES[NUM_LEAD_PLAY_STYLES] = { "POLY", "LEGATO GLIDE", "BLUES BEND", "OCTAVE STACK" };
static const char *BASS_NAMES[NUM_BASS_INSTRUMENTS] = {
    "P-BASS", "UPRIGHT", "MUTED BOOGIE", "MOOG FUNK", "60S JAZZ", "FLATWOUND", "AMPEG TUBE", "SUB OCTAVE",
    "LATELY FM", "SLAP POP", "HOFNER", "ACID 303", "TUBA", "PICK ROCK", "REAL ELECTRIC", "REAL UPRIGHT"
};
static const char *BASS_STYLE_NAMES[NUM_BASS_STYLES] = {
    "WALKING 4/4", "SHUFFLE", "BOOGIE BOX", "ROOT-5TH", "FUNK SYNC",
    "RUMBA", "GOSPEL WALK", "12/8 ROLL", "MOTOWN 8TH", "2ND LINE",
    "FUNK 16TH", "COUNTRY 2",
    /* the 2.3 riff lines; the twelve above are the classic ones */
    "TX SHUFFLE", "CHICAGO WALK", "LUMP", "SLOW BLUES", "MEMPHIS", "RHUMBA", "BOOGIE", "ROCK 8THS", "FUNK",
    "NOLA", "COUNTRY", "SWAMP", "JAZZ WALK",
    /* 2.4 riff lines */
    "LATIN TUMBAO", "REGGAE DROP", "BOSSA 2-FEEL", "SLAP OCTAVE", "MODAL PEDAL"
};
static const char *KEYS_STYLE_NAMES[NUM_KEYS_STYLES] = {
    "CHARLESTON", "BACKBEAT 2&4", "CALL & RESP", "SPARSE PAD", "CHOP 4/4",
    "STRIDE", "BOOGIE 8TH", "GOSPEL SWELL", "MONTUNO", "12/8 ARP",
    "FUNK CLAV", "COUNTRY CHP",
    /* 2.4 keys styles */
    "LATIN MNTNO", "B3 SWELL", "NEOSOUL ARP", "JAZZ SHELL", "REGGAE SKNK", "BARRELHOUSE"
};
static const char *FORM_NAMES[NUM_FORM_MODES] = {
    "12-BAR MAJ", "QUICK CHG", "1-4-5 OPEN", "8-BAR BLUES", "MINOR BLUES", "I-bVII-IV",
    "MIN JAZZ", "MIN QK-IV", "DORIAN VAMP", "ANDALUSIAN", "JAZZ BLUES", "STORMY MON", "16B FUNK"
};
static const char *VOICING_NAMES[NUM_VOICING_MODES] = {
    "AUTO", "CLASSIC", "JAZZ 9", "ROOTLESS", "HENDRIX"
};
static const char *TURNAROUND_NAMES[NUM_TURNAROUND_MODES] = {
    "AUTO", "CLASSIC", "WALKDOWN", "DIM CLIMB", "JAZZ II-V"
};
static const char *SCALE_SHORT_NAMES[NUM_LEAD_SCALE_MODES] = {
    "BLU", "CMB", "DOR", "MIX", "HRM", "BYZ", "HNG", "PHR", "SMT"
};
static const char *INTRO_SHORT_NAMES[NUM_INTRO_MODES] = {
    "OFF", "AUTO", "1B V7", "2B TURN", "2B FUNK", "4B BAND", "1B CLICK", "1B DRN"
};
static const char *OUTRO_SHORT_NAMES[NUM_OUTRO_TYPES] = {
    "SLIDE", "V-bV-IV", "IV-I TRN", "1B QUICK", "STINGER"
};

static uint8_t g_last_bar = 0xFF;
static uint8_t g_last_beat = 0xFF;
static uint8_t g_last_screen = 0xFF;
static uint8_t g_last_preset = 0xFF;
static uint8_t g_last_key = 0xFF;
static uint8_t g_last_algo = 0xFF;
static uint8_t g_last_bass_inst = 0xFF;
static uint8_t g_last_drum = 0xFF;
static uint8_t g_last_lead = 0xFF;
static uint8_t g_last_lead_play = 0xFF;
static uint8_t g_last_easy_lead = 0xFF;
static uint8_t g_last_playing = 0xFF;
static uint8_t g_last_groove = 0xFF;
static uint8_t g_last_variation = 0xFF;
static uint8_t g_last_bpm = 0xFF;
static uint8_t g_last_form = 0xFF;
static uint8_t g_last_toast_active = 0;
static uint32_t g_last_toast_until = 0;
static uint8_t g_last_stop_time = 0xFF;
static uint8_t g_last_vamp = 0xFF;
static uint8_t g_last_vamp_bar = 0xFF;
static uint8_t g_last_queued_cue = 0xFF;
static uint8_t g_last_ending = 0xFF;
static uint8_t g_last_queued_key = 0xFF;
static uint8_t g_last_intro_mode = 0xFF;
static uint8_t g_last_outro_type = 0xFF;
static uint8_t g_last_intro_bars = 0xFF;
static uint8_t g_last_stage_strum = 0xFF;
static uint8_t g_last_stage_flash = 0xFF;
static uint8_t g_last_stage_chord = 0xFF;
static uint8_t g_last_stage_chord_flash = 0xFF;
static uint32_t g_chord_flash_until = 0;
static uint8_t g_last_stage_lead  = 0xFF;
static uint8_t g_last_stage_amp   = 0xFF;
static uint8_t g_last_heat        = 0xFF;




void ui_init(void) {
    g_last_bar = 0xFF;
    g_last_beat = 0xFF;
    g_last_screen = 0xFF;
    g_last_preset = 0xFF;
    g_last_key = 0xFF;
    g_last_algo = 0xFF;
    g_last_bass_inst = 0xFF;
    g_last_drum = 0xFF;
    g_last_lead = 0xFF;
    g_last_lead_play = 0xFF;
    g_last_easy_lead = 0xFF;
    g_last_playing = 0xFF;
    g_last_groove = 0xFF;
    g_last_variation = 0xFF;
    g_last_bpm = 0xFF;
    g_last_form = 0xFF;
    g_last_toast_active = 0;
    g_last_toast_until = 0;
    g_last_stop_time = 0xFF;
    g_last_vamp = 0xFF;
    g_last_vamp_bar = 0xFF;
    g_last_queued_cue = 0xFF;
    g_last_ending = 0xFF;
    g_last_queued_key = 0xFF;
    g_last_intro_mode = 0xFF;
    g_last_outro_type = 0xFF;
    g_last_intro_bars = 0xFF;
    g_last_stage_strum = 0xFF;
    g_last_stage_flash = 0xFF;
    g_last_stage_chord = 0xFF;
    g_last_stage_chord_flash = 0xFF;
    g_chord_flash_until = 0;
    g_last_stage_lead  = 0xFF;
    g_last_stage_amp   = 0xFF;
    g_last_heat        = 0xFF;

}

static void format_chord_str(char *buf, uint8_t root_key, ScaleDegree deg) {
    ScaleDegreeInfo info = harmony_get_degree_info(deg);
    uint8_t chord_root = (root_key + info.semitone_offset) % 12;
    const char *rn = NOTE_NAMES[chord_root];
    const char *q_str = "7";
    if (info.quality == CHORD_MIN7) q_str = "m7";
    else if (info.quality == CHORD_DIM7) q_str = "dim7";
    else if (info.quality == CHORD_MIN7B5) q_str = "m7b5";
    else if (info.quality == CHORD_DOM7ALT) q_str = "7alt";
    else if (info.quality == CHORD_MAJ7) q_str = "maj7";

    int ci = 0;
    while (*rn && ci < 6) buf[ci++] = *rn++;
    while (*q_str && ci < 9) buf[ci++] = *q_str++;
    buf[ci] = '\0';
}

static void draw_rect_border(int x, int y, int w, int h, int t, uint16_t col) {
    hal_fill_rect(x, y, w, t, col);
    hal_fill_rect(x, y + h - t, w, t, col);
    hal_fill_rect(x, y + t, t, h - 2 * t, col);
    hal_fill_rect(x + w - t, y + t, t, h - 2 * t, col);
}

static void render_single_bar_box(const HarmonyState *hs, uint8_t b, uint8_t is_current) {
    uint8_t total_bars = harmony_form_bars(hs->form_mode);
    if (b >= total_bars) return;
    uint8_t page_base = (total_bars == 16 && hs->current_bar >= 8) ? 8 : 0;
    uint8_t vis_bars = (total_bars == 16) ? 8 : total_bars;
    if (b < page_base || b >= (uint8_t)(page_base + vis_bars)) return;

    uint8_t rel = (uint8_t)(b - page_base);
    uint8_t col = rel % 4;
    uint8_t row = rel / 4;
    int bx = 4 + col * 59;
    int by = 46 + row * 24;

    uint16_t border_col = is_current ? RGB(255, 190, 30) : RGB(58, 58, 64);
    uint16_t bg_col     = is_current ? RGB(75, 42, 0)    : RGB(24, 24, 28);
    uint16_t fg_col     = is_current ? C_WHITE           : RGB(215, 215, 220);

    draw_rect_border(bx, by, 55, 21, is_current ? 2 : 1, border_col);
    if (is_current) {
        hal_fill_rect(bx + 2, by + 2, 51, 17, bg_col);
    } else {
        hal_fill_rect(bx + 1, by + 1, 53, 19, bg_col);
    }

    HarmonyState tmp_hs = *hs;
    tmp_hs.current_bar = b;
    BarSlot slot = harmony_get_current_bar_slot(&tmp_hs);

    char cstr[16];
    format_chord_str(cstr, hs->root_semitone, slot.primary);
    hal_draw_text_box_bg(bx + 2, by + 3, 51, 0, cstr, fg_col, bg_col, 1);
}

static void draw_beamed_note_burst(int x, int y, uint16_t c1, uint16_t c2, uint8_t alt, uint8_t heat) {
    int dy = alt ? -2 : 0;
    if (heat <= 2) {
        // Level 1-2: Single quarter-note (plus 1 small spark at Level 2)
        hal_fill_rect(x + 11, y + 8 + dy, 4, 4, c1);
        hal_fill_rect(x + 13, y + 1 + dy, 2, 9, c1);
        hal_fill_rect(x + 13, y + 1 + dy, 5, 2, c1);
        if (heat == 2) {
            hal_fill_rect(x + 22, y + 4, 3, 2, c2);
        }
        return;
    }
    // Level 3-5: Beamed eighth-note pair + scaling sparks
    hal_fill_rect(x + 8,  y + 9 + dy, 4, 4, c1);
    hal_fill_rect(x + 16, y + 7 + dy, 4, 4, c1);
    hal_fill_rect(x + 10, y + 1 + dy, 2, 9, c1);
    hal_fill_rect(x + 18, y + 0 + dy, 2, 8, c1);
    hal_fill_rect(x + 10, y + 0 + dy, 10, 2, c1);
    // Radiating 8-bit sparks
    hal_fill_rect(x + (alt ? 1 : 0), y + 3, 3, 2, c2);
    hal_fill_rect(x + 24, y + (alt ? 1 : 2), 4, 2, c2);
    if (heat >= 4) {
        hal_fill_rect(x + (alt ? 5 : 4), y + 0, 2, 3, c1);
        hal_fill_rect(x + 28, y + (alt ? 4 : 5), 2, 4, c1);
        hal_fill_rect(x + 24, y + 10, 3, 2, c2);
    }
    if (heat >= 5) {
        // White-hot peak star cores
        hal_fill_rect(x + 2, y + 8, 2, 2, C_WHITE);
        hal_fill_rect(x + 29, y + 1, 2, 2, C_WHITE);
    }
}

static uint16_t get_stage_footlight_color(uint8_t heat, uint8_t on) {
    // Unified 5-Color Thermal Spectrum across all 3 band members:
    // 1=Blue, 2=Green, 3=Yellow, 4=Orange, 5=Red
    if (!on) {
        if (heat == 1) return RGB(18, 38, 85);   // Dim Blue
        if (heat == 2) return RGB(15, 65, 28);   // Dim Green
        if (heat == 3) return RGB(75, 62, 12);   // Dim Yellow
        if (heat == 4) return RGB(80, 36, 6);    // Dim Orange
        return RGB(85, 14, 14);                  // Dim Red (Heat 5)
    }
    if (heat == 1) return RGB(55, 130, 255);     // Bright Blue
    if (heat == 2) return RGB(45, 225, 95);      // Bright Green
    if (heat == 3) return RGB(255, 220, 35);     // Bright Yellow
    if (heat == 4) return RGB(255, 120, 15);     // Bright Orange
    return RGB(255, 35, 35);                     // Bright Red (Heat 5)
}

static void draw_tweed_amp_shell(int ax, uint8_t heat) {
    // 1. Brown leather handle + brass end caps
    hal_fill_rect(ax + 17, 140, 24, 4, RGB(105, 55, 22));
    hal_fill_rect(ax + 15, 142, 3, 2, RGB(225, 180, 75));
    hal_fill_rect(ax + 40, 142, 3, 2, RGB(225, 180, 75));
    // 2. Lacquered gold tweed cabinet with woven horizontal texture (h=54 -> y=144..197, leaving room for footlight at y=200)
    hal_fill_rect(ax, 144, 58, 54, RGB(215, 162, 68));
    for (int ty = 146; ty < 197; ty += 4) {
        hal_fill_rect(ax, ty, 58, 1, RGB(172, 118, 38));
    }
    draw_rect_border(ax, 144, 58, 54, 1, RGB(135, 88, 24));
    hal_fill_rect(ax, 198, 58, 2, C_BLACK);
    // Warm vacuum-tube vent glow on Heat >= 3
    if (heat >= 3) {
        uint16_t glow = (heat >= 5) ? RGB(255, 60, 30) :
                        (heat == 4) ? RGB(255, 130, 25) : RGB(255, 190, 50);
        hal_fill_rect(ax + 6, 145, 46, 2, glow);
    }
    // 3. Chrome control plate + knobs + jewel pilot lamp (matches Heat spectrum)
    hal_fill_rect(ax + 4, 147, 50, 8, RGB(195, 200, 210));
    hal_fill_rect(ax + 4, 154, 50, 1, RGB(120, 125, 135));
    hal_fill_rect(ax + 7,  149, 3, 4, RGB(30, 30, 35));
    hal_fill_rect(ax + 13, 149, 3, 4, RGB(30, 30, 35));
    hal_fill_rect(ax + 19, 149, 3, 4, RGB(30, 30, 35));
    hal_fill_rect(ax + 25, 149, 3, 4, RGB(30, 30, 35));
    hal_fill_rect(ax + 46, 149, 4, 4, get_stage_footlight_color(heat, 1));
    // 4. Oxblood/brown grill cloth with gold piping
    draw_rect_border(ax + 4, 158, 50, 36, 1, RGB(235, 185, 75));
    hal_fill_rect(ax + 5, 159, 48, 34, RGB(110, 42, 24));
    for (int gy = 161; gy < 192; gy += 3) {
        hal_fill_rect(ax + 5, gy, 48, 1, RGB(145, 65, 34));
    }
    draw_rect_border(ax + 8, 166, 42, 22, 1, RGB(220, 165, 60));
    hal_fill_rect(ax + 9, 167, 40, 20, RGB(18, 12, 10));
}

static void render_shred_stage(const HarmonyState *hs, const PresetConfig *preset, uint8_t full_redraw) {
    (void)preset;
    uint8_t heat = (hs->heat_level >= 1 && hs->heat_level <= 5) ? hs->heat_level : 3;
    uint8_t d_on = (hs->is_playing && hs->vis_drum_pulse > 0) ? 1 : 0;
    uint8_t b_on = (hs->is_playing && hs->vis_bass_pulse > 0) ? 1 : 0;
    uint8_t k_on = (hs->is_playing && hs->vis_keys_pulse > 0) ? 1 : 0;
    uint8_t alt = (hs->current_beat & 1u);

    if (full_redraw) {
        hal_fill_rect(0, 119, 240, 87, C_BLACK);
    }

    // 1. Drummer (x=4, y=138) + Unified Heat Footlight + Impact Rays
    uint8_t d_sig = (uint8_t)((heat << 4) | (d_on << 1) | alt);
    if (full_redraw || d_sig != g_last_stage_flash) {
        const uint8_t *dspr = !d_on ? DRUM_SPRITE_UP : (heat <= 2) ? DRUM_SPRITE_SOFT : DRUM_SPRITE_DOWN;
        hal_blit_sprite_2x(4, 138, DRUM_SPRITE_W, DRUM_SPRITE_H, DRUM_SPRITE_PAL, dspr);
        hal_fill_rect(6, 200, 50, 3, get_stage_footlight_color(heat, d_on));
        hal_fill_rect(0, 126, 60, 10, C_BLACK);
        if (d_on) {
            uint16_t r_hi = get_stage_footlight_color(heat, 1);
            uint16_t r_lo = (heat >= 5) ? C_WHITE : RGB(255, 210, 120);
            hal_fill_rect(12, 132, 4, 2, r_hi); hal_fill_rect(42, 132, 4, 2, r_hi);
            if (heat >= 2) {
                hal_fill_rect(18, 129, 2, 3, r_lo); hal_fill_rect(38, 129, 2, 3, r_lo);
            }
            if (heat >= 4) {
                hal_fill_rect(8,  134, 3, 2, r_lo); hal_fill_rect(47, 134, 3, 2, r_lo);
            }
        }
        g_last_stage_flash = d_sig;
    }

    // 2. Guitarist/Bassist (x=64, y=138) + Unified Heat Footlight + Notes & Sparks
    uint8_t b_sig = (uint8_t)((heat << 4) | (b_on << 1) | alt);
    if (full_redraw || b_sig != g_last_stage_strum) {
        const uint8_t *bspr = !b_on ? SRV_SPRITE_UP : (heat <= 2) ? SRV_SPRITE_SOFT : SRV_SPRITE_DOWN;
        hal_blit_sprite_2x(64, 138, SRV_SPRITE_W, SRV_SPRITE_H, SRV_SPRITE_PAL, bspr);
        hal_fill_rect(66, 200, 44, 3, get_stage_footlight_color(heat, b_on));
        hal_fill_rect(64, 119, 52, 17, C_BLACK);
        if (b_on) {
            draw_beamed_note_burst(74, 122, RGB(255, 215, 60), RGB(255, 150, 40), alt, heat);
        }
        g_last_stage_strum = b_sig;
    }

    // 3. Cool Girl Keyboardist (x=118, y=138) + Unified Heat Footlight + Notes & Sparks
    uint8_t k_sig = (uint8_t)((heat << 4) | (k_on << 1) | alt);
    if (full_redraw || k_sig != g_last_beat) {
        const uint8_t *kspr = !k_on ? KEYS_SPRITE_UP : (heat <= 2) ? KEYS_SPRITE_SOFT : KEYS_SPRITE_DOWN;
        hal_blit_sprite_2x(118, 138, KEYS_SPRITE_W, KEYS_SPRITE_H, KEYS_SPRITE_PAL, kspr);
        hal_fill_rect(120, 200, 50, 3, get_stage_footlight_color(heat, k_on));
        hal_fill_rect(120, 119, 54, 17, C_BLACK);
        if (k_on) {
            draw_beamed_note_burst(130, 122, RGB(60, 225, 255), RGB(180, 250, 255), alt ^ 1u, heat);
        }
        g_last_beat = k_sig;
    }

    // 4. Fender Blues Junior Mini-Amp (Redrawn only when Heat changes — zero flicker) + Live Chord
    uint8_t amp_redrawn = 0;
    if (full_redraw || heat != g_last_stage_amp) {
        draw_tweed_amp_shell(178, heat);
        g_last_stage_amp = heat;
        amp_redrawn = 1;
    }

    BarSlot slot = harmony_get_current_bar_slot(hs);
    ScaleDegree active_deg = (hs->is_playing && hs->current_beat >= 2 && slot.has_split) ? slot.secondary : slot.primary;
    uint8_t chord_sig = (uint8_t)(((hs->root_semitone & 0x0Fu) << 4) | ((uint8_t)active_deg & 0x0Fu));
    uint32_t now_ms = hal_millis();
    if (hs->is_playing && g_last_stage_chord != 0xFF && chord_sig != g_last_stage_chord) {
        g_chord_flash_until = now_ms + 240u;
    }
    uint8_t flashing = (hs->is_playing && g_chord_flash_until != 0 && ((int32_t)(g_chord_flash_until - now_ms) > 0)) ? 1 : 0;
    if (full_redraw || amp_redrawn || chord_sig != g_last_stage_chord || flashing != g_last_stage_chord_flash) {
        char cstr[16];
        format_chord_str(cstr, hs->root_semitone, active_deg);
        uint16_t border_col = RGB(220, 165, 60);
        uint16_t bg_col     = RGB(18, 12, 10);
        uint16_t fg_col     = RGB(255, 215, 70);
        if (flashing) {
            static const uint16_t HEAT_FLASH_BG[5] = {
                RGB(30, 95, 225),   // 1: Blue
                RGB(20, 155, 55),   // 2: Green
                RGB(190, 145, 0),   // 3: Yellow
                RGB(215, 85, 0),    // 4: Orange
                RGB(215, 25, 25)    // 5: Red
            };
            border_col = get_stage_footlight_color(heat, 1);
            bg_col     = HEAT_FLASH_BG[heat - 1];
            fg_col     = C_WHITE;
        }
        draw_rect_border(186, 166, 42, 22, 1, border_col);
        hal_fill_rect(187, 167, 40, 20, bg_col);
        hal_draw_text_box_bg(187, 169, 40, 0, cstr, fg_col, bg_col, 1);
        g_last_stage_chord = chord_sig;
        g_last_stage_chord_flash = flashing;
    }

    // 5. Sound waves (when lead keys held) + Amp Lead Footlight + Heat/Smoke Wisps (at Heat 5)
    uint8_t lead_on = (hal_get_keys_mask() != 0 && !(hal_get_btns_mask() & ((1u << BTN_SEL) | (1u << BTN_SAVE)))) ? 1 : 0;
    uint8_t wave_phase = (uint8_t)((hal_millis() / 90u) & 1u);
    uint8_t l_sig = (lead_on || (heat >= 5 && hs->is_playing)) ? (uint8_t)((heat << 3) | (lead_on << 1) | wave_phase) : 0u;
    if (full_redraw || amp_redrawn || l_sig != g_last_stage_lead) {
        hal_fill_rect(180, 200, 54, 3, get_stage_footlight_color(heat, lead_on));
    }
    if (full_redraw || l_sig != g_last_stage_lead) {
        hal_fill_rect(176, 120, 62, 19, C_BLACK);
        if (heat >= 5 && hs->is_playing) {
            uint16_t smk = RGB(140, 140, 155);
            int sy = wave_phase ? 0 : -2;
            hal_fill_rect(192, 134 + sy, 3, 3, smk);
            hal_fill_rect(206, 130 + sy, 3, 4, smk);
            hal_fill_rect(220, 133 + sy, 3, 3, smk);
            hal_fill_rect(196, 125 + sy, 2, 3, RGB(95, 95, 110));
            hal_fill_rect(212, 123 + sy, 2, 3, RGB(95, 95, 110));
        }
        if (lead_on) {
            uint16_t w1 = wave_phase ? RGB(255, 245, 160) : RGB(255, 195, 50);
            uint16_t w2 = wave_phase ? RGB(255, 165, 35)  : RGB(255, 245, 160);
            hal_fill_rect(198, 134, 18, 2, w1);
            hal_fill_rect(195, 132, 3, 2, w1);  hal_fill_rect(216, 132, 3, 2, w1);
            hal_fill_rect(192, 129, 20, 2, w2);
            hal_fill_rect(189, 127, 3, 2, w2);  hal_fill_rect(212, 127, 3, 2, w2);
            hal_fill_rect(186, 123, 30, 2, w1);
            hal_fill_rect(183, 121, 3, 2, w1);  hal_fill_rect(216, 121, 3, 2, w1);
            hal_fill_rect(176, 129, 4, 2, w2);  hal_fill_rect(232, 129, 4, 2, w2);
        }
        g_last_stage_lead = l_sig;
    }
}

static void render_header(const HarmonyState *hs, const PresetConfig *preset, uint8_t preset_idx) {
    (void)preset_idx;
    hal_fill_rect(0, 0, 240, 44, C_BLACK);

    // Header Title: Groove Style & Drum Kit
    char header[36];
    const char *gname = GROOVE_NAMES[preset->groove_style % NUM_GROOVES];
    const char *dname = DRUM_NAMES[preset->drum_kit % NUM_DRUM_KITS];
    int hlen = 0;
    while (*gname && hlen < 16) header[hlen++] = *gname++;
    header[hlen++] = ' ';
    header[hlen++] = '[';
    while (*dname && hlen < 32) header[hlen++] = *dname++;
    header[hlen++] = ']';
    header[hlen] = '\0';
    hal_draw_text_box(0, 6, 240, 0, header, RGB(255, 190, 0), 1);

    // Subheader: Key, Form Mode, BPM, Spice %
    char subheader[32];
    const char *kname = NOTE_NAMES[hs->root_semitone % 12];
    int slen = 0;
    subheader[slen++] = 'K'; subheader[slen++] = 'E'; subheader[slen++] = 'Y'; subheader[slen++] = ':';
    while (*kname && slen < 8) subheader[slen++] = *kname++;
    static const char *FORM_BADGE[NUM_FORM_MODES] = {
        " (MAJ)", " (QC)", " (145)", " (8B)", "m (MIN)", " (b7)",
        "m (JAZ)", "m (Q4)", "m (DOR)", "m (AND)", " (JAZ)", " (STM)", " (16B)"
    };
    const char *fb = FORM_BADGE[(uint8_t)hs->form_mode % NUM_FORM_MODES];
    while (*fb && slen < 18) subheader[slen++] = *fb++;
    subheader[slen++] = ' ';
    subheader[slen++] = 'B'; subheader[slen++] = 'P'; subheader[slen++] = 'M'; subheader[slen++] = ':';
    uint8_t bpm = preset->bpm;
    if (bpm >= 100) subheader[slen++] = '0' + (bpm / 100);
    subheader[slen++] = '0' + ((bpm % 100) / 10);
    subheader[slen++] = '0' + (bpm % 10);
    subheader[slen++] = ' ';
    subheader[slen++] = 'H'; subheader[slen++] = 'E'; subheader[slen++] = 'A'; subheader[slen++] = 'T'; subheader[slen++] = ':';
    uint8_t hl = (hs->heat_level >= 1 && hs->heat_level <= 5) ? hs->heat_level : 3;
    subheader[slen++] = '0' + hl;
    subheader[slen++] = '/';
    subheader[slen++] = '5';
    subheader[slen] = '\0';
    uint16_t sub_col = harmony_is_minor_form(hs->form_mode) ? RGB(140, 210, 255) : RGB(180, 180, 180);
    hal_draw_text_box(0, 24, 240, 0, subheader, sub_col, 1);
}

static void append_str(char *dst, int *pos, int max_len, const char *src) {
    while (*src && *pos < max_len) {
        dst[(*pos)++] = *src++;
    }
}

static void render_status_and_footer(const HarmonyState *hs, const PresetConfig *preset, uint8_t toast_active) {
    char status_buf[36];
    const char *status_str = status_buf;
    uint16_t status_col = RGB(255, 200, 60);

    uint8_t im = hs->count_in_enabled % NUM_INTRO_MODES;
    uint8_t om = (uint8_t)hs->outro_type % NUM_OUTRO_TYPES;

    if (toast_active && hs->toast_msg[0] != '\0') {
        status_str = hs->toast_msg;
        status_col = RGB(0, 220, 255);
    } else if (hs->is_playing) {
        if (hs->ending_armed == ENDING_ARMED_NEXT_BAR) {
            int p = 0;
            append_str(status_buf, &p, 34, "OUTRO NEXT BAR: ");
            append_str(status_buf, &p, 34, OUTRO_SHORT_NAMES[om]);
            status_buf[p] = '\0';
            status_col = RGB(255, 160, 60);
        } else if (hs->ending_armed >= ENDING_BAR_1) {
            static const char *OUTRO_STATUS[NUM_OUTRO_TYPES] = {
                "ENDING: CLASSIC SLIDE", "ENDING: V-bV-IV-I", "ENDING: IV-I TURN", "ENDING: 1B QUICK", "ENDING: STINGER"
            };
            status_str = OUTRO_STATUS[om];
            status_col = RGB(255, 90, 90);
        } else if (hs->count_in_bars_remaining > 0) {
            int p = 0;
            append_str(status_buf, &p, 34, "INTRO: ");
            append_str(status_buf, &p, 34, INTRO_SHORT_NAMES[(uint8_t)hs->active_intro_style % NUM_INTRO_MODES]);
            status_buf[p] = '\0';
            status_col = RGB(0, 220, 255);
        } else if (hs->stop_time_counter > 0) {
            status_str = "STOP-TIME BREAK";
            status_col = RGB(255, 80, 80);
        } else if (hs->queued_cue == CUE_TO_VAMP || hs->queued_cue == CUE_TO_12BAR) {
            status_str = (hs->queued_cue == CUE_TO_VAMP) ? "VAMP NEXT BAR" : "12-BAR NEXT BAR";
            status_col = RGB(255, 200, 60);
        } else if (hs->is_vamp_mode) {
            char c1[12], c4[12];
            uint8_t is_min = harmony_is_minor_form(hs->form_mode);
            ScaleDegree d1 = is_min ? DEG_i7 : DEG_I7;
            ScaleDegree d4 = (hs->form_mode == FORM_DORIAN_VAMP) ? DEG_IV7 : (is_min ? DEG_iv7 : DEG_IV7);
            format_chord_str(c1, hs->root_semitone, d1);
            format_chord_str(c4, hs->root_semitone, d4);
            int p = 0;
            append_str(status_buf, &p, 34, "VAMP ");
            append_str(status_buf, &p, 34, c1);
            append_str(status_buf, &p, 34, "/");
            append_str(status_buf, &p, 34, c4);
            append_str(status_buf, &p, 34, " [");
            if (p < 32) status_buf[p++] = (char)('1' + (hs->vamp_bar_counter & 3u));
            append_str(status_buf, &p, 34, "/4]");
            status_buf[p] = '\0';
            status_col = RGB(80, 200, 255);
        } else if (hs->has_queued_key) {
            status_str = "KEY MOD QUEUED";
            status_col = RGB(255, 220, 80);
        } else {
            status_str = harmony_is_minor_form(hs->form_mode) ? "PLAYING (MINOR)" : "PLAYING";
            status_col = RGB(80, 240, 80);
        }
    } else {
        int p = 0;
        if (im == INTRO_OFF) {
            append_str(status_buf, &p, 34, "PRESS PLAY [OUT:");
            append_str(status_buf, &p, 34, OUTRO_SHORT_NAMES[om]);
            append_str(status_buf, &p, 34, "]");
        } else {
            append_str(status_buf, &p, 34, "PLAY [IN:");
            append_str(status_buf, &p, 34, INTRO_SHORT_NAMES[im]);
            append_str(status_buf, &p, 34, " OUT:");
            append_str(status_buf, &p, 34, OUTRO_SHORT_NAMES[om]);
            append_str(status_buf, &p, 34, "]");
        }
        status_buf[p] = '\0';
    }
    hal_fill_rect(0, 208, 240, 16, C_BLACK);
    hal_draw_text_box(0, 208, 240, 0, status_str, status_col, 1);

    char footer[40];
    const char *lname = LEAD_NAMES[preset->lead_instrument % NUM_LEAD_INSTRUMENTS];
    const char *lbadge = LEAD_PLAY_BADGES[preset->lead_play_style % NUM_LEAD_PLAY_STYLES];
    const char *ezbadge = hs->easy_lead ? " [EZ]" : "";
    const char *aname = ALGO_NAMES[preset->ep_tone_algo % NUM_KEYS_INSTRUMENTS];
    int flen = 0;
    while (*lname && flen < 16) footer[flen++] = *lname++;
    while (*lbadge && flen < 22) footer[flen++] = *lbadge++;
    while (*ezbadge && flen < 27) footer[flen++] = *ezbadge++;
    footer[flen++] = ' ';
    footer[flen++] = '*';
    footer[flen++] = ' ';
    while (*aname && flen < 38) footer[flen++] = *aname++;
    footer[flen] = '\0';
    hal_fill_rect(0, 224, 240, 16, C_BLACK);
    hal_draw_text_box(0, 224, 240, 0, footer, hs->easy_lead ? RGB(100, 235, 180) : RGB(140, 140, 140), 1);
}

/* The pages after the lead sheet: eight rows, the four knobs and the four knobs with GLO held. A row is a meter
 * (a value of a range) or a name. Every row keeps what it last drew, so only a row that changed is drawn again. */
static uint16_t g_page_last[8];

static void page_frame(const char *title, const char *knobs, const char *glo, const char *hint) {
    hal_fill_rect(0, 0, 240, 240, C_BLACK);
    hal_draw_text_box(0, 6, 240, 0, title, RGB(255, 190, 0), 1);
    hal_draw_text_box(0, 180, 240, 0, knobs, RGB(0, 220, 255), 1);
    hal_draw_text_box(0, 198, 240, 0, glo, RGB(255, 180, 0), 1);
    hal_draw_text_box(0, 216, 240, 0, hint, RGB(140, 140, 140), 1);
    for (int i = 0; i < 8; i++) g_page_last[i] = 0xFFFF;
}

static void page_meter(uint8_t row, const char *label, uint8_t val, uint8_t max_val, uint16_t color, uint8_t full) {
    int y = 24 + 19 * row;
    if (full) hal_draw_text_box(10, y, 85, 0, label, RGB(200, 200, 200), 0);
    if (full || g_page_last[row] != val) {
        int fill_w = ((int)val * 132) / max_val;
        if (fill_w > 132) fill_w = 132;
        hal_fill_rect(98, y + 2, 132, 10, RGB(35, 35, 35));
        if (fill_w > 0) hal_fill_rect(98, y + 2, fill_w, 10, color);
        g_page_last[row] = val;
    }
}

static void page_name(uint8_t row, const char *label, const char *val, uint16_t key, uint16_t color, uint8_t full) {
    int y = 24 + 19 * row;
    if (full) hal_draw_text_box(8, y, 88, 0, label, RGB(180, 180, 180), 0);
    if (full || g_page_last[row] != key) {
        hal_fill_rect(98, y, 134, 16, RGB(24, 24, 24));
        hal_draw_text_box(102, y, 128, 0, val, color, 0);
        g_page_last[row] = key;
    }
}

static void render_mixer_view(const HarmonyState *hs, const PresetConfig *preset, uint8_t full) {
    uint8_t fm = (uint8_t)hs->form_mode % NUM_FORM_MODES;
    if (full) page_frame("BLUES BOX MIXER", "K1:BAS K2:KEY K3:DRM K4:LD", "[GLO]: REV/DRV/SWING/FORM", "HOME: DRUMS PAGE");
    page_meter(0, "BASS VOL",  preset->bass_vol,    127, RGB(80, 160, 255),  full);
    page_meter(1, "KEYS VOL",  preset->keys_vol,    127, RGB(255, 180, 40),  full);
    page_meter(2, "DRUMS VOL", preset->drums_vol,   127, RGB(255, 80, 80),   full);
    page_meter(3, "LEAD VOL",  preset->lead_vol,    127, RGB(240, 120, 255), full);
    page_meter(4, "[G]REVERB", preset->reverb_mix,  127, RGB(180, 100, 255), full);
    page_meter(5, "[G]DRIVE",  preset->drive_level, 127, RGB(255, 130, 50),  full);
    page_meter(6, "[G]SWING",  preset->swing,       100, RGB(80, 240, 120),  full);
    page_name(7, "[G] FORM", FORM_NAMES[fm], fm, RGB(80, 240, 140), full);
}

static void render_drums_view(const HarmonyState *hs, const PresetConfig *preset, uint8_t full) {
    uint8_t dp = hs->drum_pattern % NUM_DRUM_PATTERNS, di = preset->drum_kit % NUM_DRUM_KITS;
    uint8_t im = hs->count_in_enabled % NUM_INTRO_MODES, om = (uint8_t)hs->outro_type % NUM_OUTRO_TYPES;
    if (full) page_frame("DRUMS", "K1:BEAT K2:KIT K3:FUL K4:VAR", "[GLO]: VOL/SWING/INTRO/OUT", "HOME: BASS PAGE");
    page_name(0, "BEAT", GROOVE_NAMES[dp], dp, RGB(255, 95, 95), full);
    page_name(1, "KIT", DRUM_NAMES[di], di, RGB(255, 150, 150), full);
    page_meter(2, "FULLNESS",  hs->drums_fullness,  100, RGB(255, 80, 80),   full);
    page_meter(3, "VARIATION", hs->drums_variation, 100, RGB(255, 140, 140), full);
    page_meter(4, "[G]VOLUME", preset->drums_vol,   127, RGB(255, 80, 80),   full);
    page_meter(5, "[G]SWING",  preset->swing,       100, RGB(80, 240, 120),  full);
    page_name(6, "[G] INTRO", INTRO_SHORT_NAMES[im], im, RGB(0, 220, 255), full);
    page_name(7, "[G] OUTRO", OUTRO_SHORT_NAMES[om], om, RGB(255, 140, 100), full);
}

static void render_bass_view(const HarmonyState *hs, const PresetConfig *preset, uint8_t full) {
    uint8_t bs = hs->bass_style % NUM_BASS_STYLES, bi = preset->bass_instrument % NUM_BASS_INSTRUMENTS;
    uint8_t tm = hs->turnaround_mode % NUM_TURNAROUND_MODES;
    if (full) page_frame("BASS", "K1:LINE K2:SND K3:FUL K4:VAR", "[GLO] K1:VOL K2:TURNAROUND", "HOME: KEYS PAGE");
    page_name(0, "LINE", BASS_STYLE_NAMES[bs], bs, RGB(80, 180, 255), full);
    page_name(1, "SOUND", BASS_NAMES[bi], bi, RGB(140, 210, 255), full);
    page_meter(2, "FULLNESS",  hs->bass_fullness,  100, RGB(80, 160, 255),  full);
    page_meter(3, "VARIATION", hs->bass_variation, 100, RGB(140, 200, 255), full);
    page_meter(4, "[G]VOLUME", preset->bass_vol,   127, RGB(80, 160, 255),  full);
    page_name(5, "[G] TURN", TURNAROUND_NAMES[tm], tm, RGB(120, 220, 255), full);
}

static void render_keys_view(const HarmonyState *hs, const PresetConfig *preset, uint8_t full) {
    uint8_t ks = hs->keys_style % NUM_KEYS_STYLES, ki = preset->ep_tone_algo % NUM_KEYS_INSTRUMENTS;
    uint8_t vm = hs->keys_voicing % NUM_VOICING_MODES;
    if (full) page_frame("KEYS", "K1:RHY K2:TONE K3:FUL K4:VAR", "[GLO] K1:VOL K2:VOICING", "HOME: LEAD PAGE");
    page_name(0, "RHYTHM", KEYS_STYLE_NAMES[ks], ks, RGB(255, 190, 60), full);
    page_name(1, "TONE", ALGO_NAMES[ki], ki, RGB(255, 220, 100), full);
    page_meter(2, "FULLNESS",  hs->keys_fullness,  100, RGB(255, 180, 40),  full);
    page_meter(3, "VARIATION", hs->keys_variation, 100, RGB(255, 220, 100), full);
    page_meter(4, "[G]VOLUME", preset->keys_vol,   127, RGB(255, 180, 40),  full);
    page_name(5, "[G] VOIC", VOICING_NAMES[vm], vm, RGB(255, 210, 120), full);
}

static void render_lead_view(const HarmonyState *hs, const PresetConfig *preset, uint8_t full) {
    static const char *LP_EZ_NAMES[NUM_LEAD_PLAY_STYLES] = { "POLY [EASY]", "GLIDE [EASY]", "BEND [EASY]", "OCTAVE [EASY]" };
    uint8_t li = preset->lead_instrument % NUM_LEAD_INSTRUMENTS, lp = preset->lead_play_style % NUM_LEAD_PLAY_STYLES;
    uint8_t ez = hs->easy_lead ? 1 : 0;
    uint8_t f1 = preset->lead_fx1 % NUM_LEAD_FX, f2 = preset->lead_fx2 % NUM_LEAD_FX;
    uint8_t sl = (preset->lead_slide > 100) ? 100 : preset->lead_slide;
    static uint32_t last_title = 0xFFFFFFFFu;
    if (full) {
        page_frame("LEAD", "K1:VOICE K2:STY K3:SLD K4:VOL", "[GLO]: FX1/AMT/FX2/AMT", "SEL: K1 KEY K2 EZ K3 TR K4 SC");
        last_title = 0xFFFFFFFFu;
    }
    {
        /* title shows active scale (when non-default), Play-in key, and transpose: "LEAD  BYZ  IN E +2" */
        uint8_t home = (hs->lead_home <= 12) ? hs->lead_home : 0;
        uint8_t sc = hs->lead_scale % NUM_LEAD_SCALE_MODES;
        int tr = hs->lead_transpose;
        uint32_t key = ((uint32_t)sc << 16) | ((uint32_t)home << 8) | (uint8_t)(tr + 12);
        if (key != last_title) {
            static const char *PN[12] = { "C", "C#", "D", "EB", "E", "F", "F#", "G", "AB", "A", "BB", "B" };
            char t[28] = "LEAD";
            int n = 4;
            if (sc != SCALE_BLUES) {
                const char *s = SCALE_SHORT_NAMES[sc];
                t[n++] = ' '; t[n++] = ' ';
                while (*s && n < 24) t[n++] = *s++;
            }
            if (home) {
                const char *q = PN[home - 1];
                t[n++] = ' '; t[n++] = 'I'; t[n++] = 'N'; t[n++] = ' ';
                while (*q && n < 24) t[n++] = *q++;
            }
            if (tr) {
                int a = (tr < 0) ? -tr : tr;
                t[n++] = ' '; t[n++] = (tr < 0) ? '-' : '+';
                if (a >= 10) t[n++] = (char)('0' + a / 10);
                t[n++] = (char)('0' + a % 10);
            }
            t[n] = '\0';
            hal_fill_rect(0, 4, 240, 16, C_BLACK);
            hal_draw_text_box(0, 6, 240, 0, t, RGB(255, 190, 0), 1);
            last_title = key;
        }
    }
    page_name(0, "VOICE", LEAD_NAMES[li], li, RGB(240, 160, 255), full);
    page_name(1, "STYLE", ez ? LP_EZ_NAMES[lp] : LEAD_PLAY_NAMES[lp], (uint16_t)((ez << 4) | lp),
              ez ? RGB(100, 255, 180) : RGB(240, 160, 255), full);
    {
        /* the slide as its time: "OFF", "135 MS", "1.50 S" */
        char buf[12];
        uint32_t ms = ((uint32_t)sl * sl * 15u) / 100u;
        int n = 0;
        if (ms == 0) { buf[n++] = 'O'; buf[n++] = 'F'; buf[n++] = 'F'; }
        else if (ms < 1000) {
            if (ms >= 100) buf[n++] = (char)('0' + ms / 100);
            if (ms >= 10) buf[n++] = (char)('0' + (ms / 10) % 10);
            buf[n++] = (char)('0' + ms % 10);
            buf[n++] = ' '; buf[n++] = 'M'; buf[n++] = 'S';
        } else {
            buf[n++] = (char)('0' + ms / 1000); buf[n++] = '.';
            buf[n++] = (char)('0' + (ms / 100) % 10); buf[n++] = (char)('0' + (ms / 10) % 10);
            buf[n++] = ' '; buf[n++] = 'S';
        }
        buf[n] = '\0';
        page_name(2, "SLIDE", buf, sl, RGB(120, 220, 255), full);
    }
    page_meter(3, "VOLUME", preset->lead_vol, 127, RGB(240, 120, 255), full);
    page_name(4, "[G] FX1", LEAD_FX_NAMES[f1], f1, RGB(255, 170, 80), full);
    page_meter(5, "[G]FX1 AMT", preset->lead_fx1_amt, 100, RGB(255, 170, 80), full);
    page_name(6, "[G] FX2", LEAD_FX_NAMES[f2], f2, RGB(120, 230, 160), full);
    page_meter(7, "[G]FX2 AMT", preset->lead_fx2_amt, 100, RGB(120, 230, 160), full);
}

void ui_render(const HarmonyState *hs_live, const PresetConfig *preset, uint8_t preset_idx, uint8_t screen_id, uint8_t force_redraw) {
    HarmonyState snap = *hs_live;
    const HarmonyState *hs = &snap;
    uint8_t screen_switched = (screen_id != g_last_screen);
    uint8_t form_changed = (hs->form_mode != g_last_form);
    uint8_t header_changed = screen_switched || (preset_idx != g_last_preset) ||
                             (preset->groove_style != g_last_groove) || (preset->drum_kit != g_last_drum) ||
                             (hs->root_semitone != g_last_key) || form_changed || (preset->bpm != g_last_bpm) ||
                             (hs->variation != g_last_variation) || (hs->heat_level != g_last_heat) || force_redraw;

    uint8_t full_grid_needed = screen_switched || (preset_idx != g_last_preset) ||
                              (hs->root_semitone != g_last_key) || form_changed || force_redraw;

    if (screen_id == 0) {
        if (screen_switched) {
            hal_fill_rect(0, 0, 240, 240, C_BLACK);
        }

        if (header_changed) {
            render_header(hs, preset, preset_idx);
        }

        uint8_t total_bars = harmony_form_bars(hs->form_mode);
        uint8_t page_flipped = (total_bars == 16 && g_last_bar < 16 && ((g_last_bar / 8) != (hs->current_bar / 8)));
        if (full_grid_needed || page_flipped) {
            if (form_changed || screen_switched) {
                hal_fill_rect(0, 44, 240, 76, C_BLACK);
            }
            uint8_t base = (total_bars == 16 && hs->current_bar >= 8) ? 8 : 0;
            uint8_t count = (total_bars == 16) ? 8 : total_bars;
            for (uint8_t i = 0; i < count; i++) {
                uint8_t b = (uint8_t)(base + i);
                render_single_bar_box(hs, b, (b == hs->current_bar));
            }
        } else if (hs->current_bar != g_last_bar) {
            // Differential update: ONLY redraw previous and new active bar boxes!
            if (g_last_bar < total_bars) {
                render_single_bar_box(hs, g_last_bar, 0);
            }
            render_single_bar_box(hs, hs->current_bar, 1);
        }

        render_shred_stage(hs, preset, screen_switched || force_redraw);

        uint32_t now_ms = hal_millis();
        uint8_t toast_active = (hs->toast_until_ms != 0 && ((int32_t)(hs->toast_until_ms - now_ms) > 0));
        uint8_t stop_time_active = (hs->stop_time_counter > 0);
        uint8_t status_flags_changed = (stop_time_active != g_last_stop_time) ||
                                       (hs->is_vamp_mode != g_last_vamp) ||
                                       (hs->vamp_bar_counter != g_last_vamp_bar) ||
                                       ((uint8_t)hs->queued_cue != g_last_queued_cue) ||
                                       (hs->ending_armed != g_last_ending) ||
                                       (hs->has_queued_key != g_last_queued_key) ||
                                       (hs->count_in_enabled != g_last_intro_mode) ||
                                       ((uint8_t)hs->outro_type != g_last_outro_type) ||
                                       (hs->count_in_bars_remaining != g_last_intro_bars);
        uint8_t footer_changed = screen_switched || (hs->is_playing != g_last_playing) ||
                                 (preset->ep_tone_algo != g_last_algo) || (preset->lead_instrument != g_last_lead) ||
                                 (preset->lead_play_style != g_last_lead_play) || (hs->easy_lead != g_last_easy_lead) ||
                                 form_changed || (toast_active != g_last_toast_active) ||
                                 (toast_active && hs->toast_until_ms != g_last_toast_until) ||
                                 status_flags_changed;

        if (footer_changed || force_redraw) {
            render_status_and_footer(hs, preset, toast_active);
        }
        g_last_toast_active = toast_active;
        g_last_toast_until = hs->toast_until_ms;
        g_last_stop_time = stop_time_active;
        g_last_vamp = hs->is_vamp_mode;
        g_last_vamp_bar = hs->vamp_bar_counter;
        g_last_queued_cue = (uint8_t)hs->queued_cue;
        g_last_ending = hs->ending_armed;
        g_last_queued_key = hs->has_queued_key;
        g_last_intro_mode = hs->count_in_enabled;
        g_last_outro_type = (uint8_t)hs->outro_type;
        g_last_intro_bars = hs->count_in_bars_remaining;
    } else if (screen_id == 1) {
        render_mixer_view(hs, preset, screen_switched || force_redraw);
    } else if (screen_id == 2) {
        render_drums_view(hs, preset, screen_switched || force_redraw);
    } else if (screen_id == 3) {
        render_bass_view(hs, preset, screen_switched || force_redraw);
    } else if (screen_id == 4) {
        render_keys_view(hs, preset, screen_switched || force_redraw);
    } else {
        render_lead_view(hs, preset, screen_switched || force_redraw);
    }

    g_last_bar = hs->current_bar;
    g_last_screen = screen_id;
    g_last_preset = preset_idx;
    g_last_key = hs->root_semitone;
    g_last_algo = preset->ep_tone_algo;
    g_last_bass_inst = preset->bass_instrument;
    g_last_drum = preset->drum_kit;
    g_last_lead = preset->lead_instrument;
    g_last_lead_play = preset->lead_play_style;
    g_last_easy_lead = hs->easy_lead;
    g_last_playing = hs->is_playing;
    g_last_groove = preset->groove_style;
    g_last_variation = hs->variation;
    g_last_heat = hs->heat_level;
    g_last_bpm = preset->bpm;
    g_last_form = hs->form_mode;
}

void ui_render_splash(void) {
    hal_blit_sprite_2x(0, 0, SPLASH_ART_W, SPLASH_ART_H, SPLASH_ART_PAL, SPLASH_ART_DATA);
    hal_fill_rect(0, 220, 240, 20, RGB(12, 12, 18));
    hal_draw_text_box(0, 222, 240, 0, "BRIAN PROVOST  *  V2.4.2", RGB(240, 195, 90), 1);
}
