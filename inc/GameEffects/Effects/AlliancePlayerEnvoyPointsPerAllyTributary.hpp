#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AlliancePlayerEnvoyPointsPerAllyTributary final : public GameEffects::Effects::AllianceEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x23aa340
    static const char * GetTypeName();
    // XP2 declaration 0x23aa350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aa360
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aa440
    virtual bool Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
    // XP2 declaration 0x23aa480
    virtual bool Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
};

} // namespace GameEffects::Effects
