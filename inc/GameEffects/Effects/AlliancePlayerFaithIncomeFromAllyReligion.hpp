#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AlliancePlayerFaithIncomeFromAllyReligion final : public GameEffects::Effects::AllianceEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x23aaa80
    static const char * GetTypeName();
    // XP2 declaration 0x23aaa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aaaa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aab80
    virtual bool Apply(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
    // XP2 declaration 0x23aabc0
    virtual bool Remove(GameEffects::PlayerReference playera, GameEffects::PlayerReference playerb);
};

} // namespace GameEffects::Effects
