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

class AdjustPlayerTradeRouteYieldPerPathTile final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x2351910
    static const char * GetTypeName();
    // XP2 declaration 0x2351920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351930
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23519f0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2351a40
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
