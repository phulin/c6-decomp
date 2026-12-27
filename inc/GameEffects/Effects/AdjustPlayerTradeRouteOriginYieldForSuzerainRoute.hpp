#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTradeRouteOriginYieldForSuzerainRoute final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x2351270
    static const char * GetTypeName();
    // XP2 declaration 0x2351280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351290
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2351350
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23513a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
