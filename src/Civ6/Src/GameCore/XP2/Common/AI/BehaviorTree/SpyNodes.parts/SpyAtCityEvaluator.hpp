#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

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
