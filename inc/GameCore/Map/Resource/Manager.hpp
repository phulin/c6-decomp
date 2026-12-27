#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/City/Operations/ResultsType.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "uint.hpp"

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
