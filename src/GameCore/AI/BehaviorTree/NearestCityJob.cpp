#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include <type_traits>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7400
void NearestCityJob::Initialize(const Player::Instance& owner, unsigned unitId, DistrictTypes goal) {
    m_ownerId = PlayerTypes(owner.GetID());
    m_unitId = unitId;
    m_goalDistrict = goal;
    context = &owner.GetBehaviorTreeManager();
}

// Linux XP2 RVA 0x26d7460
NearestCityJob::NearestCityJob(const NearestCityJob&) = default;

// Linux XP2 RVA 0x26d74c0
unsigned NearestCityJob::GetUnit() const { return m_unitId; }

// Linux XP2 RVA 0x26d74d0
PlotCoord NearestCityJob::GetPlot() const { return PlotCoord::Copy(m_bestLocation); }

// Linux XP2 RVA 0x26d7500
GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

// Linux XP2 RVA 0x26d7510
bool NearestCityJob::GetNeedsGreatWorkBuilding() const { return m_needsGreatWorkBuilding; }

// Linux XP2 RVA 0x26d76e0
NearestCityJob::~NearestCityJob() = default;

// Linux XP2 RVA 0x26d7700
void NearestCityJob::Execute(const uint32_t) {
    if (!context || !context->grants || !context->grants->game.map)
        throw std::logic_error("nearest city search needs a map and unit roster");
    auto& grants = *context->grants;
    const auto& map = *grants.game.map;
    // State() would insert a missing roster from a worker.
    const auto roster = grants.players.find(int(m_ownerId));
    if (roster == grants.players.end()) return;
    const auto* unit = roster->second.FindByID(m_unitId);
    if (!unit || unit->operations.IsDelayedDeath() || !unit->GetLocation().IsValid()) return;
    if (int(unit->GetGreatPerson().GetClass()) != -1) {
        const auto* commands = grants.game.commands;
        const auto* activation = commands ? commands->worlds.great_people : nullptr;
        if (!activation || &activation->world.grants != &grants)
            throw std::logic_error("nearest city search needs live Great Person activation rules");
        if (!activation->GetIndividualDefinition(*unit))
            throw std::logic_error("nearest city search needs a Great Person individual");
        std::vector<unsigned> plots;
        activation->GetActivationPlots(int(unit->GetGreatPerson().GetIndividual()), int(m_ownerId), plots);

        const auto origin = PlotCoord::Copy(unit->GetLocation());
        const auto* source = unit->GetPlot(map);
        if (!source) throw std::logic_error("Great Person is outside the map");
        const auto originIndex = source->GetIndex(map);
        const auto& owner = grants.game.players.at(int(m_ownerId));
        bool found = false, danger = false;
        int bestDistance = 0;
        // A threatened choice stays provisional even against farther candidates.
        // The district pass continues the same search, including after a success.
        auto consider = [&](int distance, auto position) {
            if (!danger && found && distance >= bestDistance) return;
            if (!owner.influence_map) throw std::logic_error("Great Person search needs an influence map");
            const int influence = owner.GetInfluenceMap().GetInfluence(position);
            if (!danger && influence > 0 && m_bestLocation.IsValid()) return;
            Simulation::GreatPeople::ActivationResults results;
            const auto location = [&] {
                if constexpr (std::is_same_v<decltype(position), int>)
                    return map.GetPlot(position)->GetLocation();
                else return position;
            }();
            if (activation->CanActivate(*unit, PlotCoord::Copy(location), results)) {
                m_bestLocation = location;
                bestDistance = distance;
                danger = influence > 0;
                found = true;
            } else {
                if (results.district != -1) m_neededDistrict = DistrictTypes(results.district);
                m_needsGreatWorkBuilding |= results.work_slot;
            }
        };
        for (const int index : plots)
            consider(map.GetPlotDistance(originIndex, index), index);
        const auto* districts = owner.GetDistricts();
        if (!districts) throw std::logic_error("Great Person search needs the player district list");
        for (const auto& [id, district] : districts->districts) {
            const auto location = district->GetLocation(map);
            consider(map.GetPlotDistance(origin, location), location);
        }
        return;
    }

    const auto origin = PlotCoord::Copy(unit->GetLocation());
    const auto& owner = grants.game.players.at(int(m_ownerId));
    const auto* cities = owner.GetCities();
    if (cities && cities->cities.empty()) return;
    const auto* components = grants.game.components;
    const auto* upgrades = components ? Unit::Upgrade::Manager::Get(*components) : nullptr;
    if (!upgrades) throw std::logic_error("nearest city search needs the unit upgrade manager");
    const auto& upgrade = *upgrades;
    const auto& world = upgrade.lifetime.world;
    if (!cities) {
        const auto player = world.players.find(int(m_ownerId));
        if (player == world.players.end()) return;
        cities = &player->second;
    }
    int district = int(m_goalDistrict);
    int bestDistance = 0;
    bool found = false;
    for (const auto& [id, city] : cities->cities) {
        const int domain = unit->GetDefinition(grants)->domain;
        const int resource = upgrade.ResourceForUpgrade(unit);
        if (resource != -1 && !Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
                upgrade.ignore_strategic, upgrade.RequireExecution(unit->GetOwner()).training.resources, context->game->GetParameters(),
                DomainTypes(domain), ResourceTypes(resource))) continue;

        auto location = PlotCoord::Copy(city.GetLocation());
        const auto* districts = city.GetDistricts().production;
        if (domain == 0 && !world.IsCoastalLand(*map.GetPlot(location), -1) && districts) {
            // XP2 carries this choice into subsequent city iterations.
            const auto harbor = districts->Roster().GetDistrictIndex(static_cast<int>(0xcbecc739u));
            if (harbor != -1) district = harbor;
        }
        if (districts) {
            if (const auto* target = districts->GetDistrict(district, false))
                location = target->GetLocation(map);
        }
        const int distance = map.GetPlotDistance(origin, location);
        if (found && distance >= bestDistance) continue;
        if (domain == 0) {
            const auto* plot = map.GetPlot(location);
            if (!world.plots.at(plot->index).water && !world.IsCoastalLand(*plot, -1)) continue;
        }
        m_bestLocation = location;
        found = true;
        bestDistance = distance;
    }
}

// Linux XP2 RVA 0x26d8090
NearestCityJob::NearestCityJob(NearestCityJob&&) = default;

// Linux XP2 RVA 0x26d8130
NearestCityJob::NearestCityJob()
    : m_bestLocation(PlotCoord::Default()), m_needsGreatWorkBuilding(false), m_neededDistrict{-1} {}

} // namespace GameCore::AI::BehaviorTree
