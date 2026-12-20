#include "Simulation/Stats/Units.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "Platform/CriticalSection.hpp"

#include <algorithm>
#include <atomic>
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2142af0
UnitInfluenceJob::UnitInfluenceJob() noexcept {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}

// Linux XP2 RVA 0x2142b20
void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector* paUnits, AvailableUnitsVector* paAvailableUnits, InfluenceVector* paInfluence, InfluenceVector* paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock) {
    m_eForPlayer = eForPlayer;
    m_paUnits = paUnits;
    m_paAvailableUnits = paAvailableUnits;
    m_paInfluence = paInfluence;
    m_paReligiousInfluence = paReligiousInfluence;
    m_pkInfluenceLock = pkInfluenceLock;
}

// Linux XP2 RVA 0x2142b40
void UnitInfluenceJob::ExecuteIndex(unsigned int uiIndex) {
    struct CellLock {
        Platform::CriticalSection* section;
        explicit CellLock(Platform::CriticalSection* lock) : section(lock) {
            if (section) section->Enter();
        }
        ~CellLock() { if (section) section->Leave(); }
    };
    if (!sites_) throw std::logic_error("influence requires a world binding");
    const auto& unit = *m_paUnits->at(uiIndex);
    auto& builder = sites_->terrain.builder;
    auto& grants = builder.game.grants;
    const auto& map = *grants.game.map;
    const auto& roster = grants.players.at(unit.GetOwner()).movement;
    const auto& moving = roster.units.at(unit.GetID());
    const int range = unit.range;
    const Simulation::Stats::Unit stats{unit.health, unit.GetType(), moving.GetDomain(),
        moving.ranged_combat, moving.bombard_combat, unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
    const auto bombard = stats.GetBombardCombat();
    const auto melee = unit.health.GetCombat(false);
    int attack;
    if (bombard > 0) {
        const auto* parameters = Context::Globals::GetParameters();
        if (!parameters) throw std::logic_error("missing bombard combat parameter");
        attack = static_cast<int>(unsigned(bombard) -
                                  unsigned(parameters->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER()));
    } else {
        attack = stats.GetRangedCombat();
    }
    const bool religious = unit.GetReligion().GetSpreadCharges() > 0;
    const auto strength = static_cast<short>(religious ? unit.GetReligion().GetReligiousStrength(moving)
                                                       : std::max(melee, attack));
    const auto origin = unit.GetLocation();
    Planning::PlotsOnly reachable;
    if (moving.GetDomain() == 1) {
        CellLock lock(m_pkInfluenceLock);
        for (int dx = -range; dx <= range; ++dx)
            for (int dy = -range; dy <= range; ++dy) {
                const int index = map.GetPlotIndexFromDeltaWithRangeCheck(origin, dx, dy, range);
                if (index >= 0) m_paInfluence->at(index) += strength;
            }
        return;
    }

    reachable.Initialize(moving, range > 0, 1);
    const auto* group = roster.GetFormation(unit.GetID());
    if (!group) throw std::logic_error("influence search requires a live formation");
    if (search_) {
        // The occupancy query owns mutable scratch storage. Bind it separately per search.
        const auto& shared = search_->placement;
        Rules::Players::Shared::Instance placement{map, *group, roster.units, unit.GetOwner(),
            unit.GetLocationLayer(grants.occupants)};
        placement.definitions = shared.definitions;
        placement.players = shared.players;
        placement.relations = shared.relations;
        placement.unlock_embarkation = shared.unlock_embarkation;
        placement.technologies = shared.technologies;
        placement.civics = shared.civics;
        placement.clans_active = shared.clans_active;
        placement.bribe_turns = shared.bribe_turns;
        placement.clan_excludes = shared.clan_excludes;
        placement.find_alternate = shared.find_alternate;
        placement.improvements = shared.improvements;
        placement.plot_unit_limit = shared.plot_unit_limit;
        Planning::Instance planner;
        auto& live = grants.players.at(unit.GetOwner()).units.at(unit.GetID());
        planner.bindPlacement(live, grants, placement, plots_);
        planner.bindSearch(search_->pool, grants.game.visibility->GetVisibility(unit.GetOwner()), search_->costs);
        Formation::Movement::searchWithPlanner(group, planner, reachable, true, 1, 0x311);
    } else {
        const auto* planner = unit.GetAiPlanner();
        if (!planner || planner->GetUnit() != &unit)
            throw std::logic_error("influence search requires formation placement and visibility");
        Formation::Movement::searchWithPlanner(group, *planner, reachable, true, 1, 0x311);
    }
    Planning::PlotsOnly::PlotCoordVector extra;
    extra.reserve(36);
    const auto append = [&](PlotCoord location) {
        if (std::find(extra.begin(), extra.end(), location) == extra.end()) extra.push_back(location);
    };
    for (const auto& from : reachable) {
        for (int dx = -range; dx <= range; ++dx)
            for (int dy = -range; dy <= range; ++dy) {
                const auto* p = map.GetPlotFromDeltaWithRangeCheck(from, dx, dy, range);
                if (p && std::find(reachable.begin(), reachable.end(), p->location) == reachable.end())
                    append(p->location);
            }
    }
    if (raids_ && raids_->Effects(unit).CanConductRaid()) {
        // Linux XP2 RVA 0x21437b0
        const auto raid = [&](const Map::IInstance::Plot* p) {
            if (!builder.yields.plots.at(p->index).IsWater(builder.yields.defs)) append(p->location);
        };
        for (const auto& from : reachable) map.IterateRing(from, 1, raid);
    }
    CellLock lock(m_pkInfluenceLock);
    auto& primary = religious ? *m_paReligiousInfluence : *m_paInfluence;
    for (const auto& location : reachable) primary.at(map.GetPlotIndex(location)) += strength;
    for (const auto& location : extra) m_paInfluence->at(map.GetPlotIndex(location)) += strength;
}

// Linux XP2 RVA 0x21434a0
UnitInfluenceJob::~UnitInfluenceJob() = default;

// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(uint32_t) {
    const auto count = m_paAvailableUnits->size();
    for (unsigned i = 0; i < count; ++i) {
        long expected = 0;
        if (std::atomic_ref((*m_paAvailableUnits)[i]).compare_exchange_strong(expected, 1))
            ExecuteIndex(i);
    }
}

// Linux XP2 RVA 0x2145220
UnitInfluenceJob::UnitInfluenceJob(UnitInfluenceJob&&) noexcept = default;

void UnitInfluenceJob::bindWorld(Simulation::DistrictConstruction::World& sites, const Simulation::CoastalRaid::Capture* raids,
               const Simulation::InfluenceSearch* search,
               std::span<const Simulation::Movement::Plot> plots) {
    sites_ = &sites;
    raids_ = raids;
    search_ = search;
    plots_ = plots;
}

} // namespace GameCore::AI
