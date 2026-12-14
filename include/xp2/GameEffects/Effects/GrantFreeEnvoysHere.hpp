#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeEnvoysHere : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236a990
    static const char * GetTypeName();
    // XP2 declaration 0x236a9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24344b0
    virtual ~GrantFreeEnvoysHere();
    // XP2 declaration 0x24e5ad0
    GrantFreeEnvoysHere();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
