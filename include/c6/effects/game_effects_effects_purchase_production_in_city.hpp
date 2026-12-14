#pragma once

#include "c6/city_rewards.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::PurchaseProductionInCity
    // XP2 declaration 0x2434d30
    virtual ~PurchaseProductionInCity();  // virtual slot 0
    // XP2 declaration 0x24f9c10
    PurchaseProductionInCity();
    // XP2 declaration 0x2370f10
    static const char * GetTypeName();
    // XP2 declaration 0x2370f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
