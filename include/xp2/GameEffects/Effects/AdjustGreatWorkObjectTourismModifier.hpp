#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGreatWorkObjectTourismModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d13b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d13c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a60
    virtual ~AdjustGreatWorkObjectTourismModifier();
    // XP2 declaration 0x25f5870
    AdjustGreatWorkObjectTourismModifier();
private:
    GameCore::GreatWorkObjectTypes m_greatWorkObjectType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
