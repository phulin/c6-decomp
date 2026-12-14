#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerRandomTechnology : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x236bdc0
    static const char * GetTypeName();
    // XP2 declaration 0x236bdd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24346d0
    virtual ~GrantPlayerRandomTechnology();
    // XP2 declaration 0x24ea730
    GrantPlayerRandomTechnology();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
