#include "global.h"
#include "battle.h"
#include "random.h"
#include "overworld.h"
#include "field_specials.h"
#include "event_data.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"

// Despite having a variable to track it, the roamer is
// hard-coded to only ever be in map group 3
#define ROAMER_MAP_GROUP 3

enum
{
    MAP_GRP, // map group
    MAP_NUM, // map number
};

#define NUM_REGULAR_ROAMERS 3
#define NUM_SEVII_ROAMERS 2
#define FIRST_SEVII_ROAMER NUM_REGULAR_ROAMERS
#define NUM_ROAMERS (NUM_REGULAR_ROAMERS + NUM_SEVII_ROAMERS)
EWRAM_DATA u8 sLocationHistory[3][2] = {};
EWRAM_DATA u8 sRoamerLocation[NUM_ROAMERS][2] = {};
static EWRAM_DATA u8 sCurrentRoamer = 0;

static const u16 sRoamerSpecies[NUM_REGULAR_ROAMERS] = {
    SPECIES_ENTEI,
    SPECIES_SUICUNE,
    SPECIES_RAIKOU,
};

static const u16 sSeviiRoamerSpecies[NUM_SEVII_ROAMERS] = {
    SPECIES_LATIOS,
    SPECIES_LATIAS,
};

static const u16 sSeviiRoamerLocations[] = {
    MAP_ONE_ISLAND_KINDLE_ROAD,
    MAP_ONE_ISLAND_TREASURE_BEACH,
    MAP_TWO_ISLAND_CAPE_BRINK,
    MAP_THREE_ISLAND_BOND_BRIDGE,
    MAP_FIVE_ISLAND_RESORT_GORGEOUS,
    MAP_FIVE_ISLAND_WATER_LABYRINTH,
    MAP_FIVE_ISLAND_MEADOW,
    MAP_FIVE_ISLAND_MEMORIAL_PILLAR,
    MAP_SIX_ISLAND_OUTCAST_ISLAND,
    MAP_SIX_ISLAND_GREEN_PATH,
    MAP_SIX_ISLAND_WATER_PATH,
    MAP_SIX_ISLAND_RUIN_VALLEY,
    MAP_SEVEN_ISLAND_TRAINER_TOWER,
    MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE,
    MAP_SEVEN_ISLAND_SEVAULT_CANYON,
    MAP_SEVEN_ISLAND_TANOBY_RUINS,
};

static u8 GetSeviiRoamerLocationCount(void)
{
    if (FlagGet(FLAG_SYS_SEVII_MAP_4567))
        return ARRAY_COUNT(sSeviiRoamerLocations);
    return 4;
}

static bool8 AreSeviiRoamersAvailable(void)
{
    return FlagGet(FLAG_SYS_GAME_CLEAR)
        && (FlagGet(FLAG_SYS_SEVII_MAP_123) || FlagGet(FLAG_SYS_SEVII_MAP_4567));
}

static u16 GetRandomSeviiRoamerMap(u8 currentMapNum)
{
    u8 numLocations = GetSeviiRoamerLocationCount();
    u16 map;

    do
    {
        map = sSeviiRoamerLocations[Random() % numLocations];
    }
    while (MAP_NUM(map) == currentMapNum);

    return map;
}

static struct Roamer *GetRoamer(u8 roamer)
{
    if (roamer == 0)
        return &gSaveBlock1Ptr->roamer;
    return &gSaveBlock1Ptr->additionalRoamers[roamer - 1];
}

#define ___ MAP_NUM(MAP_UNDEFINED) // For empty spots in the location table

// Note: There are two potential softlocks that can occur with this table if its maps are
//       changed in particular ways. They can be avoided by ensuring the following:
//       - There must be at least 2 location sets that start with a different map,
//         i.e. every location set cannot start with the same map. This is because of
//         the while loop in RoamerMoveToOtherLocationSet.
//       - Each location set must have at least 3 unique maps. This is because of
//         the while loop in RoamerMove. In this loop the first map in the set is
//         ignored, and an additional map is ignored if the roamer was there recently.
//       - Additionally, while not a softlock, it's worth noting that if for any
//         map in the location table there is not a location set that starts with
//         that map then the roamer will be significantly less likely to move away
//         from that map when it lands there.
static const u8 sRoamerLocations[][7] = {
    {MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE21_NORTH), MAP_NUM(MAP_ROUTE22), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE22), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE4), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE3), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE24), ___, ___},
    {MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE24)},
    {MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE11), ___, ___},
    {MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE16), ___, ___},
    {MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE12), ___},
    {MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE24), ___, ___},
    {MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE8), MAP_NUM(MAP_ROUTE9), MAP_NUM(MAP_ROUTE12), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE11), MAP_NUM(MAP_ROUTE6), MAP_NUM(MAP_ROUTE12), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE12), MAP_NUM(MAP_ROUTE10), MAP_NUM(MAP_ROUTE11), MAP_NUM(MAP_ROUTE13), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE13), MAP_NUM(MAP_ROUTE12), MAP_NUM(MAP_ROUTE14), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE14), MAP_NUM(MAP_ROUTE13), MAP_NUM(MAP_ROUTE15), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE15), MAP_NUM(MAP_ROUTE14), MAP_NUM(MAP_ROUTE18), MAP_NUM(MAP_ROUTE19), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE16), MAP_NUM(MAP_ROUTE7), MAP_NUM(MAP_ROUTE17), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE17), MAP_NUM(MAP_ROUTE16), MAP_NUM(MAP_ROUTE18), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE18), MAP_NUM(MAP_ROUTE15), MAP_NUM(MAP_ROUTE17), MAP_NUM(MAP_ROUTE19), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE19), MAP_NUM(MAP_ROUTE15), MAP_NUM(MAP_ROUTE18), MAP_NUM(MAP_ROUTE20), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE20), MAP_NUM(MAP_ROUTE19), MAP_NUM(MAP_ROUTE21_NORTH), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE21_NORTH), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE20), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE22), MAP_NUM(MAP_ROUTE1), MAP_NUM(MAP_ROUTE2), MAP_NUM(MAP_ROUTE23), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE23), MAP_NUM(MAP_ROUTE22), MAP_NUM(MAP_ROUTE2), ___, ___, ___, ___},
    {MAP_NUM(MAP_ROUTE24), MAP_NUM(MAP_ROUTE4), MAP_NUM(MAP_ROUTE5), MAP_NUM(MAP_ROUTE9), ___, ___, ___},
    {MAP_NUM(MAP_ROUTE25), MAP_NUM(MAP_ROUTE24), MAP_NUM(MAP_ROUTE9), ___, ___, ___, ___},
    {___, ___, ___, ___, ___, ___, ___}
};

#undef ___
#define NUM_LOCATION_SETS (ARRAY_COUNT(sRoamerLocations) - 1)
#define NUM_LOCATIONS_PER_SET (ARRAY_COUNT(sRoamerLocations[0]))

static void CreateRoamer(u8 i, u16 species)
{
    struct Pokemon *mon = &gEnemyParty[0];
    struct Roamer *roamer = GetRoamer(i);

    CreateMon(mon, species, 50, USE_RANDOM_IVS, FALSE, 0, OT_ID_PLAYER_ID, 0);
    roamer->species = species;
    roamer->level = 50;
    roamer->status = 0;
    roamer->active = TRUE;
    roamer->ivs = GetMonData(mon, MON_DATA_IVS);
    roamer->personality = GetMonData(mon, MON_DATA_PERSONALITY);
    roamer->hp = GetMonData(mon, MON_DATA_MAX_HP);
    roamer->cool = GetMonData(mon, MON_DATA_COOL);
    roamer->beauty = GetMonData(mon, MON_DATA_BEAUTY);
    roamer->cute = GetMonData(mon, MON_DATA_CUTE);
    roamer->smart = GetMonData(mon, MON_DATA_SMART);
    roamer->tough = GetMonData(mon, MON_DATA_TOUGH);
    sRoamerLocation[i][MAP_GRP] = ROAMER_MAP_GROUP;
    sRoamerLocation[i][MAP_NUM] = sRoamerLocations[Random() % NUM_LOCATION_SETS][0];
}

static void InitializeMissingRoamers(void)
{
    u8 i;

    if (GetRoamer(0)->species == SPECIES_NONE)
        return;

    for (i = 1; i < NUM_REGULAR_ROAMERS; i++)
    {
        u8 speciesIndex;
        bool8 speciesExists;

        if (GetRoamer(i)->species != SPECIES_NONE)
            continue;

        for (speciesIndex = 0; speciesIndex < NUM_REGULAR_ROAMERS; speciesIndex++)
        {
            u8 j;

            speciesExists = FALSE;
            for (j = 0; j < NUM_REGULAR_ROAMERS; j++)
            {
                if (GetRoamer(j)->species == sRoamerSpecies[speciesIndex])
                {
                    speciesExists = TRUE;
                    break;
                }
            }

            if (!speciesExists)
                break;
        }

        if (speciesIndex < NUM_REGULAR_ROAMERS)
            CreateRoamer(i, sRoamerSpecies[speciesIndex]);
    }
}

static void InitializeSeviiRoamers(void)
{
    u8 firstRoamer;
    u8 i;

    if (FlagGet(FLAG_SEVII_ROAMERS_INITIALIZED) || !AreSeviiRoamersAvailable())
        return;

    for (i = 0; i < NUM_SEVII_ROAMERS; ++i)
    {
        u8 roamerId = FIRST_SEVII_ROAMER + i;

        CreateRoamer(roamerId, sSeviiRoamerSpecies[i]);
        GetRoamer(roamerId)->active = FALSE;
        sRoamerLocation[roamerId][MAP_GRP] = MAP_GROUP(sSeviiRoamerLocations[0]);
        sRoamerLocation[roamerId][MAP_NUM] = MAP_NUM(GetRandomSeviiRoamerMap(
            gSaveBlock1Ptr->location.mapNum));
    }

    firstRoamer = gSaveBlock2Ptr->playerGender == MALE
                ? FIRST_SEVII_ROAMER
                : FIRST_SEVII_ROAMER + 1;
    GetRoamer(firstRoamer)->active = TRUE;
    FlagSet(FLAG_SEVII_ROAMERS_INITIALIZED);
}

void ClearRoamerData(void)
{
    u32 i;
    u32 roamer;

    for (roamer = 0; roamer < NUM_ROAMERS; roamer++)
    {
        *GetRoamer(roamer) = (struct Roamer){};
        sRoamerLocation[roamer][MAP_GRP] = 0;
        sRoamerLocation[roamer][MAP_NUM] = 0;
    }
    sCurrentRoamer = 0;
    for (i = 0; i < ARRAY_COUNT(sLocationHistory); i++)
    {
        sLocationHistory[i][MAP_GRP] = 0;
        sLocationHistory[i][MAP_NUM] = 0;
    }
    FlagClear(FLAG_SEVII_ROAMERS_INITIALIZED);
}

void CreateInitialRoamerMon(void)
{
    u8 i;

    for (i = 0; i < NUM_REGULAR_ROAMERS; i++)
        CreateRoamer(i, sRoamerSpecies[i]);
}

void InitRoamer(void)
{
    ClearRoamerData();
    CreateInitialRoamerMon();
}

void UpdateLocationHistoryForRoamer(void)
{
    sLocationHistory[2][MAP_GRP] = sLocationHistory[1][MAP_GRP];
    sLocationHistory[2][MAP_NUM] = sLocationHistory[1][MAP_NUM];

    sLocationHistory[1][MAP_GRP] = sLocationHistory[0][MAP_GRP];
    sLocationHistory[1][MAP_NUM] = sLocationHistory[0][MAP_NUM];

    sLocationHistory[0][MAP_GRP] = gSaveBlock1Ptr->location.mapGroup;
    sLocationHistory[0][MAP_NUM] = gSaveBlock1Ptr->location.mapNum;
}

void RoamerMoveToOtherLocationSet(void)
{
    u8 i;

    InitializeMissingRoamers();
    InitializeSeviiRoamers();

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        u16 map;
        u8 mapNum;

        if (!GetRoamer(i)->active)
            continue;

        if (i >= FIRST_SEVII_ROAMER)
        {
            map = GetRandomSeviiRoamerMap(sRoamerLocation[i][MAP_NUM]);
            sRoamerLocation[i][MAP_GRP] = MAP_GROUP(map);
            sRoamerLocation[i][MAP_NUM] = MAP_NUM(map);
            continue;
        }

        sRoamerLocation[i][MAP_GRP] = ROAMER_MAP_GROUP;
        // Choose a location set that starts with a map different from the current map.
        do
        {
            mapNum = sRoamerLocations[Random() % NUM_LOCATION_SETS][0];
        }
        while (sRoamerLocation[i][MAP_NUM] == mapNum);
        sRoamerLocation[i][MAP_NUM] = mapNum;
    }
}


void RoamerMove(void)
{
    u8 i;

    InitializeMissingRoamers();
    InitializeSeviiRoamers();

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        u8 locSet = 0;
        struct Roamer *roamer = GetRoamer(i);

        if (!roamer->active)
            continue;

        if (i >= FIRST_SEVII_ROAMER)
        {
            u16 map = GetRandomSeviiRoamerMap(sRoamerLocation[i][MAP_NUM]);

            sRoamerLocation[i][MAP_GRP] = MAP_GROUP(map);
            sRoamerLocation[i][MAP_NUM] = MAP_NUM(map);
            continue;
        }

        if ((Random() % 16) == 0)
        {
            do
            {
                u8 mapNum = sRoamerLocations[Random() % NUM_LOCATION_SETS][0];
                if (sRoamerLocation[i][MAP_NUM] != mapNum)
                {
                    sRoamerLocation[i][MAP_NUM] = mapNum;
                    break;
                }
            }
            while (TRUE);
            continue;
        }

        while (locSet < NUM_LOCATION_SETS)
        {
            if (sRoamerLocation[i][MAP_NUM] == sRoamerLocations[locSet][0])
            {
                u8 mapNum;
                do
                {
                    mapNum = sRoamerLocations[locSet][(Random() % (NUM_LOCATIONS_PER_SET - 1)) + 1];
                }
                while ((sLocationHistory[2][MAP_GRP] == ROAMER_MAP_GROUP
                     && sLocationHistory[2][MAP_NUM] == mapNum)
                     || mapNum == MAP_NUM(MAP_UNDEFINED));
                sRoamerLocation[i][MAP_NUM] = mapNum;
                break;
            }
            locSet++;
        }
    }
}

bool8 IsRoamerAt(u8 mapGroup, u8 mapNum)
{
    u8 i;

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (i >= FIRST_SEVII_ROAMER && !AreSeviiRoamersAvailable())
            continue;
        if (GetRoamer(i)->active
         && mapGroup == sRoamerLocation[i][MAP_GRP]
         && mapNum == sRoamerLocation[i][MAP_NUM])
            return TRUE;
    }
    return FALSE;
}

void CreateRoamerMonInstance(void)
{
    u32 status;
    struct Pokemon *mon = &gEnemyParty[0];
    struct Roamer *roamer = GetRoamer(sCurrentRoamer);

    ZeroEnemyPartyMons();
    CreateMonWithIVsPersonality(mon, roamer->species, roamer->level, roamer->ivs, roamer->personality);
// The roamer's status field is u8, but SetMonData expects status to be u32, so will set the roamer's status
// using the status field and the following 3 bytes (cool, beauty, and cute).
#ifdef BUGFIX
    status = roamer->status;
    SetMonData(mon, MON_DATA_STATUS, &status);
#else
    SetMonData(mon, MON_DATA_STATUS, &roamer->status);
#endif
    SetMonData(mon, MON_DATA_HP, &roamer->hp);
    SetMonData(mon, MON_DATA_COOL, &roamer->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &roamer->beauty);
    SetMonData(mon, MON_DATA_CUTE, &roamer->cute);
    SetMonData(mon, MON_DATA_SMART, &roamer->smart);
    SetMonData(mon, MON_DATA_TOUGH, &roamer->tough);
}

bool8 TryStartRoamerEncounter(void)
{
    u8 candidates[NUM_ROAMERS];
    u8 numCandidates = 0;
    u8 i;

    InitializeSeviiRoamers();

    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (i >= FIRST_SEVII_ROAMER && !AreSeviiRoamersAvailable())
            continue;
        if (GetRoamer(i)->active
         && sRoamerLocation[i][MAP_GRP] == gSaveBlock1Ptr->location.mapGroup
         && sRoamerLocation[i][MAP_NUM] == gSaveBlock1Ptr->location.mapNum)
            candidates[numCandidates++] = i;
    }
    if (numCandidates == 0 || (Random() % 4) != 0)
        return FALSE;

    sCurrentRoamer = candidates[Random() % numCandidates];
    CreateRoamerMonInstance();
    return TRUE;
}

void UpdateRoamerHPStatus(struct Pokemon *mon)
{
    struct Roamer *roamer = GetRoamer(sCurrentRoamer);

    roamer->hp = GetMonData(mon, MON_DATA_HP);
    roamer->status = GetMonData(mon, MON_DATA_STATUS);

    if (sCurrentRoamer >= FIRST_SEVII_ROAMER)
    {
        u16 map = GetRandomSeviiRoamerMap(gSaveBlock1Ptr->location.mapNum);

        sRoamerLocation[sCurrentRoamer][MAP_GRP] = MAP_GROUP(map);
        sRoamerLocation[sCurrentRoamer][MAP_NUM] = MAP_NUM(map);
        return;
    }

    sRoamerLocation[sCurrentRoamer][MAP_GRP] = ROAMER_MAP_GROUP;
    do
    {
        sRoamerLocation[sCurrentRoamer][MAP_NUM] = sRoamerLocations[Random() % NUM_LOCATION_SETS][0];
    }
    while (sRoamerLocation[sCurrentRoamer][MAP_NUM] == gSaveBlock1Ptr->location.mapNum);
}

void SetRoamerInactive(void)
{
    struct Roamer *roamer = GetRoamer(sCurrentRoamer);

    roamer->active = FALSE;
    if (sCurrentRoamer >= FIRST_SEVII_ROAMER)
    {
        u8 otherRoamer = FIRST_SEVII_ROAMER
                       + ((sCurrentRoamer - FIRST_SEVII_ROAMER) ^ 1);

        if (gBattleOutcome == B_OUTCOME_CAUGHT)
            roamer->species = SPECIES_NONE;

        if (GetRoamer(otherRoamer)->species != SPECIES_NONE)
            GetRoamer(otherRoamer)->active = TRUE;
    }
}

void RestoreSeviiRoamersAfterEliteFour(void)
{
    u8 i;

    if (!FlagGet(FLAG_SEVII_ROAMERS_INITIALIZED) || !AreSeviiRoamersAvailable())
        return;

    for (i = FIRST_SEVII_ROAMER; i < NUM_ROAMERS; ++i)
    {
        struct Roamer *roamer = GetRoamer(i);

        if (roamer->species != SPECIES_NONE && roamer->hp == 0)
        {
            struct Pokemon mon;
            u8 otherRoamer = FIRST_SEVII_ROAMER
                           + ((i - FIRST_SEVII_ROAMER) ^ 1);

            CreateMonWithIVsPersonality(&mon, roamer->species, roamer->level,
                                       roamer->ivs, roamer->personality);
            roamer->hp = GetMonData(&mon, MON_DATA_MAX_HP);
            roamer->status = 0;
            roamer->active = TRUE;
            GetRoamer(otherRoamer)->active = FALSE;
            sRoamerLocation[i][MAP_GRP] = MAP_GROUP(sSeviiRoamerLocations[0]);
            sRoamerLocation[i][MAP_NUM] = MAP_NUM(GetRandomSeviiRoamerMap(
                gSaveBlock1Ptr->location.mapNum));
            break;
        }
    }
}

u8 GetCurrentRoamerLevel(void)
{
    return GetRoamer(sCurrentRoamer)->level;
}

void GetRoamerLocation(u8 *mapGroup, u8 *mapNum)
{
    *mapGroup = sRoamerLocation[sCurrentRoamer][MAP_GRP];
    *mapNum = sRoamerLocation[sCurrentRoamer][MAP_NUM];
}

u16 GetRoamerLocationMapSectionId(u16 species)
{
    u8 i;

    if (!AreSeviiRoamersAvailable())
        return MAPSEC_NONE;
    InitializeSeviiRoamers();
    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (GetRoamer(i)->active && GetRoamer(i)->species == species)
            return Overworld_GetMapHeaderByGroupAndId(sRoamerLocation[i][MAP_GRP], sRoamerLocation[i][MAP_NUM])->regionMapSectionId;
    }
    return MAPSEC_NONE;
}
