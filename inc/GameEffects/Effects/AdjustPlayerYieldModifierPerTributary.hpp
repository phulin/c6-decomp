#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerYieldModifierPerTributary final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2352c70
    static const char * GetTypeName();
    // XP2 declaration 0x2352c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352c90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352d50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352da0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
