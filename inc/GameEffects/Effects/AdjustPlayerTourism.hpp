#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTourism final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2350cf0
    static const char * GetTypeName();
    // XP2 declaration 0x2350d00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350d30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2350db0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2350dd0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
