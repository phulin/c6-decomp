#pragma once

#include "xp2/types.hpp"

namespace GameCore::AI::Control {

class UnitEvaluator {
public:
    // XP2 declaration 0x213d500
    UnitEvaluator();
    // XP2 declaration 0x213d5d0
    virtual bool IsDoneRecruiting() const;
};

} // namespace GameCore::AI::Control
