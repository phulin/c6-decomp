#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRouteInRadius : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23dd170
    static const char * GetTypeName();
    // XP2 declaration 0x23dd180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438bc0
    virtual ~GrantRouteInRadius();
    // XP2 declaration 0x261fa80
    GrantRouteInRadius();
private:
    int m_iRadius;  // 0x8
    GameCore::RouteTypes m_eRoute;  // 0xc
};

} // namespace xp2::GameEffects::Effects
