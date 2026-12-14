#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2370f10
    static const char * GetTypeName();
    // XP2 declaration 0x2370f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434d30
    void Destruct();
    // XP2 declaration 0x24f9c10
    static void Construct();
};

} // namespace c6::modifiers
