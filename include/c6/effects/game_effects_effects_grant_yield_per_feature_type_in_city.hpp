#pragma once

#include "c6/city_rewards.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerFeatureTypeInCity
    // XP2 declaration 0x2434a90
    virtual ~GrantYieldPerFeatureTypeInCity();  // virtual slot 0
    // XP2 declaration 0x24f35c0
    GrantYieldPerFeatureTypeInCity();
    // XP2 declaration 0x236f080
    static const char * GetTypeName();
    // XP2 declaration 0x236f090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
