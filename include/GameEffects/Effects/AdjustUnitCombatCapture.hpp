#pragma once

#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitCombatCapture : public GameEffects::Effects::UnitEffect {
public:
    explicit AdjustUnitCombatCapture(Simulation::Modifiers::AttachmentBindings&);
    ~AdjustUnitCombatCapture() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool m_bCanCaptureCombatUnits;
    int m_eCapturedUnitType;
};

} // namespace GameEffects::Effects
