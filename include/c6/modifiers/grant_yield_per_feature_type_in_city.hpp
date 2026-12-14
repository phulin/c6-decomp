#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/city_rewards.hpp"

namespace c6::modifiers {

struct GrantYieldPerFeatureTypeInCity final : CityEffect {
    explicit GrantYieldPerFeatureTypeInCity(CityRewardBindings& data) : data(data) {}
    using CityEffect::Apply;
    using CityEffect::Remove;
    CityRewardBindings& data;
    Id feature = -1, yield = -1, amount = 0;

    bool Initialize(const Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    bool SupportsRemove() const override;

public:
    // XP2 declaration 0x236f080
    static const char * GetTypeName();
    // XP2 declaration 0x236f090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a90
    void Destruct();
    // XP2 declaration 0x24f35c0
    static void Construct();
};

} // namespace c6::modifiers
