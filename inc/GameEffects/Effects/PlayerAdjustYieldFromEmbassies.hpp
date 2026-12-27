#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerAdjustYieldFromEmbassies final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x2370460
    static const char * GetTypeName();
    // XP2 declaration 0x2370470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370480
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2370540
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2370560
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
