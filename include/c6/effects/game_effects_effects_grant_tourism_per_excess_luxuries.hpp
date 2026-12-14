#pragma once

#include "c6/city_rewards.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantTourismPerExcessLuxuries
    // XP2 declaration 0x2434900
    virtual ~GrantTourismPerExcessLuxuries();  // virtual slot 0
    // XP2 declaration 0x24efa30
    GrantTourismPerExcessLuxuries();
    // XP2 declaration 0x236d700
    static const char * GetTypeName();
    // XP2 declaration 0x236d710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
