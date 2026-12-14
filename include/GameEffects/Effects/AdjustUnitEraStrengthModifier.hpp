#pragma once

#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitEraStrengthModifier : public GameEffects::Effects::UnitEffect {
public:
    explicit AdjustUnitEraStrengthModifier(c6::modifiers::AttachmentBindings&);
    ~AdjustUnitEraStrengthModifier() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    bool SupportsRemove() const override;
private:
    int m_Amount;
};

} // namespace GameEffects::Effects
