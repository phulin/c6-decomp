#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGovernorIdentityPressure : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23a5120
    static const char * GetTypeName();
    // XP2 declaration 0x23a5130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e90
    virtual ~AdjustGovernorIdentityPressure();
    // XP2 declaration 0x25834d0
    AdjustGovernorIdentityPressure();
private:
    int m_Amount;  // 0x8
    bool m_DomesticCities;  // 0xc
    bool m_ForeignCities;  // 0xd
    bool m_OncePerCity;  // 0xe
};

} // namespace xp2::GameEffects::Effects
