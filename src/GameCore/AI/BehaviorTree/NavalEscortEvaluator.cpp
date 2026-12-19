#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2702db0
NavalEscortEvaluator::NavalEscortEvaluator(unsigned int numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}

// Linux XP2 RVA 0x2702f30
bool NavalEscortEvaluator::ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits) {
    const auto* globalMap = Context::Globals::GetMap();
    std::vector<Unit::Instance*> chosen;
    chosen.reserve(availableUnits.size());
    int furthestDistance = 0;
    for (auto* unit : availableUnits) {
        if (!unit) continue;
        auto* grants = unit->roster;
        if (!grants && (Context::Globals::GetContext() || Context::Globals::GetGame())) {
            const auto& owner = Context::Globals::GetPlayer(PlayerTypes{unit->GetOwner()});
            grants = owner.game ? owner.game->grants : nullptr;
        }
        if (!grants) continue;
        const auto& roster = grants->State(unit->GetOwner());
        const auto mover = roster.movement.units.find(unit->GetID());
        if (mover == roster.movement.units.end() || mover->second.GetDomain() != 0) continue;
        const auto* formation = roster.movement.GetFormation(unit->GetID());
        if (!formation || Simulation::FormationCommands::GetUnitCount(*formation) != 1) continue;
        if (Simulation::Harvest::GetFormationClass(*grants, *unit) != 3) continue;
        int distance = 0;
        if (grants->game.map) distance = grants->game.map->GetPlotDistance(unit->GetLocation(), m_opCenter);
        else if (globalMap) distance = globalMap->GetPlotDistance(unit->GetLocation(), m_opCenter);
        else continue;
        if (m_range >= 0 && distance >= m_range) continue;
        if (distance < furthestDistance || chosen.size() < m_escortsNeeded) {
            chosen.push_back(unit);
            if (distance > furthestDistance) furthestDistance = distance;
        }
    }
    availableUnits = chosen;
    return !availableUnits.empty();
}

} // namespace GameCore::AI::BehaviorTree
