#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x23a77a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a77b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a77c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7850
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7890
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
