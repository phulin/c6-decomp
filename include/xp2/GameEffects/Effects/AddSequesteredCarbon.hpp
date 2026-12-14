#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddSequesteredCarbon : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23ccbe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24372e0
    virtual ~AddSequesteredCarbon();
    // XP2 declaration 0x25e23a0
    AddSequesteredCarbon();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
