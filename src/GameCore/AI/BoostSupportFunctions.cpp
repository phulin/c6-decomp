#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98e0
void BoostSupportFunctions::SetUpFunctions(::Types::Vector<BoostSupport, ::Types::LinearAlloc::Default<1, 0>>& boosts) {
    for (auto& boost : boosts)
        if (boost.TestFunctionHash) boost.BoostTestFunction = m_techBoostFunctions[boost.TestFunctionHash];
}

// Linux XP2 RVA 0x1fca5c0
BoostSupportFunctions::BoostSupportFunctions() = default;

// Linux XP2 RVA 0x1fca5f0
void BoostSupportFunctions::Initialize() {
    // Linux XP2 RVA 0x1fcb920
    m_techBoostFunctions[Utilities::MakeHash("HasAnyUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasAnyUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcba20
    m_techBoostFunctions[Utilities::MakeHash("HasUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbb20
    m_techBoostFunctions[Utilities::MakeHash("HasScout")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasScout(boost, player);
        };
    // Linux XP2 RVA 0x1fcbc20
    m_techBoostFunctions[Utilities::MakeHash("HasTradeRoute")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasTradeRoute(boost, player);
        };
    // Linux XP2 RVA 0x1fcbd20
    m_techBoostFunctions[Utilities::MakeHash("CannotDeployUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return CannotDeployUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbe20
    m_techBoostFunctions[Utilities::MakeHash("NoCampKnowledge")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoCampKnowledge(boost, player);
        };
    // Linux XP2 RVA 0x1fcbf20
    m_techBoostFunctions[Utilities::MakeHash("NoResourceToImprove")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoResourceToImprove(boost, player);
        };
    // Linux XP2 RVA 0x1fcc020
    m_techBoostFunctions[Utilities::MakeHash("NoSpecificResource")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoSpecificResource(boost, player);
        };
    // Linux XP2 RVA 0x1fcc120
    m_techBoostFunctions[Utilities::MakeHash("NoTechFor")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoTechFor(boost, player);
        };
}

// Linux XP2 RVA 0x1fca9f0
void BoostSupportFunctions::Uninitialize() {
    m_techBoostFunctions.clear();
}

namespace {
bool producingUnit(const City::BuildQueue& queue, int unit) {
    using Simulation::ProductionKind;
    return queue.GetCurrentProduction(ProductionKind::unit) == unit ||
           queue.HasProductionProgress({ProductionKind::unit, unit});
}

bool hasBoostUnits(const Player::Instance& player, int unit, int required) {
    int count = player.GetUnits()->GetNumUnitsOfType(unit);
    bool trainable = false;
    for (const auto& [id, city] : player.GetCities()->GetList()) {
        const auto& queue = city.GetBuildQueue();
        if (producingUnit(queue, unit)) {
            ++count;
            trainable = true;
        } else if (!trainable && queue.CanTrain(unit, 0, false)) {
            trainable = true;
        }
    }
    return !trainable || count >= required;
}
} // namespace

// Linux XP2 RVA 0x1fcaa00
bool BoostSupportFunctions::HasScout(const Definition::Boost&, const Player::Instance& player) {
    if (!player.GetCities()->Size()) return true;
    const int scout = int(Types::GetIndex(UnitTypes{0x6f961899}));
    if (scout == -1) return false;
    if (player.GetUnits()->GetNumUnitsOfType(scout) > 0) return true;
    for (const auto& [id, city] : player.GetCities()->GetList())
        if (producingUnit(city.GetBuildQueue(), scout)) return true;
    return false;
}

// Linux XP2 RVA 0x1fcab20
bool BoostSupportFunctions::HasTradeRoute(const Definition::Boost&, const Player::Instance& player) {
    const auto& trade = *player.GetTrade();
    const auto outgoing = trade.CountOutgoingRoutes(&player.active_upkeep()->trade->manager);
    return outgoing < trade.GetOutgoingRouteCapacity();
}

// Linux XP2 RVA 0x1fcab60
bool BoostSupportFunctions::HasAnyUnit(const Definition::Boost& boost, const Player::Instance& player) {
    if (!player.GetCities()->Size()) return true;
    return hasBoostUnits(player, boost.GetUnit1Reference(), 1);
}

// Linux XP2 RVA 0x1fcace0
bool BoostSupportFunctions::HasUnit(const Definition::Boost& boost, const Player::Instance& player) {
    if (!player.GetCities()->Size()) return true;
    const int unit = boost.GetUnit1Reference();
    const int required = boost.GetNumItems() > 0 ? boost.GetNumItems() : 1;
    return hasBoostUnits(player, unit, required);
}

// Linux XP2 RVA 0x1fcae90
bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    const int building = boost.GetBuildingReference();
    return building == -1 || !player.GetTechs()->HasTechForBuilding(player.active_upkeep()->tech_rules, building);
}

// Linux XP2 RVA 0x1fcaee0
bool BoostSupportFunctions::CannotDeployUnit(const Definition::Boost& boost, const Player::Instance& player) {
    const auto* unit = Definitions::GetUnitDefinitions().At(boost.GetUnit1Reference());
    // XP2 compares DOMAIN_AIR (rodata 0x2dfad0f) before checking coastal land.
    if (std::strcmp(unit->GetDomain(), "DOMAIN_AIR") != 0) return true;
    const auto& world = player.roster->player.world.cities;
    for (const auto& [id, city] : player.GetCities()->GetList())
        if (world.IsCoastalLand(*city.GetPlot(*world.grants.game.map), -1)) return true;
    return false;
}

// Linux XP2 RVA 0x1fcafe0
bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    return !player.GetTargets().GetKnowledgeBase().NumKnownCamps();
}

// Linux XP2 RVA 0x1fcb000
bool BoostSupportFunctions::NoResourceToImprove(const Definition::Boost& boost, const Player::Instance& player) {
    const int improvement = boost.GetImprovementReference();
    for (const auto& [id, city] : player.GetCities()->GetList()) {
        const auto* site = city.GetCityBuildAI().GetBestLocationFor(improvement, -1, boost.IsRequiresResource());
        if (!site) continue;
        if (!boost.IsRequiresResource()) return false;
        auto& game = player.roster->player.world.cities.grants.game;
        const auto& builder = game.map_instance ? game.map_instance->GetImprovementBuilder() : *game.GetSignals().build;
        const auto& rules = builder.yields;
        if (Map::Resource::Manager::IsResourceVisible(rules, player.GetID(), rules.plots.at(site->index).resource))
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x1fcb120
bool BoostSupportFunctions::NoSpecificResource(const Definition::Boost& boost, const Player::Instance& player) {
    const int resource = boost.GetResourceReference();
    const int improvement = boost.GetImprovementReference();
    for (const auto& [id, city] : player.GetCities()->GetList())
        if (city.GetCityBuildAI().GetBestLocationFor(improvement, resource, false)) return false;
    return true;
}

// Linux XP2 RVA 0x21018f0
BoostSupportFunctions::~BoostSupportFunctions() = default;

} // namespace GameCore::AI
