#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasCityOnEmergencyPlotContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bc7f0
    static const char * GetTypeName();
    // XP2 declaration 0x23bc800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bc8c0
    // XP2 declaration 0x23bc920
    virtual ~PlayerHasCityOnEmergencyPlotContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
