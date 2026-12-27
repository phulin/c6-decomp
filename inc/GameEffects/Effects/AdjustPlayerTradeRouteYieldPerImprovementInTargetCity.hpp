#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerImprovementInTargetCity final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    bool b_AffectsOrigin;
    bool b_AffectsDestination;
    GameCore::YieldTypes m_YieldType;
    GameCore::ImprovementTypes m_ImprovementType;
public:
    // XP2 declaration 0x2351660
    static const char * GetTypeName();
    // XP2 declaration 0x2351670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351680
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23517d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2351870
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
