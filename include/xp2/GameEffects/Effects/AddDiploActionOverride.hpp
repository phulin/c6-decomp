#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddDiploActionOverride : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a09f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a0a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435750
    virtual ~AddDiploActionOverride();
    // XP2 declaration 0x2571c00
    AddDiploActionOverride();
private:
    GameCore::AI::DiplomaticActions m_eAction;  // 0x8
    GameCore::CivicTypes m_eCivic;  // 0xc
    GameCore::TechTypes m_eTech;  // 0x10
};

} // namespace xp2::GameEffects::Effects
