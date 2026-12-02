Test_EventScript_NPC::
	msgbox Test_Text_WelcomeToWorldOfPokemon, MSGBOX_NPC
	end

EventScript_TestSignpostMsg::
	msgbox Test_Text_ThisIsASignpost, MSGBOX_SIGN
	end

Test_EventScript_CoordEvent::
	msgbox Test_Text_ThisIsACoordEvent, MSGBOX_SIGN
	end

Test_Text_WelcomeToWorldOfPokemon::
	.string "テストよう　メッセージです！\n"
	.string "ポケモンの　せかいへ　ようこそ！$"

Test_Text_ThisIsASignpost::
	.string "テストよう　メッセージです！\n"
	.string "かんばん　です$"

Test_Text_ThisIsACoordEvent::
	.string "テストよう　メッセージです！\n"
	.string "ざひょう　チェックの　イベントです$"

	.align 2
Test_Text_Empty::
	.string "$"

Test_EventScript_PrepareSave::
	lock
	faceplayer
	msgbox Test_Text_PrepareSaveConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Test_EventScript_PrepareSaveDeclined
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_SYS_SEVII_MAP_123
	setflag FLAG_SYS_SEVII_MAP_4567
	setflag FLAG_GOT_SS_TICKET
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND, 4
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	setworldmapflag FLAG_WORLD_MAP_PALLET_TOWN
	setworldmapflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	setworldmapflag FLAG_WORLD_MAP_PEWTER_CITY
	setworldmapflag FLAG_WORLD_MAP_CERULEAN_CITY
	setworldmapflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setworldmapflag FLAG_WORLD_MAP_VERMILION_CITY
	setworldmapflag FLAG_WORLD_MAP_CELADON_CITY
	setworldmapflag FLAG_WORLD_MAP_FUCHSIA_CITY
	setworldmapflag FLAG_WORLD_MAP_CINNABAR_ISLAND
	setworldmapflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setworldmapflag FLAG_WORLD_MAP_SAFFRON_CITY
	setworldmapflag FLAG_WORLD_MAP_ONE_ISLAND
	setworldmapflag FLAG_WORLD_MAP_TWO_ISLAND
	setworldmapflag FLAG_WORLD_MAP_THREE_ISLAND
	setworldmapflag FLAG_WORLD_MAP_FOUR_ISLAND
	setworldmapflag FLAG_WORLD_MAP_FIVE_ISLAND
	setworldmapflag FLAG_WORLD_MAP_SIX_ISLAND
	setworldmapflag FLAG_WORLD_MAP_SEVEN_ISLAND
	setworldmapflag FLAG_WORLD_MAP_VICTORY_ROAD_1F
	setworldmapflag FLAG_WORLD_MAP_CERULEAN_CAVE_1F
	setworldmapflag FLAG_WORLD_MAP_TRAINER_TOWER_LOBBY
	special EnableNationalPokedex
	setflag FLAG_GOT_HELIX_FOSSIL
	setflag FLAG_GOT_DOME_FOSSIL
	setflag FLAG_GOT_OLD_AMBER
	setflag FLAG_GOT_CLAW_FOSSIL
	setflag FLAG_GOT_ROOT_FOSSIL
	clearflag FLAG_REVIVED_HELIX
	clearflag FLAG_REVIVED_DOME
	clearflag FLAG_REVIVED_AMBER
	clearflag FLAG_REVIVED_CLAW
	clearflag FLAG_REVIVED_ROOT
	givemon SPECIES_DRAGONITE, 55
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Test_EventScript_PrepareSaveDragoniteInPC
	@ Out-of-range party indices target the last party member.
	setmonmove 7, 0, MOVE_FLY
	setmonmove 7, 1, MOVE_SURF
	goto Test_EventScript_PrepareSaveGiveItems
Test_EventScript_PrepareSaveDragoniteInPC::
	msgbox Test_Text_PrepareSaveDragoniteInPC, MSGBOX_NPC
Test_EventScript_PrepareSaveGiveItems::
	addmoney 999999
	giveitem ITEM_SS_TICKET
	giveitem ITEM_TRI_PASS
	giveitem ITEM_SUN_STONE
	giveitem ITEM_MOON_STONE
	giveitem ITEM_HM02
	giveitem ITEM_HM03
	giveitem ITEM_REPEL
	giveitem ITEM_SUPER_REPEL
	giveitem ITEM_MAX_REPEL
	giveitem ITEM_HELIX_FOSSIL
	giveitem ITEM_DOME_FOSSIL
	giveitem ITEM_OLD_AMBER
	giveitem ITEM_CLAW_FOSSIL
	giveitem ITEM_ROOT_FOSSIL
	givemon SPECIES_EEVEE, 20
	givemon SPECIES_EEVEE, 20
	givemon SPECIES_DITTO, 20
	givemon SPECIES_LATIOS, 50
	givemon SPECIES_LATIAS, 50
	msgbox Test_Text_PrepareSaveDone, MSGBOX_NPC
	release
	end

Test_EventScript_PrepareSaveDeclined::
	release
	end

Test_Text_PrepareSaveConfirm::
	.string "I can prepare a postgame test save.\n"
	.string "This changes story progress and\n"
	.string "adds test items and POKéMON.\n"
	.string "Continue?$"

Test_Text_PrepareSaveDragoniteInPC::
	.string "Your party was full, so Dragonite\n"
	.string "was sent to the PC. Withdraw it\n"
	.string "and teach it HM02 and HM03.$"

Test_Text_PrepareSaveDone::
	.string "Test setup complete!\p"
	.string "Save your game now. Leave Pallet\n"
	.string "Town once to initialize roaming\n"
	.string "POKéMON, then check their map\n"
	.string "markers in the POKéDEX.$"
