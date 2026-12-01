// Initial visualization: Shows only the first grid (Shift 0)

settings.outformat = "pdf";
settings.render = 0; // Pure vector graphics

// ==========================================
// Layout & Sizing
// ==========================================
unitsize(0.55cm);

real cellSize = 1.0;

// Colorblind-accessible palette
pen waterPen       = rgb(0.68, 0.84, 0.94); // Light sky blue
pen landPen        = rgb(0.88, 0.83, 0.74); // Warm muted sand
pen hatchPen       = rgb(0.18, 0.28, 0.44) + 0.8bp; // Deep navy diagonal hatch
pen innerGridPen   = gray(0.65) + 0.4bp;    // Standard cell line
pen blockGridPen   = gray(0.35) + 0.95bp;   // 4x4 block boundary
pen outerBorderPen = gray(0.15) + 1.3bp;    // Grid frame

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

// Shift 0 Baseline Mask (x = kept/clear, . = converted/hatched)
string[] mask0 = {
    "....",
    "xx..",
    "....",
    "..xx"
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
// Main Render Logic
// ==========================================

// 1. Fill base grid cells
for (int r = 0; r < H; ++r) {
    for (int c = 0; c < W; ++c) {
        real x = c * cellSize;
        real y = (H - 1 - r) * cellSize;
        path cellBox = box((x, y), (x + cellSize, y + cellSize));
        
        bool isWater = (substr(grid[r], c, 1) == ".");
        fill(cellBox, isWater ? waterPen : landPen);
    }
}

// 2. Draw hatch pattern on inactive (converted-to-land) mask cells
for (int r = 0; r < H; ++r) {
    for (int c = 0; c < W; ++c) {
        real x = c * cellSize;
        real y = (H - 1 - r) * cellSize;
        
        int mr = r % 4;
        int mc = c % 4;
        bool isMaskActive = (substr(mask0[mr], mc, 1) == "x");

        // INVERTED: Hatch if the mask cell is NOT active
        if (!isMaskActive) {
            drawHatch(x, y, cellSize, 0.25 * cellSize, hatchPen);
        }
    }
}

// 3. Draw grid lines (highlighting block border at c = 4)
for (int r = 1; r < H; ++r) {
    real y = r * cellSize;
    draw((0, y) -- (W * cellSize, y), innerGridPen);
}
for (int c = 1; c < W; ++c) {
    real x = c * cellSize;
    pen p = (c % 4 == 0) ? blockGridPen : innerGridPen;
    draw((x, 0) -- (x, H * cellSize), p);
}

// 4. Draw outer border
draw(box((0, 0), (W * cellSize, H * cellSize)), outerBorderPen);
