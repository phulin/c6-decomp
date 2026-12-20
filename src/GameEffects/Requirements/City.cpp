#include "Simulation/DistrictYields.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace Simulation::Requirements {

WorkerCityID CityView::key() const { return {identity.owner, id}; }

CityRequirement::CityRequirement(CityQueries queries) : queries_(std::move(queries)) {}

CityRequirement::~CityRequirement() { Unsubscribe(); }

void CityRequirement::Unsubscribe() {
    for (auto& handle : subscriptions_) {
        if (auto stop = std::exchange(handle, {})) stop();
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

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24fff90
CityHasBuilding::CityHasBuilding(Simulation::Requirements::CityQueries queries, std::int32_t building)
    : Simulation::Requirements::CityRequirement(std::move(queries)), building_(building) {}

// Linux XP2 RVA 0x262c290
CityHasBuildingTier::CityHasBuildingTier(Simulation::Requirements::CityQueries queries, std::uint32_t tier)
    : Simulation::Requirements::CityRequirement(std::move(queries)), tier_(tier) {}

// Linux XP2 RVA 0x25a6c80
CityHasDistrict::CityHasDistrict(
    Simulation::Requirements::CityQueries queries, std::int32_t type, bool exact, bool functioning)
    : Simulation::Requirements::CityRequirement(std::move(queries)), type_(type), exact_(exact), functioning_(functioning) {}

// Linux XP2 RVA 0x25aba90
CityHasXSpecialtyDistricts::CityHasXSpecialtyDistricts(
    Simulation::Requirements::CityQueries queries, std::int32_t amount_q8, bool functioning)
    : Simulation::Requirements::CityRequirement(std::move(queries)), amount_q8_(amount_q8), functioning_(functioning) {}

// Linux XP2 RVA 0x25ab260
CityHasXPopulation::CityHasXPopulation(Simulation::Requirements::CityQueries queries, std::int32_t amount_q8)
    : Simulation::Requirements::CityRequirement(std::move(queries)), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x25a74b0
CityHasFullLoyalty::CityHasFullLoyalty(Simulation::Requirements::CityQueries queries)
    : Simulation::Requirements::CityRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25a7d10
CityHasGarrisonUnit::CityHasGarrisonUnit(
    Simulation::Requirements::CityQueries queries, std::int32_t military_formation)
    : Simulation::Requirements::CityRequirement(std::move(queries)), formation_(military_formation) {}

// Linux XP2 RVA 0x2501030
CityHasFeature::CityHasFeature(Simulation::Requirements::CityQueries queries, std::int32_t feature)
    : Simulation::Requirements::CityRequirement(std::move(queries)), feature_(feature) {}

// Linux XP2 RVA 0x2501cb0
CityHasNationalPark::CityHasNationalPark(Simulation::Requirements::CityQueries queries)
    : Simulation::Requirements::CityRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x2503970
CityIsOwnerCapitalContinent::CityIsOwnerCapitalContinent(Simulation::Requirements::CityQueries queries)
    : Simulation::Requirements::CityRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25a9a00
CityHasHighAdjacencyDistrict::CityHasHighAdjacencyDistrict(
    Simulation::Requirements::CityQueries queries,
    std::int32_t district,
    std::int32_t yield,
    std::int32_t amount_q8)
    : Simulation::Requirements::CityRequirement(std::move(queries)), district_(district), yield_(yield), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x25aaa40
CityHasXFeatureType::CityHasXFeatureType(
    Simulation::Requirements::CityQueries queries, std::int32_t feature, std::int32_t amount_q8)
    : Simulation::Requirements::CityRequirement(std::move(queries)), feature_(feature), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x25ac300
CityHasXTerrainType::CityHasXTerrainType(
    Simulation::Requirements::CityQueries queries, std::int32_t terrain, std::int32_t amount_q8, bool hills)
    : Simulation::Requirements::CityRequirement(std::move(queries)), terrain_(terrain), amount_q8_(amount_q8), hills_(hills) {}

// Linux XP2 RVA 0x262cab0
CityIsPowered::CityIsPowered(Simulation::Requirements::CityQueries queries)
    : Simulation::Requirements::CityRequirement(std::move(queries)) {}

const Simulation::Requirements::CityView* CityHasAnyWonder::Subject() const {
    return queries_ ? queries_->city(GetSubject()).value_or(nullptr) : nullptr;
}

void CityHasAnyWonder::Disconnect() {
    if (auto stop = std::exchange(m_OnBuildingConstructedHandle, {})) stop();
    if (auto stop = std::exchange(m_OnBuildingDestroyedHandle, {})) stop();
}

// Linux XP2 RVA 0x2375180
// Linux XP2 RVA 0x2375200
CityHasAnyWonder::~CityHasAnyWonder() { Disconnect(); }

void CityHasAnyWonder::Bind(Simulation::Requirements::CityQueries& queries, std::span<const Simulation::BuildingDefinition> buildings) {
    Disconnect();
    queries_ = &queries;
    buildings_ = buildings;
}

// Linux XP2 RVA 0x2375050
bool CityHasAnyWonder::OnInitialize(const Simulation::Requirements::Parameters&) {
    if (!queries_) return false;
    Disconnect();
    m_OnBuildingConstructedHandle = queries_->signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x23fda00
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) {
            OnBuildingConstructed(city, type);
        });
    m_OnBuildingDestroyedHandle = queries_->signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fdae0
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) {
            OnBuildingDestroyed(city, type);
        });
    return true;
}

// Linux XP2 RVA 0x2375220
GameEffects::RequirementState CityHasAnyWonder::Test() {
    const auto* city = Subject();
    if (!city || !city->buildings) return GameEffects::RequirementState::NotMet;
    for (std::int32_t i = 0; i < std::ssize(buildings_); ++i) {
        if (city->buildings->buildings.HasBuilding(i) && buildings_[i].rules.wonder) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23752d0
void CityHasAnyWonder::OnBuildingConstructed(const Simulation::Requirements::CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x2375350
void CityHasAnyWonder::OnBuildingDestroyed(const Simulation::Requirements::CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

const Simulation::Requirements::CityView* CityHasResourceTypeImproved::Subject() const {
    return queries_ ? queries_->city(GetSubject()).value_or(nullptr) : nullptr;
}

void CityHasResourceTypeImproved::Disconnect() {
    for (auto* handle : {&m_OnPlayerResourcesChangedHandle, &m_OnPlotAnnexedHandle,
                         &m_OnCityBuiltHandle, &m_OnCityDestroyedHandle,
                         &m_ImprovementConstructedEventHandle, &m_ImprovementDestroyedEventHandle,
                         &m_ImprovementPillagedEventHandle, &m_ImprovementRepairedEventHandle}) {
        if (auto stop = std::exchange(*handle, {})) stop();
    }
}

// Linux XP2 RVA 0x2376cc0
// Linux XP2 RVA 0x2376e30
CityHasResourceTypeImproved::~CityHasResourceTypeImproved() { Disconnect(); }

void CityHasResourceTypeImproved::Bind(Simulation::Requirements::CityQueries& queries, Simulation::Requirements::ResourceQueries& resources) {
    Disconnect();
    queries_ = &queries;
    resources_ = &resources;
}

// Linux XP2 RVA 0x23767f0
bool CityHasResourceTypeImproved::OnInitialize(const Simulation::Requirements::Parameters& p) {
    if (!queries_ || !resources_) return false;
    Disconnect();
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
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
        [this](const Simulation::Requirements::PlayerView* player, std::int32_t resource, Simulation::ResourceOwnership, std::int32_t) {
            OnPlayerResourcesChanged(player, resource);
        });
    auto& signals = queries_->signals;
    m_OnPlotAnnexedHandle = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x23fe6d0
        [this](std::int32_t, const Simulation::Requirements::CityView*, const GameCore::Map::IInstance::Plot* plot, Simulation::WorkerCityID) { OnPlotChanged(plot); });
    m_OnCityBuiltHandle = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x23fe7b0
        [this](const Simulation::Requirements::CityView* city, bool) { OnCityChanged(city); });
    m_OnCityDestroyedHandle = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fe890
        [this](const Simulation::Requirements::CityView* city) { OnCityChanged(city); });
    m_ImprovementConstructedEventHandle = resources_->constructed.Subscribe(
        // Linux XP2 RVA 0x23fe970
        [this](const Simulation::PlotYield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); });
    m_ImprovementDestroyedEventHandle = resources_->destroyed.Subscribe(
        // Linux XP2 RVA 0x23fea50
        [this](const Simulation::PlotYield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); });
    // Linux XP2 RVA 0x23feb30
    auto changed = [this](const Simulation::PlotYield::Plot* plot) { OnImprovementConstructedOrDestroyed(plot); };
    m_ImprovementPillagedEventHandle = resources_->pillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = resources_->repaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2376e50
GameEffects::RequirementState CityHasResourceTypeImproved::Test() {
    const auto* city = Subject();
    if (!city || !queries_->world) return GameEffects::RequirementState::NotMet;
    const auto* record = queries_->world->Find(city->key());
    if (!record) return GameEffects::RequirementState::NotMet;
    Simulation::GrowthPlots area{*record, resources_->plots, queries_->world->cities.plots};
    return area.CountLocalResourceTypes(m_ResourceType, true) > 0 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2376eb0
void CityHasResourceTypeImproved::OnPlayerResourcesChanged(const Simulation::Requirements::PlayerView* player, std::int32_t type) {
    const auto* city = Subject();
    if (city && player && city->identity.owner == player->player.id && m_ResourceType == type) Invalidate();
}

// Linux XP2 RVA 0x2376f20
void CityHasResourceTypeImproved::OnCityChanged(const Simulation::Requirements::CityView* changed) {
    const auto* city = Subject();
    if (city && changed && city->id == changed->id) Invalidate();
}

// Linux XP2 RVA 0x2376f80
void CityHasResourceTypeImproved::OnPlotChanged(const GameCore::Map::IInstance::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_->world) return;
    std::vector<std::int32_t> purchased;
    queries_->world->GetPurchasedPlots(city->key(), purchased);
    for (auto index : purchased) {
        if (index == plot->GetIndex(resources_->plots.map)) Invalidate();
    }
}

// Linux XP2 RVA 0x23770a0
void CityHasResourceTypeImproved::OnImprovementConstructedOrDestroyed(const Simulation::PlotYield::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_->world) return;
    std::vector<std::int32_t> purchased;
    queries_->world->GetPurchasedPlots(city->key(), purchased);
    for (auto index : purchased) {
        if (&resources_->plots.plots.at(index) == plot) Invalidate();
    }
}

// Linux XP2 RVA 0x23753f0
bool CityHasBuilding::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x23fdbc0
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    subscriptions_[1] = queries_.signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fdca0
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingChanged(city,type); });
    subscriptions_[2] = queries_.signals.building_pillaged.Subscribe(
        // Linux XP2 RVA 0x23fdd80
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, bool) { OnBuildingChanged(city,type); });
    return true;
}

// Linux XP2 RVA 0x23756f0
GameEffects::RequirementState CityHasBuilding::Test() {
    const auto* city = Subject();
    if (!city || !city->buildings) return GameEffects::RequirementState::NotMet;
    const auto& view = *city->buildings;
    const auto index = view.player.GetBuildBuilding(building_);
    return view.buildings.HasBuilding(index) && !view.buildings.IsPillaged(index) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2375790
void CityHasBuilding::OnBuildingChanged(const Simulation::Requirements::CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23f1d20
bool CityHasBuildingTier::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x241a1a0
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingConstructed(city,type); });
    subscriptions_[1] = queries_.signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x241a280
        [this](const Simulation::Requirements::CityView& city, std::int32_t type, std::int32_t, bool) { OnBuildingDestroyed(city,type); });
    return true;
}

// Linux XP2 RVA 0x23f1f90
GameEffects::RequirementState CityHasBuildingTier::Test() {
    const auto* city = Subject();
    return city && city->buildings && city->buildings->HasGovernmentTierBuilding(tier_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f2000
void CityHasBuildingTier::OnBuildingConstructed(const Simulation::Requirements::CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23f2080
void CityHasBuildingTier::OnBuildingDestroyed(const Simulation::Requirements::CityView& city, std::int32_t) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Rules::Districts::Shared {

// Linux XP2 RVA 0x26ad750
std::int32_t Instance::GetGenericEquivalent(std::int32_t type) const {
    const auto row = replaces.find(type);
    return row == replaces.end() || row->second.empty() ? type : row->second.front();
}

// Linux XP2 RVA 0x26ad7b0
std::int32_t Instance::GetGenericEquivalent(const Simulation::DistrictWork* district) const {
    return district ? GetGenericEquivalent(district->GetType()) : -1;
}

// Linux XP2 RVA 0x26ad6e0
bool Instance::DistrictsMatch(std::int32_t a, std::int32_t b, bool exact) const {
    if (a == b) return true;
    if (exact) return false;
    const auto base = GetGenericEquivalent(a);
    return base == GetGenericEquivalent(b);
}

// Linux XP2 RVA 0x26ad710
bool Instance::DistrictsMatch(const Simulation::DistrictWork* district, std::int32_t type, bool exact) const {
    return DistrictsMatch(district ? district->GetType() : -1, type, exact);
}

// Linux XP2 RVA 0x2be2cf0
bool Instance::IsActive(const Simulation::DistrictWork* district) const {
    if (!district || !district->IsComplete() || district->IsMarkedForDelete()) return false;
    const auto slot = capture.find(district);
    return slot == capture.end() || !slot->second->IsMarkedForDelete();
}

// Linux XP2 RVA 0x2be2d20
bool Instance::IsFunctioning(const Simulation::DistrictWork* district) const {
    return IsActive(district) && !district->IsPillaged();
}

} // namespace GameCore::Rules::Districts::Shared

namespace GameEffects::Requirements {

void CityHasDistrict::Changed(const Simulation::WorkerCityID* id) {
    const auto* city = Subject();
    if (id && city && city->key() == *id) Invalidate();
}

// Linux XP2 RVA 0x23b0430
bool CityHasDistrict::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    if (type_ == -1) return false;
    SubscribeDistricts(functioning_,
        // Linux XP2 RVA 0x240f410
        [this](const Simulation::WorkerCityID* id, bool) { Changed(id); },
        // Linux XP2 RVA 0x240f560
        [this](const Simulation::WorkerCityID* id) { Changed(id); });
    return true;
}

// Linux XP2 RVA 0x23b0810
GameEffects::RequirementState CityHasDistrict::Test() {
    const auto* city = Subject();
    if (!city || !city->zoning || !queries_.district_rules) return GameEffects::RequirementState::NotMet;
    const auto& rules = *queries_.district_rules;
    const auto count = city->zoning->size();
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto* district = city->zoning->GetDistrictByIndex(i);
        if (!rules.IsActive(district) || !rules.DistrictsMatch(district, type_, exact_)) continue;
        if (!functioning_ || rules.IsFunctioning(district)) return GameEffects::RequirementState::Met;
    }
    if (exact_ && !city->zoning->Roster().CanEverZone(type_)) return GameEffects::RequirementState::NeverMet;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b2b60
bool CityHasXSpecialtyDistricts::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    if (!SubjectOrContext()) return false;
    amount_ = amount_q8_ >> 8;
    SubscribeDistricts(true,
        // Linux XP2 RVA 0x24105e0
        [this](const Simulation::WorkerCityID* id, bool) { OnDistrictUpdated(id); },
        // Linux XP2 RVA 0x24106c0
        [this](const Simulation::WorkerCityID* id) { OnDistrictUpdated(id); });
    return true;
}

// Linux XP2 RVA 0x23b2f50
GameEffects::RequirementState CityHasXSpecialtyDistricts::Test() {
    const auto view = SubjectOrContext();
    if (!view) return GameEffects::RequirementState::NeverMet;
    if (!*view || !(*view)->zoning) return GameEffects::RequirementState::NotMet;
    const auto count = (*view)->zoning->GetNumDistricts(true, true, false, true, functioning_);
    return count >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b2fe0
void CityHasXSpecialtyDistricts::OnDistrictUpdated(const Simulation::WorkerCityID* id) {
    if (!id) return;
    const auto view = SubjectOrContext();
    if (view && *view && (*view)->key() == *id) Invalidate();
}

// Linux XP2 RVA 0x23b2850
bool CityHasXPopulation::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    subscriptions_[0] = queries_.signals.population.Subscribe(
        // Linux XP2 RVA 0x2410500
        [this](const Simulation::Requirements::CityView* city, std::int32_t delta) { OnCityPopulationChanged(city,delta); });
    return true;
}

// Linux XP2 RVA 0x23b2a00
GameEffects::RequirementState CityHasXPopulation::Test() {
    const auto view = SubjectOrContext();
    return view && *view && (*view)->identity.city.GetPopulation() >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b2a60
void CityHasXPopulation::OnCityPopulationChanged(const Simulation::Requirements::CityView* city, std::int32_t) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x23b0970
bool CityHasFullLoyalty::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    const std::weak_ptr<CityHasFullLoyalty> weak = std::static_pointer_cast<CityHasFullLoyalty>(shared_from_this());
    // Linux XP2 RVA 0x23b0ae0
    // Linux XP2 RVA 0x240f6f0
    // Linux XP2 RVA 0x23b0b30
    // Linux XP2 RVA 0x240f730
    auto changed = [weak](const Simulation::Requirements::CityView& city) {
        if (auto self = weak.lock()) self->OnCityLoyaltyScoreChanged(city);
    };
    subscriptions_[0] = queries_.signals.loyalty.Subscribe(std::move(changed));
    return true;
}

// Linux XP2 RVA 0x23b0bc0
GameEffects::RequirementState CityHasFullLoyalty::Test() {
    const auto* city = Subject();
    if (!city || !queries_.rules) return GameEffects::RequirementState::NotMet;
    const auto maximum = std::int32_t(std::uint32_t(queries_.rules->maximum) << 8);
    return city->identity.GetLoyalty() >= maximum ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b0c50
void CityHasFullLoyalty::OnCityLoyaltyScoreChanged(const Simulation::Requirements::CityView& city) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

// Linux XP2 RVA 0x23b0cf0
bool CityHasGarrisonUnit::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    moved_ = nullptr;
    if (queries_.city(GetSubject())) {
        subscriptions_[0] = queries_.signals.moved.Subscribe(
            // Linux XP2 RVA 0x240f850
            [this](const Simulation::Requirements::GarrisonUnit& unit, Simulation::PlotCoord from, Simulation::PlotCoord to) { OnUnitMoved(unit,from,to); });
    }
    return true;
}

// Linux XP2 RVA 0x23b0ed0
GameEffects::RequirementState CityHasGarrisonUnit::Test() {
    const auto* city = Subject();
    if (!city) return GameEffects::RequirementState::NotMet;
    for (const auto* district : city->districts) {
        if (!district || !district->defensible) continue;
        const auto* unit = moved_;
        if (unit) {
            if (district->internal_only || district->location != unit->location) continue;
        } else {
            if (!district->has_garrison || !district->garrison) continue;
            unit = district->garrison;
        }
        if (formation_ == -1 || formation_ == unit->military_formation) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b1050
void CityHasGarrisonUnit::OnUnitMoved(const Simulation::Requirements::GarrisonUnit& unit, Simulation::PlotCoord, Simulation::PlotCoord to) {
    const auto* city = Subject();
    if (!city || unit.owner != city->identity.owner || !unit.can_attack) return;
    moved_ = city->identity.location == to ? &unit : nullptr;
    Invalidate();
}

// Linux XP2 RVA 0x2375e40
bool CityHasFeature::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    auto& signals = queries_.signals;
    subscriptions_[0] = signals.feature_placed.Subscribe(
        // Linux XP2 RVA 0x23fe020
        [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t type) { OnFeatureChanged(plot, type); });
    subscriptions_[1] = signals.feature_removed.Subscribe(
        // Linux XP2 RVA 0x23fe100
        [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t type) { OnFeatureChanged(plot, type); });
    subscriptions_[2] = signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x23fe200
        [this](std::int32_t, const Simulation::Requirements::CityView*, const GameCore::Map::IInstance::Plot* plot, Simulation::WorkerCityID) { OnPlotChanged(plot); });
    subscriptions_[3] = signals.city_built.Subscribe(
        // Linux XP2 RVA 0x23fe2e0
        [this](const Simulation::Requirements::CityView* city, bool) { OnCityChanged(city); });
    subscriptions_[4] = signals.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fe3c0
        [this](const Simulation::Requirements::CityView* city) { OnCityChanged(city); });
    return true;
}

// Linux XP2 RVA 0x23762a0
GameEffects::RequirementState CityHasFeature::Test() {
    const auto* city = Subject();
    if (!city || !queries_.world || !queries_.plots) return GameEffects::RequirementState::NotMet;
    std::vector<std::int32_t> purchased;
    queries_.world->GetPurchasedPlots(city->key(), purchased);
    const auto& rules = *queries_.plots;
    for (const auto index : purchased) {
        if (rules.map.GetPlot(index) && Simulation::TeleportOperations::GetFeatureType(rules.plots.at(index)) == feature_)
            return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23763d0
void CityHasFeature::OnFeatureChanged(const GameCore::Map::IInstance::Plot* plot, std::int32_t type) {
    if (queries_.city(GetSubject()) && plot && type == feature_) Invalidate();
}

// Linux XP2 RVA 0x2376410
void CityHasFeature::OnCityChanged(const Simulation::Requirements::CityView* city) {
    const auto* subject = Subject();
    if (subject && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2376470
void CityHasFeature::OnPlotChanged(const GameCore::Map::IInstance::Plot* plot) {
    const auto* city = Subject();
    if (!plot || !city || !queries_.world || !queries_.plots) return;
    std::vector<std::int32_t> purchased;
    queries_.world->GetPurchasedPlots(city->key(), purchased);
    for (const auto index : purchased) {
        if (index == plot->GetIndex(queries_.plots->map)) Invalidate();
    }
}

// Linux XP2 RVA 0x23765b0
bool CityHasNationalPark::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.park_constructed.Subscribe(
        // Linux XP2 RVA 0x23fe4d0
        [this](std::int32_t player, Simulation::PlotCoord location) { OnNationalParkBuilt(player, location); });
    return true;
}

// Linux XP2 RVA 0x23766e0
GameEffects::RequirementState CityHasNationalPark::Test() {
    const auto* city = Subject();
    if (!city || !queries_.world || !queries_.parks) return GameEffects::RequirementState::NotMet;
    const auto* record = queries_.world->Find(city->key());
    return record && queries_.parks->GetParkTourismForCity(*record) > 0 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2376730
void CityHasNationalPark::OnNationalParkBuilt(std::int32_t, Simulation::PlotCoord location) {
    const auto* city = Subject();
    if (!city || !queries_.parks) return;
    const auto& rules = queries_.parks->world.yields;
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) return;
    const auto owning = Simulation::TeleportOperations::GetOwningCity(rules.plots.at(plot->index));
    if (city->key() == Simulation::WorkerCityID{int(owning.GetOwner()), owning.GetID()}) Invalidate();
}

// Linux XP2 RVA 0x2377290
bool CityIsOwnerCapitalContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.capital_changed.Subscribe(
        // Linux XP2 RVA 0x23fec10
        [this](const Simulation::Requirements::CityView& city) { OnCapitalChanged(city.identity.owner); });
    return true;
}

// Linux XP2 RVA 0x23773e0
GameEffects::RequirementState CityIsOwnerCapitalContinent::Test() {
    const auto* city = SubjectOrContext().value_or(nullptr);
    if (!city || city->identity.owner == -1 || !queries_.world) return GameEffects::RequirementState::NotMet;
    const auto& players = queries_.world->cities.players;
    const auto owner = players.find(city->identity.owner);
    if (owner == players.end()) return GameEffects::RequirementState::NotMet;
    const auto& player = owner->second;
    if (std::ranges::none_of(player.cities, [](const auto& row) { return row.second.identity.capital; }))
        return GameEffects::RequirementState::Met;
    if (!queries_.plots) return GameEffects::RequirementState::NotMet;
    const auto* center = queries_.plots->map.GetPlot(city->identity.location);
    return center && queries_.plots->plots.at(center->index).GetContinentType() == player.home_continent
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2377490
void CityIsOwnerCapitalContinent::OnCapitalChanged(std::int32_t owner) {
    if (queries_.player && queries_.player(GetSubject()) == owner) Invalidate();
}

// Linux XP2 RVA 0x23b1b80
bool CityHasHighAdjacencyDistrict::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    SubscribeDistricts(false,
        // Linux XP2 RVA 0x240fe70
        [this](const Simulation::WorkerCityID* id, bool) { OnDistrictConstructed(id); },
        // Linux XP2 RVA 0x240ff50
        [this](const Simulation::WorkerCityID* id) { OnDistrictDestroyed(id); });
    return true;
}

// Linux XP2 RVA 0x23b1e50
GameEffects::RequirementState CityHasHighAdjacencyDistrict::Test() {
    const auto* city = SubjectOrContext().value_or(nullptr);
    if (!city || !city->zoning || !queries_.district_rules) return GameEffects::RequirementState::NotMet;
    const auto* district = city->zoning->GetDistrict(district_, true);
    if (!district) return GameEffects::RequirementState::NotMet;
    const auto& yields = queries_.district_rules->yields;
    const auto it = yields.find(district);
    if (it == yields.end() || !it->second) return GameEffects::RequirementState::NotMet;
    return it->second->GetAdjacencyYield(yield_, false) >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b1ee0
void CityHasHighAdjacencyDistrict::OnDistrictConstructed(const Simulation::WorkerCityID* id) {
    if (!id) return;
    const auto* city = Subject();
    if (city && city->id == id->id) Invalidate();
}

// Linux XP2 RVA 0x23b1f40
void CityHasHighAdjacencyDistrict::OnDistrictDestroyed(const Simulation::WorkerCityID* id) {
    if (!id) return;
    const auto* city = Subject();
    if (city && city->id == id->id) Invalidate();
}

// Linux XP2 RVA 0x23b2400
bool CityHasXFeatureType::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    subscriptions_[0] = queries_.signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x24101f0
        [this](std::int32_t player, const Simulation::Requirements::CityView* city) { OnConstCityInstancePlayerTypes(city, player); });
    subscriptions_[1] = queries_.signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x2410300
        [this](std::int32_t player, const Simulation::Requirements::CityView* city, const GameCore::Map::IInstance::Plot*, Simulation::WorkerCityID) {
            OnConstCityInstancePlayerTypes(city, player);
        });
    return true;
}

// Linux XP2 RVA 0x23b26a0
GameEffects::RequirementState CityHasXFeatureType::Test() {
    const auto* city = Subject();
    if (!city || !queries_.plots) return GameEffects::RequirementState::NotMet;
    const auto& rules = *queries_.plots;
    const auto* center = rules.map.GetPlot(city->identity.location);
    if (!center) return GameEffects::RequirementState::NotMet;
    std::int32_t count = 0;
    rules.map.IterateNeighbors(center, 3,
        // Linux XP2 RVA 0x24103e0
        [&, feature = feature_](const GameCore::Map::IInstance::Plot* plot) {
            if (!plot) return;
            const auto& tile = rules.plots.at(plot->index);
            if (tile.owner == city->identity.owner && Simulation::TeleportOperations::GetFeatureType(tile) == feature)
                ++count;
        });
    return count >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b27d0
void CityHasXFeatureType::OnConstCityInstancePlayerTypes(const Simulation::Requirements::CityView* city, std::int32_t player) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->identity.owner == player) Invalidate();
}

// Linux XP2 RVA 0x23b3090
bool CityHasXTerrainType::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    amount_ = amount_q8_ >> 8;
    subscriptions_[0] = queries_.signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x24107a0
        [this](std::int32_t player, const Simulation::Requirements::CityView* city) { OnConstCityInstancePlayerTypes(city, player); });
    subscriptions_[1] = queries_.signals.plot_annexed.Subscribe(
        // Linux XP2 RVA 0x24108b0
        [this](std::int32_t player, const Simulation::Requirements::CityView* city, const GameCore::Map::IInstance::Plot*, Simulation::WorkerCityID) {
            OnConstCityInstancePlayerTypes(city, player);
        });
    return true;
}

// Linux XP2 RVA 0x23b3360
GameEffects::RequirementState CityHasXTerrainType::Test() {
    const auto* city = Subject();
    if (!city || !queries_.plots) return GameEffects::RequirementState::NotMet;
    const auto& rules = *queries_.plots;
    const auto* center = rules.map.GetPlot(city->identity.location);
    if (!center) return GameEffects::RequirementState::NotMet;
    std::int32_t count = 1; // XP2 starts at one even before visiting the center.
    rules.map.IterateNeighbors(center, 3,
        // Linux XP2 RVA 0x2410990
        [&, terrain = terrain_, hills = hills_](const GameCore::Map::IInstance::Plot* plot) {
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
    return count >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b34a0
void CityHasXTerrainType::OnConstCityInstancePlayerTypes(const Simulation::Requirements::CityView* city, std::int32_t player) {
    if (!city) return;
    const auto* subject = Subject();
    if (subject && subject->identity.owner == player) Invalidate();
}

// Linux XP2 RVA 0x23f2120
bool CityIsPowered::OnInitialize(const Simulation::Requirements::Parameters&) {
    Unsubscribe();
    subscriptions_[0] = queries_.signals.power_changed.Subscribe(
        // Linux XP2 RVA 0x241a360
        [this](const Simulation::Requirements::CityView& city, bool) { OnCityPowerChanged(city, false); });
    return true;
}

// Linux XP2 RVA 0x23f2250
GameEffects::RequirementState CityIsPowered::Test() {
    const auto* city = Subject();
    if (!city || !city->power) return GameEffects::RequirementState::NotMet;
    return city->power->power.IsFullyPowered(city->power->context) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f22a0
void CityIsPowered::OnCityPowerChanged(const Simulation::Requirements::CityView& city, bool) {
    const auto* subject = Subject();
    if (subject && subject->key() == city.key()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Rules::Districts::Shared {

// Linux XP2 RVA 0x26ad670
bool Instance::DistrictsMatch(const Simulation::DistrictWork* first, const Simulation::DistrictWork* second, bool exact) const {
    if (first == second) return true;
    const auto a = first ? first->GetType() : -1;
    const auto b = second ? second->GetType() : -1;
    return DistrictsMatch(a, b, exact);
}

} // namespace GameCore::Rules::Districts::Shared

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23753d0
const char* CityHasBuilding::GetTypeName() { return "REQUIREMENT_CITY_HAS_BUILDING"; }

// Linux XP2 RVA 0x23753e0
void CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f1d00
const char* CityHasBuildingTier::GetTypeName() { return "REQUIREMENT_CITY_HAS_GOVERNMENT_BUILDING_TIER"; }

// Linux XP2 RVA 0x23f1d10
void CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b0340
const char* CityHasDistrict::GetTypeName() { return "REQUIREMENT_CITY_HAS_DISTRICT"; }

// Linux XP2 RVA 0x23b0350
void CityHasDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a city contains at least 1 instance of the District.");
    info.SubjectInterface<GameEffects::ICityInterface>();
    info.Argument("DistrictType")
        .Description("The type of the district to check for.")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("ExactMatch")
        .Description("Whether or not the district must be an exact match or if it can be a replacement district.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("MustBeFunctioning")
        .Description("Require the district to be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x2375e20
const char* CityHasFeature::GetTypeName() { return "REQUIREMENT_CITY_HAS_FEATURE"; }

// Linux XP2 RVA 0x2375e30
void CityHasFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b0950
const char* CityHasFullLoyalty::GetTypeName() { return "REQUIREMENT_CITY_HAS_FULL_LOYALTY"; }

// Linux XP2 RVA 0x23b0960
void CityHasFullLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b0cd0
const char* CityHasGarrisonUnit::GetTypeName() { return "REQUIREMENT_CITY_HAS_GARRISON_UNIT"; }

// Linux XP2 RVA 0x23b0ce0
void CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b1b60
const char* CityHasHighAdjacencyDistrict::GetTypeName() { return "REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT"; }

// Linux XP2 RVA 0x23b1b70
void CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2376590
const char* CityHasNationalPark::GetTypeName() { return "REQUIREMENT_CITY_HAS_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23765a0
void CityHasNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b23e0
const char* CityHasXFeatureType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_FEATURE_TYPE"; }

// Linux XP2 RVA 0x23b23f0
void CityHasXFeatureType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b2830
const char* CityHasXPopulation::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_POPULATION"; }

// Linux XP2 RVA 0x23b2840
void CityHasXPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b2ac0
const char* CityHasXSpecialtyDistricts::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x23b2ad0
void CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Checks the number of functioning (not pillaged) specialty districts a city contains is greater than or equal the provided amount.");
    info.Argument("Amount")
        .Description("The provided amount.")
        .ArgumentType("int")
        .DefaultValue("0");
    info.Argument("MustBeFunctioning")
        .Description("Require the district to be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23b3070
const char* CityHasXTerrainType::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_TERRAIN_TYPE"; }

// Linux XP2 RVA 0x23b3080
void CityHasXTerrainType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2377270
const char* CityIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x2377280
void CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f2100
const char* CityIsPowered::GetTypeName() { return "REQUIREMENT_CITY_IS_POWERED"; }

// Linux XP2 RVA 0x23f2110
void CityIsPowered::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
