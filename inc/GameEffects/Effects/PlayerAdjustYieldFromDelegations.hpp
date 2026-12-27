#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerAdjustYieldFromDelegations final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2370340
    static const char * GetTypeName();
    // XP2 declaration 0x2370350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370360
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370420
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370440
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
