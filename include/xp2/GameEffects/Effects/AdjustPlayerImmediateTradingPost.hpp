#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerImmediateTradingPost : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a78d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a78e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a78f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7970
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7990
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x24362d0
    virtual ~AdjustPlayerImmediateTradingPost();
    // XP2 declaration 0x258ec10
    AdjustPlayerImmediateTradingPost();
private:
    int m_iImmediateTradingPost;  // 0x8
};

} // namespace xp2::GameEffects::Effects
