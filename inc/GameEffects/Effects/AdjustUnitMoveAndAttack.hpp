#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitMoveAndAttack final : public GameEffects::Effects::UnitEffect {
    bool m_CanAttack;
public:
    // XP2 declaration 0x23598d0
    static const char * GetTypeName();
    // XP2 declaration 0x23598e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23598f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2359950
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359970
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
