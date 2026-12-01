#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);

static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    // Sections belonging to other regions are listed explicitly. They are
    // appended at the end of region_map_sections.json, outside the
    // Kanto/Hoenn ranges below. To make another place part of a region,
    // append its section there and add a case for it here.
    switch (sectionId)
    {
    case MAPSEC_JOHTO_AREA:
        return REGION_JOHTO;
    case MAPSEC_SINNOH_AREA:
        return REGION_SINNOH;
    case MAPSEC_UNOVA_AREA:
        return REGION_UNOVA;
    case MAPSEC_KALOS_AREA:
        return REGION_KALOS;
    case MAPSEC_ALOLA_AREA:
        return REGION_ALOLA;
    case MAPSEC_GALAR_AREA:
        return REGION_GALAR;
    case MAPSEC_HISUI_AREA:
        return REGION_HISUI;
    case MAPSEC_PALDEA_AREA:
        return REGION_PALDEA;
    case MAPSEC_ROUTE_109_ALOLA:
        return REGION_ALOLA;
    default:
        break;
    }
    if (sectionId >= KANTO_MAPSEC_START && sectionId < MAPSEC_SPECIAL_AREA)
        return REGION_KANTO;
    return REGION_HOENN;
}

static inline enum Region GetCurrentRegion(void)
{
    return GetRegionForSectionId(gMapHeader.regionMapSectionId);
}

#endif // GUARD_REGIONS_H
