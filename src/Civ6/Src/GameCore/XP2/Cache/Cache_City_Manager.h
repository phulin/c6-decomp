#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::District { class Instance; }
namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::City {

class Manager {
public:
    // XP2 declaration 0x271c100
    static const GameCore::Cache::City::Instance * GetCity(const GameCore::Player::ComponentID & kCityID);
    // XP2 declaration 0x271c170
    static const GameCore::Cache::City::Instance * GetCityAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c1f0
    static const GameCore::Cache::District::Instance * GetDistrict(const GameCore::Player::ComponentID & kDistrictID);
    // XP2 declaration 0x271c260
    static const GameCore::Cache::District::Instance * GetDistrictAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c2e0
    static const GameCore::Cache::District::Instance * GetDistrictAt(uint uiPlotIndex);
    // XP2 declaration 0x271c370
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x271c390
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int iPlotIndex);
    // XP2 declaration 0x271c3c0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(int x, int y);
    // XP2 declaration 0x271c3f0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c410
    static int GetCityIndexFromPlot(const GameCore::Player::ComponentID & kCityID, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x271c4b0
    static bool CanStartOperation(const GameCore::Player::ComponentID & kCity, GameCore::City::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x271c5c0
    static void RequestOperation(const GameCore::Player::ComponentID & kCity, GameCore::City::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x271c6c0
    static bool CanStartCommand(const GameCore::Player::ComponentID & kCityOrDistrict, GameCore::City::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x271c820
    static void RequestCommand(const GameCore::Player::ComponentID & kCityOrDistrict, GameCore::City::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters);
};

} // namespace GameCore::Cache::City
