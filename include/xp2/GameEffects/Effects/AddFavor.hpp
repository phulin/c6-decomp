#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddFavor : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cc7e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cc7f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437270
    // XP2 declaration 0x24372a0
    virtual ~AddFavor();
    // XP2 declaration 0x25e1900
    AddFavor();
private:
    int m_iAmount;  // 0x8
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
