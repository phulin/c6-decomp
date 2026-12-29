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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::WorldBuilder::City {

// XP2 declaration 0x2d5c320
bool ApplyCityAttribute(::Database::IDatabaseQuery1 * pQuery, GameCore::City::Instance * pkCity);
// XP2 declaration 0x2d5c530
bool ApplyDistrictAttribute(::Database::IDatabaseQuery1 * pQuery, GameCore::District::Instance * pkDistrict);
// XP2 declaration 0x2d5bb70
void InitializeWriteQueries(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
// XP2 declaration 0x2d5c3e0
bool ReadCityAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
// XP2 declaration 0x2d5c550
bool ReadDistrictAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase);
// XP2 declaration 0x2d5bc60
void UninitializeWriteQueries();
// XP2 declaration 0x2d5bdb0
bool WriteBuilding(GameCore::WorldBuilder::IDatabasePtr pkDatabase, GameCore::BuildingTypes eBuilding, GameCore::PlayerTypes eOwner, int iPlotIndex);
// XP2 declaration 0x2d5bcf0
bool WriteCity(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::City::Instance & kCity);
// XP2 declaration 0x2d5bfe0
bool WriteCityAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::City::Instance & kCity);
// XP2 declaration 0x2d5be20
bool WriteCityBuildings(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::City::Instance & kCity);
// XP2 declaration 0x2d5beb0
bool WriteDistrict(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::District::Instance & kDistrict);
// XP2 declaration 0x2d5c1a0
bool WriteDistrictAttributes(GameCore::WorldBuilder::IDatabasePtr pkDatabase, const GameCore::District::Instance & kDistrict);

} // namespace GameCore::WorldBuilder::City
