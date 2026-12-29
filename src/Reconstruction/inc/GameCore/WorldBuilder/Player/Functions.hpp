#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::Player {

// XP2 declaration 0x2d6c820
const char * GetConfigCivilizationLevelTypeName(GameCore::CivilizationLevelTypes eCivLevel);
// XP2 declaration 0x2d6c7d0
const char * GetConfigCivilizationTypeName(GameCore::CivilizationTypes eCiv);
// XP2 declaration 0x2d6c870
const char * GetConfigEraTypeName(GameCore::EraTypes eEra);
// XP2 declaration 0x2d6c780
const char * GetConfigLeaderTypeName(GameCore::LeaderTypes eLeader);
// XP2 declaration 0x2d6f370
bool WritePlayer(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::PlayerTypes eID);

} // namespace GameCore::WorldBuilder::Player
