#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerAlliancePointsForModifier final : public GameEffects::Effects::PlayerEffect {
    int m_AlliancePoints;
public:
    // XP2 declaration 0x23a57e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a57f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5800
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5880
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a58a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
