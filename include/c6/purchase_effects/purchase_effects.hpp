#pragma once

#include "c6/purchase.hpp"

namespace c6::initialization { struct GrantPlayer; }

namespace c6::purchase_effects {
using Int = std::int32_t;

// Decoded argument values. Numeric arguments are signed Q8.

struct AdjustBuildingPurchaseCost {
    Int building = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityGold& gold, const PlayerBuildingProduction& player) const;
    bool Remove(CityGold& gold, const PlayerBuildingProduction& player) const;

};

struct AdjustUnitPurchaseCost {
    std::vector<Int> units{}, amounts{};
    bool Initialize(std::span<const Int> types, std::span<const Int> amounts_q8);
    bool Apply(CityGold& gold, const initialization::GrantPlayer& owner) const;
    bool Remove(CityGold& gold, const initialization::GrantPlayer& owner) const;

};

struct AdjustAllUnitsPurchaseCost {
    Int amount = 0;
    std::string domain{};
    bool include_civilian = false;
    bool Initialize(Int amount_q8 = 0, std::string unit_domain = {}, bool civilians = false);
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const;

};

struct AdjustAllBuildingsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

};

struct AdjustAllDistrictsPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

};

struct AdjustCityGoldFromCitizens {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

};

struct AdjustPlotPurchaseCost {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

};

struct AdjustPlotPurchaseCostTerrain {
    Int terrain = -1, amount = 0;
    bool Initialize(Int type = -1, Int amount_q8 = 0);
    bool Apply(CityPurchase& city) const;
    bool Remove(CityPurchase& city) const;

};

struct EnableBuildingFaithPurchase {
    Int district = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const;
    bool Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const;

};

struct EnableSpecificBuildingFaithPurchase {
    Int building = -1;
    bool Initialize(Int type = -1);
    bool Apply(CityGold& gold) const;
    bool Remove(CityGold& gold) const;

};

struct EnableUnitFaithPurchase {
    std::string tag{};
    bool Initialize(std::string unit_tag = {});
    bool Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;
    bool Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const;

};

} // namespace c6::purchase_effects
