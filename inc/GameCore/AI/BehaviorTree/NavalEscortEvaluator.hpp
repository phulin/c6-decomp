#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

class NavalEscortEvaluator : public GameCore::AI::Control::UnitEvaluator {
    uint m_escortsNeeded;
    GameCore::PlotCoord m_opCenter;
    int m_range;
public:
    // XP2 declaration 0x2702db0
    NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range);
    // XP2 declaration 0x2702f30
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree
