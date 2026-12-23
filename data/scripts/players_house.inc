PlayersHouse_2F_EventScript_BlockStairsUntilClockIsSet::
	setvar VAR_LITTLEROOT_INTRO_STATE, 5
	return

PlayersHouse_1F_EventScript_EnterHouseMovingIn::
	msgbox PlayersHouse_1F_Text_IsntItNiceInHere, MSGBOX_DEFAULT
	applymovement VAR_0x8004, Common_Movement_FacePlayer
	waitmovement 0
	call_if_eq VAR_0x8005, MALE, PlayersHouse_1F_EventScript_MomFacePlayerMovingInMale
	call_if_eq VAR_0x8005, FEMALE, PlayersHouse_1F_EventScript_MomFacePlayerMovingInFemale
	msgbox PlayersHouse_1F_Text_MoversPokemonGoSetClock, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LITTLEROOT_INTRO_STATE, 4
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerWalkIn
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	releaseall
	end

PlayersHouse_1F_EventScript_MomFacePlayerMovingInMale::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomFacePlayerMovingInFemale::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_Movement_PlayerWalkIn:
	walk_up
	step_end

PlayersHouse_1F_EventScript_MomGoSeeRoom::
	msgbox PlayersHouse_1F_Text_ArentYouInterestedInRoom, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MovePlayerAwayFromDoor
	waitmovement 0
	releaseall
	end

LittlerootTown_BrendansHouse_2F_EventScript_WallClock::
	lockall
	setflag FLAG_UNUSED_0x267
	setvar VAR_0x8004, MALE
	goto PlayersHouse_2F_EventScript_WallClock
	end

LittlerootTown_MaysHouse_2F_EventScript_WallClock::
	lockall
	setflag FLAG_UNUSED_0x267
	setvar VAR_0x8004, FEMALE
	goto PlayersHouse_2F_EventScript_WallClock
	end

PlayersHouse_2F_EventScript_WallClock::
	goto_if_set FLAG_SET_WALL_CLOCK, PlayersHouse_2F_EventScript_AdjustWallClock
	call PlayersHouse_2F_EventScript_SetWallClock
	delay 30
	//setvar VAR_LITTLEROOT_INTRO_STATE, 6
	setflag FLAG_SET_WALL_CLOCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	setflag FLAG_MET_RIVAL_MOM
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PlayersHouse_2F_EventScript_MomComesUpstairsMale
	call_if_eq VAR_RESULT, FEMALE, PlayersHouse_2F_EventScript_MomComesUpstairsFemale
	playse SE_EXIT
	removeobject VAR_0x8008
	releaseall
	end

PlayersHouse_2F_EventScript_MomComesUpstairsMale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
	setvar VAR_0x8008, LOCALID_PLAYERS_HOUSE_2F_MOM
	addobject VAR_0x8008
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomEntersMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PlayersHouse_2F_Text_HowDoYouLikeYourRoom, MSGBOX_DEFAULT
	call PlayersHouse_2F_EventScript_MomAskAboutFriend
	closemessage
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomExitsMale
	waitmovement 0
	// Reset gender variable to ensure correct script is called next time
	setvar VAR_RESULT, MALE
	return

PlayersHouse_2F_EventScript_MomComesUpstairsFemale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	setvar VAR_0x8008, LOCALID_PLAYERS_HOUSE_2F_MOM
	addobject VAR_0x8008
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomEntersFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PlayersHouse_2F_Text_HowDoYouLikeYourRoom, MSGBOX_DEFAULT
	call PlayersHouse_2F_EventScript_MomAskAboutFriend
	closemessage
	applymovement VAR_0x8008, PlayersHouse_2F_Movement_MomExitsFemale
	waitmovement 0
	return

PlayersHouse_2F_EventScript_MomAskAboutFriend::
	call LittlerootTown_EventScript_SetRivalHouseShuppetFlags
	msgbox PlayersHouse_2F_Text_FriendStoppedBy, MSGBOX_DEFAULT
	multichoice 23, 8, MULTI_WALLY_STEVEN, TRUE
	copyvar VAR_0x8004, VAR_RESULT
	switch VAR_RESULT
	case 0, PlayersHouse_2F_EventScript_WallyStoppedBy
	case 1, PlayersHouse_2F_EventScript_StevenStoppedBy
	case MULTI_B_PRESSED, PlayersHouse_2F_EventScript_WallyStoppedBy
	return

PlayersHouse_2F_EventScript_WallyStoppedBy::
	setflag FLAG_WALLY_IS_CHAMPION
	bufferstring STR_VAR_1, PlayersHouse_2F_Text_Wally
	msgbox PlayersHouse_2F_Text_AhYesItWas, MSGBOX_DEFAULT
	return

PlayersHouse_2F_EventScript_StevenStoppedBy::
	clearflag FLAG_WALLY_IS_CHAMPION
	bufferstring STR_VAR_1, PlayersHouse_2F_Text_Steven
	msgbox PlayersHouse_2F_Text_AhYesItWas, MSGBOX_DEFAULT
	return

PlayersHouse_2F_EventScript_CheckWallClock::
	incrementgamestat GAME_STAT_CHECKED_CLOCK
	fadescreen FADE_TO_BLACK
	special Special_ViewWallClock
	waitstate
	releaseall
	end

PlayersHouse_2F_EventScript_AdjustWallClock:
	incrementgamestat GAME_STAT_CHECKED_CLOCK
	call PlayersHouse_2F_EventScript_SetWallClock
	releaseall
	end

PlayersHouse_2F_EventScript_SetWallClock::
	fadescreen FADE_TO_BLACK
	special StartWallClock
	waitstate
	return

PlayersHouse_2F_Movement_MomEntersMale:
	delay_8
	walk_down
	walk_in_place_faster_left
	delay_16
	delay_8
	walk_left
	step_end

PlayersHouse_2F_Movement_MomExitsMale:
	walk_right
	walk_up
	delay_8
	step_end

PlayersHouse_2F_Movement_MomEntersFemale:
	delay_8
	walk_down
	walk_in_place_faster_right
	delay_16
	delay_8
	walk_right
	step_end

PlayersHouse_2F_Movement_MomExitsFemale:
	walk_left
	walk_up
	delay_8
	step_end

PlayersHouse_1F_EventScript_SetWatchedBroadcast::
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	releaseall
	end

PlayersHouse_1F_EventScript_PetalburgGymReportMale::
	//applymovement VAR_0x8005, Common_Movement_WalkInPlaceFasterRight
	//waitmovement 0
	//call PlayersHouse_1F_EventScript_MomNoticeGymBroadcast
	//applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForGymMale
	//waitmovement 0
	//playbgm MUS_ENCOUNTER_INTERVIEWER, FALSE
	//msgbox PlayersHouse_1F_Text_MaybeDadWillBeOn, MSGBOX_DEFAULT
	//closemessage
	//applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomMakeRoomToSeeTVMale
	//waitmovement 0
	//applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerMoveToTVMale
	//waitmovement 0
	//call PlayersHouse_1F_EventScript_WatchGymBroadcast
	//applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	//waitmovement 0
	//msgbox PlayersHouse_1F_Text_ItsOverWeMissedHim, MSGBOX_DEFAULT
	//msgbox PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor, 
	//randomelement SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_TOGEPI, SPECIES_TYROGUE, SPECIES_SMOOCHUM, SPECIES_ELEKID, SPECIES_MAGBY, SPECIES_AZURILL, SPECIES_WYNAUT, SPECIES_BUDEW, SPECIES_CHINGLING, SPECIES_BONSLY, SPECIES_MIME_JR, SPECIES_HAPPINY, SPECIES_MUNCHLAX, SPECIES_RIOLU, SPECIES_MANTYKE, SPECIES_TOXEL
	//giveegg VAR_RESULT
	//playfanfare MUS_OBTAIN_ITEM
	//msgbox PlayersHouse_1F_Text_ReceivedEgg
	//waitmessage
	//waitfanfare
	//closemessage
	//setvar VAR_TEMP_1, 1
	//applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomReturnToSeatMale
	//waitmovement 0
	//goto PlayersHouse_1F_EventScript_SetWatchedBroadcast
	end

PlayersHouse_1F_EventScript_PetalburgGymReportFemale::
	//applymovement VAR_0x8005, Common_Movement_WalkInPlaceFasterLeft
	//waitmovement 0
	//call PlayersHouse_1F_EventScript_MomNoticeGymBroadcast
	//applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForGymFemale
	//waitmovement 0
	//playbgm MUS_ENCOUNTER_INTERVIEWER, FALSE
	//msgbox PlayersHouse_1F_Text_MaybeDadWillBeOn, MSGBOX_DEFAULT
	//closemessage
	//applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomMakeRoomToSeeTVFemale
	//waitmovement 0
	//applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerMoveToTVFemale
	//waitmovement 0
	//call PlayersHouse_1F_EventScript_WatchGymBroadcast
	//applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	//waitmovement 0
	//msgbox PlayersHouse_1F_Text_ItsOverWeMissedHim, MSGBOX_DEFAULT
	//msgbox PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor, MSGBOX_DEFAULT
	//randomelement SPECIES_PICHU, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_TOGEPI, SPECIES_TYROGUE, SPECIES_SMOOCHUM, SPECIES_ELEKID, SPECIES_MAGBY, SPECIES_AZURILL, SPECIES_WYNAUT, SPECIES_BUDEW, SPECIES_CHINGLING, SPECIES_BONSLY, SPECIES_MIME_JR, SPECIES_HAPPINY, SPECIES_MUNCHLAX, SPECIES_RIOLU, SPECIES_MANTYKE, SPECIES_TOXEL
	//giveegg VAR_RESULT
	//playfanfare MUS_OBTAIN_ITEM
	//msgbox PlayersHouse_1F_Text_ReceivedEgg
	//waitmessage
	//waitfanfare
	//closemessage
	setvar VAR_TEMP_1, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	setflag FLAG_MET_RIVAL_MOM
    setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	//applymovement VAR_0x8005, PlayersHouse_1F_Movement_MomReturnToSeatFemale
	//waitmovement 0
	goto PlayersHouse_1F_EventScript_SetWatchedBroadcast
	end

PlayersHouse_1F_EventScript_MomNoticeGymBroadcast::
	playse SE_PIN
	applymovement VAR_0x8005, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8005, Common_Movement_Delay48
	waitmovement 0
	msgbox PlayersHouse_1F_Text_OhComeQuickly, MSGBOX_DEFAULT
	closemessage
	return

PlayersHouse_1F_EventScript_WatchGymBroadcast::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PlayersHouse_1F_Text_ReportFromPetalburgGym, MSGBOX_DEFAULT
	fadedefaultbgm
	special TurnOffTVScreen
	setflag FLAG_SYS_TV_HOME
	delay 35
	return

PlayersHouse_1F_Movement_MomApproachDadMale:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomApproachDadFemale:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerMale:
	walk_right
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerFemale:
	walk_left
	step_end

PlayersHouse_1F_Movement_MomNoticesLatiBroadcastMale:
	walk_in_place_faster_left
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	step_end

PlayersHouse_1F_Movement_MomNoticesLatiBroadcastFemale:
	walk_in_place_faster_right
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	delay_16
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerAfterTVMale:
	walk_up
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_MomApproachPlayerAfterTVFemale:
	walk_up
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_MomMakeRoomToSeeTVMale:
	walk_left
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomMakeRoomToSeeTVFemale:
	walk_right
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomReturnToSeatMale:
	walk_left
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_MomReturnToSeatFemale:
	walk_right
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_EventScript_Mom::
	lock
	faceplayer
	goto_if_eq VAR_LITTLEROOT_HOUSES_STATE_MAY, 4, PlayersHouse_1F_EventScript_DontPushYourselfTooHard
	goto_if_eq VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4, PlayersHouse_1F_EventScript_DontPushYourselfTooHard
	//goto_if_set FLAG_HAS_MATCH_CALL, PlayersHouse_1F_EventScript_TryRegisterMom
	goto_if_set FLAG_RESCUED_BIRCH, PlayersHouse_1F_EventScript_MomHealsParty
	goto_if_eq VAR_TEMP_1, 1, PlayersHouse_1F_EventScript_SeeYouHoney
	goto_if_eq VAR_LITTLEROOT_INTRO_STATE, 7, PlayersHouse_1F_EventScript_DidYouMeetProfBirch
	msgbox PlayersHouse_1F_Text_IsntItNiceInHere, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_DontPushYourselfTooHard::
	msgbox PlayersHouse_1F_Text_DontPushYourselfTooHard, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_TryRegisterMom::
	goto_if_set FLAG_ENABLE_MOM_MATCH_CALL, PlayersHouse_1F_EventScript_CheckGiveAmuletCoin
	msgbox PlayersHouse_1F_Text_IsThatAPokenav, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox PlayersHouse_1F_Text_RegisteredMom, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_MOM_MATCH_CALL
	release
	end

PlayersHouse_1F_EventScript_CheckGiveAmuletCoin::
	goto_if_set FLAG_BADGE05_GET, PlayersHouse_1F_EventScript_TryGiveAmuletCoin
	goto PlayersHouse_1F_EventScript_MomHealsParty

PlayersHouse_1F_EventScript_TryGiveAmuletCoin::
	goto_if_set FLAG_RECEIVED_AMULET_COIN, PlayersHouse_1F_EventScript_MomHealsParty
	msgbox PlayersHouse_1F_Text_GotDadsBadgeHeresSomethingFromMom, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox PlayersHouse_1F_Text_DontPushYourselfTooHard, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_AMULET_COIN
	release
	end

PlayersHouse_1F_EventScript_MomHealsParty::
	msgbox PlayersHouse_1F_Text_YouShouldRestABit, MSGBOX_DEFAULT
	goto PlayersHouse_1F_EventScript_HealParty
	end

PlayersHouse_1F_EventScript_SeeYouHoney::
	msgbox PlayersHouse_1F_Text_SeeYouHoney, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_HealParty::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	incrementgamestat GAME_STAT_RESTED_AT_HOME
	msgbox PlayersHouse_1F_Text_TakeCareHoney, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_DidYouMeetProfBirch::
	msgbox PlayersHouse_1F_Text_DidYouMeetProfBirch, MSGBOX_DEFAULT
	release
	end

PlayersHouse_1F_EventScript_Vigoroth1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
	msgbox PlayersHouse_1F_Text_Vigoroth1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_EventScript_Vigoroth2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
	msgbox PlayersHouse_1F_Text_Vigoroth2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

PlayersHouse_1F_Movement_PlayerApproachTVForGymMale:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_PlayerMoveToTVMale:
	walk_left
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForGymFemale:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_PlayerMoveToTVFemale:
	walk_right
	step_end

PlayersHouse_1F_Movement_MovePlayerAwayFromDoor:
	walk_up
	step_end

PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PlayersHouse_1F_EventScript_SetUpObjectEventVarsMale
	call_if_eq VAR_RESULT, FEMALE, PlayersHouse_1F_EventScript_SetUpObjectEventVarsFemale
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_PlayerEnterRoomMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_PlayerEnterRoomFemale
	applymovement VAR_0x8009, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement VAR_0x8009, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8009, Common_Movement_Delay48
	waitmovement 0
	delay 20
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_DadApproachPlayerMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_DadApproachPlayerFemale
	msgbox PlayersHouse_1F_Text_TicketFromBrineyCameForYou, MSGBOX_DEFAULT
	giveitem ITEM_SS_TICKET
	msgbox PlayersHouse_1F_Text_PortsInSlateportLilycove, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachDadMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachDadFemale
	msgbox PlayersHouse_1F_Text_BetterGetBackToGym, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_DadExitsMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_DadExitsFemale
	playse SE_DOOR
	removeobject VAR_0x8009
	setflag FLAG_RECEIVED_SS_TICKET
	delay 30
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachPlayerMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachPlayerFemale
	delay 20
	msgbox PlayersHouse_1F_Text_DadShouldStayLonger, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SYS_TV_LATIAS_LATIOS
	special TurnOnTVScreen
	delay 60
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastFemale
	msgbox PlayersHouse_1F_Text_IsThatABreakingStory, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_PlayerApproachTVForLatiMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_PlayerApproachTVForLatiFemale
	msgbox PlayersHouse_1F_Text_LatiEmergencyNewsFlash, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_SYS_TV_LATIAS_LATIOS
	setflag FLAG_LATIOS_OR_LATIAS_ROAMING
	special TurnOffTVScreen
	call_if_eq VAR_0x8008, MALE, PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVMale
	call_if_eq VAR_0x8008, FEMALE, PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVFemale
	msgbox PlayersHouse_1F_Text_WhatColorDidTheySay, MSGBOX_DEFAULT
	multichoice 22, 8, MULTI_TV_LATI, TRUE
	copyvar VAR_0x8004, VAR_RESULT
	special InitRoamer
	copyvar VAR_ROAMER_POKEMON, VAR_RESULT
	msgbox PlayersHouse_1F_Text_StillUnknownPokemon, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 4
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4
	releaseall
	end

@ Never called.
PlayersHouse_1F_EventScript_AirLatiBroadcast::
	setflag FLAG_SYS_TV_LATIAS_LATIOS
	return

PlayersHouse_1F_EventScript_SetUpObjectEventVarsMale::
	setvar VAR_0x8008, MALE
	setvar VAR_0x8009, LOCALID_PLAYERS_HOUSE_1F_DAD
	setvar VAR_0x800A, LOCALID_PLAYERS_HOUSE_1F_MOM
	return

PlayersHouse_1F_EventScript_SetUpObjectEventVarsFemale::
	setvar VAR_0x8008, FEMALE
	setvar VAR_0x8009, LOCALID_PLAYERS_HOUSE_1F_DAD
	setvar VAR_0x800A, LOCALID_PLAYERS_HOUSE_1F_MOM
	return

PlayersHouse_1F_EventScript_DadApproachPlayerMale::
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadApproachPlayerMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadApproachPlayerFemale::
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadApproachPlayerFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachDadMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachDadMale
	waitmovement 0
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadFaceMomMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachDadFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachDadFemale
	waitmovement 0
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadFaceMomFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadExitsMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadExitsMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_DadExitsFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit
	applymovement VAR_0x8009, PlayersHouse_1F_Movement_DadExitsFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerEnterRoomMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerEnterRoomMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerEnterRoomFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerEnterRoomFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerApproachTVForLatiMale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForLatiMale
	waitmovement 0
	applymovement VAR_0x800A, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_EventScript_PlayerApproachTVForLatiFemale::
	applymovement LOCALID_PLAYER, PlayersHouse_1F_Movement_PlayerApproachTVForLatiFemale
	waitmovement 0
	applymovement VAR_0x800A, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomNoticesLatiBroadcastMale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomNoticesLatiBroadcastFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomNoticesLatiBroadcastFemale
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVMale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerAfterTVMale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

PlayersHouse_1F_EventScript_MomApproachPlayerAfterTVFemale::
	applymovement VAR_0x800A, PlayersHouse_1F_Movement_MomApproachPlayerAfterTVFemale
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PlayersHouse_1F_Movement_DadApproachPlayerMale:
	walk_right
	walk_right
	step_end

PlayersHouse_1F_Movement_DadApproachPlayerFemale:
	walk_left
	walk_left
	step_end

PlayersHouse_1F_Movement_DadFaceMomMale:
	face_left
	step_end

PlayersHouse_1F_Movement_DadFaceMomFemale:
	face_right
	step_end

PlayersHouse_1F_Movement_DadExitsMale:
	walk_down
	walk_right
	walk_down
	delay_8
	step_end

PlayersHouse_1F_Movement_DadExitsFemale:
	walk_down
	walk_left
	walk_down
	delay_8
	step_end

PlayersHouse_1F_Movement_PlayerEnterRoomMale:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

PlayersHouse_1F_Movement_MomAndPlayerWatchDadExit:
	delay_8
	delay_16
	delay_16
	walk_in_place_faster_down
	step_end

PlayersHouse_1F_Movement_PlayerEnterRoomFemale:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForLatiMale:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

PlayersHouse_1F_Movement_PlayerApproachTVForLatiFemale:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

EventScript_RunningShoesManual::
	msgbox PlayersHouse_1F_Text_RunningShoesManual, MSGBOX_SIGN
	end

PlayersHouse_2F_Text_FriendStoppedBy:
	.string "MOM: Oh, {PLAYER}, I almost forgot!\n"
	.string "A friend of yours stopped by to say hi.\p"
	.string "But… I'm sorry,\n"
	.string "I was so busy unpacking,\l"
	.string "I forgot to see who it was.\p"
	.string "Were you expecting someone?$"

PlayersHouse_2F_Text_Wally:
	.string "WALLY$"

PlayersHouse_2F_Text_Steven:
	.string "STEVEN$"

PlayersHouse_2F_Text_AhYesItWas:
	.string "MOM: Ah yes, it was {STR_VAR_1}!\p"
	.string "Well, he said he was in a rush,\n"
	.string "but I'm sure you'll catch up with him\l"
	.string "later!$"


PlayersHouse_2F_EventScript_Radio::
	lock
	msgbox PlayersHouse_2F_Text_WhatSongWouldYouLike, MSGBOX_DEFAULT
	dynmultipush PlayersHouse_2F_Text_MusicDefault, MUS_LITTLEROOT
	dynmultipush PlayersHouse_2F_Text_MusicOldale, MUS_OLDALE
	dynmultipush PlayersHouse_2F_Text_MusicPetalburg, MUS_PETALBURG
	dynmultipush PlayersHouse_2F_Text_MusicDewford, MUS_DEWFORD
	dynmultipush PlayersHouse_2F_Text_MusicSlateport, MUS_SLATEPORT
	dynmultipush PlayersHouse_2F_Text_MusicRustboro, MUS_RUSTBORO
	dynmultipush PlayersHouse_2F_Text_MusicVerdanturf, MUS_VERDANTURF
	dynmultipush PlayersHouse_2F_Text_MusicFallarbor, MUS_FALLARBOR
	dynmultipush PlayersHouse_2F_Text_MusicFortree, MUS_FORTREE
	dynmultipush PlayersHouse_2F_Text_MusicLilycove, MUS_LILYCOVE
	dynmultipush PlayersHouse_2F_Text_MusicSootopolis, MUS_SOOTOPOLIS
	dynmultipush PlayersHouse_2F_Text_MusicEverGrande, MUS_EVER_GRANDE
	dynmultipush PlayersHouse_2F_Text_MusicRoute101, MUS_ROUTE101
	dynmultipush PlayersHouse_2F_Text_MusicRoute104, MUS_ROUTE104
	dynmultipush PlayersHouse_2F_Text_MusicRoute110, MUS_ROUTE110
	dynmultipush PlayersHouse_2F_Text_MusicRoute113, MUS_ROUTE113
	dynmultipush PlayersHouse_2F_Text_MusicRoute119, MUS_ROUTE119
	dynmultipush PlayersHouse_2F_Text_MusicRoute120, MUS_ROUTE120
	dynmultipush PlayersHouse_2F_Text_MusicRoute122, MUS_ROUTE122
	dynmultipush PlayersHouse_2F_Text_MusicSurf, MUS_SURF
	dynmultipush PlayersHouse_2F_Text_MusicCycling, MUS_CYCLING
	dynmultipush PlayersHouse_2F_Text_MusicDive, MUS_UNDERWATER
	dynmultipush PlayersHouse_2F_Text_MusicPokeCenter, MUS_POKE_CENTER
	dynmultipush PlayersHouse_2F_Text_MusicPokeMart, MUS_POKE_MART
	dynmultipush PlayersHouse_2F_Text_MusicGym, MUS_GYM
	dynmultipush PlayersHouse_2F_Text_MusicBirchLab, MUS_BIRCH_LAB
	dynmultipush PlayersHouse_2F_Text_MusicPetalburgWoods, MUS_PETALBURG_WOODS
	dynmultipush PlayersHouse_2F_Text_MusicCaveOfOrigin, MUS_CAVE_OF_ORIGIN
	dynmultipush PlayersHouse_2F_Text_MusicMtPyre, MUS_MT_PYRE
	dynmultipush PlayersHouse_2F_Text_MusicAbandonedShip, MUS_ABANDONED_SHIP
	dynmultipush PlayersHouse_2F_Text_MusicSafariZone, MUS_SAFARI_ZONE
	dynmultipush PlayersHouse_2F_Text_MusicVictoryRoad, MUS_VICTORY_ROAD
	dynmultipush PlayersHouse_2F_Text_MusicAquaMagmaHideout, MUS_AQUA_MAGMA_HIDEOUT
	dynmultipush PlayersHouse_2F_Text_MusicContestLobby, MUS_CONTEST_LOBBY
	dynmultipush PlayersHouse_2F_Text_MusicGameCorner, MUS_GAME_CORNER
	dynmultipush PlayersHouse_2F_Text_MusicTrickHouse, MUS_TRICK_HOUSE
	dynmultipush PlayersHouse_2F_Text_MusicDesert, MUS_DESERT
	dynmultipush PlayersHouse_2F_Text_MusicMtChimney, MUS_MT_CHIMNEY
	dynmultipush PlayersHouse_2F_Text_MusicMtPyreExterior, MUS_MT_PYRE_EXTERIOR
	dynmultipush PlayersHouse_2F_Text_MusicOceanicMuseum, MUS_OCEANIC_MUSEUM
	dynmultipush PlayersHouse_2F_Text_MusicCancel, MULTI_B_PRESSED
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, PlayersHouse_2F_EventScript_RadioEnd
	special PlayBGMFromScriptResult
PlayersHouse_2F_EventScript_RadioEnd:
	release
	end

PlayersHouse_2F_Text_WhatSongWouldYouLike:
	.string "What song would you like to hear?$"

PlayersHouse_2F_Text_MusicDefault:
	.string "DEFAULT$"
PlayersHouse_2F_Text_MusicOldale:
	.string "OLDALE TOWN$"
PlayersHouse_2F_Text_MusicPetalburg:
	.string "PETALBURG CITY$"
PlayersHouse_2F_Text_MusicDewford:
	.string "DEWFORD TOWN$"
PlayersHouse_2F_Text_MusicSlateport:
	.string "SLATEPORT CITY$"
PlayersHouse_2F_Text_MusicRustboro:
	.string "RUSTBORO CITY$"
PlayersHouse_2F_Text_MusicVerdanturf:
	.string "VERDANTURF TOWN$"
PlayersHouse_2F_Text_MusicFallarbor:
	.string "FALLARBOR TOWN$"
PlayersHouse_2F_Text_MusicFortree:
	.string "FORTREE CITY$"
PlayersHouse_2F_Text_MusicLilycove:
	.string "LILYCOVE CITY$"
PlayersHouse_2F_Text_MusicSootopolis:
	.string "SOOTOPOLIS CITY$"
PlayersHouse_2F_Text_MusicEverGrande:
	.string "EVER GRANDE CITY$"
PlayersHouse_2F_Text_MusicRoute101:
	.string "ROUTE 101$"
PlayersHouse_2F_Text_MusicRoute104:
	.string "ROUTE 104$"
PlayersHouse_2F_Text_MusicRoute110:
	.string "ROUTE 110$"
PlayersHouse_2F_Text_MusicRoute113:
	.string "ROUTE 113$"
PlayersHouse_2F_Text_MusicRoute119:
	.string "ROUTE 119$"
PlayersHouse_2F_Text_MusicRoute120:
	.string "ROUTE 120$"
PlayersHouse_2F_Text_MusicRoute122:
	.string "ROUTE 122$"
PlayersHouse_2F_Text_MusicSurf:
	.string "SURF$"
PlayersHouse_2F_Text_MusicCycling:
	.string "CYCLING$"
PlayersHouse_2F_Text_MusicDive:
	.string "DIVE$"
PlayersHouse_2F_Text_MusicPokeCenter:
	.string "POKéMON CENTER$"
PlayersHouse_2F_Text_MusicPokeMart:
	.string "POKé MART$"
PlayersHouse_2F_Text_MusicGym:
	.string "GYM$"
PlayersHouse_2F_Text_MusicBirchLab:
	.string "PROF. BIRCH'S LAB$"
PlayersHouse_2F_Text_MusicPetalburgWoods:
	.string "PETALBURG WOODS$"
PlayersHouse_2F_Text_MusicCaveOfOrigin:
	.string "CAVE OF ORIGIN$"
PlayersHouse_2F_Text_MusicMtPyre:
	.string "MT. PYRE$"
PlayersHouse_2F_Text_MusicAbandonedShip:
	.string "ABANDONED SHIP$"
PlayersHouse_2F_Text_MusicSafariZone:
	.string "SAFARI ZONE$"
PlayersHouse_2F_Text_MusicVictoryRoad:
	.string "VICTORY ROAD$"
PlayersHouse_2F_Text_MusicAquaMagmaHideout:
	.string "AQUA/MAGMA HIDEOUT$"
PlayersHouse_2F_Text_MusicBattleFrontier:
	.string "BATTLE FRONTIER$"
PlayersHouse_2F_Text_MusicContestLobby:
	.string "CONTEST LOBBY$"
PlayersHouse_2F_Text_MusicGameCorner:
	.string "GAME CORNER$"
PlayersHouse_2F_Text_MusicTrickHouse:
	.string "TRICK HOUSE$"
PlayersHouse_2F_Text_MusicDesert:
	.string "ROUTE 111 DESERT$"
PlayersHouse_2F_Text_MusicMtChimney:
	.string "MT. CHIMNEY$"
PlayersHouse_2F_Text_MusicMtPyreExterior:
	.string "MT. PYRE EXTERIOR$"
PlayersHouse_2F_Text_MusicOceanicMuseum:
	.string "OCEANIC MUSEUM$"
PlayersHouse_2F_Text_MusicCancel:
	.string "CANCEL$"

PlayersHouse_2F_EventScript_Notebook::
	msgbox PlayersHouse_2F_Text_NotebookNotes, MSGBOX_SIGN
	end

PlayersHouse_2F_Text_NotebookNotes:
	.string "A collection of notes are scrawled\n"
	.string "on the page:\p"
	.string "Ability Patches, Energy Guru,\n"
	.string "Move Relearner, Day Care…\p"
	.string "Something about remembering to\n"
	.string "buy berries?\p"
	.string "…Probably nothing important.$"
