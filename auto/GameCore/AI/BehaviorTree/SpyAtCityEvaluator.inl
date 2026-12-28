#pragma once
#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
namespace GameCore::AI::BehaviorTree {
inline SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination)
    : m_destination(destination) {}
}
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Types/Vector.inl"
namespace GameCore::AI::BehaviorTree {
inline bool SpyAtCityEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > chosenUnits;
    chosenUnits.reserve(availableUnits.size());
    for (GameCore::Unit::Instance *& unit : availableUnits) {
        if (!(unit->GetLocation() == m_destination)) continue;
        if (unit->GetAiController() != 0xffffffffu) continue;
        if (!unit->GetDefinition()->IsSpy()) continue;
        chosenUnits.push_back(unit);
        break;
    }
    availableUnits = chosenUnits;
    return availableUnits.size() != 0;
}
}
