#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
