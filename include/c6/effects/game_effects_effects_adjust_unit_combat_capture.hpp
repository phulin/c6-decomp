#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatCapture
namespace GameEffects::Effects {
class AdjustUnitCombatCapture : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2432ce0
    virtual ~AdjustUnitCombatCapture();  // virtual slot 0
    // XP2 declaration 0x24b36e0
    AdjustUnitCombatCapture();
    // XP2 declaration 0x2355cc0
    static const char * GetTypeName();
    // XP2 declaration 0x2355cd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355ce0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2355d80
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x2355df0
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    bool m_bCanCaptureCombatUnits;  // offset 0x8
    GameCore::UnitTypes m_eCapturedUnitType;  // offset 0xc
};
}
#endif // XP2 scaffold
