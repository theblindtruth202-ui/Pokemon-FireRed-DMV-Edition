SixIsland_RuinValley_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SixIsland_RuinValley_OnLoad
	.byte 0

SixIsland_RuinValley_OnLoad::
	call_if_set FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE, SixIsland_RuinValley_EventScript_OpenDottedHoleDoor
	end

SixIsland_RuinValley_EventScript_OpenDottedHoleDoor::
	setmetatile 24, 24, METATILE_SeviiIslands67_DottedHoleDoor_Open, 0
	return

SixIsland_RuinValley_EventScript_Scientist::
	lock
	msgbox SixIsland_RuinValley_Text_CantFigureOutHowToGetInside
	applymovement LOCALID_RUIN_VALLEY_SCIENTIST, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixIsland_RuinValley_Text_IFoundThisPlace
	applymovement LOCALID_RUIN_VALLEY_SCIENTIST, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SixIsland_RuinValley_EventScript_DottedHoleDoor::
	lockall
	goto_if_set FLAG_USED_CUT_ON_RUIN_VALLEY_BRAILLE, SixIsland_RuinValley_EventScript_DottedHoleDoorOpen
	msgbox SixIsland_RuinValley_Text_CheckDoorMoreThoroughly, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixIsland_RuinValley_EventScript_IgnoreDottedHoleDoor
	msgbox SixIsland_RuinValley_Text_SeveralDotsOnTheDoor
	braillemessage Braille_Text_Cut
	waitbuttonpress
	releaseall
	end

SixIsland_RuinValley_EventScript_DottedHoleDoorOpen::
	msgbox SixIsland_RuinValley_Text_DoorIsOpen
	releaseall
	end

SixIsland_RuinValley_EventScript_IgnoreDottedHoleDoor::
	msgbox SixIsland_RuinValley_Text_LeftDoorAlone
	releaseall
	end

DMVFieldReport_NOSEPASS::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_NOSEPASS
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_NOSEPASS
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_NOSEPASS, 35
	dowildbattle
	goto DMVFieldReport_End
	end

DMVFieldReport_MAWILE::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_MAWILE
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_MAWILE
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_MAWILE, 35
	dowildbattle
	goto DMVFieldReport_End
	end

DMVFieldReport_REGIROCK::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_REGIROCK
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_REGIROCK
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_REGIROCK, 60
	dowildbattle
	goto DMVFieldReport_End
	end
