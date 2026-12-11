FiveIsland_LostCave_Room1_MapScripts::
	.byte 0

FiveIsland_LostCave_Room1_EventScript_Lawson::
	trainerbattle_single TRAINER_RUIN_MANIAC_LAWSON, FiveIsland_LostCave_Room1_Text_LawsonIntro, FiveIsland_LostCave_Room1_Text_LawsonDefeat
	msgbox FiveIsland_LostCave_Room1_Text_LawsonPostBattle, MSGBOX_AUTOCLOSE
	end

DMVFieldReport_JIRACHI::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_JIRACHI
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_JIRACHI
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_JIRACHI, 65
	dowildbattle
	goto DMVFieldReport_End
	end
