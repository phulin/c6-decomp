#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTradeRouteYieldPerPostInForeignCity final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x2351aa0
    static const char * GetTypeName();
    // XP2 declaration 0x2351ab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351ac0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2351b80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2351bd0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
