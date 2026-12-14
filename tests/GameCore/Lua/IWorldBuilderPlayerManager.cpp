#include "GameCore/Lua/IWorldBuilderPlayerManager.hpp"

// XP2 test 0x2d46610 IWorldBuilderPlayerManager::PushMethods
// XP2 test 0x2d46a70 IWorldBuilderPlayerManager::lInitializePlayer
// XP2 test 0x2d46ad0 IWorldBuilderPlayerManager::lUninitializePlayer
// XP2 test 0x2d46b20 IWorldBuilderPlayerManager::lIsPlayerInitialized
// XP2 test 0x2d46b80 IWorldBuilderPlayerManager::lSetPlayerLeader
// XP2 test 0x2d46c50 IWorldBuilderPlayerManager::lSetPlayerSlotStatus
// XP2 test 0x2d46cc0 IWorldBuilderPlayerManager::lSetPlayerStartingPosition
// XP2 test 0x2d46d40 IWorldBuilderPlayerManager::lSetLeaderStartingPosition
// XP2 test 0x2d46dc0 IWorldBuilderPlayerManager::lSetCivilizationStartingPosition
// XP2 test 0x2d46e40 IWorldBuilderPlayerManager::lSetRandomMajorStartingPosition
// XP2 test 0x2d46eb0 IWorldBuilderPlayerManager::lSetRandomMinorStartingPosition
// XP2 test 0x2d46f20 IWorldBuilderPlayerManager::lClearPlayerStartingPosition
// XP2 test 0x2d46f70 IWorldBuilderPlayerManager::lClearStartingPosition
// XP2 test 0x2d46fe0 IWorldBuilderPlayerManager::lSetPlayerEra
// XP2 test 0x2d47040 IWorldBuilderPlayerManager::lSetPlayerHasTech
// XP2 test 0x2d470b0 IWorldBuilderPlayerManager::lSetPlayerHasCivic
// XP2 test 0x2d47120 IWorldBuilderPlayerManager::lSetPlayerGold
// XP2 test 0x2d471a0 IWorldBuilderPlayerManager::lSetPlayerFaith
// XP2 test 0x2d47220 IWorldBuilderPlayerManager::lAddPlayer
// XP2 test 0x2d47270 IWorldBuilderPlayerManager::lGetSlotStatus
// XP2 test 0x2d472f0 IWorldBuilderPlayerManager::lGetPlayerConfig
// XP2 test 0x2d47740 IWorldBuilderPlayerManager::lGetMaxPlayers
// XP2 test 0x2d47760 IWorldBuilderPlayerManager::lPlayerHasTech
// XP2 test 0x2d47800 IWorldBuilderPlayerManager::lPlayerHasCivic
// XP2 test 0x2d478a0 IWorldBuilderPlayerManager::lGetStartPositionInfo
// XP2 test 0x2d479f0 IWorldBuilderPlayerManager::lGetStartPositionPlayer
