#include "Data/VariantKey.hpp"
#ifdef _MSC_VER
// XP2 inlines the 64 player-key assignments in the startup initializer.
#include "Data/VariantKeyPairArray.inl"
#else
#include "Data/VariantKeyPairArray.hpp"
#endif
#include "Data/VariantManager.hpp"
#include "au/GameCore/Configuration/Keys.cpp.h"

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

namespace GameCore::Configuration::Map {

Data::VariantKey Key_Map = Data::VariantManager::DefaultKeyCreator("MAP_ROOT");
Data::VariantKey Key_MapName = Data::VariantManager::DefaultKeyCreator("MAP_NAME");
Data::VariantKey Key_MapImportFilename = Data::VariantManager::DefaultKeyCreator("MAP_IMPORT_FILENAME");
Data::VariantKey Key_IsWrapOn = Data::VariantManager::DefaultKeyCreator("MAP_WRAP_ON");
Data::VariantKey Key_MapSize = Data::VariantManager::DefaultKeyCreator("MAP_SIZE");
Data::VariantKey Key_IsRandomMapSize = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SIZE");
Data::VariantKey Key_MapScript = Data::VariantManager::DefaultKeyCreator("MAP_SCRIPT");
Data::VariantKey Key_IsRandomMapScript = Data::VariantManager::DefaultKeyCreator("IS_RANDOM_MAP_SCRIPT");
Data::VariantKey Key_RandomSeed = Data::VariantManager::DefaultKeyCreator("RANDOM_SEED");
Data::VariantKey Key_MinMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MAJOR_PLAYERS");
Data::VariantKey Key_MaxMajorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MAJOR_PLAYERS");
Data::VariantKey Key_MinMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MIN_MINOR_PLAYERS");
Data::VariantKey Key_MaxMinorPlayers = Data::VariantManager::DefaultKeyCreator("MAP_MAX_MINOR_PLAYERS");
Data::VariantKey Key_IsWorldBuilder = Data::VariantManager::DefaultKeyCreator("MAP_IS_WORLD_BUILDER");
Data::VariantKey Key_MapTemperatureType = Data::VariantManager::DefaultKeyCreator("temperature");
Data::VariantKey Key_StartingTemperatureAverageValue = Data::VariantManager::DefaultKeyCreator("StartingTemperatureAverageValue");
Data::VariantKey Key_MinFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MIN_FLOODPLAIN_SIZE");
Data::VariantKey Key_MaxFloodplainSize = Data::VariantManager::DefaultKeyCreator("MAP_MAX_FLOODPLAIN_SIZE");

} // namespace GameCore::Configuration::Map

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x3c03cc0
Data::VariantKeyPairArray<64, 64> Key_Players(64, "PLAYER_");
Data::VariantKey Key_PlayerID = Data::VariantManager::DefaultKeyCreator("PLAYER_ID");
Data::VariantKey Key_CivilizationTypeName = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_TYPE_NAME");
Data::VariantKey Key_CivilizationTypeID = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_TYPE_ID");
Data::VariantKey Key_CivilizationDescription = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_DESCRIPTION");
Data::VariantKey Key_CivilizationShortDescription = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_SHORT_DESCRIPTION");
Data::VariantKey Key_CivilizationAdjective = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_ADJECTIVE");
Data::VariantKey Key_CivilizationLevelTypeName = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_LEVEL_TYPE_NAME");
Data::VariantKey Key_CivilizationLevelTypeID = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_LEVEL_TYPE_ID");
Data::VariantKey Key_LeaderTypeName = Data::VariantManager::DefaultKeyCreator("LEADER_TYPE_NAME");
Data::VariantKey Key_LeaderTypeID = Data::VariantManager::DefaultKeyCreator("LEADER_TYPE_ID");
Data::VariantKey Key_LeaderDescription = Data::VariantManager::DefaultKeyCreator("LEADER_DESCRIPTION");
Data::VariantKey Key_LeaderShortDescription = Data::VariantManager::DefaultKeyCreator("LEADER_SHORT_DESCRIPTION");
Data::VariantKey Key_LeaderName = Data::VariantManager::DefaultKeyCreator("LEADER_NAME");
Data::VariantKey Key_LeaderRandomPoolID = Data::VariantManager::DefaultKeyCreator("LEADER_RANDOM_POOL_ID");
Data::VariantKey Key_NetworkName = Data::VariantManager::DefaultKeyCreator("NETWORK_NAME");
Data::VariantKey Key_HotseatPassword = Data::VariantManager::DefaultKeyCreator("HOTSEAT_PASSWORD");
Data::VariantKey Key_NickName = Data::VariantManager::DefaultKeyCreator("NICK_NAME");
Data::VariantKey Key_AgendaTypeID = Data::VariantManager::DefaultKeyCreator("AGENDA_TYPE_ID");
Data::VariantKey Key_AgendaTypeName = Data::VariantManager::DefaultKeyCreator("AGENDA_TYPE_NAME");
Data::VariantKey Key_Team = Data::VariantManager::DefaultKeyCreator("TEAM");
Data::VariantKey Key_HandicapTypeID = Data::VariantManager::DefaultKeyCreator("HANDICAP_TYPE_ID");
Data::VariantKey Key_PlayerColorType = Data::VariantManager::DefaultKeyCreator("PLAYER_COLOR_TYPE");
Data::VariantKey Key_PlayerColorAlternateType = Data::VariantManager::DefaultKeyCreator("PLAYER_COLOR_ALTERNATE");
Data::VariantKey Key_StartingEraTypeName = Data::VariantManager::DefaultKeyCreator("STARTING_ERA_TYPE_NAME");
Data::VariantKey Key_StartingGoldAmount = Data::VariantManager::DefaultKeyCreator("STARTING_GOLD_AMOUNT");
Data::VariantKey Key_StartingFaithAmount = Data::VariantManager::DefaultKeyCreator("STARTING_FAITH_AMOUNT");
Data::VariantKey Key_SlotStatus = Data::VariantManager::DefaultKeyCreator("SLOT_STATUS");
Data::VariantKey Key_StartingPosition = Data::VariantManager::DefaultKeyCreator("STARTING_POSITION");
Data::VariantKey Key_Ready = Data::VariantManager::DefaultKeyCreator("READY_STATUS");
Data::VariantKey Key_ModReady = Data::VariantManager::DefaultKeyCreator("MOD_READY_STATUS");
Data::VariantKey Key_WantsPause = Data::VariantManager::DefaultKeyCreator("WANTS_PAUSE");
Data::VariantKey Key_HumanRequired = Data::VariantManager::DefaultKeyCreator("HUMAN_REQUIRED");
Data::VariantKey Key_IsLocked = Data::VariantManager::DefaultKeyCreator("IS_LOCKED");
Data::VariantKey Key_IsHidden = Data::VariantManager::DefaultKeyCreator("IS_HIDDEN");
Data::VariantKey Key_IsAlive = Data::VariantManager::DefaultKeyCreator("IS_ALIVE");
Data::VariantKey Key_MapPins = Data::VariantManager::DefaultKeyCreator("MAP_PINS");
Data::VariantKey Key_CloudSlotNum = Data::VariantManager::DefaultKeyCreator("CLOUD_SLOT_NUM");
Data::VariantKey Key_TurnWebHookURL = Data::VariantManager::DefaultKeyCreator("WEBHOOK_URL");
Data::VariantKey Key_TurnWebHookFrequency = Data::VariantManager::DefaultKeyCreator("WEBHOOK_FREQUENCY");

} // namespace GameCore::Configuration::Player
