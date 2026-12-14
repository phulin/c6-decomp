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
        const auto district = districts->player.GetMilitaryDomainDistrict(domain);
        if (static_cast<unsigned int>(resource) < districts->world.defs.resources.size() && district != -1)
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

// XP2 pending 0x2bcc6d0
bool Manager::CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource) {
    /* XP2 assembly
    0x2bcc6d0: push   rbp
    0x2bcc6d1: push   r14
    0x2bcc6d3: push   rbx
    0x2bcc6d4: mov    r14d,edx
    0x2bcc6d7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2bcc6dc: mov    rbx,rax
    0x2bcc6df: mov    rdi,rbx
    0x2bcc6e2: call   1e763c0 <GameCore::Player::Instance::GetLevel() const@plt>
    0x2bcc6e7: mov    ebp,eax
    0x2bcc6e9: call   1fb79a0 <GameCore::Definitions::GetCivilizationLevelDefinitions()@plt>
    0x2bcc6ee: mov    rdi,rax
    0x2bcc6f1: mov    esi,ebp
    0x2bcc6f3: call   1f1faf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::Find(unsigned int) const@plt>
    0x2bcc6f8: test   rax,rax
    0x2bcc6fb: je     2bcc70d
    0x2bcc6fd: mov    rdi,rax
    0x2bcc700: call   1fa0c10 <GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const@plt>
    0x2bcc705: mov    ecx,eax
    0x2bcc707: mov    al,0x1
    0x2bcc709: test   cl,cl
    0x2bcc70b: jne    2bcc75c
    0x2bcc70d: mov    rdi,rbx
    0x2bcc710: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc715: xor    edx,edx
    0x2bcc717: mov    ecx,0x1
    0x2bcc71c: mov    rdi,rax
    0x2bcc71f: mov    esi,r14d
    0x2bcc722: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc727: mov    ebp,eax
    0x2bcc729: mov    rdi,rbx
    0x2bcc72c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc731: mov    edx,0x1
    0x2bcc736: mov    ecx,0x1
    0x2bcc73b: mov    rdi,rax
    0x2bcc73e: mov    esi,r14d
    0x2bcc741: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc746: mov    ebx,eax
    0x2bcc748: add    ebx,ebp
    0x2bcc74a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc74f: mov    rdi,rax
    0x2bcc752: call   1eb3510 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const@plt>
    0x2bcc757: cmp    ebx,eax
    0x2bcc759: setge  al
    0x2bcc75c: pop    rbx
    0x2bcc75d: pop    r14
    0x2bcc75f: pop    rbp
    0x2bcc760: ret
    */
    xp2::unimplemented(0x2bcc6d0);
}

} // namespace GameCore::Map::Resource
