#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AttackerPlotRequirement : public GameEffects::Requirements::SimpleRequirement {
protected:
    // XP2 declaration 0x23744f0
    // XP2 declaration 0x2374920
    virtual ~AttackerPlotRequirement();
private:
    xp2::Type<"GameCore::Message::Handle"> m_UnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
