#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatCapture final : public GameEffects::Effects::UnitEffect {
    bool m_bCanCaptureCombatUnits;
    GameCore::UnitTypes m_eCapturedUnitType;
public:
    // XP2 declaration 0x2355cc0
    static const char * GetTypeName();
    // XP2 declaration 0x2355cd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355ce0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355d80
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355df0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
