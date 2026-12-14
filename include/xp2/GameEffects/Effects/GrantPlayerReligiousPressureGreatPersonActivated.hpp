#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerReligiousPressureGreatPersonActivated : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236beb0
    static const char * GetTypeName();
    // XP2 declaration 0x236bec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346f0
    virtual ~GrantPlayerReligiousPressureGreatPersonActivated();
    // XP2 declaration 0x24eac90
    GrantPlayerReligiousPressureGreatPersonActivated();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
