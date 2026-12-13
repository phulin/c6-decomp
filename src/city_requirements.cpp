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
    throw "TODO: reconstruct 0x26ad550";
}
// XP2 pending 0x26ad670
bool c6::requirements::DistrictRules::DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch) {
    throw "TODO: reconstruct 0x26ad670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuilding
// XP2 pending 0x2375620
c6::requirements::CityHasBuilding::~CityHasBuilding() {
    throw "TODO: reconstruct 0x2375620";
}
// XP2 pending 0x23756d0
c6::requirements::CityHasBuilding::~CityHasBuilding() {
    throw "TODO: reconstruct 0x23756d0";
}
// XP2 pending 0x23753d0
const char * c6::requirements::CityHasBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x23753d0";
}
// XP2 pending 0x23753e0
void c6::requirements::CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23753e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuildingTier
// XP2 pending 0x23f1ef0
c6::requirements::CityHasBuildingTier::~CityHasBuildingTier() {
    throw "TODO: reconstruct 0x23f1ef0";
}
// XP2 pending 0x23f1f70
c6::requirements::CityHasBuildingTier::~CityHasBuildingTier() {
    throw "TODO: reconstruct 0x23f1f70";
}
// XP2 pending 0x23f1d00
const char * c6::requirements::CityHasBuildingTier::GetTypeName() {
    throw "TODO: reconstruct 0x23f1d00";
}
// XP2 pending 0x23f1d10
void c6::requirements::CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f1d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasDistrict
// XP2 pending 0x23b0720
c6::requirements::CityHasDistrict::~CityHasDistrict() {
    throw "TODO: reconstruct 0x23b0720";
}
// XP2 pending 0x23b07f0
c6::requirements::CityHasDistrict::~CityHasDistrict() {
    throw "TODO: reconstruct 0x23b07f0";
}
// XP2 pending 0x23b0340
const char * c6::requirements::CityHasDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23b0340";
}
// XP2 pending 0x23b0350
void c6::requirements::CityHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b0350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFeature
// XP2 pending 0x2376190
c6::requirements::CityHasFeature::~CityHasFeature() {
    throw "TODO: reconstruct 0x2376190";
}
// XP2 pending 0x2376280
c6::requirements::CityHasFeature::~CityHasFeature() {
    throw "TODO: reconstruct 0x2376280";
}
// XP2 pending 0x2375e20
const char * c6::requirements::CityHasFeature::GetTypeName() {
    throw "TODO: reconstruct 0x2375e20";
}
// XP2 pending 0x2375e30
void c6::requirements::CityHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2375e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFullLoyalty
// XP2 pending 0x23b0b40
c6::requirements::CityHasFullLoyalty::~CityHasFullLoyalty() {
    throw "TODO: reconstruct 0x23b0b40";
}
// XP2 pending 0x23b0ba0
c6::requirements::CityHasFullLoyalty::~CityHasFullLoyalty() {
    throw "TODO: reconstruct 0x23b0ba0";
}
// XP2 pending 0x23b0950
const char * c6::requirements::CityHasFullLoyalty::GetTypeName() {
    throw "TODO: reconstruct 0x23b0950";
}
// XP2 pending 0x23b0960
void c6::requirements::CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b0960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGarrisonUnit
// XP2 pending 0x23b0e50
c6::requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    throw "TODO: reconstruct 0x23b0e50";
}
// XP2 pending 0x23b0eb0
c6::requirements::CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    throw "TODO: reconstruct 0x23b0eb0";
}
// XP2 pending 0x23b0cd0
const char * c6::requirements::CityHasGarrisonUnit::GetTypeName() {
    throw "TODO: reconstruct 0x23b0cd0";
}
// XP2 pending 0x23b0ce0
void c6::requirements::CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b0ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasHighAdjacencyDistrict
// XP2 pending 0x23b1db0
c6::requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    throw "TODO: reconstruct 0x23b1db0";
}
// XP2 pending 0x23b1e30
c6::requirements::CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    throw "TODO: reconstruct 0x23b1e30";
}
// XP2 pending 0x23b1b60
const char * c6::requirements::CityHasHighAdjacencyDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23b1b60";
}
// XP2 pending 0x23b1b70
void c6::requirements::CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b1b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasNationalPark
// XP2 pending 0x2376660
c6::requirements::CityHasNationalPark::~CityHasNationalPark() {
    throw "TODO: reconstruct 0x2376660";
}
// XP2 pending 0x23766c0
c6::requirements::CityHasNationalPark::~CityHasNationalPark() {
    throw "TODO: reconstruct 0x23766c0";
}
// XP2 pending 0x2376590
const char * c6::requirements::CityHasNationalPark::GetTypeName() {
    throw "TODO: reconstruct 0x2376590";
}
// XP2 pending 0x23765a0
void c6::requirements::CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23765a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXFeatureType
// XP2 pending 0x23b2600
c6::requirements::CityHasXFeatureType::~CityHasXFeatureType() {
    throw "TODO: reconstruct 0x23b2600";
}
// XP2 pending 0x23b2680
c6::requirements::CityHasXFeatureType::~CityHasXFeatureType() {
    throw "TODO: reconstruct 0x23b2680";
}
// XP2 pending 0x23b23e0
const char * c6::requirements::CityHasXFeatureType::GetTypeName() {
    throw "TODO: reconstruct 0x23b23e0";
}
// XP2 pending 0x23b23f0
void c6::requirements::CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b23f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXPopulation
// XP2 pending 0x23b2980
c6::requirements::CityHasXPopulation::~CityHasXPopulation() {
    throw "TODO: reconstruct 0x23b2980";
}
// XP2 pending 0x23b29e0
c6::requirements::CityHasXPopulation::~CityHasXPopulation() {
    throw "TODO: reconstruct 0x23b29e0";
}
// XP2 pending 0x23b2830
const char * c6::requirements::CityHasXPopulation::GetTypeName() {
    throw "TODO: reconstruct 0x23b2830";
}
// XP2 pending 0x23b2840
void c6::requirements::CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b2840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXSpecialtyDistricts
// XP2 pending 0x23b2e60
c6::requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    throw "TODO: reconstruct 0x23b2e60";
}
// XP2 pending 0x23b2f30
c6::requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    throw "TODO: reconstruct 0x23b2f30";
}
// XP2 pending 0x23b2ac0
const char * c6::requirements::CityHasXSpecialtyDistricts::GetTypeName() {
    throw "TODO: reconstruct 0x23b2ac0";
}
// XP2 pending 0x23b2ad0
void c6::requirements::CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b2ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXTerrainType
// XP2 pending 0x23b32c0
c6::requirements::CityHasXTerrainType::~CityHasXTerrainType() {
    throw "TODO: reconstruct 0x23b32c0";
}
// XP2 pending 0x23b3340
c6::requirements::CityHasXTerrainType::~CityHasXTerrainType() {
    throw "TODO: reconstruct 0x23b3340";
}
// XP2 pending 0x23b3070
const char * c6::requirements::CityHasXTerrainType::GetTypeName() {
    throw "TODO: reconstruct 0x23b3070";
}
// XP2 pending 0x23b3080
void c6::requirements::CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b3080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOwnerCapitalContinent
// XP2 pending 0x2377360
c6::requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    throw "TODO: reconstruct 0x2377360";
}
// XP2 pending 0x23773c0
c6::requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    throw "TODO: reconstruct 0x23773c0";
}
// XP2 pending 0x2377270
const char * c6::requirements::CityIsOwnerCapitalContinent::GetTypeName() {
    throw "TODO: reconstruct 0x2377270";
}
// XP2 pending 0x2377280
void c6::requirements::CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2377280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsPowered
// XP2 pending 0x23f21d0
c6::requirements::CityIsPowered::~CityIsPowered() {
    throw "TODO: reconstruct 0x23f21d0";
}
// XP2 pending 0x23f2230
c6::requirements::CityIsPowered::~CityIsPowered() {
    throw "TODO: reconstruct 0x23f2230";
}
// XP2 pending 0x23f2100
const char * c6::requirements::CityIsPowered::GetTypeName() {
    throw "TODO: reconstruct 0x23f2100";
}
// XP2 pending 0x23f2110
void c6::requirements::CityIsPowered::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2110";
}
#endif // XP2 scaffold
