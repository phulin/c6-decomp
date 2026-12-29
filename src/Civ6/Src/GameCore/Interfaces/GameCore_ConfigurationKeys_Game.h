#pragma once

namespace GameCore::Configuration::Game {

Data::VariantKey Key_Game = Data::VariantManager::DefaultKeyCreator("GAME_ROOT");
Data::VariantKey Key_SyncRandomSeed = Data::VariantManager::DefaultKeyCreator("GAME_SYNC_RANDOM_SEED");
Data::VariantKey Key_StartTurn = Data::VariantManager::DefaultKeyCreator("GAME_START_TURN");
Data::VariantKey Key_StartYear = Data::VariantManager::DefaultKeyCreator("GAME_START_YEAR");
Data::VariantKey Key_TurnLimitType = Data::VariantManager::DefaultKeyCreator("GAME_TURN_LIMIT");
Data::VariantKey Key_MaxTurns = Data::VariantManager::DefaultKeyCreator("GAME_MAX_TURNS");
Data::VariantKey Key_TurnTimerType = Data::VariantManager::DefaultKeyCreator("TURN_TIMER_TYPE");
Data::VariantKey Key_TurnTimerTime = Data::VariantManager::DefaultKeyCreator("TURN_TIMER_TIME");
Data::VariantKey Key_TurnPhaseType = Data::VariantManager::DefaultKeyCreator("TURN_PHASE_TYPE");
Data::VariantKey Key_LastTurnPhaseType = Data::VariantManager::DefaultKeyCreator("LAST_TURN_PHASE_TYPE");
Data::VariantKey Key_GameSpeedName = Data::VariantManager::DefaultKeyCreator("GAME_SPEED_NAME");
Data::VariantKey Key_GameSpeedType = Data::VariantManager::DefaultKeyCreator("GAME_SPEED_TYPE");
Data::VariantKey Key_CalendarType = Data::VariantManager::DefaultKeyCreator("CALENDAR_TYPE");
Data::VariantKey Key_StartEra = Data::VariantManager::DefaultKeyCreator("GAME_START_ERA");
Data::VariantKey Key_QuickMovement = Data::VariantManager::DefaultKeyCreator("GAME_QUICK_MOVEMENT");
Data::VariantKey Key_SavedGame = Data::VariantManager::DefaultKeyCreator("SAVED_GAME");
Data::VariantKey Key_GameName = Data::VariantManager::DefaultKeyCreator("GAME_NAME");
Data::VariantKey Key_PrivateGame = Data::VariantManager::DefaultKeyCreator("PRIVATE_GAME");
Data::VariantKey Key_KickVote = Data::VariantManager::DefaultKeyCreator("KICK_VOTE");
Data::VariantKey Key_GameMode = Data::VariantManager::DefaultKeyCreator("GAME_MODE");
Data::VariantKey Key_GameState = Data::VariantManager::DefaultKeyCreator("GAME_STATE");
Data::VariantKey Key_GamePaused = Data::VariantManager::DefaultKeyCreator("GAME_PAUSED");
Data::VariantKey Key_GameReady = Data::VariantManager::DefaultKeyCreator("GAME_READY");
Data::VariantKey Key_GameHandicap = Data::VariantManager::DefaultKeyCreator("GAME_HANDICAP");
Data::VariantKey Key_RuleSet = Data::VariantManager::DefaultKeyCreator("RULESET");
Data::VariantKey Key_RuleSetName = Data::VariantManager::DefaultKeyCreator("RULESET_NAME");
Data::VariantKey Key_EnabledMods = Data::VariantManager::DefaultKeyCreator("ENABLED_MODS");
Data::VariantKey Key_RequiredMods = Data::VariantManager::DefaultKeyCreator("REQUIRED_MODS");
Data::VariantKey Key_ModID = Data::VariantManager::DefaultKeyCreator("MOD_ID");
Data::VariantKey Key_ModTitle_Loc = Data::VariantManager::DefaultKeyCreator("MOD_TITLE_KEY");
Data::VariantKey Key_WorldBuilder = Data::VariantManager::DefaultKeyCreator("WORLD_BUILDER");
Data::VariantKey Key_GameGUIDHi = Data::VariantManager::DefaultKeyCreator("GAME_GUID_HI");
Data::VariantKey Key_GameGUIDLo = Data::VariantManager::DefaultKeyCreator("GAME_GUID_LO");
Data::VariantKey Key_DisableSave = Data::VariantManager::DefaultKeyCreator("DISABLE_SAVING");
Data::VariantKey Key_NoTeams = Data::VariantManager::DefaultKeyCreator("NO_TEAMS");
Data::VariantKey Key_NoExtendedGame = Data::VariantManager::DefaultKeyCreator("NO_EXTENDED_GAME");
Data::VariantKey Key_CloudTurnPlayer = Data::VariantManager::DefaultKeyCreator("CLOUD_TURN_PLAYER");
Data::VariantKey Key_VictoryType = Data::VariantManager::DefaultKeyCreator("VICTORY_TYPE");
Data::VariantKey Key_VictoryTeam = Data::VariantManager::DefaultKeyCreator("VICTORY_TEAM");
Data::VariantKey Key_VictoryName = Data::VariantManager::DefaultKeyCreator("VICTORY_NAME");
Data::VariantKey Key_VictoryPlayerName = Data::VariantManager::DefaultKeyCreator("VICTORY_PLAYER_NAME");
Data::VariantKey Key_MatchMaking = Data::VariantManager::DefaultKeyCreator("MATCHMAKING");
Data::VariantKey Key_GameRealism = Data::VariantManager::DefaultKeyCreator("GAME_REALISM");
Data::VariantKey Key_EnabledGameModeNames = Data::VariantManager::DefaultKeyCreator("GAMEMODES_ENABLED_NAMES");

} // namespace GameCore::Configuration::Game
