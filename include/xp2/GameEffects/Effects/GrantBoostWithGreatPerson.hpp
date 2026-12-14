#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantBoostWithGreatPerson : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23adf90
    static const char * GetTypeName();
    // XP2 declaration 0x23adfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d10
    virtual ~GrantBoostWithGreatPerson();
    // XP2 declaration 0x25a09b0
    GrantBoostWithGreatPerson();
private:
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;  // 0x8
    bool m_bTechBoost;  // 0xc
    bool m_bOtherPlayers;  // 0xd
};

} // namespace xp2::GameEffects::Effects
