#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerRandomCivic : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x236bcd0
    static const char * GetTypeName();
    // XP2 declaration 0x236bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346b0
    virtual ~GrantPlayerRandomCivic();
    // XP2 declaration 0x24ea1d0
    GrantPlayerRandomCivic();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
