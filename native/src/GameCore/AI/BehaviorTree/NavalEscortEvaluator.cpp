#include "Types/Vector.inl"

#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2702db0
NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}

// Linux XP2 RVA 0x2702f30
bool NavalEscortEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    const GameCore::Map::Instance *const map =
        GameCore::Context::Globals::GetMap();
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > desiredUnits;
    desiredUnits.reserve(availableUnits.size());

    int furthestRange = 0;
    for (GameCore::Unit::Instance *const unit : availableUnits) {
        if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA &&
            unit->GetFormation()->GetUnitCount() == 1 &&
            unit->GetFormationClass() == GameCore::FormationClassTypes::FORMATION_CLASS_NAVAL) {
            int range = map->GetPlotDistance(unit->GetLocation(), m_opCenter);
            if ((m_range < 0 || range < m_range) &&
                (desiredUnits.size() < m_escortsNeeded || range < furthestRange)) {
                desiredUnits.push_back(unit);
                furthestRange = std::max(range, furthestRange);
            }
        }
    }

    // XP2 queries the selected count before copying, even though the result is unused.
    (void)desiredUnits.size();
    availableUnits = desiredUnits;
    return availableUnits.size() != 0;
}

} // namespace GameCore::AI::BehaviorTree
