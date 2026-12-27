#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerYieldModifierPerEarnedGreatPerson final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2352af0
    static const char * GetTypeName();
    // XP2 declaration 0x2352b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352b10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352bd0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352c20
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
