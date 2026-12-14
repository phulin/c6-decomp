#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatCapture : public GameEffects::Effects::UnitEffect {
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
    // XP2 declaration 0x2432ce0
    virtual ~AdjustUnitCombatCapture();
    // XP2 declaration 0x24b36e0
    static void Construct();
private:
    bool m_bCanCaptureCombatUnits;  // 0x8
    GameCore::UnitTypes m_eCapturedUnitType;  // 0xc
};

} // namespace GameEffects::Effects
