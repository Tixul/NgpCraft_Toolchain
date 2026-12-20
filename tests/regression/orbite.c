#include "game.h"

unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
static const signed char proj_sine[256] = {
    0, 3, 6, 9, 12, 16, 19, 22, 25, 28, 31, 34,
    37, 40, 43, 46, 49, 51, 54, 57, 60, 63, 65, 68,
    71, 73, 76, 78, 81, 83, 85, 88, 90, 92, 94, 96,
    98, 100, 102, 104, 106, 107, 109, 111, 112, 113, 115, 116,
    117, 118, 120, 121, 122, 122, 123, 124, 125, 125, 126, 126,
    126, 127, 127, 127, 127, 127, 127, 127, 126, 126, 126, 125,
    125, 124, 123, 122, 122, 121, 120, 118, 117, 116, 115, 113,
    112, 111, 109, 107, 106, 104, 102, 100, 98, 96, 94, 92,
    90, 88, 85, 83, 81, 78, 76, 73, 71, 68, 65, 63,
    60, 57, 54, 51, 49, 46, 43, 40, 37, 34, 31, 28,
    25, 22, 19, 16, 12, 9, 6, 3, 0, -3, -6, -9,
    -12, -16, -19, -22, -25, -28, -31, -34, -37, -40, -43, -46,
    -49, -51, -54, -57, -60, -63, -65, -68, -71, -73, -76, -78,
    -81, -83, -85, -88, -90, -92, -94, -96, -98, -100, -102, -104,
    -106, -107, -109, -111, -112, -113, -115, -116, -117, -118, -120, -121,
    -122, -122, -123, -124, -125, -125, -126, -126, -126, -127, -127, -127,
    -127, -127, -127, -127, -126, -126, -126, -125, -125, -124, -123, -122,
    -122, -121, -120, -118, -117, -116, -115, -113, -112, -111, -109, -107,
    -106, -104, -102, -100, -98, -96, -94, -92, -90, -88, -85, -83,
    -81, -78, -76, -73, -71, -68, -65, -63, -60, -57, -54, -51,
    -49, -46, -43, -40, -37, -34, -31, -28, -25, -22, -19, -16,
    -12, -9, -6, -3,
};
static unsigned char cp_i;
static unsigned char cp_phase[6];
static signed char cp_freq[6];
static signed char cp_amp[6];
static short cp_sine;
static short cp_cosine;

static void cp_phase_step(void)
{
    cp_phase[cp_i] = (unsigned char)((unsigned short)cp_phase[cp_i] + (unsigned short)(unsigned char)cp_freq[cp_i]);
    cp_sine = (short)((short)(((short)proj_sine[cp_phase[cp_i]] * (short)cp_amp[cp_i]) >> 7) * (short)2);
}

static unsigned long orbite(unsigned char j, unsigned char k)
{
    static const signed char amps[4] = { 37, -29, 127, -128 };
    cp_i = k;
    cp_phase[k] = (unsigned char)(k * 41 + j * 13);
    cp_freq[k] = (signed char)(k * 7 - 20);
    cp_amp[k] = amps[(j + k) & 3];
    cp_phase_step();
    cp_cosine = (short)((short)(((short)proj_sine[(unsigned char)((unsigned short)cp_phase[cp_i] + 64u)] * (short)cp_amp[cp_i]) >> 7) * (short)2);
    return ((unsigned long)(unsigned short)cp_sine << 16) | (unsigned short)cp_cosine;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 6 + 0] = orbite(j, 0);
        fz_res[j * 6 + 1] = orbite(j, 1);
        fz_res[j * 6 + 2] = orbite(j, 2);
        fz_res[j * 6 + 3] = orbite(j, 3);
        fz_res[j * 6 + 4] = orbite(j, 4);
        fz_res[j * 6 + 5] = orbite(j, 5);
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}

void ngc_game_tick(void)
{
}
