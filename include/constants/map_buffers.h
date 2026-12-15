#ifndef GUARD_CONSTANTS_MAP_BUFFERS_H
#define GUARD_CONSTANTS_MAP_BUFFERS_H

// Vanilla size is 10240. The frontier base had shrunk this to 8192 to save
// EWRAM, which made the largest Hoenn layouts (Route 111/119, the 80x80 sea
// routes and their underwater maps) unloadable, so it was restored to 10240
// for the Hoenn map restoration (paid for by shrinking HEAP_SIZE by 4 KB).
// Shrunk again to 9000 on 2026-12-15 to reclaim EWRAM: the largest layouts
// are the 80x80 sea routes, needing (80 + MAP_OFFSET_W) * (80 + MAP_OFFSET_H)
// = 95 * 94 = 8930 entries, so 9000 covers every current layout (verified
// against data/layouts and data/layouts_unused) and frees 2480 bytes.
// Trade-off: no future map larger than that envelope can be added; new areas
// are planned as smaller maps linked by warps. MapLayoutFitsBuffer asserts
// at load time if a layout ever exceeds this.
#define MAX_MAP_DATA_SIZE 9000
#define MAP_OFFSET 7
#define MAP_OFFSET_W (MAP_OFFSET * 2 + 1)
#define MAP_OFFSET_H (MAP_OFFSET * 2)

#endif
