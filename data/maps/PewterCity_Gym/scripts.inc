PewterCity_Gym_MapScripts::
	.byte 0

PewterCity_Gym_EventScript_Brock::
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_BrockBattle
	goto_if_ge VAR_PEWTER_CAVE_STATE, 5, PewterCity_Gym_EventScript_BrockProgramStarted
	goto_if_not_defeated TRAINER_CAMPER_LIAM, PewterCity_Gym_EventScript_LiamIntercepts
	goto_if_unset FLAG_BROCK_GYM_BATTLE_UNLOCKED, PewterCity_Gym_EventScript_BrockNotReady
	goto PewterCity_Gym_EventScript_BrockBattle
	end

@ Ya inscrito en el programa (Pokédex recibida): sin combate (será al final del juego)
PewterCity_Gym_EventScript_BrockProgramStarted::
	lock
	faceplayer
	msgbox PewterCity_Gym_Text_BrockProgramStarted
	release
	end

PewterCity_Gym_EventScript_BrockNotReady::
	lock
	faceplayer
	msgbox PewterCity_Gym_Text_BrockNotReadyYet
	setflag FLAG_BROCK_GAVE_MOSS_QUEST
	release
	end

PewterCity_Gym_EventScript_BrockBattle::
	famechecker FAMECHECKER_BROCK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_BROCK, PewterCity_Gym_Text_BrockIntro, PewterCity_Gym_Text_BrockDefeat, PewterCity_Gym_EventScript_DefeatedBrock, NO_MUSIC
	goto_if_unset FLAG_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39
	msgbox PewterCity_Gym_Text_BrockPostBattle
	release
	end

PewterCity_Gym_EventScript_DefeatedBrock::
	famechecker FAMECHECKER_BROCK, 1
	setflag FLAG_DEFEATED_BROCK
	setflag FLAG_BADGE01_GET
	setvar VAR_MAP_SCENE_PEWTER_CITY, 1
	setflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	clearflag FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY
	set_gym_trainers 1
	goto PewterCity_Gym_EventScript_GiveTM39
	end

PewterCity_Gym_EventScript_GiveTM39::
	msgbox PewterCity_Gym_Text_TakeThisWithYou
	checkitemspace ITEM_TM39
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
	giveitem_msg PewterCity_Gym_Text_ReceivedTM39FromBrock, ITEM_TM39
	setflag FLAG_GOT_TM39_FROM_BROCK
	msgbox PewterCity_Gym_Text_ExplainTM39
	release
	end

PewterCity_Gym_EventScript_NoRoomForTM39::
	msgbox PewterCity_Gym_Text_DontHaveRoomForThis
	release
	end

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat, PewterCity_Gym_EventScript_LiamDefeated
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

@ Nada más ganar el combate, Liam suelta su diálogo sin tener que volver a hablarle
PewterCity_Gym_EventScript_LiamDefeated::
	msgbox PewterCity_Gym_Text_LiamPostBattle
	release
	end

PewterCity_Gym_EventScript_LiamIntercepts::
	lock
	applymovement LOCALID_PEWTER_GYM_LIAM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PEWTER_GYM_LIAM, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PEWTER_GYM_LIAM, PewterCity_Gym_Movement_LiamIntercept
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	setvar VAR_LAST_TALKED, LOCALID_PEWTER_GYM_LIAM
	message PewterCity_Gym_Text_LiamIntro
	waitmessage
	playbgm MUS_ENCOUNTER_BOY, 0
	waitbuttonpress
	trainerbattle_no_intro TRAINER_CAMPER_LIAM, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle
	closemessage
	applymovement LOCALID_PEWTER_GYM_LIAM, PewterCity_Gym_Movement_LiamReturnToPost
	waitmovement 0
	release
	end

PewterCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_GymGuyPostVictory
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Gym_EventScript_GymGuyTakeMeToTop
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop
	end

PewterCity_Gym_EventScript_GymGuyPostVictory::
	msgbox PewterCity_Gym_Text_YoureChampMaterial
	release
	end

PewterCity_Gym_EventScript_GymGuyTakeMeToTop::
	msgbox PewterCity_Gym_Text_LetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop::
	msgbox PewterCity_Gym_Text_ItsFreeLetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyAdvice::
	msgbox PewterCity_Gym_Text_TryDifferentPartyOrders
	release
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_EventScript_SecretaryTriggerLeft::
	lockall
	setvar VAR_TEMP_2, 0
	goto PewterCity_Gym_EventScript_SecretaryTrigger
	end

PewterCity_Gym_EventScript_SecretaryTriggerMid::
	lockall
	setvar VAR_TEMP_2, 1
	goto PewterCity_Gym_EventScript_SecretaryTrigger
	end

PewterCity_Gym_EventScript_SecretaryTriggerRight::
	lockall
	setvar VAR_TEMP_2, 2
	goto PewterCity_Gym_EventScript_SecretaryTrigger
	end

PewterCity_Gym_EventScript_SecretaryTrigger::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_SecretarySkip
	goto_if_set FLAG_PASSED_PEWTER_GYM_INTERVIEW, PewterCity_Gym_EventScript_SecretarySkip
	textcolor NPC_TEXT_COLOR_MALE
	call_if_eq VAR_TEMP_2, 0, PewterCity_Gym_EventScript_SecretaryApproachLeft
	call_if_eq VAR_TEMP_2, 1, PewterCity_Gym_EventScript_SecretaryApproachMid
	call_if_eq VAR_TEMP_2, 2, PewterCity_Gym_EventScript_SecretaryApproachRight
	msgbox PewterCity_Gym_Text_SecretaryWelcome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_EventScript_SecretaryExpel
	goto PewterCity_Gym_EventScript_SecretaryQuiz
	end

PewterCity_Gym_EventScript_SecretarySkip::
	releaseall
	end

PewterCity_Gym_EventScript_SecretaryApproachLeft::
	applymovement LOCALID_PEWTER_GYM_GUY, PewterCity_Gym_Movement_SecretaryApproachLeft
	waitmovement 0
	return

PewterCity_Gym_EventScript_SecretaryApproachMid::
	applymovement LOCALID_PEWTER_GYM_GUY, PewterCity_Gym_Movement_SecretaryApproachMid
	waitmovement 0
	return

PewterCity_Gym_EventScript_SecretaryApproachRight::
	applymovement LOCALID_PEWTER_GYM_GUY, PewterCity_Gym_Movement_SecretaryApproachRight
	waitmovement 0
	return

PewterCity_Gym_EventScript_SecretaryQuiz::
	message PewterCity_Gym_Text_QuizQuestion1
	waitmessage
	multichoice 14, 8, MULTICHOICE_GYM_QUIZ_TYPE_COUNT, TRUE
	goto_if_ne VAR_RESULT, 1, PewterCity_Gym_EventScript_SecretaryQuizFailedExpel
	message PewterCity_Gym_Text_QuizQuestion2
	waitmessage
	multichoice 14, 8, MULTICHOICE_GYM_QUIZ_ROCK_WEAKNESS, TRUE
	goto_if_ne VAR_RESULT, 1, PewterCity_Gym_EventScript_SecretaryQuizFailedExpel
	message PewterCity_Gym_Text_QuizQuestion3
	waitmessage
	multichoice 14, 8, MULTICHOICE_GYM_QUIZ_BADGE_COUNT, TRUE
	goto_if_ne VAR_RESULT, 0, PewterCity_Gym_EventScript_SecretaryQuizFailedExpel
	msgbox PewterCity_Gym_Text_SecretaryQuizPassed
	setflag FLAG_PASSED_PEWTER_GYM_INTERVIEW
	call_if_eq VAR_TEMP_2, 0, PewterCity_Gym_EventScript_SecretaryReturnLeft
	call_if_eq VAR_TEMP_2, 1, PewterCity_Gym_EventScript_SecretaryReturnMid
	releaseall
	end

PewterCity_Gym_EventScript_SecretaryReturnLeft::
	applymovement LOCALID_PEWTER_GYM_GUY, PewterCity_Gym_Movement_SecretaryReturnLeft
	waitmovement 0
	return

PewterCity_Gym_EventScript_SecretaryReturnMid::
	applymovement LOCALID_PEWTER_GYM_GUY, PewterCity_Gym_Movement_SecretaryReturnToPost
	waitmovement 0
	return

PewterCity_Gym_EventScript_SecretaryExpel::
	msgbox PewterCity_Gym_Text_SecretaryQuizFailed
	closemessage
	goto PewterCity_Gym_EventScript_SecretaryExpelWarpOut
	end

PewterCity_Gym_EventScript_SecretaryQuizFailedExpel::
	msgbox PewterCity_Gym_Text_SecretaryQuizFailed
	closemessage
	checkmoney 1, 0
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_SecretaryExpelWarpOut
	special OverworldWhiteOutTakeMoneyLoss
	msgbox PewterCity_Gym_Text_SecretaryLostMoney
	goto PewterCity_Gym_EventScript_SecretaryExpelWarpOut
	end

PewterCity_Gym_EventScript_SecretaryExpelWarpOut::
	warp MAP_PEWTER_CITY, 2
	waitstate
	releaseall
	end

PewterCity_Gym_Movement_SecretaryApproachLeft::
	walk_down
	walk_left
	walk_left
	face_down
	step_end

PewterCity_Gym_Movement_SecretaryApproachMid::
	walk_down
	face_left
	step_end

PewterCity_Gym_Movement_SecretaryApproachRight::
	walk_down
	step_end

PewterCity_Gym_Movement_SecretaryReturnLeft::
	walk_right
	walk_right
	walk_up
	face_down
	step_end

PewterCity_Gym_Movement_SecretaryReturnToPost::
	walk_up
	face_down
	step_end

PewterCity_Gym_Movement_LiamIntercept::
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PewterCity_Gym_Movement_LiamReturnToPost::
	walk_down
	walk_left
	walk_left
	walk_left
	face_right
	step_end

@ Entrada del pasadizo (9,1), al fondo del pasillo de detrás de Brock: baja a la conexión
@ con la parte secreta, pero solo para empleados ya inscritos (si no, se le hace retroceder)
PewterCity_Gym_EventScript_SecretPassageEnter::
	lockall
	goto_if_lt VAR_PEWTER_CAVE_STATE, 5, PewterCity_Gym_EventScript_RestrictedArea
	playse SE_EXIT
	warp MAP_CONEXIONPARTESECRETABROCK, 7, 8
	waitstate
	releaseall
	end

PewterCity_Gym_EventScript_RestrictedArea::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	msgbox PewterCity_Gym_Text_RestrictedArea
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	call_if_eq VAR_RESULT, DIR_NORTH, PewterCity_Gym_EventScript_StepBackDown
	call_if_eq VAR_RESULT, DIR_EAST, PewterCity_Gym_EventScript_StepBackLeft
	call_if_eq VAR_RESULT, DIR_WEST, PewterCity_Gym_EventScript_StepBackRight
	call_if_eq VAR_RESULT, DIR_SOUTH, PewterCity_Gym_EventScript_StepBackUp
	releaseall
	end

PewterCity_Gym_EventScript_StepBackDown::
	applymovement LOCALID_PLAYER, PewterCity_Gym_Movement_WalkDown
	waitmovement 0
	return

PewterCity_Gym_EventScript_StepBackLeft::
	applymovement LOCALID_PLAYER, PewterCity_Gym_Movement_WalkLeft
	waitmovement 0
	return

PewterCity_Gym_EventScript_StepBackRight::
	applymovement LOCALID_PLAYER, PewterCity_Gym_Movement_WalkRight
	waitmovement 0
	return

PewterCity_Gym_EventScript_StepBackUp::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	return

PewterCity_Gym_Movement_WalkDown::
	walk_down
	step_end

PewterCity_Gym_Movement_WalkLeft::
	walk_left
	step_end

PewterCity_Gym_Movement_WalkRight::
	walk_right
	step_end
