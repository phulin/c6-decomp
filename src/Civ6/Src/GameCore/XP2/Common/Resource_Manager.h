#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Resource {

class Manager {
public:
    // XP2 declaration 0x2bcb9e0
    static bool IsResourceVisible(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba00
    static bool IsResourceVisible(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba20
    static GameCore::ResourceTypes GetVisibleResource(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba50
    static GameCore::ResourceTypes GetVisibleResource(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba70
    static bool CanCityAutoHarvestResource(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::City::Instance & kCity, bool bIgnorePlotOwner);
    // XP2 declaration 0x2bcbe60
    static bool CanUnitHarvestResource(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcbb00
    static bool CanPlayerHarvestResource(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Player::Instance & kPlayer, bool bIsExclusionTest, bool bIgnoreImprovement, GameCore::Unit::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcbed0
    static bool MoveHiddenResource(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bcc040
    static int ScorePlotForResourceMove(GameCore::Map::Plot::Instance * pkOriginPlot, const GameCore::Map::Plot::Instance * pkTargetPlot, uint uiIndex);
    // XP2 declaration 0x2bcc170
    static bool CanAccessResourceForProjectProduction(const GameCore::City::Instance & kProductionCity, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc1d0
    static bool CanAccessResourceForUnitProduction(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcc450
    static bool CanAccessResourceForUnitPurchase(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcc6d0
    static bool CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc770
    static bool CanAccessResourceForUnitHealing(const GameCore::Player::Instance & kUnitOwner, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc800
    static bool CanAccessResourceForAmenities(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc860
    static bool HasResourceInTerritory(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
};

} // namespace GameCore::Map::Resource

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer,
    GameCore::ResourceTypes eResource) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER) return eResource != GameCore::ResourceTypes::NO_RESOURCE;
    return IsResourceVisible(GameCore::Context::Globals::GetPlayer(ePlayer), eResource);
}
inline bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance& kPlayer,
    GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().IsResourceVisible(eResource);
}

inline GameCore::ResourceTypes GameCore::Map::Resource::Manager::GetVisibleResource(
    const GameCore::Player::Instance& kPlayer, GameCore::ResourceTypes eResource) {
    return kPlayer.GetResources().GetVisibleResource(eResource);
}
