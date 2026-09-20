#include "release.h"

#include <raylib.h>
#include <stdlib.h>

Font sekuya;
Font chicoree;

void initFonts(void) {
    sekuya = LoadFontEx("assets/fonts/Sekuya.otf", 128, NULL, 0);
    chicoree = LoadFontEx("assets/fonts/Chicoree.otf", 128, NULL, 0);

    SetTextureFilter(sekuya.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(chicoree.texture, TEXTURE_FILTER_BILINEAR);
}
