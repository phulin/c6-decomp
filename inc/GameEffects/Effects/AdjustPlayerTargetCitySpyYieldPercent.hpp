#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTargetCitySpyYieldPercent final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Percent;
public:
    // XP2 declaration 0x2350990
    static const char * GetTypeName();
    // XP2 declaration 0x23509a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23509b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2350a70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2350a90
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
