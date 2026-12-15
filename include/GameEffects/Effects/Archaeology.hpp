#pragma once

#include "GameEffects/Effects/UnitEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432f70
struct AdjustUnitExtractSeaArtifacts : UnitEffect {
    // Linux XP2 RVA 0x24b8d10
    AdjustUnitExtractSeaArtifacts() = default;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_Extract;
};

} // namespace GameEffects::Effects
