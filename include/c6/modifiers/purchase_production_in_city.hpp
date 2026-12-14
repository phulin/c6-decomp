#pragma once

#include "c6/modifiers/city_rewards.hpp"

namespace c6::modifiers {

struct PurchaseProductionInCity final : CityEffect {
    explicit PurchaseProductionInCity(CityRewardBindings& data) : data(data) {}
    using CityEffect::Apply;
    using CityEffect::Remove;
    CityRewardBindings& data;

    bool Initialize(const Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    bool SupportsRemove() const override;

};

} // namespace c6::modifiers
