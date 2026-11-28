/* SPDX-License-Identifier: MIT
 *
 * xpctl_layout_place: what dragging a monitor in the control panel does.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "xpctl.h"

static xpctl_layout
mon(const char *name, int w, int h, int x, int y)
{
    xpctl_layout l = { .enabled = true, .width = w, .height = h, .x = x, .y = y };
    snprintf(l.name, sizeof(l.name), "%s", name);
    return l;
}

int
main(void)
{
    /* dropped near the right edge of the other: snaps to it */
    xpctl_layout a[2] = { mon("DP-1", 1920, 1080, 0, 0), mon("HDMI-1", 1280, 1024, 0, 0) };
    xpctl_layout_place(a, 2, 1, 1950, 20, 50);
    assert(a[1].x == 1920 && a[1].y == 0);          /* right of it, tops lined up */
    assert(a[0].x == 0 && a[0].y == 0);

    /* bottoms lined up */
    xpctl_layout_place(a, 2, 1, 1910, 70, 50);
    assert(a[1].x == 1920 && a[1].y == 1080 - 1024);

    /* away from the other: moved against its nearest side, keeping its
       height (300 is still beside it) */
    xpctl_layout_place(a, 2, 1, 2500, 30, 10);
    assert(a[1].x == 1920 && a[1].y == 30);
    /* slid no further than lined up with an end: bottoms lined up */
    xpctl_layout_place(a, 2, 1, 2500, 300, 10);
    assert(a[1].x == 1920 && a[1].y == 1080 - 1024);
    /* far below and right: below it, right edges lined up */
    xpctl_layout_place(a, 2, 1, 2500, 3000, 10);
    assert(a[1].x == 1920 - 1280 && a[1].y == 1080);
    /* only a corner in common is not touching */
    int sx, sy;
    xpctl_layout_snap(a, 2, 1, 1920, 1080, 0, &sx, &sy);
    assert(!(sx == 1920 && sy == 1080));

    /* left of the other: the layout shifts to start at 0,0 */
    xpctl_layout_place(a, 2, 1, -1300, 10, 50);
    assert(a[1].x == 0 && a[1].y == 0);
    assert(a[0].x == 1280 && a[0].y == 0);

    /* above, left edges lined up */
    xpctl_layout b[2] = { mon("A", 1920, 1080, 0, 0), mon("B", 1920, 1080, 1920, 0) };
    xpctl_layout_place(b, 2, 1, 20, -1100, 50);
    assert(b[1].x == 0 && b[1].y == 0);
    assert(b[0].x == 0 && b[0].y == 1080);

    /* a rotated monitor takes its turned size */
    xpctl_layout c[2] = { mon("A", 1920, 1080, 0, 0), mon("P", 1920, 1080, 0, 0) };
    c[1].rotation = 90;
    int w, h;
    xpctl_layout_size(&c[1], &w, &h);
    assert(w == 1080 && h == 1920);
    xpctl_layout_place(c, 2, 1, -1070, 0, 50);       /* left of A */
    assert(c[1].x == 0 && c[0].x == 1080);

    /* disabled outputs neither snap nor move */
    xpctl_layout d[3] = { mon("A", 1920, 1080, 0, 0), mon("B", 1920, 1080, 0, 0),
                          mon("OFF", 800, 600, 5000, 5000) };
    d[2].enabled = false;
    xpctl_layout_place(d, 3, 1, 1925, 0, 50);
    assert(d[1].x == 1920 && d[2].x == 5000 && d[2].y == 5000);

    /* one monitor: back at 0,0 wherever it is dropped */
    xpctl_layout e[1] = { mon("A", 1920, 1080, 0, 0) };
    xpctl_layout_place(e, 1, 0, 300, 200, 50);
    assert(e[0].x == 0 && e[0].y == 0);

    /* extend: primary first, then left to right, tops lined up */
    xpctl_layout f[3] = { mon("HDMI-2", 1920, 1080, 0, 0), mon("DP-4", 2560, 1440, 0, 0),
                          mon("OFF", 800, 600, 9, 9) };
    f[1].primary = true;
    f[2].enabled = false;
    assert(!xpctl_layout_mirrored(f, 3));       /* same place, other sizes */
    xpctl_layout g[2] = { mon("A", 1920, 1080, 0, 0), mon("B", 1920, 1080, 0, 0) };
    assert(xpctl_layout_mirrored(g, 2));
    xpctl_layout_extend(f, 3);
    assert(f[1].x == 0 && f[0].x == 2560 && f[0].y == 0);
    assert(f[2].x == 9);                        /* off: untouched */
    assert(!xpctl_layout_mirrored(f, 3));
    /* one display is not "mirrored" */
    assert(!xpctl_layout_mirrored(e, 1));

    puts("layout: ok");
    return 0;
}
