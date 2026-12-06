#include <genesis.h>
#include "resources.h"
// VRAM setup
u16 ind = TILE_USER_INDEX;
int main(bool hardReset)
{

    PAL_setPalette(PAL0, green_hill_bg.palette->data, DMA);
    VDP_drawImageEx(BG_B, &green_hill_bg, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    // Foreground
    // Advance VRAM index past bg1's tiles
    ind += green_hill_bg.tileset->numTile;
    PAL_setPalette(PAL1, green_hill_fg.palette->data, DMA);
    VDP_drawImageEx(BG_A, &green_hill_fg, TILE_ATTR_FULL(PAL1, FALSE, FALSE, FALSE, ind), 0, 0, FALSE, TRUE);
    // Advance VRAM index past fg1's tiles for any future graphics
    ind += fg1.tileset->numTile;
    int hscroll_offset = 0;      // Tracks BG_B (background) position
    int hscroll_offset_fore = 0; // Tracks BG_A (foreground) position
    VDP_setScrollingMode(HSCROLL_PLANE, VSCROLL_PLANE);

    while (TRUE)
    {
        // Apply current pixel offsets to each plane
        VDP_setHorizontalScroll(BG_B, hscroll_offset);
        VDP_setHorizontalScroll(BG_A, hscroll_offset_fore);

        // Move background slowly (1 px/frame) and foreground faster (2 px/frame)
        hscroll_offset -= 1;
        hscroll_offset_fore -= 2;

        // Wait for vertical blanking to render the frame cleanly
        SYS_doVBlankProcess();
    }
}