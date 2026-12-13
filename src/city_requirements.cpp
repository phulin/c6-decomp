#include "c6/city_requirements.hpp"

namespace c6::requirements {

CityRequirement::~CityRequirement() { Unsubscribe(); }

void CityRequirement::Unsubscribe() {
    if (auto stop = std::exchange(stop_, {})) stop();
}

const CityView* CityRequirement::Subject() const {
    return queries_.city(GetSubject()).value_or(nullptr);
}

// Linux XP2 RVA 0x23b2850
bool CityHasXPopulation::OnInitialize(const Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    stop_ = queries_.signals.population.Subscribe(
        // Linux XP2 RVA 0x2410500
        [this](const CityView* city, std::int32_t delta) { OnCityPopulationChanged(city,delta); });
    return true;
}

// Linux XP2 RVA 0x23b2a00
State CityHasXPopulation::Test() {
    auto view = queries_.city(GetSubject());
    if (!view) view = queries_.city(GetContext());
    return view && *view && (*view)->identity.city.GetPopulation() >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23b2a60
void CityHasXPopulation::OnCityPopulationChanged(const CityView* city, std::int32_t) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x23b0970
bool CityHasFullLoyalty::OnInitialize(const Parameters&) {
    Unsubscribe();
    stop_ = queries_.signals.loyalty.Subscribe(
        // Linux XP2 RVA 0x240f730
        [this](const CityView& city) { OnCityLoyaltyScoreChanged(city); });
    return true;
}

// Linux XP2 RVA 0x23b0bc0
State CityHasFullLoyalty::Test() {
    const auto* city = Subject();
    if (!city || !queries_.rules) return NotMet;
    const auto maximum = std::int32_t(std::uint32_t(queries_.rules->maximum) << 8);
    return city->identity.GetLoyalty() >= maximum ? Met : NotMet;
}

// Linux XP2 RVA 0x23b0c50
void CityHasFullLoyalty::OnCityLoyaltyScoreChanged(const CityView& city) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23b0cf0
bool CityHasGarrisonUnit::OnInitialize(const Parameters&) {
    Unsubscribe();
    moved_ = nullptr;
    if (queries_.city(GetSubject())) {
        stop_ = queries_.signals.moved.Subscribe(
            // Linux XP2 RVA 0x240f850
            [this](const GarrisonUnit& unit, PlotCoord from, PlotCoord to) { OnUnitMoved(unit,from,to); });
    }
    return true;
}

// Linux XP2 RVA 0x23b0ed0
State CityHasGarrisonUnit::Test() {
    const auto* city = Subject();
    if (!city) return NotMet;
    for (const auto* district : city->districts) {
        if (!district || !district->defensible) continue;
        const auto* unit = moved_;
        if (unit) {
            if (district->internal_only || district->location != unit->location) continue;
        } else {
            if (!district->has_garrison || !district->garrison) continue;
            unit = district->garrison;
        }
        if (formation_ == -1 || formation_ == unit->military_formation) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b1050
void CityHasGarrisonUnit::OnUnitMoved(const GarrisonUnit& unit, PlotCoord, PlotCoord to) {
    const auto* city = Subject();
    if (!city || unit.owner != city->identity.owner || !unit.can_attack) return;
    moved_ = city->identity.location == to ? &unit : nullptr;
    Invalidate();
}

} // namespace c6::requirements
