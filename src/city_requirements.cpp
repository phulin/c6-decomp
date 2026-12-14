#include "c6/city_requirements.hpp"
#include "c6/city_transfer.hpp"
#include "c6/city_yield.hpp"
#include "c6/culture_operations.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/power.hpp"
#include "c6/production.hpp"
#include "c6/requirements/game_effects_requirements_city_has_any_wonder.hpp"
#include "c6/requirements/game_effects_requirements_city_has_resource_type_improved.hpp"
#include "c6/teleport_operations.hpp"

namespace c6::requirements {

CityRequirement::~CityRequirement() { Unsubscribe(); }

void CityRequirement::Unsubscribe() {
    for (auto it = subscriptions_.rbegin(); it != subscriptions_.rend(); ++it) {
        if (auto stop = std::exchange(*it, {})) stop();
    }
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
    subscriptions_[0] = signals.constructed.Subscribe(std::move(constructed));
    subscriptions_[1] = signals.destroyed.Subscribe(changed);
    if (functioning) {
        subscriptions_[2] = signals.pillaged.Subscribe(changed);
        subscriptions_[3] = signals.repaired.Subscribe(std::move(changed));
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

const CityView* CityHasAnyWonder::Subject() const {
    return queries_ ? queries_->city(GetSubject()).value_or(nullptr) : nullptr;
}

void CityHasAnyWonder::Disconnect() {
    if (auto stop = std::exchange(m_OnBuildingDestroyedHandle, {})) stop();
    if (auto stop = std::exchange(m_OnBuildingConstructedHandle, {})) stop();
}

CityHasAnyWonder::~CityHasAnyWonder() { Disconnect(); }

void CityHasAnyWonder::Bind(CityQueries& queries, std::span<const BuildingDefinition> buildings) {
    Disconnect();
    queries_ = &queries;
    buildings_ = buildings;
}

// Linux XP2 RVA 0x2375050
bool CityHasAnyWonder::OnInitialize(const Parameters&) {
    if (!queries_) return false;
    Disconnect();
    m_OnBuildingConstructedHandle = queries_->signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x23fda00
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) {
            OnBuildingConstructed(city, type);
        });
    m_OnBuildingDestroyedHandle = queries_->signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fdae0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) {
            OnBuildingDestroyed(city, type);
        });
    return true;
}

// Linux XP2 RVA 0x2375220
State CityHasAnyWonder::Test() {
    const auto* city = Subject();
    if (!city || !city->buildings) return NotMet;
    for (std::int32_t i = 0; i < std::ssize(buildings_); ++i) {
        if (city->buildings->buildings.HasBuilding(i) && buildings_[i].rules.wonder) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23752d0
void CityHasAnyWonder::OnBuildingConstructed(const CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x2375350
void CityHasAnyWonder::OnBuildingDestroyed(const CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

const CityView* CityHasResourceTypeImproved::Subject() const {
    return queries_ ? queries_->city(GetSubject()).value_or(nullptr) : nullptr;
}

void CityHasResourceTypeImproved::Disconnect() {
    for (auto* handle : {&m_ImprovementRepairedEventHandle, &m_ImprovementPillagedEventHandle,
                         &m_ImprovementDestroyedEventHandle, &m_ImprovementConstructedEventHandle,
                         &m_OnCityDestroyedHandle, &m_OnCityBuiltHandle, &m_OnPlotAnnexedHandle,
                         &m_OnPlayerResourcesChangedHandle}) {
        if (auto stop = std::exchange(*handle, {})) stop();
    }
}

CityHasResourceTypeImproved::~CityHasResourceTypeImproved() { Disconnect(); }

void CityHasResourceTypeImproved::Bind(CityQueries& queries, ResourceQueries& resources) {
    Disconnect();
    queries_ = &queries;
    resources_ = &resources;
}

// Linux XP2 RVA 0x23767f0
bool CityHasResourceTypeImproved::OnInitialize(const Parameters& p) {
    if (!queries_ || !resources_) return false;
    Disconnect();
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    std::string type;
    m_ResourceType = -1;
    if (args.TryGetValue("ResourceType", type)) {
        const auto& rows = resources_->plots.defs.resources;
        for (std::int32_t i = 0; i < std::ssize(rows); ++i) {
            if (rows[i].name == type) {
                m_ResourceType = i;
                break;
            }
        }
    }
    m_OnPlayerResourcesChangedHandle = resources_->resources.Subscribe(
        // Linux XP2 RVA 0x23fe5d0
        [this](const PlayerView* player, std::int32_t resource, ResourceOwnership, std::int32_t) {
            OnPlayerResourcesChanged(player, resource);
        });
    auto& signals = queries_->signals;
    m_OnPlotAnnexedHandle = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x23fe6d0
        [this](std::int32_t, const CityView*, const Map::Plot* plot, WorkerCityID) { OnPlotChanged(plot); });
    m_OnCityBuiltHandle = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x23fe7b0
        [this](const CityView* city, bool) { OnCityChanged(city); });
    m_OnCityDestroyedHandle = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fe890
        [this](const CityView* city) { OnCityChanged(city); });
    m_ImprovementConstructedEventHandle = resources_->constructed.Subscribe(
        // Linux XP2 RVA 0x23fe970
        [this](const plot_yield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); });
    m_ImprovementDestroyedEventHandle = resources_->destroyed.Subscribe(
        // Linux XP2 RVA 0x23fea50
        [this](const plot_yield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); });
    // Linux XP2 RVA 0x23feb30
    auto changed = [this](const plot_yield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); };
    m_ImprovementPillagedEventHandle = resources_->pillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = resources_->repaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2376e50
State CityHasResourceTypeImproved::Test() {
    const auto* city = Subject();
    if (!city || !queries_->world) return NotMet;
    const auto* record = queries_->world->Find(city->key());
    if (!record) return NotMet;
    GrowthPlots area{*record, resources_->plots, queries_->world->cities.plots};
    return area.CountLocalResourceTypes(m_ResourceType, true) > 0 ? Met : NotMet;
}

// Linux XP2 RVA 0x2376eb0
void CityHasResourceTypeImproved::OnPlayerResourcesChanged(const PlayerView* player, std::int32_t type) {
    const auto* city = Subject();
    if (city && player && city->identity.owner == player->player.id && m_ResourceType == type) Invalidate();
}

// Linux XP2 RVA 0x2376f20
void CityHasResourceTypeImproved::OnCityChanged(const CityView* changed) {
    const auto* city = Subject();
    if (city && changed && city->id == changed->id) Invalidate();
}

// Linux XP2 RVA 0x2376f80
void CityHasResourceTypeImproved::OnPlotChanged(const Map::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_->world) return;
    std::vector<std::int32_t> purchased;
    queries_->world->GetPurchasedPlots(city->key(), purchased);
    for (auto index : purchased) {
        if (index == plot->GetIndex(resources_->plots.map)) Invalidate();
    }
}

// Linux XP2 RVA 0x23770a0
void CityHasResourceTypeImproved::OnImprovementConstructedOrDestroyed(const plot_yield::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_->world) return;
    std::vector<std::int32_t> purchased;
    queries_->world->GetPurchasedPlots(city->key(), purchased);
    for (auto index : purchased) {
        if (&resources_->plots.plots.at(index) == plot) Invalidate();
    }
}

// Linux XP2 RVA 0x23753f0
bool CityHasBuilding::OnInitialize(const Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x23fdbc0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    subscriptions_[1] = queries_.signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fdca0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    subscriptions_[2] = queries_.signals.building_pillaged.Subscribe(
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
    subscriptions_[0] = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x241a1a0
        [this](const CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingConstructed(city,type); });
    subscriptions_[1] = queries_.signals.building_destroyed.Subscribe(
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
    if (!district || !district->IsComplete() || district->IsMarkedForDelete()) return false;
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
    subscriptions_[0] = queries_.signals.population.Subscribe(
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
    subscriptions_[0] = queries_.signals.loyalty.Subscribe(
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
        subscriptions_[0] = queries_.signals.moved.Subscribe(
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

// Linux XP2 RVA 0x2375e40
bool CityHasFeature::OnInitialize(const Parameters&) {
    Unsubscribe();
    auto& signals = queries_.signals;
    subscriptions_[0] = signals.feature_placed.Subscribe(
        // Linux XP2 RVA 0x23fe020
        [this](const Map::Plot* plot, std::int32_t type) { OnFeatureChanged(plot, type); });
    subscriptions_[1] = signals.feature_removed.Subscribe(
        // Linux XP2 RVA 0x23fe100
        [this](const Map::Plot* plot, std::int32_t type) { OnFeatureChanged(plot, type); });
    subscriptions_[2] = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x23fe200
        [this](std::int32_t, const CityView*, const Map::Plot* plot, WorkerCityID) { OnPlotChanged(plot); });
    subscriptions_[3] = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x23fe2e0
        [this](const CityView* city, bool) { OnCityChanged(city); });
    subscriptions_[4] = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fe3c0
        [this](const CityView* city) { OnCityChanged(city); });
    return true;
}

// Linux XP2 RVA 0x23762a0
State CityHasFeature::Test() {
    const auto* city = Subject();
    if (!city || !queries_.world || !queries_.plots) return NotMet;
    std::vector<std::int32_t> purchased;
    queries_.world->GetPurchasedPlots(city->key(), purchased);
    const auto& rules = *queries_.plots;
    for (const auto index : purchased) {
        if (rules.map.GetPlot(index) && teleport_operations::GetFeatureType(rules.plots.at(index)) == feature_)
            return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23763d0
void CityHasFeature::OnFeatureChanged(const Map::Plot* plot, std::int32_t type) {
    if (queries_.city(GetSubject()) && plot && type == feature_) Invalidate();
}

// Linux XP2 RVA 0x2376410
void CityHasFeature::OnCityChanged(const CityView* city) {
    const auto* subject = Subject();
    if (subject && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2376470
void CityHasFeature::OnPlotChanged(const Map::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_.world || !queries_.plots) return;
    std::vector<std::int32_t> purchased;
    queries_.world->GetPurchasedPlots(city->key(), purchased);
    for (const auto index : purchased) {
        if (index == plot->GetIndex(queries_.plots->map)) Invalidate();
    }
}

// Linux XP2 RVA 0x23765b0
bool CityHasNationalPark::OnInitialize(const Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.park_constructed.Subscribe(
        // Linux XP2 RVA 0x23fe4d0
        [this](std::int32_t player, PlotCoord location) { OnNationalParkBuilt(player, location); });
    return true;
}

// Linux XP2 RVA 0x23766e0
State CityHasNationalPark::Test() {
    const auto* city = Subject();
    if (!city || !queries_.world || !queries_.parks) return NotMet;
    const auto* record = queries_.world->Find(city->key());
    return record && queries_.parks->GetParkTourismForCity(*record) > 0 ? Met : NotMet;
}

// Linux XP2 RVA 0x2376730
void CityHasNationalPark::OnNationalParkBuilt(std::int32_t, PlotCoord location) {
    const auto* city = Subject();
    if (!city || !queries_.parks) return;
    const auto& rules = queries_.parks->world.yields;
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) return;
    const auto owning = teleport_operations::GetOwningCity(rules.plots.at(plot->index));
    if (city->key() == WorkerCityID{owning.owner, owning.id}) Invalidate();
}

// Linux XP2 RVA 0x2377290
bool CityIsOwnerCapitalContinent::OnInitialize(const Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.capital_changed.Subscribe(
        // Linux XP2 RVA 0x23fec10
        [this](const CityView& city) { OnCapitalChanged(city.identity.owner); });
    return true;
}

// Linux XP2 RVA 0x23773e0
State CityIsOwnerCapitalContinent::Test() {
    const auto* city = SubjectOrContext().value_or(nullptr);
    if (!city || city->identity.owner == -1 || !queries_.world) return NotMet;
    const auto& players = queries_.world->cities.players;
    const auto owner = players.find(city->identity.owner);
    if (owner == players.end()) return NotMet;
    const auto& player = owner->second;
    if (std::ranges::none_of(player.cities, [](const auto& row) { return row.second.identity.capital; }))
        return Met;
    if (!queries_.plots) return NotMet;
    const auto* center = queries_.plots->map.GetPlot(city->identity.location);
    return center && queries_.plots->plots.at(center->index).GetContinentType() == player.home_continent
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2377490
void CityIsOwnerCapitalContinent::OnCapitalChanged(std::int32_t owner) {
    if (queries_.player && queries_.player(GetSubject()) == owner) Invalidate();
}

// Linux XP2 RVA 0x23b1b80
bool CityHasHighAdjacencyDistrict::OnInitialize(const Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    SubscribeDistricts(false,
        // Linux XP2 RVA 0x240fe70
        [this](const WorkerCityID* id, bool) { OnDistrictConstructed(id); },
        // Linux XP2 RVA 0x240ff50
        [this](const WorkerCityID* id) { OnDistrictDestroyed(id); });
    return true;
}

// Linux XP2 RVA 0x23b1e50
State CityHasHighAdjacencyDistrict::Test() {
    const auto* city = SubjectOrContext().value_or(nullptr);
    if (!city || !city->zoning || !queries_.district_rules) return NotMet;
    const auto* district = city->zoning->GetDistrict(district_, true);
    if (!district) return NotMet;
    const auto& yields = queries_.district_rules->yields;
    const auto it = yields.find(district);
    if (it == yields.end() || !it->second) return NotMet;
    return it->second->GetAdjacencyYield(yield_, false) >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23b1ee0
void CityHasHighAdjacencyDistrict::OnDistrictConstructed(const WorkerCityID* id) {
    if (!id) return;
    const auto* city = Subject();
    if (city && city->id == id->id) Invalidate();
}

// Linux XP2 RVA 0x23b1f40
void CityHasHighAdjacencyDistrict::OnDistrictDestroyed(const WorkerCityID* id) {
    if (!id) return;
    const auto* city = Subject();
    if (city && city->id == id->id) Invalidate();
}

// Linux XP2 RVA 0x23b2400
bool CityHasXFeatureType::OnInitialize(const Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    subscriptions_[0] = queries_.signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x24101f0
        [this](std::int32_t player, const CityView* city) { OnConstCityInstancePlayerTypes(city, player); });
    subscriptions_[1] = queries_.signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x2410300
        [this](std::int32_t player, const CityView* city, const Map::Plot*, WorkerCityID) {
            OnConstCityInstancePlayerTypes(city, player);
        });
    return true;
}

// Linux XP2 RVA 0x23b26a0
State CityHasXFeatureType::Test() {
    const auto* city = Subject();
    if (!city || !queries_.plots) return NotMet;
    const auto& rules = *queries_.plots;
    const auto* center = rules.map.GetPlot(city->identity.location);
    if (!center) return NotMet;
    std::int32_t count = 0;
    rules.map.IterateNeighbors(center, 3,
        // Linux XP2 RVA 0x24103e0
        [&, feature = feature_](const Map::Plot* plot) {
            if (!plot) return;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.owner == city->identity.owner && teleport_operations::GetFeatureType(tile) == feature)
                ++count;
        });
    return count >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23b27d0
void CityHasXFeatureType::OnConstCityInstancePlayerTypes(const CityView* city, std::int32_t player) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->identity.owner == player) Invalidate();
}

// Linux XP2 RVA 0x23b3090
bool CityHasXTerrainType::OnInitialize(const Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    subscriptions_[0] = queries_.signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x24107a0
        [this](std::int32_t player, const CityView* city) { OnConstCityInstancePlayerTypes(city, player); });
    subscriptions_[1] = queries_.signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x24108b0
        [this](std::int32_t player, const CityView* city, const Map::Plot*, WorkerCityID) {
            OnConstCityInstancePlayerTypes(city, player);
        });
    return true;
}

// Linux XP2 RVA 0x23b3360
State CityHasXTerrainType::Test() {
    const auto* city = Subject();
    if (!city || !queries_.plots) return NotMet;
    const auto& rules = *queries_.plots;
    const auto* center = rules.map.GetPlot(city->identity.location);
    if (!center) return NotMet;
    std::int32_t count = 1; // XP2 starts at one even before visiting the center.
    rules.map.IterateNeighbors(center, 3,
        // Linux XP2 RVA 0x2410990
        [&, terrain = terrain_, hills = hills_](const Map::Plot* plot) {
            if (!plot) return;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.owner != city->identity.owner) return;
            if (tile.terrain == terrain) ++count;
            if (!hills) return;
            switch (terrain) {
            case 0: case 3: case 6: case 9: case 12:
                if (tile.terrain == terrain + 1) ++count;
                break;
            }
        });
    return count >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23b34a0
void CityHasXTerrainType::OnConstCityInstancePlayerTypes(const CityView* city, std::int32_t player) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->identity.owner == player) Invalidate();
}

// Linux XP2 RVA 0x23f2120
bool CityIsPowered::OnInitialize(const Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.power_changed.Subscribe(
        // Linux XP2 RVA 0x241a360
        [this](const CityView& city, bool) { OnCityPowerChanged(city, false); });
    return true;
}

// Linux XP2 RVA 0x23f2250
State CityIsPowered::Test() {
    const auto* city = Subject();
    if (!city || !city->power) return NotMet;
    return city->power->power.IsFullyPowered(city->power->context) ? Met : NotMet;
}

// Linux XP2 RVA 0x23f22a0
void CityIsPowered::OnCityPowerChanged(const CityView& city, bool) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Shared::Instance
// XP2 pending 0x26ad550
c6::requirements::DistrictRules::DistrictRules() {
    /* XP2 assembly
    0x26ad550: ret
    */
    throw "TODO: reconstruct 0x26ad550";
}
// XP2 pending 0x26ad670
bool c6::requirements::DistrictRules::DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch) {
    /* XP2 assembly
    0x26ad670: push   rbp
    0x26ad671: push   r15
    0x26ad673: push   r14
    0x26ad675: push   r12
    0x26ad677: push   rbx
    0x26ad678: mov    r14d,ecx
    0x26ad67b: mov    rbp,rdx
    0x26ad67e: mov    r15,rdi
    0x26ad681: cmp    rsi,rbp
    0x26ad684: je     26ad6c9
    0x26ad686: mov    r12d,0xffffffff
    0x26ad68c: mov    ebx,0xffffffff
    0x26ad691: test   rsi,rsi
    0x26ad694: je     26ad6a0
    0x26ad696: mov    rdi,rsi
    0x26ad699: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x26ad69e: mov    ebx,eax
    0x26ad6a0: test   rbp,rbp
    0x26ad6a3: je     26ad6b0
    0x26ad6a5: mov    rdi,rbp
    0x26ad6a8: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x26ad6ad: mov    r12d,eax
    0x26ad6b0: movzx  ecx,r14b
    0x26ad6b4: mov    rdi,r15
    0x26ad6b7: mov    esi,ebx
    0x26ad6b9: mov    edx,r12d
    0x26ad6bc: pop    rbx
    0x26ad6bd: pop    r12
    0x26ad6bf: pop    r14
    0x26ad6c1: pop    r15
    0x26ad6c3: pop    rbp
    0x26ad6c4: jmp    1e11f60 <GameCore::Rules::Districts::Shared::Instance::DistrictsMatch(GameCore::DistrictTypes, GameCore::DistrictTypes, bool)@plt>
    0x26ad6c9: mov    al,0x1
    0x26ad6cb: pop    rbx
    0x26ad6cc: pop    r12
    0x26ad6ce: pop    r14
    0x26ad6d0: pop    r15
    0x26ad6d2: pop    rbp
    0x26ad6d3: ret
    */
    throw "TODO: reconstruct 0x26ad670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuilding
// XP2 pending 0x2375620
c6::requirements::CityHasBuilding::~CityHasBuilding() {
    /* XP2 assembly
    0x2375620: push   r15
    0x2375622: push   r14
    0x2375624: push   r12
    0x2375626: push   rbx
    0x2375627: push   rax
    0x2375628: mov    r12,rdi
    0x237562b: mov    rax,QWORD PTR [rip+0x17a7a26]        # 3b1d058 <vtable for GameEffects::Requirements::CityHasBuilding+0xf2998>
    0x2375632: add    rax,0x10
    0x2375636: mov    QWORD PTR [r12],rax
    0x237563a: lea    r14,[r12+0x90]
    0x2375642: mov    rdi,r14
    0x2375645: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237564a: lea    r15,[r12+0xa0]
    0x2375652: mov    rdi,r15
    0x2375655: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237565a: lea    rbx,[r12+0xb0]
    0x2375662: mov    rdi,rbx
    0x2375665: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237566a: mov    rdi,rbx
    0x237566d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2375672: mov    rdi,r15
    0x2375675: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237567a: mov    rdi,r14
    0x237567d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2375682: mov    rdi,r12
    0x2375685: add    rsp,0x8
    0x2375689: pop    rbx
    0x237568a: pop    r12
    0x237568c: pop    r14
    0x237568e: pop    r15
    0x2375690: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2375695: mov    rbx,rax
    0x2375698: lea    rdi,[r12+0xb0]
    0x23756a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756a5: lea    rdi,[r12+0xa0]
    0x23756ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756b2: mov    rdi,r14
    0x23756b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756ba: mov    rdi,r12
    0x23756bd: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23756c2: mov    rdi,rbx
    0x23756c5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2375620";
}
// XP2 pending 0x23756d0
c6::requirements::CityHasBuilding::~CityHasBuilding() {
    /* XP2 assembly
    0x23756d0: push   rbx
    0x23756d1: mov    rbx,rdi
    0x23756d4: call   1f40fb0 <GameEffects::Requirements::CityHasBuilding::~CityHasBuilding()@plt>
    0x23756d9: mov    rdi,rbx
    0x23756dc: pop    rbx
    0x23756dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23756d0";
}
// XP2 pending 0x23753d0
const char * c6::requirements::CityHasBuilding::GetTypeName() {
    /* XP2 assembly
    0x23753d0: lea    rax,[rip+0xa9eb20]        # 2e13ef7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2447>
    0x23753d7: ret
    */
    throw "TODO: reconstruct 0x23753d0";
}
// XP2 pending 0x23753e0
void c6::requirements::CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23753e0: ret
    */
    throw "TODO: reconstruct 0x23753e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuildingTier
// XP2 pending 0x23f1ef0
c6::requirements::CityHasBuildingTier::~CityHasBuildingTier() {
    /* XP2 assembly
    0x23f1ef0: push   r15
    0x23f1ef2: push   r14
    0x23f1ef4: push   rbx
    0x23f1ef5: mov    r15,rdi
    0x23f1ef8: mov    rax,QWORD PTR [rip+0x172d001]        # 3b1ef00 <vtable for GameEffects::Requirements::CityHasBuildingTier+0xe7310>
    0x23f1eff: add    rax,0x10
    0x23f1f03: mov    QWORD PTR [r15],rax
    0x23f1f06: lea    r14,[r15+0x90]
    0x23f1f0d: mov    rdi,r14
    0x23f1f10: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f1f15: lea    rbx,[r15+0xa0]
    0x23f1f1c: mov    rdi,rbx
    0x23f1f1f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f1f24: mov    rdi,rbx
    0x23f1f27: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f2c: mov    rdi,r14
    0x23f1f2f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f34: mov    rdi,r15
    0x23f1f37: pop    rbx
    0x23f1f38: pop    r14
    0x23f1f3a: pop    r15
    0x23f1f3c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f1f41: mov    rbx,rax
    0x23f1f44: lea    rdi,[r15+0xa0]
    0x23f1f4b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f50: mov    rdi,r14
    0x23f1f53: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f1f58: mov    rdi,r15
    0x23f1f5b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f1f60: mov    rdi,rbx
    0x23f1f63: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f1ef0";
}
// XP2 pending 0x23f1f70
c6::requirements::CityHasBuildingTier::~CityHasBuildingTier() {
    /* XP2 assembly
    0x23f1f70: push   rbx
    0x23f1f71: mov    rbx,rdi
    0x23f1f74: call   1eb98e0 <GameEffects::Requirements::CityHasBuildingTier::~CityHasBuildingTier()@plt>
    0x23f1f79: mov    rdi,rbx
    0x23f1f7c: pop    rbx
    0x23f1f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f1f70";
}
// XP2 pending 0x23f1d00
const char * c6::requirements::CityHasBuildingTier::GetTypeName() {
    /* XP2 assembly
    0x23f1d00: lea    rax,[rip+0xab3611]        # 2ea5318 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbe8>
    0x23f1d07: ret
    */
    throw "TODO: reconstruct 0x23f1d00";
}
// XP2 pending 0x23f1d10
void c6::requirements::CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f1d10: ret
    */
    throw "TODO: reconstruct 0x23f1d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasDistrict
// XP2 pending 0x23b0720
c6::requirements::CityHasDistrict::~CityHasDistrict() {
    /* XP2 assembly
    0x23b0720: push   r15
    0x23b0722: push   r14
    0x23b0724: push   r13
    0x23b0726: push   r12
    0x23b0728: push   rbx
    0x23b0729: mov    r13,rdi
    0x23b072c: mov    rax,QWORD PTR [rip+0x175fd6d]        # 3b104a0 <vtable for GameEffects::Requirements::CityHasDistrict+0xdeaf0>
    0x23b0733: add    rax,0x10
    0x23b0737: mov    QWORD PTR [r13+0x0],rax
    0x23b073b: lea    r14,[r13+0x90]
    0x23b0742: mov    rdi,r14
    0x23b0745: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b074a: lea    r15,[r13+0xa0]
    0x23b0751: mov    rdi,r15
    0x23b0754: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0759: lea    r12,[r13+0xb0]
    0x23b0760: mov    rdi,r12
    0x23b0763: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0768: lea    rbx,[r13+0xc0]
    0x23b076f: mov    rdi,rbx
    0x23b0772: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0777: mov    rdi,rbx
    0x23b077a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b077f: mov    rdi,r12
    0x23b0782: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0787: mov    rdi,r15
    0x23b078a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b078f: mov    rdi,r14
    0x23b0792: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0797: mov    rdi,r13
    0x23b079a: pop    rbx
    0x23b079b: pop    r12
    0x23b079d: pop    r13
    0x23b079f: pop    r14
    0x23b07a1: pop    r15
    0x23b07a3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b07a8: mov    rbx,rax
    0x23b07ab: lea    rdi,[r13+0xc0]
    0x23b07b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07b7: lea    rdi,[r13+0xb0]
    0x23b07be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07c3: lea    rdi,[r13+0xa0]
    0x23b07ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07cf: mov    rdi,r14
    0x23b07d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b07d7: mov    rdi,r13
    0x23b07da: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b07df: mov    rdi,rbx
    0x23b07e2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b0720";
}
// XP2 pending 0x23b07f0
c6::requirements::CityHasDistrict::~CityHasDistrict() {
    /* XP2 assembly
    0x23b07f0: push   rbx
    0x23b07f1: mov    rbx,rdi
    0x23b07f4: call   1e19f00 <GameEffects::Requirements::CityHasDistrict::~CityHasDistrict()@plt>
    0x23b07f9: mov    rdi,rbx
    0x23b07fc: pop    rbx
    0x23b07fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b07f0";
}
// XP2 pending 0x23b0340
const char * c6::requirements::CityHasDistrict::GetTypeName() {
    /* XP2 assembly
    0x23b0340: lea    rax,[rip+0xa63bce]        # 2e13f15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2465>
    0x23b0347: ret
    */
    throw "TODO: reconstruct 0x23b0340";
}
// XP2 pending 0x23b0350
void c6::requirements::CityHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0350: push   r14
    0x23b0352: push   rbx
    0x23b0353: push   rax
    0x23b0354: mov    rbx,rdi
    0x23b0357: lea    rsi,[rip+0xaef397]        # 2e9f6f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9fc5>
    0x23b035e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b0363: mov    rdi,rbx
    0x23b0366: call   1e761a0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICityInterface>()@plt>
    0x23b036b: lea    rsi,[rip+0xb80816]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23b0372: mov    rdi,rbx
    0x23b0375: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b037a: lea    rsi,[rip+0xaef3b1]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23b0381: mov    rdi,rax
    0x23b0384: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b0389: lea    rsi,[rip+0xae834d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23b0390: mov    rdi,rax
    0x23b0393: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b0398: lea    rsi,[rip+0xaeb44b]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23b039f: mov    rdi,rax
    0x23b03a2: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23b03a7: mov    rdi,rax
    0x23b03aa: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23b03af: lea    rsi,[rip+0xaef3a3]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23b03b6: mov    rdi,rbx
    0x23b03b9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b03be: lea    rsi,[rip+0xaef39f]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23b03c5: mov    rdi,rax
    0x23b03c8: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b03cd: lea    r14,[rip+0xae7c0f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23b03d4: mov    rdi,rax
    0x23b03d7: mov    rsi,r14
    0x23b03da: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b03df: lea    rsi,[rip+0xae8d0a]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23b03e6: mov    rdi,rax
    0x23b03e9: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b03ee: lea    rsi,[rip+0xaef3ca]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23b03f5: mov    rdi,rbx
    0x23b03f8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b03fd: lea    rsi,[rip+0xaef3cd]        # 2e9f7d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0a1>
    0x23b0404: mov    rdi,rax
    0x23b0407: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b040c: mov    rdi,rax
    0x23b040f: mov    rsi,r14
    0x23b0412: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b0417: lea    rsi,[rip+0xaecb1c]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23b041e: mov    rdi,rax
    0x23b0421: add    rsp,0x8
    0x23b0425: pop    rbx
    0x23b0426: pop    r14
    0x23b0428: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23b0350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFeature
// XP2 pending 0x2376190
c6::requirements::CityHasFeature::~CityHasFeature() {
    /* XP2 assembly
    0x2376190: push   rbp
    0x2376191: push   r15
    0x2376193: push   r14
    0x2376195: push   r13
    0x2376197: push   r12
    0x2376199: push   rbx
    0x237619a: push   rax
    0x237619b: mov    rbx,rdi
    0x237619e: mov    rax,QWORD PTR [rip+0x17aa223]        # 3b203c8 <vtable for GameEffects::Requirements::CityHasFeature+0xf5b68>
    0x23761a5: add    rax,0x10
    0x23761a9: mov    QWORD PTR [rbx],rax
    0x23761ac: lea    r14,[rbx+0x90]
    0x23761b3: mov    rdi,r14
    0x23761b6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761bb: lea    r15,[rbx+0xa0]
    0x23761c2: mov    rdi,r15
    0x23761c5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761ca: lea    r12,[rbx+0xb0]
    0x23761d1: mov    rdi,r12
    0x23761d4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761d9: lea    r13,[rbx+0xc0]
    0x23761e0: mov    rdi,r13
    0x23761e3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761e8: lea    rbp,[rbx+0xd0]
    0x23761ef: mov    rdi,rbp
    0x23761f2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761f7: mov    rdi,rbp
    0x23761fa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23761ff: mov    rdi,r13
    0x2376202: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376207: mov    rdi,r12
    0x237620a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237620f: mov    rdi,r15
    0x2376212: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376217: mov    rdi,r14
    0x237621a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237621f: mov    rdi,rbx
    0x2376222: add    rsp,0x8
    0x2376226: pop    rbx
    0x2376227: pop    r12
    0x2376229: pop    r13
    0x237622b: pop    r14
    0x237622d: pop    r15
    0x237622f: pop    rbp
    0x2376230: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376235: mov    rbp,rax
    0x2376238: lea    rdi,[rbx+0xd0]
    0x237623f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376244: lea    rdi,[rbx+0xc0]
    0x237624b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376250: lea    rdi,[rbx+0xb0]
    0x2376257: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237625c: lea    rdi,[rbx+0xa0]
    0x2376263: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376268: mov    rdi,r14
    0x237626b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376270: mov    rdi,rbx
    0x2376273: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376278: mov    rdi,rbp
    0x237627b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2376190";
}
// XP2 pending 0x2376280
c6::requirements::CityHasFeature::~CityHasFeature() {
    /* XP2 assembly
    0x2376280: push   rbx
    0x2376281: mov    rbx,rdi
    0x2376284: call   1f93a30 <GameEffects::Requirements::CityHasFeature::~CityHasFeature()@plt>
    0x2376289: mov    rdi,rbx
    0x237628c: pop    rbx
    0x237628d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2376280";
}
// XP2 pending 0x2375e20
const char * c6::requirements::CityHasFeature::GetTypeName() {
    /* XP2 assembly
    0x2375e20: lea    rax,[rip+0xb25cfd]        # 2e9bb24 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x63f4>
    0x2375e27: ret
    */
    throw "TODO: reconstruct 0x2375e20";
}
// XP2 pending 0x2375e30
void c6::requirements::CityHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2375e30: ret
    */
    throw "TODO: reconstruct 0x2375e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFullLoyalty
// XP2 pending 0x23b0b40
c6::requirements::CityHasFullLoyalty::~CityHasFullLoyalty() {
    /* XP2 assembly
    0x23b0b40: push   r15
    0x23b0b42: push   r14
    0x23b0b44: push   rbx
    0x23b0b45: mov    rbx,rdi
    0x23b0b48: mov    rax,QWORD PTR [rip+0x1769d79]        # 3b1a8c8 <vtable for GameEffects::Requirements::CityHasFullLoyalty+0xe8e48>
    0x23b0b4f: add    rax,0x10
    0x23b0b53: mov    QWORD PTR [rbx],rax
    0x23b0b56: lea    r14,[rbx+0x88]
    0x23b0b5d: mov    rdi,r14
    0x23b0b60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0b65: mov    rdi,r14
    0x23b0b68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0b6d: mov    rdi,rbx
    0x23b0b70: pop    rbx
    0x23b0b71: pop    r14
    0x23b0b73: pop    r15
    0x23b0b75: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0b7a: mov    r15,rax
    0x23b0b7d: mov    rdi,r14
    0x23b0b80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0b85: mov    rdi,rbx
    0x23b0b88: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0b8d: mov    rdi,r15
    0x23b0b90: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b0b40";
}
// XP2 pending 0x23b0ba0
c6::requirements::CityHasFullLoyalty::~CityHasFullLoyalty() {
    /* XP2 assembly
    0x23b0ba0: push   rbx
    0x23b0ba1: mov    rbx,rdi
    0x23b0ba4: call   1e23960 <GameEffects::Requirements::CityHasFullLoyalty::~CityHasFullLoyalty()@plt>
    0x23b0ba9: mov    rdi,rbx
    0x23b0bac: pop    rbx
    0x23b0bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b0ba0";
}
// XP2 pending 0x23b0950
const char * c6::requirements::CityHasFullLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23b0950: lea    rax,[rip+0xaeeeb1]        # 2e9f808 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0d8>
    0x23b0957: ret
    */
    throw "TODO: reconstruct 0x23b0950";
}
// XP2 pending 0x23b0960
void c6::requirements::CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0960: ret
    */
    throw "TODO: reconstruct 0x23b0960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGarrisonUnit
// XP2 pending 0x23b0e50
c6::requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    /* XP2 assembly
    0x23b0e50: push   r15
    0x23b0e52: push   r14
    0x23b0e54: push   rbx
    0x23b0e55: mov    rbx,rdi
    0x23b0e58: mov    rax,QWORD PTR [rip+0x176cfe9]        # 3b1de48 <vtable for GameEffects::Requirements::CityHasGarrisonUnit+0xec2f8>
    0x23b0e5f: add    rax,0x10
    0x23b0e63: mov    QWORD PTR [rbx],rax
    0x23b0e66: lea    r14,[rbx+0x90]
    0x23b0e6d: mov    rdi,r14
    0x23b0e70: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0e75: mov    rdi,r14
    0x23b0e78: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0e7d: mov    rdi,rbx
    0x23b0e80: pop    rbx
    0x23b0e81: pop    r14
    0x23b0e83: pop    r15
    0x23b0e85: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0e8a: mov    r15,rax
    0x23b0e8d: mov    rdi,r14
    0x23b0e90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0e95: mov    rdi,rbx
    0x23b0e98: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b0e9d: mov    rdi,r15
    0x23b0ea0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b0e50";
}
// XP2 pending 0x23b0eb0
c6::requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    /* XP2 assembly
    0x23b0eb0: push   rbx
    0x23b0eb1: mov    rbx,rdi
    0x23b0eb4: call   1ef0e40 <GameEffects::Requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit()@plt>
    0x23b0eb9: mov    rdi,rbx
    0x23b0ebc: pop    rbx
    0x23b0ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b0eb0";
}
// XP2 pending 0x23b0cd0
const char * c6::requirements::CityHasGarrisonUnit::GetTypeName() {
    /* XP2 assembly
    0x23b0cd0: lea    rax,[rip+0xa63287]        # 2e13f5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ae>
    0x23b0cd7: ret
    */
    throw "TODO: reconstruct 0x23b0cd0";
}
// XP2 pending 0x23b0ce0
void c6::requirements::CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0ce0: ret
    */
    throw "TODO: reconstruct 0x23b0ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasHighAdjacencyDistrict
// XP2 pending 0x23b1db0
c6::requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    /* XP2 assembly
    0x23b1db0: push   r15
    0x23b1db2: push   r14
    0x23b1db4: push   rbx
    0x23b1db5: mov    r15,rdi
    0x23b1db8: mov    rax,QWORD PTR [rip+0x1767139]        # 3b18ef8 <vtable for GameEffects::Requirements::CityHasHighAdjacencyDistrict+0xe7138>
    0x23b1dbf: add    rax,0x10
    0x23b1dc3: mov    QWORD PTR [r15],rax
    0x23b1dc6: lea    r14,[r15+0x98]
    0x23b1dcd: mov    rdi,r14
    0x23b1dd0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b1dd5: lea    rbx,[r15+0xa8]
    0x23b1ddc: mov    rdi,rbx
    0x23b1ddf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b1de4: mov    rdi,rbx
    0x23b1de7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1dec: mov    rdi,r14
    0x23b1def: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1df4: mov    rdi,r15
    0x23b1df7: pop    rbx
    0x23b1df8: pop    r14
    0x23b1dfa: pop    r15
    0x23b1dfc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1e01: mov    rbx,rax
    0x23b1e04: lea    rdi,[r15+0xa8]
    0x23b1e0b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1e10: mov    rdi,r14
    0x23b1e13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1e18: mov    rdi,r15
    0x23b1e1b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1e20: mov    rdi,rbx
    0x23b1e23: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b1db0";
}
// XP2 pending 0x23b1e30
c6::requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    /* XP2 assembly
    0x23b1e30: push   rbx
    0x23b1e31: mov    rbx,rdi
    0x23b1e34: call   1fa9120 <GameEffects::Requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict()@plt>
    0x23b1e39: mov    rdi,rbx
    0x23b1e3c: pop    rbx
    0x23b1e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b1e30";
}
// XP2 pending 0x23b1b60
const char * c6::requirements::CityHasHighAdjacencyDistrict::GetTypeName() {
    /* XP2 assembly
    0x23b1b60: lea    rax,[rip+0xa62438]        # 2e13f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x24ef>
    0x23b1b67: ret
    */
    throw "TODO: reconstruct 0x23b1b60";
}
// XP2 pending 0x23b1b70
void c6::requirements::CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1b70: ret
    */
    throw "TODO: reconstruct 0x23b1b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasNationalPark
// XP2 pending 0x2376660
c6::requirements::CityHasNationalPark::~CityHasNationalPark() {
    /* XP2 assembly
    0x2376660: push   r15
    0x2376662: push   r14
    0x2376664: push   rbx
    0x2376665: mov    rbx,rdi
    0x2376668: mov    rax,QWORD PTR [rip+0x17913f1]        # 3b07a60 <vtable for GameEffects::Requirements::CityHasNationalPark+0xdd130>
    0x237666f: add    rax,0x10
    0x2376673: mov    QWORD PTR [rbx],rax
    0x2376676: lea    r14,[rbx+0x88]
    0x237667d: mov    rdi,r14
    0x2376680: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376685: mov    rdi,r14
    0x2376688: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237668d: mov    rdi,rbx
    0x2376690: pop    rbx
    0x2376691: pop    r14
    0x2376693: pop    r15
    0x2376695: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237669a: mov    r15,rax
    0x237669d: mov    rdi,r14
    0x23766a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23766a5: mov    rdi,rbx
    0x23766a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23766ad: mov    rdi,r15
    0x23766b0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2376660";
}
// XP2 pending 0x23766c0
c6::requirements::CityHasNationalPark::~CityHasNationalPark() {
    /* XP2 assembly
    0x23766c0: push   rbx
    0x23766c1: mov    rbx,rdi
    0x23766c4: call   1fac720 <GameEffects::Requirements::CityHasNationalPark::~CityHasNationalPark()@plt>
    0x23766c9: mov    rdi,rbx
    0x23766cc: pop    rbx
    0x23766cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23766c0";
}
// XP2 pending 0x2376590
const char * c6::requirements::CityHasNationalPark::GetTypeName() {
    /* XP2 assembly
    0x2376590: lea    rax,[rip+0xb255aa]        # 2e9bb41 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6411>
    0x2376597: ret
    */
    throw "TODO: reconstruct 0x2376590";
}
// XP2 pending 0x23765a0
void c6::requirements::CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23765a0: ret
    */
    throw "TODO: reconstruct 0x23765a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXFeatureType
// XP2 pending 0x23b2600
c6::requirements::CityHasXFeatureType::~CityHasXFeatureType() {
    /* XP2 assembly
    0x23b2600: push   r15
    0x23b2602: push   r14
    0x23b2604: push   rbx
    0x23b2605: mov    r15,rdi
    0x23b2608: mov    rax,QWORD PTR [rip+0x175c3e1]        # 3b0e9f0 <vtable for GameEffects::Requirements::CityHasXFeatureType+0xdca90>
    0x23b260f: add    rax,0x10
    0x23b2613: mov    QWORD PTR [r15],rax
    0x23b2616: lea    r14,[r15+0x90]
    0x23b261d: mov    rdi,r14
    0x23b2620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2625: lea    rbx,[r15+0xa0]
    0x23b262c: mov    rdi,rbx
    0x23b262f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2634: mov    rdi,rbx
    0x23b2637: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b263c: mov    rdi,r14
    0x23b263f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2644: mov    rdi,r15
    0x23b2647: pop    rbx
    0x23b2648: pop    r14
    0x23b264a: pop    r15
    0x23b264c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2651: mov    rbx,rax
    0x23b2654: lea    rdi,[r15+0xa0]
    0x23b265b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2660: mov    rdi,r14
    0x23b2663: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2668: mov    rdi,r15
    0x23b266b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2670: mov    rdi,rbx
    0x23b2673: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b2600";
}
// XP2 pending 0x23b2680
c6::requirements::CityHasXFeatureType::~CityHasXFeatureType() {
    /* XP2 assembly
    0x23b2680: push   rbx
    0x23b2681: mov    rbx,rdi
    0x23b2684: call   1f07570 <GameEffects::Requirements::CityHasXFeatureType::~CityHasXFeatureType()@plt>
    0x23b2689: mov    rdi,rbx
    0x23b268c: pop    rbx
    0x23b268d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b2680";
}
// XP2 pending 0x23b23e0
const char * c6::requirements::CityHasXFeatureType::GetTypeName() {
    /* XP2 assembly
    0x23b23e0: lea    rax,[rip+0xaed4bb]        # 2e9f8a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa172>
    0x23b23e7: ret
    */
    throw "TODO: reconstruct 0x23b23e0";
}
// XP2 pending 0x23b23f0
void c6::requirements::CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b23f0: ret
    */
    throw "TODO: reconstruct 0x23b23f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXPopulation
// XP2 pending 0x23b2980
c6::requirements::CityHasXPopulation::~CityHasXPopulation() {
    /* XP2 assembly
    0x23b2980: push   r15
    0x23b2982: push   r14
    0x23b2984: push   rbx
    0x23b2985: mov    rbx,rdi
    0x23b2988: mov    rax,QWORD PTR [rip+0x17574f1]        # 3b09e80 <vtable for GameEffects::Requirements::CityHasXPopulation+0xd7e50>
    0x23b298f: add    rax,0x10
    0x23b2993: mov    QWORD PTR [rbx],rax
    0x23b2996: lea    r14,[rbx+0x90]
    0x23b299d: mov    rdi,r14
    0x23b29a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b29a5: mov    rdi,r14
    0x23b29a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b29ad: mov    rdi,rbx
    0x23b29b0: pop    rbx
    0x23b29b1: pop    r14
    0x23b29b3: pop    r15
    0x23b29b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b29ba: mov    r15,rax
    0x23b29bd: mov    rdi,r14
    0x23b29c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b29c5: mov    rdi,rbx
    0x23b29c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b29cd: mov    rdi,r15
    0x23b29d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b2980";
}
// XP2 pending 0x23b29e0
c6::requirements::CityHasXPopulation::~CityHasXPopulation() {
    /* XP2 assembly
    0x23b29e0: push   rbx
    0x23b29e1: mov    rbx,rdi
    0x23b29e4: call   1e63d50 <GameEffects::Requirements::CityHasXPopulation::~CityHasXPopulation()@plt>
    0x23b29e9: mov    rdi,rbx
    0x23b29ec: pop    rbx
    0x23b29ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b29e0";
}
// XP2 pending 0x23b2830
const char * c6::requirements::CityHasXPopulation::GetTypeName() {
    /* XP2 assembly
    0x23b2830: lea    rax,[rip+0xa61795]        # 2e13fcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x251c>
    0x23b2837: ret
    */
    throw "TODO: reconstruct 0x23b2830";
}
// XP2 pending 0x23b2840
void c6::requirements::CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b2840: ret
    */
    throw "TODO: reconstruct 0x23b2840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXSpecialtyDistricts
// XP2 pending 0x23b2e60
c6::requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    /* XP2 assembly
    0x23b2e60: push   r15
    0x23b2e62: push   r14
    0x23b2e64: push   r13
    0x23b2e66: push   r12
    0x23b2e68: push   rbx
    0x23b2e69: mov    r13,rdi
    0x23b2e6c: mov    rax,QWORD PTR [rip+0x176e89d]        # 3b21710 <vtable for GameEffects::Requirements::CityHasXSpecialtyDistricts+0xef610>
    0x23b2e73: add    rax,0x10
    0x23b2e77: mov    QWORD PTR [r13+0x0],rax
    0x23b2e7b: lea    r14,[r13+0x90]
    0x23b2e82: mov    rdi,r14
    0x23b2e85: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2e8a: lea    r15,[r13+0xa0]
    0x23b2e91: mov    rdi,r15
    0x23b2e94: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2e99: lea    r12,[r13+0xb0]
    0x23b2ea0: mov    rdi,r12
    0x23b2ea3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2ea8: lea    rbx,[r13+0xc0]
    0x23b2eaf: mov    rdi,rbx
    0x23b2eb2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2eb7: mov    rdi,rbx
    0x23b2eba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ebf: mov    rdi,r12
    0x23b2ec2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ec7: mov    rdi,r15
    0x23b2eca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ecf: mov    rdi,r14
    0x23b2ed2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ed7: mov    rdi,r13
    0x23b2eda: pop    rbx
    0x23b2edb: pop    r12
    0x23b2edd: pop    r13
    0x23b2edf: pop    r14
    0x23b2ee1: pop    r15
    0x23b2ee3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2ee8: mov    rbx,rax
    0x23b2eeb: lea    rdi,[r13+0xc0]
    0x23b2ef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ef7: lea    rdi,[r13+0xb0]
    0x23b2efe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f03: lea    rdi,[r13+0xa0]
    0x23b2f0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f0f: mov    rdi,r14
    0x23b2f12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f17: mov    rdi,r13
    0x23b2f1a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2f1f: mov    rdi,rbx
    0x23b2f22: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b2e60";
}
// XP2 pending 0x23b2f30
c6::requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    /* XP2 assembly
    0x23b2f30: push   rbx
    0x23b2f31: mov    rbx,rdi
    0x23b2f34: call   1e03150 <GameEffects::Requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts()@plt>
    0x23b2f39: mov    rdi,rbx
    0x23b2f3c: pop    rbx
    0x23b2f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b2f30";
}
// XP2 pending 0x23b2ac0
const char * c6::requirements::CityHasXSpecialtyDistricts::GetTypeName() {
    /* XP2 assembly
    0x23b2ac0: lea    rax,[rip+0xa6146c]        # 2e13f33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2483>
    0x23b2ac7: ret
    */
    throw "TODO: reconstruct 0x23b2ac0";
}
// XP2 pending 0x23b2ad0
void c6::requirements::CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b2ad0: push   rbx
    0x23b2ad1: mov    rbx,rdi
    0x23b2ad4: lea    rsi,[rip+0xaecdeb]        # 2e9f8c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa196>
    0x23b2adb: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b2ae0: lea    rsi,[rip+0xae60cf]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23b2ae7: mov    rdi,rbx
    0x23b2aea: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b2aef: lea    rsi,[rip+0xaece52]        # 2e9f948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa218>
    0x23b2af6: mov    rdi,rax
    0x23b2af9: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b2afe: lea    rsi,[rip+0xbcd9e7]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23b2b05: mov    rdi,rax
    0x23b2b08: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b2b0d: lea    rsi,[rip+0xa826c3]        # 2e351d7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b7>
    0x23b2b14: mov    rdi,rax
    0x23b2b17: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b2b1c: lea    rsi,[rip+0xaecc9c]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23b2b23: mov    rdi,rbx
    0x23b2b26: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b2b2b: lea    rsi,[rip+0xaecc9f]        # 2e9f7d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0a1>
    0x23b2b32: mov    rdi,rax
    0x23b2b35: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b2b3a: lea    rsi,[rip+0xae54a2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23b2b41: mov    rdi,rax
    0x23b2b44: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b2b49: lea    rsi,[rip+0xaea3ea]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23b2b50: mov    rdi,rax
    0x23b2b53: pop    rbx
    0x23b2b54: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23b2ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXTerrainType
// XP2 pending 0x23b32c0
c6::requirements::CityHasXTerrainType::~CityHasXTerrainType() {
    /* XP2 assembly
    0x23b32c0: push   r15
    0x23b32c2: push   r14
    0x23b32c4: push   rbx
    0x23b32c5: mov    r15,rdi
    0x23b32c8: mov    rax,QWORD PTR [rip+0x176d499]        # 3b20768 <vtable for GameEffects::Requirements::CityHasXTerrainType+0xee598>
    0x23b32cf: add    rax,0x10
    0x23b32d3: mov    QWORD PTR [r15],rax
    0x23b32d6: lea    r14,[r15+0x98]
    0x23b32dd: mov    rdi,r14
    0x23b32e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b32e5: lea    rbx,[r15+0xa8]
    0x23b32ec: mov    rdi,rbx
    0x23b32ef: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b32f4: mov    rdi,rbx
    0x23b32f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b32fc: mov    rdi,r14
    0x23b32ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3304: mov    rdi,r15
    0x23b3307: pop    rbx
    0x23b3308: pop    r14
    0x23b330a: pop    r15
    0x23b330c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3311: mov    rbx,rax
    0x23b3314: lea    rdi,[r15+0xa8]
    0x23b331b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3320: mov    rdi,r14
    0x23b3323: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3328: mov    rdi,r15
    0x23b332b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3330: mov    rdi,rbx
    0x23b3333: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b32c0";
}
// XP2 pending 0x23b3340
c6::requirements::CityHasXTerrainType::~CityHasXTerrainType() {
    /* XP2 assembly
    0x23b3340: push   rbx
    0x23b3341: mov    rbx,rdi
    0x23b3344: call   1e63350 <GameEffects::Requirements::CityHasXTerrainType::~CityHasXTerrainType()@plt>
    0x23b3349: mov    rdi,rbx
    0x23b334c: pop    rbx
    0x23b334d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b3340";
}
// XP2 pending 0x23b3070
const char * c6::requirements::CityHasXTerrainType::GetTypeName() {
    /* XP2 assembly
    0x23b3070: lea    rax,[rip+0xaec8e6]        # 2e9f95d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa22d>
    0x23b3077: ret
    */
    throw "TODO: reconstruct 0x23b3070";
}
// XP2 pending 0x23b3080
void c6::requirements::CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3080: ret
    */
    throw "TODO: reconstruct 0x23b3080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOwnerCapitalContinent
// XP2 pending 0x2377360
c6::requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x2377360: push   r15
    0x2377362: push   r14
    0x2377364: push   rbx
    0x2377365: mov    rbx,rdi
    0x2377368: mov    rax,QWORD PTR [rip+0x17aa521]        # 3b21890 <vtable for GameEffects::Requirements::CityIsOwnerCapitalContinent+0xf6dc0>
    0x237736f: add    rax,0x10
    0x2377373: mov    QWORD PTR [rbx],rax
    0x2377376: lea    r14,[rbx+0x88]
    0x237737d: mov    rdi,r14
    0x2377380: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2377385: mov    rdi,r14
    0x2377388: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237738d: mov    rdi,rbx
    0x2377390: pop    rbx
    0x2377391: pop    r14
    0x2377393: pop    r15
    0x2377395: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237739a: mov    r15,rax
    0x237739d: mov    rdi,r14
    0x23773a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23773a5: mov    rdi,rbx
    0x23773a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23773ad: mov    rdi,r15
    0x23773b0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2377360";
}
// XP2 pending 0x23773c0
c6::requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x23773c0: push   rbx
    0x23773c1: mov    rbx,rdi
    0x23773c4: call   1e3c4e0 <GameEffects::Requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent()@plt>
    0x23773c9: mov    rdi,rbx
    0x23773cc: pop    rbx
    0x23773cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23773c0";
}
// XP2 pending 0x2377270
const char * c6::requirements::CityIsOwnerCapitalContinent::GetTypeName() {
    /* XP2 assembly
    0x2377270: lea    rax,[rip+0xa9cd77]        # 2e13fee <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x253e>
    0x2377277: ret
    */
    throw "TODO: reconstruct 0x2377270";
}
// XP2 pending 0x2377280
void c6::requirements::CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377280: ret
    */
    throw "TODO: reconstruct 0x2377280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsPowered
// XP2 pending 0x23f21d0
c6::requirements::CityIsPowered::~CityIsPowered() {
    /* XP2 assembly
    0x23f21d0: push   r15
    0x23f21d2: push   r14
    0x23f21d4: push   rbx
    0x23f21d5: mov    rbx,rdi
    0x23f21d8: mov    rax,QWORD PTR [rip+0x1723b61]        # 3b15d40 <vtable for GameEffects::Requirements::CityIsPowered+0xde080>
    0x23f21df: add    rax,0x10
    0x23f21e3: mov    QWORD PTR [rbx],rax
    0x23f21e6: lea    r14,[rbx+0x88]
    0x23f21ed: mov    rdi,r14
    0x23f21f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f21f5: mov    rdi,r14
    0x23f21f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f21fd: mov    rdi,rbx
    0x23f2200: pop    rbx
    0x23f2201: pop    r14
    0x23f2203: pop    r15
    0x23f2205: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f220a: mov    r15,rax
    0x23f220d: mov    rdi,r14
    0x23f2210: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2215: mov    rdi,rbx
    0x23f2218: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f221d: mov    rdi,r15
    0x23f2220: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f21d0";
}
// XP2 pending 0x23f2230
c6::requirements::CityIsPowered::~CityIsPowered() {
    /* XP2 assembly
    0x23f2230: push   rbx
    0x23f2231: mov    rbx,rdi
    0x23f2234: call   1f68e20 <GameEffects::Requirements::CityIsPowered::~CityIsPowered()@plt>
    0x23f2239: mov    rdi,rbx
    0x23f223c: pop    rbx
    0x23f223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f2230";
}
// XP2 pending 0x23f2100
const char * c6::requirements::CityIsPowered::GetTypeName() {
    /* XP2 assembly
    0x23f2100: lea    rax,[rip+0xab3256]        # 2ea535d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfc2d>
    0x23f2107: ret
    */
    throw "TODO: reconstruct 0x23f2100";
}
// XP2 pending 0x23f2110
void c6::requirements::CityIsPowered::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2110: ret
    */
    throw "TODO: reconstruct 0x23f2110";
}
#endif // XP2 scaffold
