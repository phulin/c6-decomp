#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTokenOnFirstMeeting final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2350ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2350ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350ad0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2350b50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2350b90
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
