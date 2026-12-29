#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"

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
