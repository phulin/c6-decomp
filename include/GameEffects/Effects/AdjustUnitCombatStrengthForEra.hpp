#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatStrengthForEra : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustUnitCombatStrengthForEra(c6::modifiers::AttachmentBindings& bindings);
    ~AdjustUnitCombatStrengthForEra() override;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit& object) override;
    bool Remove(const Unit& object) override;
    [[nodiscard]] int GetEraAmount(const Unit& object) const;
private:
    bool Change(const Unit& object, int delta);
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
