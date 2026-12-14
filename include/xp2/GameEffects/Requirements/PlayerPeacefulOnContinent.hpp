#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerPeacefulOnContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c24e0
    static const char * GetTypeName();
    // XP2 declaration 0x23c24f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c25b0
    // XP2 declaration 0x23c2610
    virtual ~PlayerPeacefulOnContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
