#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/CityRewards.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434d30
struct PurchaseProductionInCity final : Simulation::Modifiers::CityEffectAdapter {
    explicit PurchaseProductionInCity(Simulation::Modifiers::CityRewardBindings& data) : data(data) {}
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    Simulation::Modifiers::CityRewardBindings& data;

    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance&) override;
    bool Remove(GameCore::City::Instance&) override;
    bool SupportsRemove() const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f9c10
    static void Construct();
};

} // namespace GameEffects::Effects
