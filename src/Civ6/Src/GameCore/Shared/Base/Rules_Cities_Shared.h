#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Cities::Shared {

class Instance {
public:
    // XP2 declaration 0x26ac210
    Instance();
    // XP2 declaration 0x26ac220
    const GameCore::Map::Plot::Instance * GetBestWonderLocation(const GameCore::City::Instance * pCity, GameCore::BuildingTypes eWonder);
    // XP2 declaration 0x26ac310
    const bool IsGreatWorkReligious(GameCore::GreatWorkTypes eGreatWorkType);
    // XP2 declaration 0x26ac370
    void TransferCityProperties(const ::Data::TypedVariantMap kProperties, GameCore::City::Instance * pkToCity) const;
    // XP2 declaration 0x26ac3c0
    void OnCityBuildingOverrideAdded(GameCore::City::Instance & kCity, GameCore::BuildingTypes eOldBuilding, GameCore::BuildingTypes eNewBuilding) const;
    // XP2 declaration 0x26ac410
    void OnCityBuildingOverrideRemoved(GameCore::City::Instance & kCity, GameCore::BuildingTypes eOldBuilding, GameCore::BuildingTypes eNewBuilding) const;
    // XP2 declaration 0x26ac420
    void RelocateBuildingGreatWorks(GameCore::City::Instance & kCity, const eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & aGreatWorkIndices) const;
    // XP2 declaration 0x26ac590
    static const GameCore::City::Instance * GetNearestPlayerCity(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, int iMaxDistance);
};

} // namespace GameCore::Rules::Cities::Shared
