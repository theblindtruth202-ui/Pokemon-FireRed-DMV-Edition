@ DMV developer code-warp system v0.1.
@ Only callable from the hidden TBT Phone L+R+SELECT shortcut in test builds.
@ WARPS ONLY. No badges, flags, inventory, party or quest progression is changed.
@ Do not use on your only save; preserve a separate normal-play save.

EventScript_DMVTestCodeEntry::
    lockall
    msgbox Text_DMVTestCodeWarning, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, EventScript_DMVTestCodeExit
    closemessage
    special DMVOpenTestCodeScreen
    waitstate
    switch VAR_RESULT
    case 1000, EventScript_DMVTestCode_Anacostia
    case 1001, EventScript_DMVTestCode_OakLab
    case 1100, EventScript_DMVTestCode_Brookland
    case 1200, EventScript_DMVTestCode_Takoma
    case 1300, EventScript_DMVTestCode_NavyYard
    case 1400, EventScript_DMVTestCode_UStreet
    case 1500, EventScript_DMVTestCode_Deanwood
    case 1600, EventScript_DMVTestCode_OxonHill
    case 1700, EventScript_DMVTestCode_NationalHarbor
    case 1800, EventScript_DMVTestCode_CapitolHill
    case 1900, EventScript_DMVTestCode_Clarendon
    msgbox Text_DMVTestCodeInvalid
    goto EventScript_DMVTestCodeExit

EventScript_DMVTestCodeExit::
    releaseall
    end

@ 1000: Anacostia
EventScript_DMVTestCode_Anacostia::
    warp MAP_PALLET_TOWN, 0
    waitstate
    end

@ 1001: OakLab
EventScript_DMVTestCode_OakLab::
    warp MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 0
    waitstate
    end

@ 1100: Brookland
EventScript_DMVTestCode_Brookland::
    warp MAP_PEWTER_CITY, 0
    waitstate
    end

@ 1200: Takoma
EventScript_DMVTestCode_Takoma::
    warp MAP_CERULEAN_CITY, 0
    waitstate
    end

@ 1300: NavyYard
EventScript_DMVTestCode_NavyYard::
    warp MAP_VERMILION_CITY, 0
    waitstate
    end

@ 1400: UStreet
EventScript_DMVTestCode_UStreet::
    warp MAP_CELADON_CITY, 0
    waitstate
    end

@ 1500: Deanwood
EventScript_DMVTestCode_Deanwood::
    warp MAP_LAVENDER_TOWN, 0
    waitstate
    end

@ 1600: OxonHill
EventScript_DMVTestCode_OxonHill::
    warp MAP_FUCHSIA_CITY, 0
    waitstate
    end

@ 1700: NationalHarbor
EventScript_DMVTestCode_NationalHarbor::
    warp MAP_CINNABAR_ISLAND, 0
    waitstate
    end

@ 1800: CapitolHill
EventScript_DMVTestCode_CapitolHill::
    warp MAP_INDIGO_PLATEAU_EXTERIOR, 0
    waitstate
    end

@ 1900: Clarendon
EventScript_DMVTestCode_Clarendon::
    warp MAP_SAFFRON_CITY, 0
    waitstate
    end

Text_DMVTestCodeWarning::
    .string "DEVELOPER TEST CODES!\\p"
    .string "Warping skips normal travel.\\n"
    .string "Use a separate test save.\\p"
    .string "Enter a 4-digit code?$"

Text_DMVTestCodeInvalid::
    .string "Code not recognized.\\p"
    .string "Nothing was changed.$"
