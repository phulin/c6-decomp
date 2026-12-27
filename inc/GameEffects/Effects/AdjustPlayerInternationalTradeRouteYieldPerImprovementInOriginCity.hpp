#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
    GameCore::ImprovementTypes m_ImprovementType;
public:
    // XP2 declaration 0x234efd0
    static const char * GetTypeName();
    // XP2 declaration 0x234efe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234eff0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f0e0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f130
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
