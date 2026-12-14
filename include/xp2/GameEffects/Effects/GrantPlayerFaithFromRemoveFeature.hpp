#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerFaithFromRemoveFeature : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236bbf0
    static const char * GetTypeName();
    // XP2 declaration 0x236bc00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434690
    virtual ~GrantPlayerFaithFromRemoveFeature();
    // XP2 declaration 0x24e9c70
    GrantPlayerFaithFromRemoveFeature();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
