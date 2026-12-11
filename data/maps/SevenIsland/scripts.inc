SevenIsland_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_OnTransition
	.byte 0

SevenIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SEVEN_ISLAND
	end

SevenIsland_EventScript_IslandSign::
	msgbox SevenIsland_Text_IslandSign, MSGBOX_SIGN
	end

SevenIsland_EventScript_OldWoman::
	msgbox SevenIsland_Text_IslandsMadeInSevenDays, MSGBOX_NPC
	end

SevenIsland_EventScript_Scientist::
	msgbox SevenIsland_Text_IslandVirtuallyUntouched, MSGBOX_NPC
	end

SevenIsland_DmvShopSign::
	msgbox SevenIsland_DmvShopSignText, MSGBOX_SIGN
	end

SevenIsland_DmvShopSignText::
	.string "Canyon Corner Store$"

SevenIsland_DmvHospitalSign::
	msgbox SevenIsland_DmvHospitalSignText, MSGBOX_SIGN
	end

SevenIsland_DmvHospitalSignText::
	.string "Canyon Clinic$"
