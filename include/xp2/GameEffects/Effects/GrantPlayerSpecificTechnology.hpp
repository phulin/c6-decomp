#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerSpecificTechnology : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236c1f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434710
    virtual ~GrantPlayerSpecificTechnology();
    // XP2 declaration 0x24eb770
    GrantPlayerSpecificTechnology();
private:
    GameCore::TechTypes m_TechType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
