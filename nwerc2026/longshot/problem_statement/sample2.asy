// Tennis (Sample 2) - Solid target span & projected baseline copy at 2x distance
settings.outformat = "pdf";
settings.tex="pdflatex";
settings.render = 0;
settings.prc = false;
import three;

size(16cm, 0);

// -------------------------------------------------------------
// Camera Setup (Elevated 3D view from behind amateur baseline)
// -------------------------------------------------------------
currentprojection = perspective(
    camera = (5.0, -10.5, 6.2),
    target = (5.0,  12.0, 0.8),
    up     = Z
);

// -------------------------------------------------------------
// Soft Lawn Palette & Muted Court Line Pens
// -------------------------------------------------------------
// Subtle, light, non-distracting grass stripes
pen grassLight    = rgb(0.54, 0.80, 0.50);
pen grassDark     = rgb(0.49, 0.76, 0.45);

// Court markings: subtle lighter shade of green
pen linePen       = rgb(0.82, 0.93, 0.80) + linewidth(1.5pt);
pen thinLinePen   = rgb(0.76, 0.88, 0.74) + linewidth(0.7pt);

// Coverage zones & Aim zone
pen borderPen     = black + linewidth(1.2pt);
pen cov1Fill      = rgb(0.45, 0.18, 0.55) + opacity(0.52); // Warm Purple (s_1 = 6)
pen cov2Fill      = rgb(0.45, 0.18, 0.55) + opacity(0.52); // Match color for both players

// Trajectory pen (smooth arc downcourt)
pen trajectoryPen = rgb(0.92, 0.40, 0.15) + linewidth(1.6pt);
pen trajectoryBasePen = white + linewidth(2.4pt);

// Tennis Net
pen netMeshPen    = white + opacity(0.96);
pen netTapePen    = white + linewidth(2.2pt);
pen postPen       = rgb(0.75, 0.75, 0.75) + linewidth(2.8pt);

// Arrow pen for double-headed indicators & labels
pen spanArrowPen  = black + linewidth(1.5pt);
pen labelPen      = black + fontsize(8pt);

// -------------------------------------------------------------
// Court Dimensions [0, W] x [0, L]
// -------------------------------------------------------------
real W = 10.0;    // Court width
real L = 24.0;    // Total length
real netY = 12.0; // Net position

// Alternating Lawn Stripes across Length of Court
int numStripes = 12;
real stripeWidth = L / numStripes;
for (int i = 0; i < numStripes; ++i) {
    real y1 = i * stripeWidth;
    real y2 = (i + 1) * stripeWidth;
    path3 stripe = (0, y1, 0) -- (W, y1, 0) -- (W, y2, 0) -- (0, y2, 0) -- cycle;
    pen sColor = (i % 2 == 0) ? grassDark : grassLight;
    draw(surface(stripe), sColor);
}

// -------------------------------------------------------------
// Court Markings (Lighter Green)
// -------------------------------------------------------------
// Outer boundary lines
draw((0, 0, 0.006) -- (W, 0, 0.006), linePen);       // Near Baseline
draw((0, L, 0.006) -- (W, L, 0.006), linePen);       // Far Baseline
draw((0, 0, 0.006) -- (0, L, 0.006), linePen);       // Left Sideline
draw((W, 0, 0.006) -- (W, L, 0.006), linePen);       // Right Sideline

// Service lines (6m from net)
draw((0, netY - 6, 0.006) -- (W, netY - 6, 0.006), thinLinePen);
draw((0, netY + 6, 0.006) -- (W, netY + 6, 0.006), thinLinePen);
draw((W/2, netY - 6, 0.006) -- (W/2, netY + 6, 0.006), thinLinePen);

// Baseline tick marks
draw((W/2, 0, 0.006) -- (W/2, 0.5, 0.006), linePen);
draw((W/2, L, 0.006) -- (W/2, L - 0.5, 0.006), linePen);

// -------------------------------------------------------------
// Tennis Net
// -------------------------------------------------------------
real netH_post = 1.05;
real netH_mid  = 0.914;

// Net Wall Surface
path3 netSurface = (0, netY, 0) -- (W, netY, 0) -- 
                   (W, netY, netH_post) -- (W/2, netY, netH_mid) -- 
                   (0, netY, netH_post) -- cycle;
draw(surface(netSurface), netMeshPen);

// Top tape profile & posts
draw((0, netY, netH_post) .. (W/2, netY, netH_mid) .. (W, netY, netH_post), netTapePen);
draw((0, netY, 0) -- (0, netY, netH_post), postPen);
draw((W, netY, 0) -- (W, netY, netH_post), postPen);

// -------------------------------------------------------------
// Shaded Defense Zones (Player Corridors)
// -------------------------------------------------------------
// Player 2 Zone: corridor [0.25, 1.25], from baseline to net
path3 cov2 = (0.25, 0, 0.005) -- (1.25, 0, 0.005) -- 
             (1.25, netY, 0.005) -- (0.25, netY, 0.005) -- cycle;
draw(surface(cov2), cov2Fill);
draw(cov2, borderPen + dotted);

// Player 1 Zone: corridor [2.50, 8.50], from baseline to net
path3 cov1 = (2.50, 0, 0.005) -- (8.50, 0, 0.005) -- 
             (8.50, netY, 0.005) -- (2.50, netY, 0.005) -- cycle;
draw(surface(cov1), cov1Fill);
draw(cov1, borderPen + dotted);

// -------------------------------------------------------------
// Defending Player Spans (y = -0.6)
// -------------------------------------------------------------
real spanY = -0.6; 

// Player 2 defending span [0.25, 1.25]
path3 p2SpanLine = (0.25, spanY, 0.01) -- (1.25, spanY, 0.01);
// draw(p2SpanLine, spanArrowPen, Arrows3(size=5pt));
// label("P2: [0.25, 1.25]", (0.75, spanY - 0.35, 0.01), labelPen);

// Player 1 defending span [2.50, 8.50]
path3 p1SpanLine = (2.50, spanY, 0.01) -- (8.50, spanY, 0.01);
// draw(p1SpanLine, spanArrowPen, Arrows3(size=5pt));
// label("P1: [2.50, 8.50]", (5.50, spanY - 0.35, 0.01), labelPen);

// -------------------------------------------------------------
// Serve Target Regions (1D horizontal solid arrow spans)
// -------------------------------------------------------------
real d = 2.0;
real aimX = 2.0; 
real targetY = 5.5; // Average target depth of service action

// 1. Primary Solid Target Arrow inside the court boundaries (y = 5.5)
path3 serveSpanInner = (aimX - d, targetY, 0.01) -- (aimX + d, targetY, 0.01);
draw(serveSpanInner, borderPen, Arrows3(size=6pt));

// 2. Duplicated Baseline Target Arrow (at 2x the distance of player arrows: y = -1.2)
real doubleSpanY = -1.2;
path3 serveSpanOuter = (aimX - d, doubleSpanY, 0.01) -- (aimX + d, doubleSpanY, 0.01);
// draw(serveSpanOuter, borderPen, Arrows3(size=6pt));
// label("Target: [0.00, 4.00]", (aimX, doubleSpanY - 0.35, 0.01), labelPen);

// -------------------------------------------------------------
// Three Serve Trajectories (Left, Center, Right)
// -------------------------------------------------------------
triple borisBall = (4.8, 23.5, 1.9);
// label("\includegraphics[height=1.5cm]{boris.png}", project((borisBall.x, borisBall.y, 0.0)), N);

// Target landing points adjusted to span all the way to the edges of the [0, 4] range
triple landLeft   = (0.0, targetY, 0.0);
triple landCenter = (2.0, targetY, 0.0);
triple landRight  = (4.0, targetY, 0.0);

// Trajectory 1: Left (to x = 0.0)
triple apexLeft = ((borisBall.x + landLeft.x) / 2, (borisBall.y + landLeft.y) / 2, 1.55);
path3 pathLeft  = borisBall .. apexLeft .. landLeft;
draw(pathLeft, trajectoryBasePen, Arrow3(size=7pt));
draw(pathLeft, trajectoryPen, Arrow3(size=7pt));

// Trajectory 2: Center (to x = 2.0)
triple apexCenter = ((borisBall.x + landCenter.x) / 2, (borisBall.y + landCenter.y) / 2, 1.6);
path3 pathCenter  = borisBall .. apexCenter .. landCenter;
draw(pathCenter, trajectoryBasePen, Arrow3(size=7pt));
draw(pathCenter, trajectoryPen, Arrow3(size=7pt));

// Trajectory 3: Right (to x = 4.0)
triple apexRight = ((borisBall.x + landRight.x) / 2, (borisBall.y + landRight.y) / 2, 1.55);
path3 pathRight  = borisBall .. apexRight .. landRight;
draw(pathRight, trajectoryBasePen, Arrow3(size=7pt));
draw(pathRight, trajectoryPen, Arrow3(size=7pt));

