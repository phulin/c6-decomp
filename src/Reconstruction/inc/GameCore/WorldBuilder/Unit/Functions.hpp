#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::Unit {

// XP2 declaration 0x2d74490
void InitializeWriteQueries(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
// XP2 declaration 0x2d744c0
void UninitializeWriteQueries();
// XP2 declaration 0x2d744e0
bool WriteUnit(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::Unit::Instance & kUnit, int & iID);

} // namespace GameCore::WorldBuilder::Unit
