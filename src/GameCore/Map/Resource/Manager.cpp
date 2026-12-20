#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/Map/Resource/Manager.hpp"

#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Map::Resource {

// Linux XP2 RVA 0x2bcb9e0
bool Manager::IsResourceVisible(const GameCore::Map::Improvement::Yields& rules, int player, int resource) {
    if (player == -1) return resource != -1;
    const auto* viewer = rules.players.slots.at(player).player;
    if (!viewer) throw std::logic_error("missing resource viewer");
    return IsResourceVisible(rules, *viewer, resource);
}

// Linux XP2 RVA 0x2bcba00
bool Manager::IsResourceVisible(const GameCore::Map::Improvement::Yields& rules,
    const Simulation::PlotYield::Player& player, int resource) {
    return rules.IsResourceVisible(player, resource);
}

// Linux XP2 RVA 0x2bcbed0
bool Manager::MoveHiddenResource(Simulation::Harvest::World& world, const Simulation::Wonders::World& land,
    const GameCore::Map::IInstance::Plot& origin) {
    using Simulation::FoundCity::CityHexspace;
    struct PotentialLocation {
        int plot, score;
        // Linux XP2 RVA 0x2bcd020
        bool operator<(const PotentialLocation& other) const { return score > other.score; }
    };
    const auto& rules = world.build.yields;
    std::vector<PotentialLocation> candidates;
    for (unsigned int index = 1; index < CityHexspace::GetNumPlots(); ++index) {
        const auto* target = CityHexspace::GetPlotFromCenterLocation(rules.map, origin.location, index);
        if (!target) continue;
        const int score = ScorePlotForResourceMove(world, land, origin, *target, index);
        if (score > 0) candidates.push_back({target->index, score});
    }
    if (!candidates.empty()) {
        // Score bonuses are multiples of 50, so indices 1..36 always break ties.
        std::sort(candidates.begin(), candidates.end());
        const auto* target = rules.map.GetPlot(candidates.front().plot);
        const int resource = rules.plots.at(origin.index).resource;
        const int quantity = world.build.tiles.at(origin.index).GetResourceCount();
        world.SetResourceType(*target, resource, quantity);
    }
    world.SetResourceType(origin, -1, 0);
    return !candidates.empty();
}

// Linux XP2 RVA 0x2bcc040
int Manager::ScorePlotForResourceMove(const Simulation::Harvest::World& world, const Simulation::Wonders::World& land,
    const GameCore::Map::IInstance::Plot& origin, const GameCore::Map::IInstance::Plot& target, unsigned int index) {
    const auto& rules = world.build.yields;
    const auto& from = rules.plots.at(origin.index);
    if (!world.reveal.CanHaveResource(&target, from.resource, false, land)) return 0;
    const auto& to = rules.plots.at(target.index);
    const auto distance = rules.map.GetPlotDistance(origin.location, target.location);
    unsigned int score = (3u - distance) * 400u;
    if (from.terrain == to.terrain) score += 200;
    if (from.feature == to.feature) score += 100;
    if (from.owner == to.owner) score += 50;
    return static_cast<int>(score + index);
}

// Linux XP2 RVA 0x2bcc1d0
bool Manager::CanAccessResourceForUnitProduction(const GameCore::City::BuildQueue& city,
    const Definition::CivilizationLevel* ownerLevel, const Game::GlobalParameters& parameters,
    int domain, int resource, Simulation::ProductionDiagnostics* results) {
    if (ownerLevel && ownerLevel->IsIgnoresUnitStrategicResourceRequirements()) return true;
    const auto* training = city.effects.units;
    if (!training || !training->resources) throw std::logic_error("missing production resources");
    const auto& stock = *training->resources;
    const auto owned = stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true);
    const auto imported = stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Imported, true);
    const int amount = static_cast<int>(static_cast<unsigned int>(owned) + imported);
    const int anywhere = parameters.STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE();
    if (amount >= anywhere || (amount > 0 && stock.IsFullAccessOneStrategic())) return true;
    const int local = parameters.STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT();
    const auto* districts = city.effects.districts;
    if (amount >= local && districts && districts->HasDistrictOfMilitaryDomain(domain)) return true;
    if (results && districts) {
        const auto district = districts->Roster().GetMilitaryDomainDistrict(domain);
        if (static_cast<unsigned int>(resource) < districts->Yields().defs.resources.size() && district != -1)
            results->AddString(Simulation::ProductionDiagnostics::failure,
                {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS", {resource, anywhere, local, district}});
    }
    return false;
}

// Linux XP2 RVA 0x2bcc860
bool Manager::HasResourceInTerritory(const GameCore::Map::Improvement::Builder& world,
    const Simulation::FoundCity::Player& player, int resource) {
    if (resource == -1) return false;
    for (const auto& [id, city] : player.cities) {
        const Simulation::GrowthPlots area{city, world.yields, world.game.plots};
        if (area.CountLocalResourceTypes(resource, false) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcc6d0
bool Manager::CanAccessResourceForUnitUpgrade(bool ignoresRequirements, const GameCore::Player::Resources* resources,
    const Game::GlobalParameters& parameters, DomainTypes, ResourceTypes resource) {
    if (ignoresRequirements) return true;
    if (!resources) throw std::logic_error("missing upgrade resources");
    const int owned = resources->GetResourceAmount(int(resource), Simulation::ResourceOwnership::Owned, true);
    const int imported = resources->GetResourceAmount(int(resource), Simulation::ResourceOwnership::Imported, true);
    const int amount = static_cast<int>(static_cast<unsigned>(owned) + imported);
    return amount >= parameters.STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING();
}

} // namespace GameCore::Map::Resource
