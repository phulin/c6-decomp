#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotHasFallout : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x238d650
    static const char * GetTypeName();
    // XP2 declaration 0x238d660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238d830
    virtual ~PlotHasFallout();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnFalloutChangedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
