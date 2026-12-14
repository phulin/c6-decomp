#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddDiploMovementModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23a0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435790
    virtual ~AddDiploMovementModifier();
    // XP2 declaration 0x25726c0
    AddDiploMovementModifier();
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x8
    int m_iTurnsActive;  // 0xc
    int m_iExtraMoves;  // 0x10
};

} // namespace xp2::GameEffects::Effects
