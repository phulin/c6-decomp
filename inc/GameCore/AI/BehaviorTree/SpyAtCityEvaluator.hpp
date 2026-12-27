#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::BehaviorTree {

class SpyAtCityEvaluator : public GameCore::AI::Control::UnitEvaluator {
    GameCore::PlotCoord m_destination;
public:
    // XP2 declaration 0x2704900
    SpyAtCityEvaluator(const GameCore::PlotCoord & destination);
    // XP2 declaration 0x2704a50
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree
