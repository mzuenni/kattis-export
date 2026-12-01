// Solution visualization: 4 cyclic downward shifts side-by-side.
// Downward motion arrows are placed above the newly cleared (kept) cells.

settings.outformat = "pdf";
settings.render = 0; // Pure vector graphics

// ==========================================
// Layout & Sizing
// ==========================================
unitsize(0.36cm);

real cellSize = 1.0;
real gapX = 1.0;

// Colorblind-accessible palette
pen waterPen       = rgb(0.68, 0.84, 0.94); // Light sky blue
pen landPen        = rgb(0.88, 0.83, 0.74); // Warm muted sand
pen hatchPen       = rgb(0.18, 0.28, 0.44) + 0.6bp; // Deep navy diagonal hatch
pen innerGridPen   = gray(0.65) + 0.35bp;   // Standard cell line
pen blockGridPen   = gray(0.35) + 0.85bp;   // 4x4 block boundary
pen outerBorderPen = gray(0.15) + 1.1bp;    // Grid frame

// Downward motion arrow styling: high-contrast vermilion with white underlay halo
pen arrowCorePen   = rgb(0.85, 0.12, 0.12) + 1.3bp;
pen arrowHaloPen   = white + 2.6bp;
real arrowHeadSize = 4.5;

// ==========================================
// Grid and Mask Definitions
// ==========================================
int H = 4;
int W = 8;

string[] grid = {
    "..######",
    "....###.",
    "#....#..",
    "##.#####"
};

// 4 disjoint cyclic downward shifts of the 4x4 mask (x = kept/clear, . = converted/hatched)
string[][] masks = {
    // Shift 0
    {
        "....",
        "xx..",
        "....",
        "..xx"
    },
    // Shift 1 (Down 1 modulo 4)
    {
        "..xx",
        "....",
        "xx..",
        "...."
    },
    // Shift 2 (Down 2 modulo 4)
    {
        "....",
        "..xx",
        "....",
        "xx.."
    },
    // Shift 3 (Down 3 modulo 4)
    {
        "xx..",
        "....",
        "..xx",
        "...."
    }
};

// ==========================================
// Helper: Seamless 45-degree Vector Hatching
// ==========================================
void drawHatch(real x, real y, real s = 1.0, real step = 0.25, pen p = hatchPen) {
    for (real d = -s + step; d < s; d += step) {
        pair p1, p2;
        if (d <= 0) {
            p1 = (x - d, y);
            p2 = (x + s, y + s + d);
        } else {
            p1 = (x, y + d);
            p2 = (x + s - d, y + s);
        }
        draw(p1 -- p2, p);
    }
}

// ==========================================
// Helper: Draw Downward Motion Arrow
// ==========================================
void drawDownwardArrow(pair center, real len = 0.65) {
    // Shift the arrow upwards by half a cell to show transition from top cell to bottom cell
    pair shiftOffset = (0, 0.5 * cellSize);
    pair pStart = center + (0,  0.5 * len) + shiftOffset;
    pair pEnd   = center + (0, -0.5 * len) + shiftOffset;
    draw(pStart -- pEnd, arrowHaloPen, Arrow(arrowHeadSize));
    draw(pStart -- pEnd, arrowCorePen, Arrow(arrowHeadSize));
}

// ==========================================
// Draw a Single Grid Variation
// ==========================================
void drawVariation(int shiftIdx, real ox, real oy) {
    string[] currentMask = masks[shiftIdx];

    // 1. Fill base grid cells
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            real x = ox + c * cellSize;
            real y = oy + (H - 1 - r) * cellSize;
            path cellBox = box((x, y), (x + cellSize, y + cellSize));
            
            bool isWater = (substr(grid[r], c, 1) == ".");
            fill(cellBox, isWater ? waterPen : landPen);
        }
    }

    // 2. Draw hatch pattern on inactive mask cells
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            real x = ox + c * cellSize;
            real y = oy + (H - 1 - r) * cellSize;
            
            int mr = r % 4;
            int mc = c % 4;
            bool isMaskActive = (substr(currentMask[mr], mc, 1) == "x");

            // INVERTED: Hatch if the mask cell is NOT active
            if (!isMaskActive) {
                drawHatch(x, y, cellSize, 0.25 * cellSize, hatchPen);
            }
        }
    }

    // 3. Draw grid lines (highlighting block border at c = 4)
    for (int r = 1; r < H; ++r) {
        real y = oy + r * cellSize;
        draw((ox, y) -- (ox + W * cellSize, y), innerGridPen);
    }
    for (int c = 1; c < W; ++c) {
        real x = ox + c * cellSize;
        pen p = (c % 4 == 0) ? blockGridPen : innerGridPen;
        draw((x, oy) -- (x, oy + H * cellSize), p);
    }

    // 4. Draw outer border
    draw(box((ox, oy), (ox + W * cellSize, oy + H * cellSize)), outerBorderPen);

    // 5. Draw downward shift indicator arrows above newly cleared cells (shifts 1, 2, 3 only)
    if (shiftIdx > 0) {
        // In shift s: Domino 1 (cols 0,1) is at row (s+1)%4; Domino 2 (cols 2,3) is at row (s+3)%4
        int r1 = (shiftIdx + 1) % 4;
        int r2 = (shiftIdx + 3) % 4;

        for (int p = 0; p < 2; ++p) { // Repeat for both 4x4 blocks across the 4x8 grid
            real blockOx = ox + p * 4.0 * cellSize;

            // Center of Domino 1 (cols 0..1, row r1)
            pair c1 = (blockOx + 1.0 * cellSize, oy + (3.5 - r1) * cellSize);
            drawDownwardArrow(c1, 0.65 * cellSize);

            // Center of Domino 2 (cols 2..3, row r2)
            pair c2 = (blockOx + 3.0 * cellSize, oy + (3.5 - r2) * cellSize);
            drawDownwardArrow(c2, 0.65 * cellSize);
        }
    }
}

// ==========================================
// Render All 4 Variations Side-by-Side
// ==========================================
for (int s = 0; s < 4; ++s) {
    real ox = s * (W * cellSize + gapX);
    real oy = 0.0;
    drawVariation(s, ox, oy);
}
