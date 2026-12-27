#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AlliancePlayerTourismSharingWithAlly final : public GameEffects::Effects::AllianceEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x23aa910
    static const char * GetTypeName();
    // XP2 declaration 0x23aa920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aa930
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aaa10
    virtual bool Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
    // XP2 declaration 0x23aaa50
    virtual bool Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
};

} // namespace GameEffects::Effects
