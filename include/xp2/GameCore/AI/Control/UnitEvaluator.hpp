#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Control {

class UnitEvaluator {
public:
    // XP2 declaration 0x213d500
    UnitEvaluator();
    // XP2 declaration 0x213d5d0
    virtual bool IsDoneRecruiting() const;
};

} // namespace xp2::GameCore::AI::Control
