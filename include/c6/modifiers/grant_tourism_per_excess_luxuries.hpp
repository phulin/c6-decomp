#pragma once

#include "c6/modifiers/city_rewards.hpp"

namespace c6::modifiers {

struct GrantTourismPerExcessLuxuries final : CityEffect {
    explicit GrantTourismPerExcessLuxuries(CityRewardBindings& data) : data(data) {}
    using CityEffect::Apply;
    using CityEffect::Remove;
    CityRewardBindings& data;
    Id amount = 0;

    bool Initialize(const Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    bool SupportsRemove() const override;

};

} // namespace c6::modifiers
