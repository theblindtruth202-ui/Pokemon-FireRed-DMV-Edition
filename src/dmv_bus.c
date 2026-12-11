#include "global.h"
#include "event_data.h"
#include "field_fadetransition.h"
#include "gflib.h"
#include "list_menu.h"
#include "menu.h"
#include "menu_indicators.h"
#include "overworld.h"
#include "script.h"
#include "task.h"
#include "new_menu_helpers.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/songs.h"
#include "constants/vars.h"

#define BUS_CANCEL 127
#define BUS_MENU_ROWS 6

struct DmvBusStop
{
    const u8 name[19];
    u16 map;
    u16 visitFlag;
    u8 x;
    u8 y;
    bool8 isIsland;
};

#define BUS_STOP(mapName, displayName, arrivalX, signY, island) \
    { _(displayName), MAP_##mapName, FLAG_WORLD_MAP_##mapName, arrivalX, (signY) + 1, island }

// Arrival is one tile south of each bus stop sign.
static const struct DmvBusStop sBusStops[] =
{
    BUS_STOP(PALLET_TOWN, "Anacostia", 7, 12, FALSE),
    BUS_STOP(VIRIDIAN_CITY, "Congress Heights", 26, 31, FALSE),
    BUS_STOP(PEWTER_CITY, "Brookland", 16, 29, FALSE),
    BUS_STOP(CERULEAN_CITY, "Takoma", 20, 21, FALSE),
    BUS_STOP(VERMILION_CITY, "Navy Yard", 21, 7, FALSE),
    BUS_STOP(LAVENDER_TOWN, "Deanwood", 6, 8, FALSE),
    BUS_STOP(CELADON_CITY, "U Street", 42, 12, FALSE),
    BUS_STOP(FUCHSIA_CITY, "Oxon Hill", 25, 36, FALSE),
    BUS_STOP(CINNABAR_ISLAND, "National Harbor", 17, 12, FALSE),
    BUS_STOP(SAFFRON_CITY, "Clarendon", 22, 39, FALSE),
    BUS_STOP(INDIGO_PLATEAU_EXTERIOR, "Capitol Hill", 9, 10, FALSE),
    BUS_STOP(ONE_ISLAND, "One Island", 10, 12, TRUE),
    BUS_STOP(TWO_ISLAND, "Two Island", 21, 11, TRUE),
    BUS_STOP(THREE_ISLAND, "Three Island", 10, 30, TRUE),
    BUS_STOP(FOUR_ISLAND, "Four Island", 19, 22, TRUE),
    BUS_STOP(FIVE_ISLAND, "Five Island", 16, 7, TRUE),
    BUS_STOP(SIX_ISLAND, "Six Island", 12, 13, TRUE),
    BUS_STOP(SEVEN_ISLAND, "Seven Island", 15, 9, TRUE),
};

#undef BUS_STOP

static const u8 sBusCancelText[] = _("Cancel");

static EWRAM_DATA struct ListMenuItem *sBusMenuItems = NULL;
static EWRAM_DATA u16 sBusScrollOffset = 0;

enum
{
    BUS_TASK_WINDOW,
    BUS_TASK_LIST,
    BUS_TASK_ARROWS
};

static u16 GetCurrentBusStop(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(sBusStops); i++)
    {
        if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(sBusStops[i].map)
         && gSaveBlock1Ptr->location.mapNum == MAP_NUM(sBusStops[i].map))
            break;
    }
    return i;
}

static bool8 CanRideBus(u16 origin, u16 destination)
{
    if (origin >= ARRAY_COUNT(sBusStops)
     || destination >= ARRAY_COUNT(sBusStops)
     || origin == destination
     || !FlagGet(sBusStops[destination].visitFlag))
        return FALSE;

    // The first Sevii trip ends with a scripted ferry return led by Bill.
    if (sBusStops[origin].isIsland != sBusStops[destination].isIsland
     && VarGet(VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F) < 3)
        return FALSE;

    return TRUE;
}

static void BusMenuCursorMoved(s32 itemIndex, bool8 onInit, struct ListMenu *listMenu)
{
    if (!onInit)
        PlaySE(SE_SELECT);
}

static void Task_BusMenuInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s32 selection = ListMenu_ProcessInput(data[BUS_TASK_LIST]);

    if (selection == LIST_NOTHING_CHOSEN)
    {
        ListMenuGetScrollAndRow(data[BUS_TASK_LIST], &sBusScrollOffset, NULL);
        return;
    }

    gSpecialVar_Result = selection == LIST_CANCEL ? BUS_CANCEL : selection;
    PlaySE(SE_SELECT);
    if (data[BUS_TASK_ARROWS] != TASK_NONE)
        RemoveScrollIndicatorArrowPair(data[BUS_TASK_ARROWS]);
    DestroyListMenuTask(data[BUS_TASK_LIST], NULL, NULL);
    ClearStdWindowAndFrameToTransparent(data[BUS_TASK_WINDOW], TRUE);
    RemoveWindow(data[BUS_TASK_WINDOW]);
    Free(sBusMenuItems);
    sBusMenuItems = NULL;
    DestroyTask(taskId);
    ScriptContext_Enable();
}

bool8 DMVOpenBusMenu(void)
{
    u16 i, itemCount = 0;
    u16 origin = GetCurrentBusStop();
    u8 taskId, windowId, visibleRows, freeTasks = 0;
    struct WindowTemplate window;
    struct ListMenuTemplate list = {
        .moveCursorFunc = BusMenuCursorMoved,
        .item_X = 8,
        .cursorPal = 2,
        .fillValue = 1,
        .cursorShadowPal = 3,
        .lettersSpacing = 1,
        .fontId = FONT_NORMAL,
    };

    if (sBusMenuItems != NULL)
        return FALSE;

    sBusMenuItems = Alloc((ARRAY_COUNT(sBusStops) + 1) * sizeof(*sBusMenuItems));
    if (sBusMenuItems == NULL)
        return FALSE;

    for (i = 0; i < ARRAY_COUNT(sBusStops); i++)
    {
        if (CanRideBus(origin, i))
        {
            sBusMenuItems[itemCount].label = sBusStops[i].name;
            sBusMenuItems[itemCount++].index = i;
        }
    }
    if (itemCount == 0)
    {
        Free(sBusMenuItems);
        sBusMenuItems = NULL;
        return FALSE;
    }
    sBusMenuItems[itemCount].label = sBusCancelText;
    sBusMenuItems[itemCount++].index = BUS_CANCEL;

    visibleRows = min(itemCount, BUS_MENU_ROWS);
    for (i = 0; i < NUM_TASKS; i++)
        freeTasks += !gTasks[i].isActive;
    // One task handles input, one draws the list, and a scrolling list also uses an arrow task.
    if (freeTasks < (itemCount > visibleRows ? 3 : 2))
    {
        Free(sBusMenuItems);
        sBusMenuItems = NULL;
        return FALSE;
    }
    taskId = CreateTask(Task_BusMenuInput, 8);
    window = SetWindowTemplateFields(0, 10, 2, 18, visibleRows * 2, 15, 0x038);
    windowId = AddWindow(&window);
    if (windowId == WINDOW_NONE)
    {
        DestroyTask(taskId);
        Free(sBusMenuItems);
        sBusMenuItems = NULL;
        return FALSE;
    }

    SetStdWindowBorderStyle(windowId, 0);
    list.items = sBusMenuItems;
    list.totalItems = itemCount;
    list.maxShowed = visibleRows;
    list.windowId = windowId;
    gTasks[taskId].data[BUS_TASK_WINDOW] = windowId;
    gTasks[taskId].data[BUS_TASK_LIST] = ListMenuInit(&list, 0, 0);
    gTasks[taskId].data[BUS_TASK_ARROWS] = TASK_NONE;
    sBusScrollOffset = 0;
    if (itemCount > visibleRows)
    {
        const struct ScrollArrowsTemplate arrows = {
            .firstArrowType = 2,
            .secondArrowType = 3,
            .firstX = 152,
            .firstY = 8,
            .secondX = 152,
            .secondY = 120,
            .fullyUpThreshold = 0,
            .fullyDownThreshold = itemCount - visibleRows,
            .tileTag = 2000,
            .palTag = 100,
        };
        gTasks[taskId].data[BUS_TASK_ARROWS] = AddScrollIndicatorArrowPair(&arrows, &sBusScrollOffset);
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    return TRUE;
}

bool8 DMVBoardBus(void)
{
    u16 destination = gSpecialVar_Result;
    const struct DmvBusStop *stop;

    if (!CanRideBus(GetCurrentBusStop(), destination))
        return FALSE;

    stop = &sBusStops[destination];
    SetWarpDestination(MAP_GROUP(stop->map), MAP_NUM(stop->map), WARP_ID_NONE, stop->x, stop->y);
    DoWarp();
    ResetInitialPlayerAvatarState();
    return TRUE;
}
