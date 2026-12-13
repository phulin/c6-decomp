#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrengthForEra
namespace GameEffects::Effects {
class AdjustUnitCombatStrengthForEra : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2432d20
    virtual ~AdjustUnitCombatStrengthForEra();  // virtual slot 0
    // XP2 declaration 0x24b41a0
    AdjustUnitCombatStrengthForEra();
    // XP2 declaration 0x23561a0
    static const char * GetTypeName();
    // XP2 declaration 0x23561b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23561c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2356690
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x2356810
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
private:
    // XP2 declaration 0x2356720
    int GetEraAmount(GameEffects::UnitReference object) const;
    GameEffects::Effects::StrengthTypes m_eType;  // offset 0x8
    int m_iAncientEraAmount;  // offset 0xc
    int m_iMedievalEraAmount;  // offset 0x10
    int m_iClassicalEraAmount;  // offset 0x14
    int m_iRenaissanceEraAmount;  // offset 0x18
    int m_iIndustrialEraAmount;  // offset 0x1c
    int m_iModernEraAmount;  // offset 0x20
    int m_iAtomicEraAmount;  // offset 0x24
    int m_iInformationEraAmount;  // offset 0x28
    int m_iFutureEraAmount;  // offset 0x2c
};
}
#endif // XP2 scaffold
