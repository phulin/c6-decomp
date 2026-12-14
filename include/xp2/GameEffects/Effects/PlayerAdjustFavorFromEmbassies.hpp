#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustFavorFromEmbassies : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dd5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c20
    virtual ~PlayerAdjustFavorFromEmbassies();
    // XP2 declaration 0x2620c20
    PlayerAdjustFavorFromEmbassies();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
