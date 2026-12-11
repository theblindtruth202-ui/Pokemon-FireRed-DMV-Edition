EventScript_DmvBusStop::
	lockall
	specialvar VAR_RESULT, DMVOpenBusMenu
	goto_if_eq VAR_RESULT, FALSE, EventScript_DmvBusNoDestinations
	waitstate
	goto_if_eq VAR_RESULT, 127, EventScript_DmvBusCancel
	specialvar VAR_RESULT, DMVBoardBus
	goto_if_eq VAR_RESULT, FALSE, EventScript_DmvBusNoDestinations
	waitstate
	end

EventScript_DmvBusNoDestinations::
	msgbox DMVBus_Text_NoDestinations, MSGBOX_DEFAULT
EventScript_DmvBusCancel::
	releaseall
	end

DMVBus_Text_NoDestinations::
	.string "DMV BUS STOP\p"
	.string "No other visited stops are available.\n"
	.string "Visit another town to add a stop.$"
