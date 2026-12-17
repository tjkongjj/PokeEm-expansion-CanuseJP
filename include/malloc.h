#ifndef GUARD_ALLOC_H
#define GUARD_ALLOC_H


#define FREE_AND_SET_NULL(ptr)          \
do {                                    \
    Free(ptr);                          \
    ptr = NULL;                         \
} while (0)

#define TRY_FREE_AND_SET_NULL(ptr) if (ptr != NULL) FREE_AND_SET_NULL(ptr)

#define MALLOC_SYSTEM_ID 0xA3A3

struct MemBlock
{
    // Whether this block is currently allocated.
    u16 allocated:1;

    u16 unused_00:4;

    // High 11 bits of location pointer.
    u16 locationHi:11;

    // Magic number used for error checking. Should equal MALLOC_SYSTEM_ID.
    u16 magic;

    // Size of the block (not including this header struct).
    u32 size:18;

    // Low 14 bits of location pointer.
    u32 locationLo:14;

    // Previous block pointer. Equals sHeapStart if this is the first block.
    struct MemBlock *prev;

    // Next block pointer. Equals sHeapStart if this is the last block.
    struct MemBlock *next;

    // Data in the memory block. (Arrays of length 0 are a GNU extension.)
    u8 data[0];
};

#define HEAP_SIZE 0x1B500 // 0x1C500 - 0x1000: 4 KB originally moved to MAX_MAP_DATA_SIZE (heap peak measured at 99,840 bytes). MAX_MAP_DATA_SIZE has since shrunk to 9000, but the freed EWRAM is kept as headroom rather than returned to the heap.
extern u8 gHeap[HEAP_SIZE];

#if TESTING || !defined(NDEBUG)

#define Alloc(size) Alloc_(size, __FILE__ ":" STR(__LINE__))
#define AllocUnchecked(size) AllocUnchecked_(size, __FILE__ ":" STR(__LINE__))

#define AllocZeroed(size) AllocZeroed_(size, __FILE__ ":" STR(__LINE__))
#define AllocZeroedUnchecked(size) AllocZeroedUnchecked_(size, __FILE__ ":" STR(__LINE__))

#else

#define Alloc(size) Alloc_(size, NULL)
#define AllocUnchecked(size) AllocUnchecked_(size, NULL)
#define AllocZeroed(size) AllocZeroed_(size, NULL)
#define AllocZeroedUnchecked(size) AllocZeroedUnchecked_(size, NULL)

#endif

void *Alloc_(u32 size, const char *location);
void *AllocUnchecked_(u32 size, const char *location);
void *AllocZeroed_(u32 size, const char *location);
void *AllocZeroedUnchecked_(u32 size, const char *location);
void Free(void *pointer);
void InitHeap(void *heapStart, u32 heapSize);
void PrintHeap(void);

const struct MemBlock *HeapHead(void);
const char *MemBlockLocation(const struct MemBlock *block);

// TEMPDBG (Pokedex AREA crash hunt, 2026-12-17): walks the heap block
// list and fatalf()s with the checkpoint name if it is corrupt.
// Remove together with all TEMPDBG call sites once the cause is found.
void DebugHeapCheck(const char *where);

#endif // GUARD_ALLOC_H
