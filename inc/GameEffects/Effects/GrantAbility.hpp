#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitAbilityTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantAbility final : public GameEffects::Effects::UnitEffect {
    GameCore::UnitAbilityTypes m_Ability;
public:
    // XP2 declaration 0x2369910
    static const char * GetTypeName();
    // XP2 declaration 0x2369920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369930
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23699a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23699c0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
