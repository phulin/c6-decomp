#pragma once

#include "c6/city_rewards.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerExcessLuxuries
    // XP2 declaration 0x2434a70
    virtual ~GrantYieldPerExcessLuxuries();  // virtual slot 0
    // XP2 declaration 0x24f3060
    GrantYieldPerExcessLuxuries();
    // XP2 declaration 0x236ef10
    static const char * GetTypeName();
    // XP2 declaration 0x236ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
