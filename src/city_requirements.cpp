#include "c6/city_requirements.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/production.hpp"

namespace c6::requirements {

CityRequirement::~CityRequirement() { Unsubscribe(); }

void CityRequirement::Unsubscribe() {
    if (auto stop = std::exchange(repaired_, {})) stop();
    if (auto stop = std::exchange(pillaged_, {})) stop();
    if (auto stop = std::exchange(destroyed_, {})) stop();
    if (auto stop = std::exchange(stop_, {})) stop();
}

const CityView* CityRequirement::Subject() const {
    return queries_.city(GetSubject()).value_or(nullptr);
}

std::optional<const CityView*> CityRequirement::SubjectOrContext() const {
    auto view = queries_.city(GetSubject());
    return view ? view : queries_.city(GetContext());
}

void CityRequirement::SubscribeDistricts(bool functioning,
    Signal<const WorkerCityID*, bool>::Callback constructed,
    Signal<const WorkerCityID*>::Callback changed) {
    auto& signals = queries_.signals;
    stop_ = signals.constructed.Subscribe(std::move(constructed));
    destroyed_ = signals.destroyed.Subscribe(changed);
    if (functioning) {
        pillaged_ = signals.pillaged.Subscribe(changed);
        repaired_ = signals.repaired.Subscribe(std::move(changed));
    }
}

// Linux XP2 RVA 0x2868220
bool BuildingView::HasGovernmentTierBuilding(std::uint32_t tier) const {
    for (std::size_t i = 0; i < government_tiers.size(); ++i) {
        if (buildings.HasBuilding(static_cast<std::int32_t>(i)) && government_tiers[i] == tier)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x23753f0
bool CityHasBuilding::OnInitialize(const Parameters&) {
    Unsubscribe();
    stop_ = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x23fdbc0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    destroyed_ = queries_.signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fdca0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    pillaged_ = queries_.signals.building_pillaged.Subscribe(
        // Linux XP2 RVA 0x23fdd80
        [this](const CityView& city, std::int32_t type, bool) { OnBuildingChanged(city,type); });
    return true;
}

// Linux XP2 RVA 0x23756f0
State CityHasBuilding::Test() {
    const auto* city = Subject();
    if (!city || !city->buildings) return NotMet;
    const auto& view = *city->buildings;
    const auto index = view.player.GetBuildBuilding(building_);
    return view.buildings.HasBuilding(index) && !view.buildings.IsPillaged(index) ? Met : NotMet;
}

// Linux XP2 RVA 0x2375790
void CityHasBuilding::OnBuildingChanged(const CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23f1d20
bool CityHasBuildingTier::OnInitialize(const Parameters&) {
    Unsubscribe();
    stop_ = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x241a1a0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingConstructed(city,type); });
    destroyed_ = queries_.signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x241a280
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingDestroyed(city,type); });
    return true;
}

// Linux XP2 RVA 0x23f1f90
State CityHasBuildingTier::Test() {
    const auto* city = Subject();
    return city && city->buildings && city->buildings->HasGovernmentTierBuilding(tier_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23f2000
void CityHasBuildingTier::OnBuildingConstructed(const CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23f2080
void CityHasBuildingTier::OnBuildingDestroyed(const CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x26ad750
std::int32_t DistrictRules::GetGenericEquivalent(std::int32_t type) const {
    const auto row = replaces.find(type);
    return row == replaces.end() || row->second.empty() ? type : row->second.front();
}

// Linux XP2 RVA 0x26ad7b0
std::int32_t DistrictRules::GetGenericEquivalent(const DistrictWork* district) const {
    return district ? GetGenericEquivalent(district->GetType()) : -1;
}

// Linux XP2 RVA 0x26ad6e0
bool DistrictRules::DistrictsMatch(std::int32_t a, std::int32_t b, bool exact) const {
    if (a == b) return true;
    if (exact) return false;
    const auto base = GetGenericEquivalent(a);
    return base == GetGenericEquivalent(b);
}

// Linux XP2 RVA 0x26ad710
bool DistrictRules::DistrictsMatch(const DistrictWork* district, std::int32_t type, bool exact) const {
    return DistrictsMatch(district ? district->GetType() : -1, type, exact);
}

// Linux XP2 RVA 0x2be2cf0
bool DistrictRules::IsActive(const DistrictWork* district) const {
    if (!district || !district->IsComplete()) return false;
    const auto slot = capture.find(district);
    return slot == capture.end() || !slot->second->IsMarkedForDelete();
}

// Linux XP2 RVA 0x2be2d20
bool DistrictRules::IsFunctioning(const DistrictWork* district) const {
    return IsActive(district) && !district->IsPillaged();
}

void CityHasDistrict::Changed(const WorkerCityID* id) {
    const auto* city = Subject();
    if (id && city && city->key() == *id) Invalidate();
}

// Linux XP2 RVA 0x23b0430
bool CityHasDistrict::OnInitialize(const Parameters&) {
    Unsubscribe();
    if (type_ == -1) return false;
    SubscribeDistricts(functioning_,
        // Linux XP2 RVA 0x240f410
        [this](const WorkerCityID* id, bool) { Changed(id); },
        // Linux XP2 RVA 0x240f560
        [this](const WorkerCityID* id) { Changed(id); });
    return true;
}

// Linux XP2 RVA 0x23b0810
State CityHasDistrict::Test() {
    const auto* city = Subject();
    if (!city || !city->zoning || !queries_.district_rules) return NotMet;
    const auto& rules = *queries_.district_rules;
    for (const auto* district : city->zoning->districts) {
        if (!rules.IsActive(district) || !rules.DistrictsMatch(district, type_, exact_)) continue;
        if (!functioning_ || rules.IsFunctioning(district)) return Met;
    }
    if (exact_ && !city->zoning->player.CanEverZone(type_)) return NeverMet;
    return NotMet;
}

// Linux XP2 RVA 0x23b2b60
bool CityHasXSpecialtyDistricts::OnInitialize(const Parameters&) {
    Unsubscribe();
    if (!SubjectOrContext()) return false;
    amount_ = amount_q8_ >> 8;
    SubscribeDistricts(true,
        // Linux XP2 RVA 0x24105e0
        [this](const WorkerCityID* id, bool) { OnDistrictUpdated(id); },
        // Linux XP2 RVA 0x24106c0
        [this](const WorkerCityID* id) { OnDistrictUpdated(id); });
    return true;
}

// Linux XP2 RVA 0x23b2f50
State CityHasXSpecialtyDistricts::Test() {
    const auto view = SubjectOrContext();
    if (!view) return NeverMet;
    if (!*view || !(*view)->zoning) return NotMet;
    const auto count = (*view)->zoning->GetNumDistricts(true, true, false, true, functioning_);
    return count >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23b2fe0
void CityHasXSpecialtyDistricts::OnDistrictUpdated(const WorkerCityID* id) {
    if (!id) return;
    const auto view = SubjectOrContext();
    if (view && *view && (*view)->key() == *id) Invalidate();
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
    const auto view = SubjectOrContext();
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
