#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerGreatPersonFavorModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3b50
    static const char * GetTypeName();
    // XP2 declaration 0x23d3b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437e60
    virtual ~AdjustPlayerGreatPersonFavorModifier();
    // XP2 declaration 0x2600030
    AdjustPlayerGreatPersonFavorModifier();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
