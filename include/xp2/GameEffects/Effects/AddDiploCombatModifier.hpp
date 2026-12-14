#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddDiploCombatModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a0b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a0b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435770
    virtual ~AddDiploCombatModifier();
    // XP2 declaration 0x2572160
    AddDiploCombatModifier();
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x8
    int m_iTurnsActive;  // 0xc
    int m_iCombatBonus;  // 0x10
    bool m_bReligiousOnly;  // 0x14
};

} // namespace xp2::GameEffects::Effects
