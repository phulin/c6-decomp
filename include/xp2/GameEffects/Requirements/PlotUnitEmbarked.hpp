#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotUnitEmbarked : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c8db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c8e70
    // XP2 declaration 0x23c8ed0
    virtual ~PlotUnitEmbarked();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
