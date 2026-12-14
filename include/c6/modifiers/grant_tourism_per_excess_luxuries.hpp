#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x236d700
    static const char * GetTypeName();
    // XP2 declaration 0x236d710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434900
    void Destruct();
    // XP2 declaration 0x24efa30
    static void Construct();
};

} // namespace c6::modifiers
