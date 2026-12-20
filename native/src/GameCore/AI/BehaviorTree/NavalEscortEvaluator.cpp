#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2702db0
NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}

} // namespace GameCore::AI::BehaviorTree
