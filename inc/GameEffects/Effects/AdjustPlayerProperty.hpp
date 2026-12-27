#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerProperty final : public GameEffects::Effects::PlayerEffect {
    uint32_t m_Key;
    int32_t m_Amount;
public:
    // XP2 declaration 0x234fa80
    static const char * GetTypeName();
    // XP2 declaration 0x234fa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234faa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234fb90
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234fc00
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
