#pragma once

#include "GameEffects/IModifierEffect.hpp"

namespace GameEffects::Effects {

struct BaseEffect : IModifierEffect {
    BaseEffect();
    // Linux XP2 RVA 0x2430a30 0x2431c70
    virtual ~BaseEffect() = default;

    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;
};

// Linux XP2 RVA 0x2433b90
struct CityEffect : BaseEffect {
    CityEffect();
    bool Apply(const ModifierObjectReference&, int) override;
    virtual bool Apply(CityReference) = 0;
    bool Remove(const ModifierObjectReference&, int) override;
    virtual bool Remove(CityReference);
};

} // namespace GameEffects::Effects
