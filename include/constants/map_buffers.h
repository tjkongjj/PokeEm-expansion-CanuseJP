#ifndef GUARD_CONSTANTS_MAP_BUFFERS_H
#define GUARD_CONSTANTS_MAP_BUFFERS_H

// 10240 = vanilla size. The frontier base had shrunk this to 8192 to save
// EWRAM, which made the largest Hoenn layouts (Route 111/119, the 80x80 sea
// routes and their underwater maps) unloadable. Restored for the Hoenn map
// restoration; the +4 KB of EWRAM is paid for by shrinking HEAP_SIZE by the
// same amount (measured heap peak: 99,840 of 115,968 bytes).
#define MAX_MAP_DATA_SIZE 10240
#define MAP_OFFSET 7
#define MAP_OFFSET_W (MAP_OFFSET * 2 + 1)
#define MAP_OFFSET_H (MAP_OFFSET * 2)

#endif
