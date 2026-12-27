#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Control {

class UnitEvaluator {
public:
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    // XP2 declaration 0x213d5d0
    virtual bool IsDoneRecruiting() const;
};

} // namespace GameCore::AI::Control
