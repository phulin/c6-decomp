#pragma once

#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatCapture : public GameEffects::Effects::UnitEffect {
public:
    explicit AdjustUnitCombatCapture(c6::modifiers::AttachmentBindings&);
    ~AdjustUnitCombatCapture() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool m_bCanCaptureCombatUnits;
    int m_eCapturedUnitType;
};

} // namespace GameEffects::Effects
