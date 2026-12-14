#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernmentSlotType : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234cea0
    static const char * GetTypeName();
    // XP2 declaration 0x234ceb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431dc0
    virtual ~AdjustGovernmentSlotType();
    // XP2 declaration 0x248dae0
    AdjustGovernmentSlotType();
private:
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
