EventScript_RepelWoreOff::
	checkitem ITEM_MAX_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_AskToUseRepel
	checkitem ITEM_SUPER_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_AskToUseRepel
	checkitem ITEM_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_AskToUseRepel
	msgbox Text_RepelWoreOff, MSGBOX_SIGN
	end

EventScript_AskToUseRepel::
	msgbox Text_RepelWoreOffAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_RepelWoreOffDeclined
	checkitem ITEM_MAX_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_UseMaxRepel
	checkitem ITEM_SUPER_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_UseSuperRepel
	checkitem ITEM_REPEL
	goto_if_eq VAR_RESULT, TRUE, EventScript_UseRepel
	goto EventScript_RepelWoreOffDeclined

EventScript_UseMaxRepel::
	removeitem ITEM_MAX_REPEL
	setvar VAR_REPEL_STEP_COUNT, 250
	goto EventScript_RepelRenewed

EventScript_UseSuperRepel::
	removeitem ITEM_SUPER_REPEL
	setvar VAR_REPEL_STEP_COUNT, 200
	goto EventScript_RepelRenewed

EventScript_UseRepel::
	removeitem ITEM_REPEL
	setvar VAR_REPEL_STEP_COUNT, 100
	goto EventScript_RepelRenewed

EventScript_RepelRenewed::
	closemessage
	msgbox Text_RepelRenewed, MSGBOX_SIGN
	end

EventScript_RepelWoreOffDeclined::
	closemessage
	end

Text_RepelWoreOff::
	.string "REPEL's effect wore off…$"

Text_RepelWoreOffAsk::
	.string "REPEL's effect wore off.\nUse another?$"

Text_RepelRenewed::
	.string "{PLAYER} used a REPEL.$"
