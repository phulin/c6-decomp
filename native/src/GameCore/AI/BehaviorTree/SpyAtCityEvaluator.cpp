#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2704900
SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination)
    : m_destination(destination) {}

} // namespace GameCore::AI::BehaviorTree
