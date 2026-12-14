#pragma once

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/tourism/tourism.hpp"

namespace c6 { struct CityCulture; }
namespace c6::relics { struct Rules; }

namespace c6::tourism {

using civics::PlayerCulture;

class AdjustCityGreenEnergyTourism final : public modifiers::CityEffect {
public:
    using CityEffect::Apply;
    using CityEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const modifiers::Definition&) override;
    bool Apply(found_city::Record&) override;
    bool Remove(found_city::Record&) override;
    std::span<const modifiers::ArgumentFunction> functions{};
private:
    Int amount_ = 0;

};

[[nodiscard]] std::optional<modifiers::EffectFactory> TourismEffectFactory(
    Hash type, std::string_view name, std::span<const modifiers::ArgumentFunction> functions = {});

// Resolved arguments. Numeric inputs are signed Q8 and types are collection indices.
struct Arguments {
    Int amount_q8 = 0, modifier_q8 = 0, change_q8 = 0, scaling_q8 = 0;
    Int object = -1, yield = -1, era = -1, improvement = -1, building = -1, slot = -1;
    bool boosts_wonders = false, religious = false, no_tourism = false, enable = false, is_wonder = false;
};

struct AdjustDistrictTourismAdjacencyYieldModifier {
    Int amount = 0, yield = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, std::span<const std::string> yields);
    bool Apply(District&) const;
    bool Remove(District&) const;
};

struct AdjustCityGreatWorkYield {
    Int change = 0, scaling = 0, object = -1, yield = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

};

struct AdjustCityTourismLateEras {
    Int era = -1, modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityCulture&) const;
    bool Remove(CityCulture&) const;

};

struct CityObject final : modifiers::ModifierObject {
    explicit CityObject(Int id) : ModifierObject(id) {}
    City* city = nullptr;
};

struct AdjustCityTourism {
    Int scaling = 0, improvement = -1, object = -1;
    bool wonders = false, religious = false;
    bool Initialize(const Arguments&);
    bool Apply(City&, Int source) const;
    bool Remove(City&, Int source) const;
    bool Apply(const modifiers::Object&, Int source) const;
    bool Remove(const modifiers::Object&, Int source) const;
    [[nodiscard]] modifiers::Effect Bind() const;

};

struct AdjustExtraGreatWorkSlots {
    Int building = -1, slot = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(relics::Buildings&, const PlayerBuildingProduction&, const relics::Rules&) const;
    bool Remove(relics::Buildings&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantYieldPerGreatWorkInCity {
    Int object = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const City&, const plot_yield::YieldTypes&) const;
    bool Remove(const City&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerAutoThemedBuilding {
    Int building = -1;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&, const PlayerBuildingProduction&);
    bool Remove(PlayerCulture&) const;

};

struct AdjustAutoThemedBuildingsWithXSlots {
    Int amount = 0;
    bool wonder = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustGreatWorkObjectNoTourism {
    Int object = -1;
    bool disabled = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustGreatWorkObjectTourismModifier {
    Int object = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerAlwaysFullReligiousTourism {
    bool enable = false;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerTourismFromNationalParks {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(culture_operations::NationalParks&, Int player) const;
    bool Remove(culture_operations::NationalParks&, Int player) const;

};

struct AdjustDistrictTourismChange {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(District&) const;
    bool Remove(District&) const;

};

struct AdjustCityImprovementTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

};

struct AdjustCityNationalParkTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

};

struct AdjustCityTourismPerFeature {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(City&) const;
    bool Remove(City&) const;

};

struct AdjustAllGreatWorksTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustAllGreatWorksYieldsModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerReligiousTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerTourism {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerTradeRouteTourismModifier {
    Int amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

struct AdjustPlayerOverallTourismReduction {
    Int modifier = 0;
    bool Initialize(const Arguments&);
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;

};

} // namespace c6::tourism
