#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitCannotAttack final : public GameEffects::Effects::UnitEffect {
    bool m_Disable;
public:
    // XP2 declaration 0x2355b10
    static const char * GetTypeName();
    // XP2 declaration 0x2355b20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355b30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355b90
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355bb0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
