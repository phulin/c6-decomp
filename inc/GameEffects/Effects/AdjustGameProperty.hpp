#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GameEffect.hpp"
#include "GameEffects/GameReference.hpp"

namespace GameEffects::Effects {

class AdjustGameProperty final : public GameEffects::Effects::GameEffect {
    uint32_t m_Key;
    int32_t m_Amount;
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
};

} // namespace GameEffects::Effects
