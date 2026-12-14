#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GameEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGameProperty : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x234cb70
    static const char * GetTypeName();
    // XP2 declaration 0x234cb80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cb90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234cc80
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x234ccd0
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2431d80
    virtual ~AdjustGameProperty();
    // XP2 declaration 0x248d000
    AdjustGameProperty();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
