#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Unit {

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

} // namespace xp2::GameCore::WorldBuilder::Unit
