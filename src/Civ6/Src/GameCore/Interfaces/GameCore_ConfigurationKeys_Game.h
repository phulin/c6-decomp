#pragma once

namespace GameCore::Configuration::Game {

extern const Data::VariantKey Key_Game = Data::VariantManager::DefaultKeyCreator("GAME_ROOT");
extern const Data::VariantKey Key_SyncRandomSeed = Data::VariantManager::DefaultKeyCreator("GAME_SYNC_RANDOM_SEED");
extern const Data::VariantKey Key_StartTurn = Data::VariantManager::DefaultKeyCreator("GAME_START_TURN");
extern const Data::VariantKey Key_StartYear = Data::VariantManager::DefaultKeyCreator("GAME_START_YEAR");
extern const Data::VariantKey Key_TurnLimitType = Data::VariantManager::DefaultKeyCreator("GAME_TURN_LIMIT");
extern const Data::VariantKey Key_MaxTurns = Data::VariantManager::DefaultKeyCreator("GAME_MAX_TURNS");
extern const Data::VariantKey Key_TurnTimerType = Data::VariantManager::DefaultKeyCreator("TURN_TIMER_TYPE");
extern const Data::VariantKey Key_TurnTimerTime = Data::VariantManager::DefaultKeyCreator("TURN_TIMER_TIME");
extern const Data::VariantKey Key_TurnPhaseType = Data::VariantManager::DefaultKeyCreator("TURN_PHASE_TYPE");
extern const Data::VariantKey Key_LastTurnPhaseType = Data::VariantManager::DefaultKeyCreator("LAST_TURN_PHASE_TYPE");
extern const Data::VariantKey Key_GameSpeedName = Data::VariantManager::DefaultKeyCreator("GAME_SPEED_NAME");
extern const Data::VariantKey Key_GameSpeedType = Data::VariantManager::DefaultKeyCreator("GAME_SPEED_TYPE");
extern const Data::VariantKey Key_CalendarType = Data::VariantManager::DefaultKeyCreator("CALENDAR_TYPE");
extern const Data::VariantKey Key_StartEra = Data::VariantManager::DefaultKeyCreator("GAME_START_ERA");
extern const Data::VariantKey Key_QuickMovement = Data::VariantManager::DefaultKeyCreator("GAME_QUICK_MOVEMENT");
extern const Data::VariantKey Key_SavedGame = Data::VariantManager::DefaultKeyCreator("SAVED_GAME");
extern const Data::VariantKey Key_GameName = Data::VariantManager::DefaultKeyCreator("GAME_NAME");
extern const Data::VariantKey Key_PrivateGame = Data::VariantManager::DefaultKeyCreator("PRIVATE_GAME");
extern const Data::VariantKey Key_KickVote = Data::VariantManager::DefaultKeyCreator("KICK_VOTE");
extern const Data::VariantKey Key_GameMode = Data::VariantManager::DefaultKeyCreator("GAME_MODE");
extern const Data::VariantKey Key_GameState = Data::VariantManager::DefaultKeyCreator("GAME_STATE");
extern const Data::VariantKey Key_GamePaused = Data::VariantManager::DefaultKeyCreator("GAME_PAUSED");
extern const Data::VariantKey Key_GameReady = Data::VariantManager::DefaultKeyCreator("GAME_READY");
extern const Data::VariantKey Key_GameHandicap = Data::VariantManager::DefaultKeyCreator("GAME_HANDICAP");
extern const Data::VariantKey Key_RuleSet = Data::VariantManager::DefaultKeyCreator("RULESET");
extern const Data::VariantKey Key_RuleSetName = Data::VariantManager::DefaultKeyCreator("RULESET_NAME");
extern const Data::VariantKey Key_EnabledMods = Data::VariantManager::DefaultKeyCreator("ENABLED_MODS");
extern const Data::VariantKey Key_RequiredMods = Data::VariantManager::DefaultKeyCreator("REQUIRED_MODS");
extern const Data::VariantKey Key_ModID = Data::VariantManager::DefaultKeyCreator("MOD_ID");
extern const Data::VariantKey Key_ModTitle_Loc = Data::VariantManager::DefaultKeyCreator("MOD_TITLE_KEY");
extern const Data::VariantKey Key_WorldBuilder = Data::VariantManager::DefaultKeyCreator("WORLD_BUILDER");
extern const Data::VariantKey Key_GameGUIDHi = Data::VariantManager::DefaultKeyCreator("GAME_GUID_HI");
extern const Data::VariantKey Key_GameGUIDLo = Data::VariantManager::DefaultKeyCreator("GAME_GUID_LO");
extern const Data::VariantKey Key_DisableSave = Data::VariantManager::DefaultKeyCreator("DISABLE_SAVING");
extern const Data::VariantKey Key_NoTeams = Data::VariantManager::DefaultKeyCreator("NO_TEAMS");
extern const Data::VariantKey Key_NoExtendedGame = Data::VariantManager::DefaultKeyCreator("NO_EXTENDED_GAME");
extern const Data::VariantKey Key_CloudTurnPlayer = Data::VariantManager::DefaultKeyCreator("CLOUD_TURN_PLAYER");
extern const Data::VariantKey Key_VictoryType = Data::VariantManager::DefaultKeyCreator("VICTORY_TYPE");
extern const Data::VariantKey Key_VictoryTeam = Data::VariantManager::DefaultKeyCreator("VICTORY_TEAM");
extern const Data::VariantKey Key_VictoryName = Data::VariantManager::DefaultKeyCreator("VICTORY_NAME");
extern const Data::VariantKey Key_VictoryPlayerName = Data::VariantManager::DefaultKeyCreator("VICTORY_PLAYER_NAME");
extern const Data::VariantKey Key_MatchMaking = Data::VariantManager::DefaultKeyCreator("MATCHMAKING");
extern const Data::VariantKey Key_GameRealism = Data::VariantManager::DefaultKeyCreator("GAME_REALISM");
extern const Data::VariantKey Key_EnabledGameModeNames = Data::VariantManager::DefaultKeyCreator("GAMEMODES_ENABLED_NAMES");

} // namespace GameCore::Configuration::Game
