#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class DemandReceived : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2378d60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2378e20
    // XP2 declaration 0x2378e80
    virtual ~DemandReceived();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDemandHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
