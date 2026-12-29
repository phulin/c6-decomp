#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::WorldBuilder::Player::Remapping { class RemapList; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

namespace GameCore::WorldBuilder::City {

class Serializer {
public:
    // XP2 declaration 0x2d5c1c0
    static bool Write(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5c6a0
    static bool Read(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
    // XP2 declaration 0x2d5cb70
    static bool GetRemappingList(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::WorldBuilder::Player::Remapping::RemapList & kList);
    // XP2 declaration 0x2d5bfa0
    static int CityIDToSerializedID(const GameCore::Player::CityID & kCityID);
    // XP2 declaration 0x2d5cb80
    static GameCore::Player::ComponentID SerializedIDToCityID(int id);
    // XP2 declaration 0x2d5cad0
    static GameCore::City::Instance * SerializedIDToCityInstance(int id);
};

} // namespace GameCore::WorldBuilder::City
