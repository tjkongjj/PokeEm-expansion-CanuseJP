#include "global.h"
#include "battle.h"
#include "party_menu.h"
#include "pokemon.h"
#include "test/test.h"

#define TEST_MENU_DIR_DOWN     1
#define TEST_MENU_DIR_UP      -1
#define TEST_MENU_DIR_RIGHT    2
#define TEST_MENU_DIR_LEFT    -2

static void SetTestPartySize(enum BattleTrainer trainer, u8 partySize)
{
    for (u32 i = 0; i < PARTY_SIZE; i++)
        ZeroMonData(&gParties[trainer][i]);

    for (u32 i = 0; i < partySize; i++)
        CreateMon(&gParties[trainer][i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PRESET(0));

    gPartiesCount[trainer] = partySize;
}

TEST("Full multi partner party menu stops down navigation at partner party count")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    SetTestPartySize(B_TRAINER_PARTNER, 2);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, FALSE, 0), PARTY_SIZE + 1);
}

TEST("Full multi partner party menu moves down within the same column")
{
    SetTestPartySize(B_TRAINER_PLAYER, 2);
    SetTestPartySize(B_TRAINER_PARTNER, PARTY_SIZE);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, FALSE, 0), 3);
}

TEST("Party menu grid moves right and left between columns")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    gPartyMenu.layout = PARTY_LAYOUT_SINGLE;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(0, TEST_MENU_DIR_RIGHT, FALSE, 0), 1);
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_LEFT, FALSE, 0), 0);
    // Left from the left column does not wrap to another row
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(2, TEST_MENU_DIR_LEFT, FALSE, 0), 2);
}

TEST("Party menu grid moves down and up within a column")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    gPartyMenu.layout = PARTY_LAYOUT_SINGLE;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(0, TEST_MENU_DIR_DOWN, FALSE, 0), 2);
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(2, TEST_MENU_DIR_UP, FALSE, 0), 0);
    // Down from the bottom row leaves the grid for the Cancel button
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(5, TEST_MENU_DIR_DOWN, FALSE, 0), PARTY_SIZE + 1);
    // Up from the top row wraps around to the Cancel button
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(0, TEST_MENU_DIR_UP, FALSE, 0), PARTY_SIZE + 1);
}

TEST("Party menu grid skips empty slots when moving down a column")
{
    SetTestPartySize(B_TRAINER_PLAYER, 3);
    gPartyMenu.layout = PARTY_LAYOUT_SINGLE;

    // Slots 3 and 5 are empty, so down from slot 1 leaves the grid
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, FALSE, 0), PARTY_SIZE + 1);
    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(1, TEST_MENU_DIR_DOWN, TRUE, 0), PARTY_SIZE);
}

TEST("Party menu grid left from confirm goes to the last occupied slot")
{
    SetTestPartySize(B_TRAINER_PLAYER, 2);
    gPartyMenu.layout = PARTY_LAYOUT_SINGLE;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(PARTY_SIZE, TEST_MENU_DIR_LEFT, TRUE, 0), 1);
}

TEST("Full multi partner party menu wraps cancel up to partner party count")
{
    SetTestPartySize(B_TRAINER_PLAYER, PARTY_SIZE);
    SetTestPartySize(B_TRAINER_PARTNER, 2);
    gPartyMenu.layout = PARTY_LAYOUT_MULTI_FULL_PARTNER;

    EXPECT_EQ(Test_UpdatePartySelectionSingleLayout(PARTY_SIZE + 1, TEST_MENU_DIR_UP, FALSE, 0), 1);
}
