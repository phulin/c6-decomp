#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class UnitID; }
namespace GameCore::WorldBuilder::Player::Remapping { class RemapList; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::Unit {

class Serializer {
public:
    // XP2 declaration 0x2d745e0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d746c0
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d74870
    static bool GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList);
    // XP2 declaration 0x2d74880
    static int UnitIDToSerializedID(const GameCore::Player::UnitID & kUnitID);
};

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::Unit { class Instance; }

namespace GameCore::WorldBuilder::Unit {

// XP2 declaration 0x2d74490
void InitializeWriteQueries(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
// XP2 declaration 0x2d744c0
void UninitializeWriteQueries();
// XP2 declaration 0x2d744e0
bool WriteUnit(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::Unit::Instance & kUnit, int & iID);

} // namespace GameCore::WorldBuilder::Unit
