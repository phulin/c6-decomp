#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/BoostSupportFunctions.cpp.h"
#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98e0
void BoostSupportFunctions::SetUpFunctions(::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > & boosts) {
    for (auto& boost : boosts)
        if (boost.TestFunctionHash) boost.BoostTestFunction = m_techBoostFunctions[boost.TestFunctionHash];
}

// Linux XP2 RVA 0x1fca5f0
void BoostSupportFunctions::Initialize() {
    // Linux XP2 RVA 0x1fcb920
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasAnyUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasAnyUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcba20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbb20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasScout"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasScout(boost, player);
        };
    // Linux XP2 RVA 0x1fcbc20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("HasTradeRoute"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasTradeRoute(boost, player);
        };
    // Linux XP2 RVA 0x1fcbd20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("CannotDeployUnit"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return CannotDeployUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbe20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoCampKnowledge"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoCampKnowledge(boost, player);
        };
    // Linux XP2 RVA 0x1fcbf20
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoResourceToImprove"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoResourceToImprove(boost, player);
        };
    // Linux XP2 RVA 0x1fcc020
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoSpecificResource"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoSpecificResource(boost, player);
        };
    // Linux XP2 RVA 0x1fcc120
    m_techBoostFunctions[static_cast<const unsigned int&>(Utilities::MakeHash("NoTechFor"))] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoTechFor(boost, player);
        };
}

// Linux XP2 RVA 0x1fca9f0
void BoostSupportFunctions::Uninitialize() {
    m_techBoostFunctions.clear();
}

// Linux XP2 RVA 0x1fcafe0
bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    return !player.GetTargets().GetKnowledgeBase().NumKnownCamps();
}

// Linux XP2 RVA 0x1fcab20
bool BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    return player.GetTrade().CountOutgoingRoutes() < player.GetTrade().GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x1fcb120
bool BoostSupportFunctions::NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::ResourceTypes resourceNeeded = static_cast<GameCore::ResourceTypes>(
        boost.GetResourceReference()->GetCollectionIndex());
    const GameCore::ImprovementTypes improvementNeeded = static_cast<GameCore::ImprovementTypes>(
        boost.GetImprovementReference()->GetCollectionIndex());
    const GameCore::Player::Cities & cities = player.GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::AI::CityBuild & cityAi = it->GetCityBuildAI();
        const GameCore::Map::Plot::Instance * buildPlot =
            cityAi.GetBestLocationFor(improvementNeeded, resourceNeeded, false);
        if (buildPlot) return false;
    }
    return true;
}

// Linux XP2 RVA 0x1fcaee0
bool BoostSupportFunctions::CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    const GameCore::Definition::UnitReference & unitDef =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint32_t>(unitNeeded));
    if (std::strcmp(unitDef->GetDomain(), "DOMAIN_AIR") != 0) return true;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city)
        if (!city->GetPlot()->IsCoastalLand(-1)) return false;
        return true;
}

// Linux XP2 RVA 0x1fcb000
bool BoostSupportFunctions::NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const GameCore::ImprovementTypes improvementNeeded = static_cast<GameCore::ImprovementTypes>(
        boost.GetImprovementReference()->GetCollectionIndex());
    const GameCore::Player::Cities & cities = player.GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::AI::CityBuild & cityAi = it->GetCityBuildAI();
        const GameCore::Map::Plot::Instance * buildPlot = cityAi.GetBestLocationFor(
            improvementNeeded, static_cast<GameCore::ResourceTypes>(-1), boost.IsRequiresResource());
        if (buildPlot) {
            if (!boost.IsRequiresResource()) return false;
            if (player.GetResources().IsResourceVisible(buildPlot->GetResourceType())) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x1fcaa00
bool BoostSupportFunctions::HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const uint scoutTypeHash = 0x6f961899;
    const GameCore::UnitTypes scoutType = GameCore::Types::GetIndex(static_cast<GameCore::UnitTypes>(scoutTypeHash));
    if (scoutType == GameCore::UnitTypes(-1)) return false;
    if (player.GetUnits().GetNumUnitsOfType(scoutType) > 0) return true;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == scoutType) return true;
        if (city->GetBuildQueue().HasProductionProgress(scoutType)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x1fcab60
bool BoostSupportFunctions::HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    const int numNeeded = 1;
    int numOwned = player.GetUnits().GetNumUnitsOfType(unitNeeded);
    bool hasCityThatCanBuildUnit = false;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == unitNeeded ||
            city->GetBuildQueue().HasProductionProgress(unitNeeded)) {
            ++numOwned;
            hasCityThatCanBuildUnit = true;
        } else if (!hasCityThatCanBuildUnit && city->GetBuildQueue().CanTrain(
                       unitNeeded, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
            hasCityThatCanBuildUnit = true;
        }
    }
    if (!hasCityThatCanBuildUnit) return true;
    return numOwned >= numNeeded;
}

// Linux XP2 RVA 0x1fcace0
bool BoostSupportFunctions::HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!player.GetCities().GetCount()) return true;
    const GameCore::UnitTypes unitNeeded = static_cast<GameCore::UnitTypes>(
        boost.GetUnit1Reference()->GetCollectionIndex());
    int numNeeded;
    if (boost.GetNumItems() < 1) numNeeded = 1;
    else numNeeded = boost.GetNumItems();
    int numOwned = player.GetUnits().GetNumUnitsOfType(unitNeeded);
    bool hasCityThatCanBuildUnit = false;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->GetBuildQueue().GetCurrentProductionUnit() == unitNeeded ||
            city->GetBuildQueue().HasProductionProgress(unitNeeded)) {
            ++numOwned;
            hasCityThatCanBuildUnit = true;
        } else if (!hasCityThatCanBuildUnit && city->GetBuildQueue().CanTrain(
                       unitNeeded, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
            hasCityThatCanBuildUnit = true;
        }
    }
    if (!hasCityThatCanBuildUnit) return true;
    return numOwned >= numNeeded;
}

} // namespace GameCore::AI

namespace GameCore::AI {


// Linux XP2 RVA 0x1fcae90
bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!boost.GetBuildingReference()) return true;
    const auto building = static_cast<BuildingTypes>(boost.GetBuildingReference()->GetCollectionIndex());
    return !player.GetTechs().HasTechFor(building);
}

} // namespace GameCore::AI

namespace GameCore::AI {
BoostSupportFunctions::BoostSupportFunctions() = default;
}
