#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerAdjustEnvoysNonSpecialty final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x236fdb0
    static const char * GetTypeName();
    // XP2 declaration 0x236fdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236fdd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236fe50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236fe70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
