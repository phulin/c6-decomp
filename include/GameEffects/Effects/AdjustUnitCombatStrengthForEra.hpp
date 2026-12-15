#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatStrengthForEra : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AdjustUnitCombatStrengthForEra();
    ~AdjustUnitCombatStrengthForEra() override;
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference object) override;
    bool Remove(UnitReference object) override;
    [[nodiscard]] int GetEraAmount(UnitReference object) const;
private:
    bool Change(UnitReference object, int delta);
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

} // namespace GameEffects::Effects
