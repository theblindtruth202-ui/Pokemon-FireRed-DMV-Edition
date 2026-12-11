Route25_MapScripts::
	.byte 0

Route25_EventScript_SeaCottageSign::
	msgbox Route25_Text_SeaCottageSign, MSGBOX_SIGN
	end

Route25_EventScript_Man::
	msgbox Route25_Text_AreYouHereAlone, MSGBOX_NPC
	end

DMVFieldReport_SUDOWOODO::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_SUDOWOODO
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_SUDOWOODO
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_SUDOWOODO, 30
	dowildbattle
	goto DMVFieldReport_End
	end

DMVFieldReport_SUICUNE::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_SUICUNE
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_SUICUNE
	msgbox DMVFieldReport_Text_Encounter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	setwildbattle SPECIES_SUICUNE, 55
	dowildbattle
	goto DMVFieldReport_End
	end
