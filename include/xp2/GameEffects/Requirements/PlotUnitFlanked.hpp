#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotUnitFlanked : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x2390080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2390140
    // XP2 declaration 0x23901a0
    virtual ~PlotUnitFlanked();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
