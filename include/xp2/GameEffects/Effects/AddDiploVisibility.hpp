#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddDiploVisibility : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2343bc0
    static const char * GetTypeName();
    // XP2 declaration 0x2343bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430e70
    virtual ~AddDiploVisibility();
    // XP2 declaration 0x2469550
    AddDiploVisibility();
private:
    int m_iAmount;  // 0x8
    GameCore::DiplomaticVisibilitySources m_eSource;  // 0xc
    GameCore::DiplomaticSourceTypes m_eSourceType;  // 0x10
};

} // namespace xp2::GameEffects::Effects
