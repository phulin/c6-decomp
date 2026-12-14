#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/CityRewards.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434a90
struct GrantYieldPerFeatureTypeInCity final : Simulation::Modifiers::CityEffectAdapter {
    explicit GrantYieldPerFeatureTypeInCity(Simulation::Modifiers::CityRewardBindings& data) : data(data) {}
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    Simulation::Modifiers::CityRewardBindings& data;
    Simulation::Modifiers::Id feature = -1, yield = -1, amount = 0;

    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance&) override;
    bool Remove(GameCore::City::Instance&) override;
    bool SupportsRemove() const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f35c0
    static void Construct();
};

} // namespace GameEffects::Effects
