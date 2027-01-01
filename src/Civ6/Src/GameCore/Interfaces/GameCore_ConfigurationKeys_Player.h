#pragma once

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x3c03cc0
Data::VariantKeyPairArray<64, 64> Key_Players(64, "PLAYER_");
extern const Data::VariantKey Key_PlayerID = Data::VariantManager::DefaultKeyCreator("PLAYER_ID");
extern const Data::VariantKey Key_CivilizationTypeName = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_TYPE_NAME");
extern const Data::VariantKey Key_CivilizationTypeID = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_TYPE_ID");
extern const Data::VariantKey Key_CivilizationDescription = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_DESCRIPTION");
extern const Data::VariantKey Key_CivilizationShortDescription = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_SHORT_DESCRIPTION");
extern const Data::VariantKey Key_CivilizationAdjective = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_ADJECTIVE");
extern const Data::VariantKey Key_CivilizationLevelTypeName = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_LEVEL_TYPE_NAME");
extern const Data::VariantKey Key_CivilizationLevelTypeID = Data::VariantManager::DefaultKeyCreator("CIVILIZATION_LEVEL_TYPE_ID");
extern const Data::VariantKey Key_LeaderTypeName = Data::VariantManager::DefaultKeyCreator("LEADER_TYPE_NAME");
extern const Data::VariantKey Key_LeaderTypeID = Data::VariantManager::DefaultKeyCreator("LEADER_TYPE_ID");
extern const Data::VariantKey Key_LeaderDescription = Data::VariantManager::DefaultKeyCreator("LEADER_DESCRIPTION");
extern const Data::VariantKey Key_LeaderShortDescription = Data::VariantManager::DefaultKeyCreator("LEADER_SHORT_DESCRIPTION");
extern const Data::VariantKey Key_LeaderName = Data::VariantManager::DefaultKeyCreator("LEADER_NAME");
extern const Data::VariantKey Key_LeaderRandomPoolID = Data::VariantManager::DefaultKeyCreator("LEADER_RANDOM_POOL_ID");
extern const Data::VariantKey Key_NetworkName = Data::VariantManager::DefaultKeyCreator("NETWORK_NAME");
extern const Data::VariantKey Key_HotseatPassword = Data::VariantManager::DefaultKeyCreator("HOTSEAT_PASSWORD");
extern const Data::VariantKey Key_NickName = Data::VariantManager::DefaultKeyCreator("NICK_NAME");
extern const Data::VariantKey Key_AgendaTypeID = Data::VariantManager::DefaultKeyCreator("AGENDA_TYPE_ID");
extern const Data::VariantKey Key_AgendaTypeName = Data::VariantManager::DefaultKeyCreator("AGENDA_TYPE_NAME");
extern const Data::VariantKey Key_Team = Data::VariantManager::DefaultKeyCreator("TEAM");
extern const Data::VariantKey Key_HandicapTypeID = Data::VariantManager::DefaultKeyCreator("HANDICAP_TYPE_ID");
extern const Data::VariantKey Key_PlayerColorType = Data::VariantManager::DefaultKeyCreator("PLAYER_COLOR_TYPE");
extern const Data::VariantKey Key_PlayerColorAlternateType = Data::VariantManager::DefaultKeyCreator("PLAYER_COLOR_ALTERNATE");
extern const Data::VariantKey Key_StartingEraTypeName = Data::VariantManager::DefaultKeyCreator("STARTING_ERA_TYPE_NAME");
extern const Data::VariantKey Key_StartingGoldAmount = Data::VariantManager::DefaultKeyCreator("STARTING_GOLD_AMOUNT");
extern const Data::VariantKey Key_StartingFaithAmount = Data::VariantManager::DefaultKeyCreator("STARTING_FAITH_AMOUNT");
extern const Data::VariantKey Key_SlotStatus = Data::VariantManager::DefaultKeyCreator("SLOT_STATUS");
extern const Data::VariantKey Key_StartingPosition = Data::VariantManager::DefaultKeyCreator("STARTING_POSITION");
extern const Data::VariantKey Key_Ready = Data::VariantManager::DefaultKeyCreator("READY_STATUS");
extern const Data::VariantKey Key_ModReady = Data::VariantManager::DefaultKeyCreator("MOD_READY_STATUS");
extern const Data::VariantKey Key_WantsPause = Data::VariantManager::DefaultKeyCreator("WANTS_PAUSE");
extern const Data::VariantKey Key_HumanRequired = Data::VariantManager::DefaultKeyCreator("HUMAN_REQUIRED");
extern const Data::VariantKey Key_IsLocked = Data::VariantManager::DefaultKeyCreator("IS_LOCKED");
extern const Data::VariantKey Key_IsHidden = Data::VariantManager::DefaultKeyCreator("IS_HIDDEN");
extern const Data::VariantKey Key_IsAlive = Data::VariantManager::DefaultKeyCreator("IS_ALIVE");
extern const Data::VariantKey Key_MapPins = Data::VariantManager::DefaultKeyCreator("MAP_PINS");
extern const Data::VariantKey Key_CloudSlotNum = Data::VariantManager::DefaultKeyCreator("CLOUD_SLOT_NUM");
extern const Data::VariantKey Key_TurnWebHookURL = Data::VariantManager::DefaultKeyCreator("WEBHOOK_URL");
extern const Data::VariantKey Key_TurnWebHookFrequency = Data::VariantManager::DefaultKeyCreator("WEBHOOK_FREQUENCY");

} // namespace GameCore::Configuration::Player
