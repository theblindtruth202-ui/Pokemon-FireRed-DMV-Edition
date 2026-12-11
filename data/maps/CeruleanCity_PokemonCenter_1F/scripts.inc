CeruleanCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

CeruleanCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_CERULEAN_CITY
	end

CeruleanCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	goto_if_questlog EventScript_ReleaseEnd
	message CeruleanCity_PokemonCenter_1F_DmvGreeting
	waitmessage
	call EventScript_PkmnCenterNurse_AskToHeal
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CeruleanCity_PokemonCenter_1F_Text_EveryoneCallsBillPokemaniac, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Rocker::
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillDoesWhateverForRareMons, MSGBOX_NPC
	end

CeruleanCity_PokemonCenter_1F_EventScript_Youngster::
	lock
	faceplayer
	famechecker FAMECHECKER_BILL, 1
	msgbox CeruleanCity_PokemonCenter_1F_Text_BillCollectsRareMons
	release
	end

CeruleanCity_PokemonCenter_1F_EventScript_Lass::
	msgbox CeruleanCity_PokemonCenter_1F_Text_TryTradingUpstairs, MSGBOX_NPC
	end

DMVFieldReport_MR_MIME::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_NATIONAL_DEX, DMVFieldReport_Locked
	setvar VAR_0x8004, SPECIES_MR_MIME
	specialvar VAR_RESULT, DMVFieldReportHasCaught
	goto_if_eq VAR_RESULT, TRUE, DMVFieldReport_Done
	bufferspeciesname STR_VAR_1, SPECIES_MR_MIME
	msgbox DMVFieldReport_Text_Gift, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DMVFieldReport_End
	givemon SPECIES_MR_MIME, 25
	goto_if_eq VAR_RESULT, 2, EventScript_NoMoreRoomForPokemon
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, DMVFieldReport_ToPC
	msgbox DMVFieldReport_Text_Joined
	goto DMVFieldReport_End
	end

CeruleanCity_PokemonCenter_1F_DmvGreeting::
	.string "Adventist Takoma\p"
	.string "Heal your POKéMON?$"
