#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ff0
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::Trade
