#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitCombatStrengthForEra : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23561a0
    static const char * GetTypeName();
    // XP2 declaration 0x23561b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23561c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2356690
    virtual bool Apply(GameEffects::UnitReference object);
private:
    // XP2 declaration 0x2356720
    int GetEraAmount(GameEffects::UnitReference object) const;
public:
    // XP2 declaration 0x2356810
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2432d20
    virtual ~AdjustUnitCombatStrengthForEra();
    // XP2 declaration 0x24b41a0
    AdjustUnitCombatStrengthForEra();
private:
    GameEffects::Effects::StrengthTypes m_eType;  // 0x8
    int m_iAncientEraAmount;  // 0xc
    int m_iMedievalEraAmount;  // 0x10
    int m_iClassicalEraAmount;  // 0x14
    int m_iRenaissanceEraAmount;  // 0x18
    int m_iIndustrialEraAmount;  // 0x1c
    int m_iModernEraAmount;  // 0x20
    int m_iAtomicEraAmount;  // 0x24
    int m_iInformationEraAmount;  // 0x28
    int m_iFutureEraAmount;  // 0x2c
};

} // namespace xp2::GameEffects::Effects
