#pragma once

#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitEraStrengthModifier : public GameEffects::Effects::UnitEffect {
public:
    AdjustUnitEraStrengthModifier();
    ~AdjustUnitEraStrengthModifier() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    bool SupportsRemove() const override;
private:
    int m_Amount;
};

} // namespace GameEffects::Effects
