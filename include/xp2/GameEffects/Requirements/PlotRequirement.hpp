#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotRequirement : public GameEffects::Requirements::SimpleRequirement {
protected:
    // XP2 declaration 0x238f0b0
    // XP2 declaration 0x23f8b20
    virtual ~PlotRequirement();
private:
    bool m_bFixedPlot;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_UnitMovedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
