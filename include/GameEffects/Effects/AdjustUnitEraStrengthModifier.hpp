#pragma once

#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitEraStrengthModifier : public GameEffects::Effects::UnitEffect {
public:
    explicit AdjustUnitEraStrengthModifier(Simulation::Modifiers::AttachmentBindings&);
    ~AdjustUnitEraStrengthModifier() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    bool SupportsRemove() const override;
private:
    int m_Amount;
};

} // namespace GameEffects::Effects
