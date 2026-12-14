#pragma once

#include "c6/modifiers/city_rewards.hpp"

namespace c6::modifiers {

struct GrantYieldPerExcessLuxuries final : CityEffect {
    explicit GrantYieldPerExcessLuxuries(CityRewardBindings& data) : data(data) {}
    using CityEffect::Apply;
    using CityEffect::Remove;
    CityRewardBindings& data;
    Id yield = -1, amount = 0;

    bool Initialize(const Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    bool SupportsRemove() const override;

};

} // namespace c6::modifiers
