#include "global.h"
#include "roamer.h"
#include "pokemon.h"
#include "overworld.h"
#include "random.h"

static u8 sRoamerLocation[NUM_ROAMERS][2];

void ClearRoamers(void)
{
    int i;
    for (i = 0; i < NUM_ROAMERS; i++)
    {
        memset(ROAMER(i), 0, sizeof(struct Roamer));
        sRoamerLocation[i][MAP_GRP] = 0;
        sRoamerLocation[i][MAP_NUM] = 0;
    }
}

void CreateRoamer(u8 index, u16 species, u8 level)
{
    ROAMER(index)->ivs = GetMonData(&gEnemyParty[0], MON_DATA_IVS);
    ROAMER(index)->personality = GetMonData(&gEnemyParty[0], MON_DATA_PERSONALITY);
    ROAMER(index)->species = species;
    ROAMER(index)->level = level;
    ROAMER(index)->statusA = 0;
    ROAMER(index)->statusB = 0;
    ROAMER(index)->hp = GetMonData(&gEnemyParty[0], MON_DATA_MAX_HP);
    ROAMER(index)->cool = GetMonData(&gEnemyParty[0], MON_DATA_COOL);
    ROAMER(index)->beauty = GetMonData(&gEnemyParty[0], MON_DATA_BEAUTY);
    ROAMER(index)->cute = GetMonData(&gEnemyParty[0], MON_DATA_CUTE);
    ROAMER(index)->smart = GetMonData(&gEnemyParty[0], MON_DATA_SMART);
    ROAMER(index)->tough = GetMonData(&gEnemyParty[0], MON_DATA_TOUGH);
    ROAMER(index)->shiny = GetMonData(&gEnemyParty[0], MON_DATA_IS_SHINY);
    ROAMER(index)->active = TRUE;

    // Place roamer in a random starting location
    sRoamerLocation[index][MAP_GRP] = Random() % NUM_MAP_GROUPS;
    sRoamerLocation[index][MAP_NUM] = Random() % 0xFF; // adjust range
}

s8 GetFirstInactiveRoamerIndex(void)
{
    int i;
    for (i = 0; i < NUM_ROAMERS; i++)
    {
        if (!ROAMER(i)->active)
            return i;
    }
    return -1;
}

void RoamerMoveToOtherLocationSet(u8 roamerIndex)
{
    if (!ROAMER(roamerIndex)->active)
        return;

    sRoamerLocation[roamerIndex][MAP_GRP] = Random() % NUM_MAP_GROUPS;
    sRoamerLocation[roamerIndex][MAP_NUM] = Random() % 0xFF;
}

void RoamerMove(u8 roamerIndex)
{
    if (!ROAMER(roamerIndex)->active)
        return;

    // Could implement adjacency rules here
    RoamerMoveToOtherLocationSet(roamerIndex);
}

bool8 IsRoamerAt(u8 roamerIndex, u8 mapGroup, u8 mapNum)
{
    if (ROAMER(roamerIndex)->active
        && mapGroup == sRoamerLocation[roamerIndex][MAP_GRP]
        && mapNum == sRoamerLocation[roamerIndex][MAP_NUM])
    {
        return TRUE;
    }
    return FALSE;
}

void CreateRoamerMonInstance(u8 roamerIndex, struct Pokemon *mon)
{
    if (!ROAMER(roamerIndex)->active)
        return;

    u32 status = ROAMER(roamerIndex)->statusA + (ROAMER(roamerIndex)->statusB << 8);

    CreateMonWithIVsPersonality(mon,
        ROAMER(roamerIndex)->species,
        ROAMER(roamerIndex)->level,
        ROAMER(roamerIndex)->ivs,
        ROAMER(roamerIndex)->personality);

    SetMonData(mon, MON_DATA_HP, &ROAMER(roamerIndex)->hp);
    SetMonData(mon, MON_DATA_COOL, &ROAMER(roamerIndex)->cool);
    SetMonData(mon, MON_DATA_BEAUTY, &ROAMER(roamerIndex)->beauty);
    SetMonData(mon, MON_DATA_CUTE, &ROAMER(roamerIndex)->cute);
    SetMonData(mon, MON_DATA_SMART, &ROAMER(roamerIndex)->smart);
    SetMonData(mon, MON_DATA_TOUGH, &ROAMER(roamerIndex)->tough);
    SetMonData(mon, MON_DATA_IS_SHINY, &ROAMER(roamerIndex)->shiny);
    SetMonData(mon, MON_DATA_STATUS, &status);
}

void UpdateRoamerHPStatus(u8 roamerIndex, struct Pokemon *mon, u32 status)
{
    ROAMER(roamerIndex)->hp = GetMonData(mon, MON_DATA_HP);
    ROAMER(roamerIndex)->statusA = status;
    ROAMER(roamerIndex)->statusB = status >> 8;
}

void SetRoamerInactive(u8 roamerIndex)
{
    ROAMER(roamerIndex)->active = FALSE;
}
