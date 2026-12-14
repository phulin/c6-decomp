#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/CityRewards.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x2434a70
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

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f3060
    static void Construct();
};

} // namespace c6::modifiers
