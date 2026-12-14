#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddMountainPortal : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23cc990
    static const char * GetTypeName();
    // XP2 declaration 0x23cc9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24372c0
    virtual ~AddMountainPortal();
    // XP2 declaration 0x25e1e40
    AddMountainPortal();
};

} // namespace xp2::GameEffects::Effects
