#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernmentSlotTypeGrantFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d08f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d0900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437970
    virtual ~AdjustGovernmentSlotTypeGrantFavor();
    // XP2 declaration 0x25f35e0
    AdjustGovernmentSlotTypeGrantFavor();
private:
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
