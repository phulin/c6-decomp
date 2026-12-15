#pragma once

#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

#include <optional>

namespace Simulation { struct City; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24311f0 0x2471ca0
struct AdjustCityAppeal : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431c10
struct AdjustFeatureAppealModifier {
    Simulation::Appeal::Index feature = -1, amount = 0;
    bool Initialize(std::optional<Simulation::Appeal::Index> amount_q8, std::optional<Simulation::Appeal::Index> resolved_feature);
    bool Apply(Simulation::City&) const;
    bool Remove(Simulation::City&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24894e0
    static void Construct();
};

} // namespace GameEffects::Effects
