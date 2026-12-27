#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/RandomEventTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustRandomEventModifiedDamageOpposingPlayer final : public GameEffects::Effects::PlayerEffect {
    GameCore::RandomEventTypes m_Event;
    int m_Amount;
public:
    // XP2 declaration 0x23d62b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d62c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d62d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6390
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d63b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
