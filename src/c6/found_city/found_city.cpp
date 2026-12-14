#include "GameCore/Player/UnitID.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/heroes.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/influence/envoy_orders.hpp"
#include "c6/great_people/great_activation.hpp"
#include "c6/player_operations/roster_lifetime.hpp"
#include "c6/appeal.hpp"
#include "c6/harvest/harvest.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/district_placement.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/terrain/terrain.hpp"
#include "c6/plot_yield/plot_views.hpp"
#include "c6/map/instance.hpp"
#include "c6/resource_effects/resource_effects.hpp"
#include "c6/visibility/visibility.hpp"
#include "c6/found_city/found_city_effects.hpp"
#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/formation_commands/formation_commands.hpp"
#include "c6/unit_lifetime/unit_lifetime.hpp"
#include "c6/player_operations/roster_lifetime.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::found_city {
namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(std::int64_t{a} + b);
}

} // namespace

// The single message handle unsubscribes on destruction.
// Linux XP2 RVA 0x28870b0
EventManager::~EventManager() { Uninitialize(); }

// Linux XP2 RVA 0x28870c0
void EventManager::Initialize(Record& city, initialization::GameSignals& signals) {
    parent = &city;
    auto next = signals.resource_traded.Subscribe([this](Id type, WorkerCityID from, WorkerCityID to) {
        OnResourceTraded(type, from, to);
    });
    Uninitialize();
    disconnect = std::move(next);
}

// Linux XP2 RVA 0x2887170
void EventManager::Uninitialize() {
    if (disconnect) disconnect();
    disconnect = {};
}

// Linux XP2 RVA 0x2887180
void EventManager::OnResourceTraded(Id, const WorkerCityID&, const WorkerCityID&) {}

// Linux XP2 RVA 0x288cb70
IInstance::IInstance() : key{0, UINT32_MAX}, identity{city, 0, PlotCoord::Default(), 0, 0, 0} {}

// Linux XP2 RVA 0x286d0b0
CInstance::CInstance() { queue.effects.delayed_death = false; }

// Linux XP2 RVA 0x28c66b0
CityResources::CityResources(const WorkerCityID& key, const std::optional<CityYields>& yields)
    : city(key), rates(yields) {}

// Linux XP2 RVA 0x1fe4890
CityBuildQueue& Record::EditBuildQueue() { MarkEdited(&queue); return queue; }

// Linux XP2 RVA 0x24200c0
CityDistricts& Record::EditDistricts() { MarkEdited(&districts); return districts; }

// Linux XP2 RVA 0x2898730
DistrictWork* Record::EditDistrict() {
    auto* roster = EditDistricts().production;
    return roster ? roster->EditDistrictAt(GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x2420430
religion::CityReligion& Record::EditReligion() { MarkEdited(&faith); return faith; }

// Linux XP2 RVA 0x2420510
trade::CityTrade& Record::EditTrade() { MarkEdited(&trade); return trade; }

// Linux XP2 RVA 0x2428490
identity::CulturalIdentity& Record::EditCulturalIdentity() { return identity; }

// Linux XP2 RVA 0x242b310
CityPower& Record::EditPower() { MarkEdited(&turn.power); return turn.power; }

// Linux XP2 RVA 0x2bf1080
void ExpelOptions::SetExpeller(NotificationTarget target) { expeller = target; }

// Linux XP2 RVA 0x2bf1090
void ExpelOptions::SetFailureAction(Id action) { mode = action; }

// Local convenience for standalone callers that supply a pre-initialized city.
Record::Record(WorkerCityID key, const religion::PlayerReligion& player, initialization::GameSignals* signals)
    : Record(key, player, CityConstruction{}) {
    identity.original_owner = identity.owner_before_occupation = identity.liberator = -1;
    transfer = initialization::none;
    founded = -1;
    max_unit_level = 2;
    turn.combat.attacks_per_turn = 1;
    settler_consume_pop = has_city_build_ai = true;
    citizens.focus.clear();
    citizens.plots.clear();
    if (signals) events.Initialize(*this, *signals);
}

CityArchive::CityArchive(Record& owner, ArchiveSync* sync)
    : AutoArchive(&owner, "City", sync), identity(owner.identity.archive) {}

void CityArchive::ReleasePowerAndIdentity() noexcept {
    if (!variables.empty() && variables.back().name == "m_kPower") ReleaseLast();
    identity.Close();
}

CityArchive::~CityArchive() { ReleasePowerAndIdentity(); }

void Record::MarkEdited(const void* field) {
    auto it = std::ranges::find(archive.variables, field, &AutoArchive::Variable::value);
    if (it != archive.variables.end()) it->dirty = true;
}

bool Record::ResetArchiveVariable(std::string_view name, GoldResetScalars tail) {
    const auto field = std::ranges::find(archive.variables, name, &AutoArchive::Variable::name);
    if (field == archive.variables.end() || field->value != &gold) return false;
    gold.Reset(tail);
    return true;
}

// Borrow the slot key for local child views until SetComponentID publishes
// the archive ID. The registration sequence includes both base classes.
// Linux XP2 RVA 0x2892010
Record::Record(WorkerCityID key, const religion::PlayerReligion& player, const CityConstruction& context)
    : view{city, player, initialization::invalid}, has_city_build_ai(false),
      founded(0), transfer(0), max_unit_level(0), settler_consume_pop(false),
      archive(*this, context.world ? context.world->city_sync : nullptr) {
    this->key = plot_state.key = key;
    identity.owner = key.owner;
    turn.combat.attacks_per_turn = 0;
    auto* world = context.world;
    auto* rules = context.rules;
    auto* signals = world ? &world->grants.game.GetSignals() : nullptr;
    const auto sizes = context.production;
    if (rules) {
        yields.emplace(CityYields{city, citizens, queue, *rules, plot_state});
        yields->project = 0;
        yields->religion = &faith;
        yields->gold = &gold;
        gold.rates = &*yields;
    }
    // The archive binds split transfer state by its roster key. Yield columns
    // share the optional CityYields owner so late binding keeps the same address.
    archive.variables.reserve(73);
    archive.Register("m_id", &this->key.id);
    archive.Register("m_kLocation", &identity.location);
    archive.Register("m_eOwner", &this->key.owner);
    archive.Register("m_eOriginalOwner", &identity.original_owner);
    archive.Register("m_kAttributes", &attributes);
    archive.Register("m_kProperties", &properties);
    archive.Register("m_bDelayedDeath", &queue.effects.delayed_death);
    archive.Register("m_eOwnerBeforeOccupation", &identity.owner_before_occupation);
    archive.Register("m_eLiberator", &identity.liberator);
    archive.Register("m_cityAiId", &city_build_ai_id);
    archive.Register("m_iPopulation", &city.population);
    archive.Register("m_bCapital", &identity.capital);
    archive.Register("m_bOriginalCapital", &original_capital);
    archive.Register("m_bTransferring", &this->key);
    archive.Register("m_eLastTransferType", &transfer);
    archive.Register("m_eJustConqueredFrom", &this->key);
    archive.Register("m_eJustRebelledFrom", &this->key);
    archive.Register("m_iLastBarbarianInvasionTurn", &last_barbarian_invasion);
    archive.Register("m_bOccupied", &identity.occupied);
    archive.Register("m_iLastWarmongerPenalty", &last_warmonger_penalty);
    archive.Register("m_iProductionUnitChanges", &yields);
    archive.Register("m_iProductionBuildingChanges", &yields);
    archive.Register("m_iProductionDistrictChanges", &yields);
    archive.Register("m_iWonderEnvoy", &wonder_envoys);
    archive.Register("m_aYieldModifiers", &yields);
    archive.Register("m_aFollowerYieldModifiers", &yields);
    archive.Register("m_aYieldModifiersPerGovernorTitle", &yields);
    archive.Register("m_aYieldChanges", &yields);
    archive.Register("m_aYieldPerDistrict", &yields);
    archive.Register("m_aYieldPerUnitComplete", &per_unit);
    archive.Register("m_aYieldPerBuildingComplete", &per_building);
    archive.Register("m_aYieldPerWonderComplete", &per_wonder);
    archive.Register("m_aYieldModifierFromFaithCity", &yields);
    archive.Register("m_aYieldPerTerrainClassCities", &per_terrain_class);
    archive.Register("m_aExtraYieldPerPopulation", &yields);
    archive.Register("m_aAllowIncomingRegionalStackingCounts", &yields);
    archive.Register("m_aProjectYield", &yields);
    archive.Register("m_aCityHappinessModifierList", &yields);
    archive.Register("m_aCityTerrainModifierList", &plot_state.terrain_modifiers);
    archive.Register("m_aCityImprovementValidTerrainList", &plot_state.valid_terrains);
    archive.Register("m_aCityYieldPerTerrainClassCitiesImprovementList", &plot_state.class_modifiers);
    archive.Register("m_uiProjectYieldProjectHash", &yields);
    archive.Register("m_iHousingPerDistrict", &growth.housing.housing_per_district);
    archive.Register("m_aDynamicBonuses", &plot_state.dynamic_adjacency);
    archive.Register("m_aYieldPerTerrainType", &yields);
    archive.Register("m_iMaxUnitLevel", &max_unit_level);
    archive.Register("m_xUnitExperienceModifier", &unit_experience_q8);
    archive.Register("m_szName", &name);
    archive.Register("m_kGold", &gold);
    archive.Register("m_kGrowth", &city.growth);
    archive.Register("m_kCombat", &turn.combat);
    archive.Register("m_kReligion", &faith);
    archive.Register("m_kDistricts", &districts);
    archive.Register("m_kCulture", &turn.culture);
    archive.Register("m_kCitizens", &citizens);
    citizens.Construct(context.yield_count);
    archive.Register("m_kBuildings", &buildings);
    archive.Register("m_kResources", &resources);
    archive.Register("m_kTrade", &trade);
    archive.Register("m_kBuildQueue", &queue);
    archive.Register("m_aiController", &controller_id);
    archive.Register("m_iTurnCityFounded", &founded);
    archive.Register("m_iAttacksPerTurn", &turn.combat.attacks_per_turn);
    archive.Register("m_iGreatPersonPointBonusPercent", &great_person_bonus_percent);
    archive.Register("m_bSettlerConsumePop", &settler_consume_pop);
    archive.Register("m_aYieldPerFlood", &plot_state.per_flood);
    archive.Register("m_aAllowedImprovements", &plot_state.allowed_improvements);
    archive.Register("m_aPopulationChangeOnCreation", &population_unit_created);
    archive.Register("m_aYieldChangeBonusWithPowerModifier", &yields);
    archive.Register("m_iEspionageDefenseBonus", &espionage_defense);
    archive.Register("m_bProjectProduction", &turn.project_production);
    archive.Register("m_iPreventBypassOuterDefenses", &prevent_bypass);
    archive.Register("m_iPreventMeleeAttackOuterDefenses", &prevent_melee);
    if (archive.sync) identity.BindArchive(archive.sync);
    archive.Register("m_kPower", &turn.power);

    if (world) EditDistricts().Initialize(*this, *world);
    else EditDistricts().parent = this;
    EditGold().Initialize(*this, {sizes.units, sizes.buildings,
                                 rules ? rules->defs.districts.size() : sizes.districts,
                                 rules ? rules->defs.terrains.size() : 0});
    EditGrowth().Initialize(*this);
    turn_manager.Initialize(*this);
    if (signals) events.Initialize(*this, *signals);
    EditCombat().Initialize(*this);
    EditTrade().Initialize(key, Id(context.yield_count));
    EditCitizens().Initialize(this, context.yield_count);
    EditCulture().Initialize(*this);
    identity.culture_citizens_per_work = &turn.culture.citizens_per_work;
    EditResources().Initialize(*this, world ? std::span<const Plot>(world->plots) : std::span<const Plot>{});
    EditBuildQueue().Initialize(*this, rules ? static_cast<PurchaseYield>(rules->defs.types.production)
                                             : PurchaseYield::production, sizes);
    EditBuildings().Initialize(*this, sizes.buildings, context.prerequisites);
    EditReligion().Initialize(view);
    EditCulturalIdentity().Initialize(context.loyalty);
    EditPower().Initialize(*this);
    SubscribeToSignals(signals);
    archive.priority = 2;
    archive.debug_full_payload_delta_union = true;
}

// Unpublished load nodes and standalone records can also leave scope. Only
// disconnect weak signal handles here. ReleaseCity runs live game callbacks.
Record::~Record() { UnsubscribeFromSignals(true); }

// Linux XP2 RVA 0x28939b0
void Record::SubscribeToSignals(initialization::GameSignals* signals) {
    if (!signals) return;
    auto* world = districts.world;
    if (!world) throw std::logic_error("city signals require a city world");
    // A local rebind retires the previous weak handles. XP2 normally
    // subscribes once at construction, with both handles empty.
    auto token = signals->gave_influence_token.Subscribe(
        [this, world, signals](Id sender, Id recipient, Id delta, Id, bool) {
            if (signals->envoys) signals->envoys->OnCityToken(*world, *this, sender, recipient, delta);
        });
    if (subscriptions[0]) subscriptions[0]();
    subscriptions[0] = std::move(token);
    auto activated = signals->great_person_activated.Subscribe([this, world](const StartingUnit* unit, Id person) {
        great_people::ActivationCity{*this}.OnActivation(*world, unit, person);
    });
    if (subscriptions[1]) subscriptions[1]();
    subscriptions[1] = std::move(activated);
}

// Linux XP2 RVA 0x241ff00
CityBuildings& Record::EditBuildings() { MarkEdited(&buildings); return buildings; }

// Linux XP2 RVA 0x241f8b0
CityCulture& Record::EditCulture() { MarkEdited(&turn.culture); return turn.culture; }

// Linux XP2 RVA 0x2819910
CityCitizens& Record::EditCitizens() { MarkEdited(&citizens); return citizens; }

// Linux XP2 RVA 0x1fe6e30
std::uint32_t CityHexspace::ComputePlotsFromRadius(Id radius) {
    if (radius < 0) return 0;
    // Center plus 6 plots per side length in each successive ring.
    const auto r = static_cast<std::uint32_t>(radius);
    return 1 + 3 * r * (r + 1);
}

// Linux XP2 RVA 0x1fe3bf0
std::uint32_t CityHexspace::GetNumPlots() {
    return ComputePlotsFromRadius(3);
}

// Linux XP2 RVA 0x28c9260
const Map::Plot* CityHexspace::GetPlotFromCenterLocation(const Map& map, PlotCoord center, Id index) {
    if (!center.IsValid() || static_cast<std::uint32_t>(index) >= GetNumPlots()) return nullptr;
    if (index == 0) return map.GetPlot(center);
    // Generate the axial offsets in city index order, including missing
    // positions on clipped rings. Interpolate between adjacent corners.
    Id radius = 1;
    while (static_cast<std::uint32_t>(index) >= ComputePlotsFromRadius(radius)) ++radius;
    const Id offset = index - static_cast<Id>(ComputePlotsFromRadius(radius - 1));
    const Id side = offset / radius;
    const Id step = offset % radius;
    constexpr PlotCoord corners[]{{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    const auto a = corners[side], b = corners[(side + 1) % 6];
    return map.GetPlotFromDelta(center, (radius - step) * a.x + step * b.x,
        (radius - step) * a.y + step * b.y);
}

// Linux XP2 RVA 0x28c9230
const Map::Plot* CityHexspace::GetPlotFromCityIndex(const Map& map, const Record& city, Id index) {
    return GetPlotFromCenterLocation(map, city.GetLocation(), index);
}

// Linux XP2 RVA 0x28c9030
Id CityHexspace::GetCityIndexFromPlot(const Map& map, const Record& city, PlotCoord target) {
    return GetCityIndexFromPlot(city.GetLocation(), target, map.GetGridWidth(),
        map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

// Linux XP2 RVA 0x28c90d0
Id CityHexspace::GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
    bool wrap_x, bool wrap_y) {
    const Id dx = Map::WrapCoordDifference(target.x - center.x, width, wrap_x);
    const Id dr = Map::WrapCoordDifference(target.y - center.y, height, wrap_y);
    const Id dq = Map::WrapCoordDifference(dx + (center.y >> 1) - ((center.y + dr) >> 1), width, wrap_x);
    const Id radius = Hexspace::Distance(dq, dr);
    if (radius > 4) return -1;
    if (radius == 0) return 0;
    // Invert the six sides of the native radius-four index table.
    const Id first = static_cast<Id>(ComputePlotsFromRadius(radius - 1));
    if (dq >= 0 && dr > 0) return first + dq;
    if (dq == radius) return first + radius - dr;
    if (dr < 0) return first + 3 * radius - dq;
    if (dq == -radius) return first + 4 * radius + dr;
    return first + 6 * radius + dq;
}

// Linux XP2 RVA 0x28c9190
Id CityHexspace::GetCityIndexFromPlot(const Map& map, const Record& city, const Map::Plot& plot) {
    return GetCityIndexFromPlot(city.GetLocation(), plot.location, map.GetGridWidth(),
        map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

// Linux XP2 RVA 0x28c94b0
const Map::Plot* CityHexspace::FindClosestCityPlot(const plot_yield::Rules& rules, const Record& city,
    PlotCoord target) {
    if (!target.IsValid()) return nullptr;
    const auto owner = city.GetOwner();
    const auto count = static_cast<Id>(GetNumPlots());
    Id best = std::numeric_limits<Id>::max();
    const Map::Plot* closest = nullptr;
    for (Id i = 0; i < count; ++i) {
        const auto* plot = GetPlotFromCityIndex(rules.map, city, i);
        if (!plot || rules.plots.at(plot->index).GetOwner() != owner) continue;
        const auto distance = rules.map.GetPlotDistance(target, plot->GetLocation());
        if (distance < best) {
            best = distance;
            closest = plot;
        }
    }
    return closest;
}

const Map& World::Geometry() const {
    if (!grants.game.map) throw std::logic_error("founding requires a map");
    return *grants.game.map;
}

void World::Signal(Step step, Record* city, StartingUnit* unit, Id plot) {
    if (step == Step::delayed_death && grants.hero_manager && grants.hero_manager->IsActive())
        grants.hero_manager->OnUnitDestroyed(unit);
    if (dispatch) dispatch(step, city, unit, plot);
}

WorkerInputs World::Workers(Record& city) const {
    auto inputs = workers(city);
    inputs.city = city.key;
    if (inputs.yields.empty()) inputs.yields = city.citizens.focus;
    if (appeal) inputs.appeal = appeal;
    if (const auto* rules = YieldRules()) inputs.yield_rules = rules;
    return inputs;
}

const Feature* World::Removable(const Plot& plot) const {
    const auto it = features.find(plot.feature);
    if (plot.feature == -1 || it == features.end() || !it->second.removable) return nullptr;
    return &it->second;
}

const initialization::StartEra* World::ConfiguredStartEra() const {
    const auto& config = grants.game.config;
    const auto it = std::ranges::find(config.start_eras, config.GetStartEra(), &initialization::StartEra::GetEraTypeHash);
    return it == config.start_eras.end() ? nullptr : &*it;
}

const Era* World::StartingEra() const {
    const auto& config = grants.game.config;
    const auto it = std::ranges::find(config.eras, config.start_era, &initialization::Era::type);
    if (it == config.eras.end()) return nullptr;
    const auto row = eras.find(static_cast<Id>(it - config.eras.begin()));
    return row == eras.end() ? nullptr : &row->second;
}

// Linux XP2 RVA 0x2b2bcd0
Id World::GetStartingCapitalPopulation() const {
    if (const auto* era = StartingEra()) return era->capital_population;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingPopulationCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd10
Id World::GetStartingOtherPopulation() const {
    if (const auto* era = StartingEra()) return era->other_population;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingPopulationOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bd50
Id World::GetStartingCapitalHousing() const {
    if (const auto* era = StartingEra()) return era->capital_housing;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingHousingCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd90
Id World::GetStartingOtherHousing() const {
    if (const auto* era = StartingEra()) return era->other_housing;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingHousingOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bdd0
Id World::GetStartingCapitalAmenities() const {
    if (const auto* era = StartingEra()) return era->capital_amenities;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingAmenitiesCapital() : 0;
}

// Linux XP2 RVA 0x2b2be00
Id World::GetStartingOtherAmenities() const {
    if (const auto* era = StartingEra()) return era->other_amenities;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingAmenitiesOtherCities() : 0;
}

// Linux XP2 RVA 0x2b2be30
Id World::GetNumTiles() const {
    if (const auto* era = StartingEra()) return era->tiles;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetTiles() : 0;
}

// Linux XP2 RVA 0x28bdec0
void Record::ChangeHousingFromStartingEraModifier(Id delta) {
    auto& amount = growth.housing.starting_era;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x28bded0
void Record::ChangeAmenitiesFromStartingEra(Id delta) {
    auto& amount = growth.amenities.starting_era;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2a59a90
const Record* World::GetOriginalCapitalCity(Id owner) const {
    for (Id id : grants.game.lists.ever_alive) {
        const auto player = players.find(id);
        if (player == players.end()) continue;
        const Record* first = nullptr;
        for (const auto& [key, city] : player->second.cities) {
            if (city.original_capital && city.identity.original_owner == owner &&
                (!first || (key & 0xffffu) < (first->key.id & 0xffffu))) first = &city;
        }
        if (first) return first;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59ba0
Record* World::EditOriginalCapitalCity(Id owner) {
    for (Id id : grants.game.lists.ever_alive) {
        auto player = players.find(id);
        if (player == players.end()) continue;
        for (auto& [key, city] : player->second.cities)
            if (city.original_capital && city.identity.original_owner == owner) return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28ba120
Id World::GetGameAverageCitySize() const {
    Id sum = 0, count = 0;
    for (Id id : grants.game.lists.majors) {
        const auto player = players.find(id);
        if (player == players.end()) continue;
        for (const auto& [key, city] : player->second.cities) {
            sum = add(sum, city.city.GetPopulation());
            ++count;
        }
    }
    return count ? sum / count : 0;
}

// Linux XP2 RVA 0x2bf1580
bool World::CanSetOriginalCapital(Id owner) const {
    return owner != -1 && !GetOriginalCapitalCity(owner);
}

// Every same-landmass plot in range counts. A different landmass excludes
// the outermost ring only. The distance query takes the neighbor first.
const Map::Plot* World::Near(const Map::Plot& center, Id dq, Id dr) const {
    const auto& map = Geometry();
    const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, minimum_range);
    if (p && plots.at(p->index).landmass != plots.at(center.index).landmass &&
        map.GetPlotDistance(p->index, center.index) >= minimum_range) return nullptr;
    return p;
}

// Linux XP2 RVA 0x2bd57d0
std::optional<WorkerCityID> World::FindCityWithinMinimumDistanceToCity(
    const Map::Plot& center) const {
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            const auto* p = Near(center, dq, dr);
            if (p && plots.at(p->index).city) return plots.at(p->index).purchased;
        }
    }
    return {};
}

// Linux XP2 RVA 0x2bd5680
void World::EnumerateCityMinimumDistancePlots(const Record* city, const Map::Visitor& visit) const {
    if (!city) return;
    const auto* center = Geometry().GetPlot(city->identity.location);
    if (!center) return;
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            if (const auto* p = Near(*center, dq, dr)) visit(p);
        }
    }
}

// Linux XP2 RVA 0x28bda20
bool World::IsValidFoundLocation(Id owner, Id x, Id y) const {
    const auto* map = grants.game.map;
    const auto* center = map ? map->GetPlot(x, y) : nullptr;
    if (!center) return false;
    const auto& tile = plots.at(center->index);
    if (tile.impassable || (tile.feature != -1 && !features.at(tile.feature).settlement) ||
        tile.district != -1 || (tile.owner != -1 && tile.owner != owner) || tile.water) return false;
    if (FindCityWithinMinimumDistanceToCity(*center)) return false;
    // XP2 repeats the scan, rejecting city plots even with no valid owning ID.
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            const auto* p = Near(*center, dq, dr);
            if (p && plots.at(p->index).city) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21269c0
bool World::IsValidFoundLocation(Id owner, PlotCoord location) const {
    return IsValidFoundLocation(owner, location.x, location.y);
}

// Linux XP2 RVA 0x28bd7a0
bool World::IsValidLocation(const Record& city, Id x, Id y) const {
    return !city.identity.location.IsValid() && IsValidFoundLocation(city.key.owner, x, y);
}

// Linux XP2 RVA 0x287fff0
Id World::GetNumStartingPlots(const Record* city) const {
    if (!city || city->key.owner == -1) return 0;
    const auto& slot = grants.game.config.slots.at(city->key.owner);
    const auto row = starting_tiles.find(slot.level);
    Id total = row == starting_tiles.end() ? 0 : row->second;
    total = add(total, players.at(city->key.owner).modified_tiles);
    return slot.IsMajor() ? add(total, GetNumTiles()) : total;
}

// Linux XP2 RVA 0x2bc8390
void Plot::SetDomainValid(Id mask, bool enabled) {
    valid_domains = static_cast<std::int16_t>(enabled ? valid_domains | mask : valid_domains & ~mask);
}

// Linux XP2 RVA 0x2bc9710
bool World::IsCoastalLand(const Map::Plot& p, Id minimum) const {
    if (plots.at(p.index).water) return false;
    if (minimum == -1) minimum = 10; // OCEAN_MIN_WATER_SIZE
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* neighbor = Geometry().GetAdjacentPlot(p.location, direction);
        if (!neighbor) continue;
        const auto& tile = plots.at(neighbor->index);
        if (!tile.water || tile.impassable) continue;
        if (minimum <= 0) return true;
        const auto it = landmass_sizes.find(tile.landmass);
        if (it != landmass_sizes.end() && it->second >= minimum) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a41b40
bool World::IsValidForDomain(const Map::Plot& p, Id domain) const {
    const auto& tile = plots.at(p.index);
    switch (domain) {
    case 0: return tile.water || (tile.city && IsCoastalLand(p, 1));
    case 1: case 4: return true;
    case 2: return !tile.water;
    default: return false;
    }
}

// Linux XP2 RVA 0x2a41a80
void World::SetValidDomains(const Map::Plot& p) {
    auto& tile = EditCityAttributes(p);
    tile.valid_domains = 0;
    for (Id domain : {0, 2, 4, 1}) {
        if (IsValidForDomain(p, domain)) tile.SetDomainTypeValid(domain, true);
    }
}

// Linux XP2 RVA 0x2bca7b0
bool Plot::HasCityAttributes() const {
    return attributes != 0;
}

// Linux XP2 RVA 0x2bcac40
void Plot::SetOwningCity(WorkerCityID key) {
    SetPlayer(key.owner);
    SetOwningCity(key.id);
}

// Linux XP2 RVA 0x2a42610
Hash Plot::GetPlotYieldEffect() const {
    return yield_effect;
}

// Linux XP2 RVA 0x2a42620
void Plot::SetPlotYieldEffect(Hash id) {
    yield_effect = id;
}

// Linux XP2 RVA 0x2bca790
Plot& World::EditCityAttributes(const Map::Plot& p) {
    auto& tile = plots.at(p.index);
    if (!tile.HasCityAttributes()) tile.attributes = plot_views::AllocateAttributes(*this);
    return tile;
}

// Linux XP2 RVA 0x2bca7c0
void World::ClearCityAttributes(const Map::Plot& p) {
    auto& tile = plots.at(p.index);
    plot_views::DeallocateAttributes(*this, tile);
    tile.InitializeCityAttributes();
    plot_yield::Plot detached;
    auto* rules = YieldRules();
    tile.Initialize(rules ? rules->plots.at(p.index) : detached);
}

// Linux XP2 RVA 0x2a41a10
void World::RestoreValidDomainData() {
    for (Hash i = 0; i < Geometry().GetPlotCount(); ++i) {
        const auto* plot = Geometry().GetPlot(static_cast<Id>(i));
        if (plot && plots.at(i).HasCityAttributes()) SetValidDomains(*plot);
    }
}

// Linux XP2 RVA 0x2bc8db0
void World::SetOwner(const Map::Plot& p, Id player, Hash city) {
    if (static_cast<Hash>(player) >= 65 || !grants.players.contains(player)) player = -1;
    auto& tile = plots.at(p.index);
    const auto old = tile.purchased;
    const Id before = tile.owner;
    if (before == player && (player == -1 || (old ? old->id : initialization::none) == city)) return;
    const auto sight = [&](Id owner, Id delta) {
        if (owner == -1) return;
        const auto change = [&](Id plot) {
            if (auto* manager = grants.game.visibility) manager->ChangeVisibilityCount(owner, plot, delta, -1, true);
            else if (visibility) visibility(owner, plot, delta);
        };
        change(p.index);
        for (Id direction = 0; direction < 6; ++direction) {
            if (const auto* neighbor = Geometry().GetAdjacentPlot(p.location, direction))
                change(neighbor->index);
        }
    };
    if (before != player) sight(before, -1);
    if (player == -1) ClearCityAttributes(p);
    else {
        EditCityAttributes(p).SetOwningCity({player, city});
        if (auto* rules = YieldRules()) {
            auto& live = rules->plots.at(p.index);
            live.owner = static_cast<std::int8_t>(player);
            live.city_id = city;
        }
    }
    const auto current = tile.purchased;
    if (owner_report) owner_report(p.location, before);
    constexpr WorkerCityID invalid{-1, initialization::none};
    grants.game.GetSignals().plot_city_ownership_changed.Emit(
        p.location, current.value_or(invalid), old.value_or(invalid));
    if (owner_signal) owner_signal(p.location, current, old);
    if (before != player) sight(player, 1);
}

// Linux XP2 RVA 0x23edd30
PlotYieldObject::PlotYieldObject(World& world, Id plot, WorkerCityID city, Id improvement)
    : ModifierObject(0), world(world), plot(plot), city(city), improvement(improvement) {
    if (const auto* map = world.grants.game.map) data.plot = map->GetPlot(plot);
    temporary = IsTemporary();
}

// Linux XP2 RVA 0x23ee240
bool PlotYieldObject::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ee460
bool PlotYieldObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ee1e0
bool PlotYieldObject::Equal(const modifiers::ModifierObject& other) const {
    return dynamic_cast<const PlotYieldObject*>(&other) && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x23ee350
Id PlotYieldObject::GetPlayerId() const {
    const auto* location = GetPlot();
    if (!location) return -1;
    const auto& tile = world.plots.at(location->index);
    return tile.owner == -1 ? tile.GetImprovementOwner() : tile.owner;
}

// Linux XP2 RVA 0x23ee4e0
NotificationTarget PlotYieldObject::GetCityComponentId() const {
    NotificationTarget key{-1, 2, UINT32_MAX};
    if (const auto* location = GetPlot()) {
        if (const auto& city = world.plots.at(location->index).purchased) key.Set(city->owner, city->id);
    }
    return key;
}

// Linux XP2 RVA 0x23edec0
modifiers::events::ObjectInterface* PlotYieldObject::QueryInterface(const modifiers::ObjectTypeId& type, bool report) {
    using namespace modifiers::events;
    if (type == IPlotYieldsInterface::GetInterfaceTypeId()) return static_cast<PlotYieldInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId()) return static_cast<CityInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && world.plot_modifiers && world.plot_modifiers->unsupported_interface)
        world.plot_modifiers->unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ee250
initialization::Initializer* PlotYieldObject::EditGame() { return &world.grants.game; }

// Linux XP2 RVA 0x23ee270
const initialization::Initializer* PlotYieldObject::GetGame() const { return &world.grants.game; }

// Linux XP2 RVA 0x23ee290
plot_yield::PlotYieldData& PlotYieldObject::EditPlotYields() { return data; }

// Linux XP2 RVA 0x23ee2b0
const plot_yield::PlotYieldData& PlotYieldObject::GetPlotYields() const { return data; }

// Linux XP2 RVA 0x23ee2d0
const Map::Plot* PlotYieldObject::GetPlot() const { return data.GetPlot(); }

// Linux XP2 RVA 0x23ee300
Id PlotYieldObject::GetPlotIndex() const {
    const auto* map = GetGame()->map;
    return map ? data.GetPlotIndex(*map) : -1;
}

// Linux XP2 RVA 0x23ee400
PlotCoord PlotYieldObject::GetPlotLocation() const { return data.GetPlotLocation(); }

// Linux XP2 RVA 0x23ee320
initialization::Player* PlotYieldObject::EditPlayer() {
    const Id owner = GetPlayerId();
    return owner == -1 ? nullptr : EditGame()->GetPlayerManager().EditValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee3b0
const initialization::Player* PlotYieldObject::GetPlayer() const {
    const Id owner = GetPlayerId();
    if (owner == -1) return nullptr;
    const auto& manager = GetGame()->GetPlayerManager();
    if (static_cast<Hash>(owner) > initialization::Initializer::scratch_id ||
        manager.GetPlayerToIndex()[owner] == -1) return nullptr;
    return manager.GetPlayer(owner);
}

namespace {
Record* owning_city(World& world, NotificationTarget key) {
    if (!key.IsValid()) return nullptr;
    const auto owner = world.players.find(key.GetOwner());
    if (owner == world.players.end()) return nullptr;
    auto& cities = owner->second.cities;
    const auto city = cities.find(key.GetID());
    return city == cities.end() ? nullptr : &city->second;
}
} // namespace

// Linux XP2 RVA 0x23ee480
Record* PlotYieldObject::EditCity() { return owning_city(world, GetCityComponentId()); }

// Linux XP2 RVA 0x23ee550
Record* PlotYieldObject::GetCity() const { return owning_city(world, GetCityComponentId()); }

// Linux XP2 RVA 0x23ee5e0
Id PlotYieldObject::GetTeam() const {
    const auto* player = GetPlayer();
    return player ? GetGame()->GetTeam(player->GetID()) : -1;
}

// Linux XP2 RVA 0x23ee610
const std::vector<Id>* PlotYieldObject::GetTeamPlayers() const {
    const auto team = GetTeam();
    return team == -1 ? nullptr : GetGame()->GetPlayerManager().GetTeamPlayers(team);
}

// Linux XP2 RVA 0x23531c0
void PlotYieldObject::ChangePlotYield(Id type, Id amount) {
    auto it = std::ranges::find(data.changes, type, &plot_yield::Change::yield);
    if (it == data.changes.end()) data.changes.push_back({type, amount});
    else it->amount = add(it->amount, amount);
}

// Linux XP2 RVA 0x23fcaa0
Id AdjustPlotYield::WholeAmount(Id amount_q8) {
    return amount_q8 >> 8;
}

// Linux XP2 RVA 0x23fcab0
Id AdjustPlotYield::YieldIndex(Hash index) {
    return static_cast<Id>(index);
}

// Linux XP2 RVA 0x2352f80
bool AdjustPlotYield::Initialize(std::span<const Id> amounts_q8, std::span<const Id> types) {
    // Inputs are the two resolved argument processor ranges, each with capacity 32.
    for (Id value : amounts_q8) amounts.push_back(WholeAmount(value));
    for (Id index : types) yields.push_back(YieldIndex(index));
    return !yields.empty() && (amounts.size() == 1 || amounts.size() == yields.size());
}

// Linux XP2 RVA 0x2353110
bool AdjustPlotYield::Apply(const modifiers::Object& subject, Id) const {
    auto* object = dynamic_cast<PlotYieldObject*>(subject.get());
    if (!object || amounts.empty() || yields.empty()) return false;
    for (std::size_t i = 0; i < yields.size(); ++i)
        object->ChangePlotYield(yields[i], amounts[i < amounts.size() ? i : 0]);
    return true;
}

// Linux XP2 RVA 0x2353270
bool AdjustPlotYield::Remove(const modifiers::Object& subject, Id) const {
    auto* object = dynamic_cast<PlotYieldObject*>(subject.get());
    if (!object || amounts.empty() || yields.empty()) return false;
    for (std::size_t i = 0; i < yields.size(); ++i) {
        const Id amount = amounts[i < amounts.size() ? i : 0];
        object->ChangePlotYield(yields[i], static_cast<Id>(0u - static_cast<Hash>(amount)));
    }
    return true;
}

modifiers::Effect AdjustPlotYield::Bind() const {
    modifiers::Effect effect;
    effect.apply = [rule = *this](const auto& subject, Id id) { return rule.Apply(subject, id); };
    effect.remove = [rule = *this](const auto& subject, Id id) { return rule.Remove(subject, id); };
    return effect;
}

PlotYieldCollection::~PlotYieldCollection() {
    if (disconnect) disconnect();
}

bool PlotYieldCollection::Listen(bool valid) {
    if (disconnect) disconnect();
    disconnect = {};
    if (valid) disconnect = world.PlotModifiers().GetCollectionItemAddedEvent().Subscribe([this](const auto& item) { ItemAdded(item); });
    return valid;
}

bool PlotYieldCollection::AppendItems(modifiers::Objects& out) {
    if (disconnect) {
        const auto& items = world.PlotModifiers().GetCollection(world);
        out.reserve(items.size());
        for (const auto& effect : items) {
            if (ObjectRelevant(effect.object)) out.push_back(effect.object);
        }
    }
    return true;
}

// Linux XP2 RVA 0x233f850
bool CityPlotYields::GetItems(modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x233f940
bool CityPlotYields::OnInitialize() {
    key.reset();
    if (city) key = city(GetOwner());
    else if (const auto* target = dynamic_cast<modifiers::events::CityInterface*>(GetOwner().get())) {
        const auto component = target->GetCityComponentId();
        key = WorkerCityID{component.GetOwner(), component.GetID()};
    }
    return Listen(key && key->owner != -1 && key->id != initialization::none);
}

// Linux XP2 RVA 0x233f8f0
bool CityPlotYields::ObjectRelevant(const modifiers::Object& item) const {
    const auto* object = dynamic_cast<PlotYieldObject*>(item.get());
    if (!object || !key) return false;
    const auto city = object->GetCityComponentId();
    return city.GetOwner() == key->owner && city.GetID() == key->id;
}

// Linux XP2 RVA 0x23faaf0
void CityPlotYields::ItemAdded(const modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

// Linux XP2 RVA 0x2341df0
bool PlayerPlotYields::GetItems(modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x2341ec0
bool PlayerPlotYields::OnInitialize() {
    const auto* target = dynamic_cast<modifiers::events::PlayerInterface*>(GetOwner().get());
    owner = player ? player(GetOwner()) : target ? target->GetPlayerId() : -1;
    return Listen(owner != -1);
}

// Linux XP2 RVA 0x2341e90
bool PlayerPlotYields::ObjectRelevant(const modifiers::Object& item) const {
    const auto* object = dynamic_cast<PlotYieldObject*>(item.get());
    return object && object->GetPlayerId() == owner;
}

// Linux XP2 RVA 0x23fc080
void PlayerPlotYields::ItemAdded(const modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

// Linux XP2 RVA 0x23423b0
bool SinglePlotYields::GetItems(modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x2342480
bool SinglePlotYields::OnInitialize() {
    // The missing-interface path retains the initial index of zero.
    const auto* target = dynamic_cast<modifiers::events::PlotInterface*>(GetOwner().get());
    index = plot ? plot(GetOwner()).value_or(0) : target ? target->GetPlotIndex() : 0;
    return Listen(index >= 0);
}

// Linux XP2 RVA 0x2342450
bool SinglePlotYields::ObjectRelevant(const modifiers::Object& item) const {
    const auto* object = dynamic_cast<PlotYieldObject*>(item.get());
    return object && object->GetPlotIndex() == index;
}

// Linux XP2 RVA 0x23fc420
void SinglePlotYields::ItemAdded(const modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

plot_yield::Rules* World::YieldRules() const {
    return yield_rules ? yield_rules : grants.entry ? &grants.entry->build.yields : nullptr;
}

std::vector<Id> World::BuyablePlots(const Record& city) {
    const auto& grid = Geometry();
    const auto* rules = YieldRules();
    if (!rules || &rules->map != &grid) throw std::logic_error("border expansion requires matching plot rules");
    const auto* center = city.GetPlot(grid);
    if (!center) throw std::logic_error("border expansion requires a placed city");
    const map::CityPlots purchases{*this};
    const PlotInfluence::Live live{*rules, purchases};
    const Id camp = grants.entry ? grants.entry->build.GetBarbarianCampImprovement() : barbarian_camp;
    const PlotInfluence influence{{}, center->index, city.GetOwner(), city.GetID(), plot_influence, camp, &live};
    std::vector<Id> candidates;
    city.GetCulture().GetBuyablePlotList(grid, influence, candidates);
    return candidates;
}

void World::BindPlotYields(plot_yield::Rules& rules) {
    if (&rules.map != &Geometry()) throw std::invalid_argument("plot effects require the same map");
    yield_rules = &rules;
    if (!buyable) buyable = [this](const Record& city) { return BuyablePlots(city); };
    preview_effects.add = [this](const Map::Plot& p, const plot_yield::CityState* city, Id improvement) {
        return AddPlotYields(p, city ? city->key : WorkerCityID{-1, initialization::none}, improvement);
    };
    preview_effects.get = [this](Hash id) -> const plot_yield::PlotYieldData& {
        const auto* data = GetPlotYields(id);
        if (!data) throw std::logic_error("missing preview plot yield object");
        return *data;
    };
    preview_effects.remove = [this](Hash id) { RemovePlotYields(id); };
    rules.effects = &preview_effects;
    for (const auto& effect : yield_effects) {
        if (plots.at(effect.plot).yield_effect == effect.id)
            rules.plots.at(effect.plot).effects = &effect.object->data;
    }
}

// Linux XP2 RVA 0x233ec90
const std::vector<PlotYieldEffect>& PlotYieldBindings::GetCollection(const World& world) const {
    return world.yield_effects;
}

// Linux XP2 RVA 0x233ed30
requirements::Signal<const modifiers::Object&>& PlotYieldBindings::GetCollectionItemAddedEvent() {
    return added;
}

// Linux XP2 RVA 0x2328850
void PlotYieldBindings::RemoveAllPlotYields(World& world) {
    const auto old = std::exchange(world.yield_effects, {});
    // Release borrowed data views before callbacks can replace them.
    if (auto* rules = world.YieldRules()) {
        for (const auto& item : old) {
            auto& data = rules->plots.at(item.plot).effects;
            if (data == &item.object->data) data = nullptr;
        }
    }
    for (const auto& item : old) {
        if (system) system->ObjectDestroyed(item.object);
        else item.object->GetOnDestroyed().Emit(item.object);
        if (world.yield_destroyed) world.yield_destroyed(item);
    }
}

// Linux XP2 RVA 0x23f1790
PlotYieldBindings::PlotYieldBindings(modifiers::ModifierSystem* effects) : system(effects), added{} {}

PlotYieldBindings& World::PlotModifiers() {
    if (!plot_modifiers) plot_modifiers = std::make_shared<PlotYieldBindings>(grants.game.GetGameEffects());
    return *plot_modifiers;
}

void World::PublishYield(const PlotYieldEffect& effect) {
    PlotModifiers().GetCollectionItemAddedEvent().Emit(effect.object);
    if (yield_added) yield_added(effect);
}

// Linux XP2 RVA 0x23f1840
Hash World::AddPlotYields(const Map::Plot& p, const Record& city, Id improvement) {
    return AddPlotYields(p, city.key, improvement);
}

// Linux XP2 RVA 0x23f1840
Hash World::AddPlotYields(const Map::Plot& p, WorkerCityID city, Id improvement) {
    auto object = std::make_shared<PlotYieldObject>(*this, p.index, city, improvement);
    object->SetInstanceId(static_cast<Id>(++yield_serial));
    const PlotYieldEffect effect{yield_serial, p.index, city, improvement, std::move(object)};
    yield_effects.push_back(effect);
    PublishYield(effect);
    return effect.id;
}

// Linux XP2 RVA 0x23f1c20
const plot_yield::PlotYieldData* World::GetPlotYields(Hash id) const {
    const auto it = std::ranges::lower_bound(yield_effects, id, {}, &PlotYieldEffect::id);
    if (it == yield_effects.end() || it->id != id || !it->object) return nullptr;
    return &it->object->GetPlotYields();
}

// Linux XP2 RVA 0x23f1970
void World::RemovePlotYields(Hash id) {
    const auto it = std::ranges::lower_bound(yield_effects, id, {}, &PlotYieldEffect::id);
    if (it == yield_effects.end() || it->id != id) return;
    const auto effect = *it;
    yield_effects.erase(it);
    if (auto* rules = YieldRules()) {
        auto& data = rules->plots.at(effect.plot).effects;
        if (data == &effect.object->data) data = nullptr;
    }
    if (plot_modifiers && plot_modifiers->system) plot_modifiers->system->ObjectDestroyed(effect.object);
    else effect.object->GetOnDestroyed().Emit(effect.object);
    if (yield_destroyed) yield_destroyed(effect);
}

void World::ReplacePlotYields(const Map::Plot& p, const Record& city) {
    const auto effect = AddPlotYields(p, city, -1);
    auto& tile = EditCityAttributes(p);
    if (tile.GetPlotYieldEffect()) RemovePlotYields(tile.GetPlotYieldEffect());
    tile.SetPlotYieldEffect(effect);
    if (auto* rules = YieldRules()) rules->plots.at(p.index).effects = GetPlotYields(effect);
}

// Linux XP2 RVA 0x2a41e70
void World::SetPurchasedByCity(PlotCoord location, Id owner, Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    SetOwner(*p, owner, city);
    if (static_cast<Hash>(owner) >= 65 || !grants.players.contains(owner) || !players.contains(owner)) return;
    const auto* record = teleport_operations::FindCity(players.at(owner), city);
    if (!record) return;
    ReplacePlotYields(*p, *record);
    SetValidDomains(*p);
}

// Linux XP2 RVA 0x2a41ca0
void World::SetWorkingCity(PlotCoord location, Id owner, Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (p) EditCityAttributes(*p).SetWorkingCity(owner, city);
}

// Linux XP2 RVA 0x2a42630
void Plot::SetWorkingCity(Id, Hash city) {
    // Only the city ID is stored. The player comes from the owning city.
    SetWorkingCity(city);
}

// Linux XP2 RVA 0x2882a00
Id World::AnnexFailure(const StartingUnit* unit, PlotCoord location) const {
    if (!unit || grants.players.at(unit->owner).movement.units.at(unit->id).GetDomain() != 1) return 0;
    if (notify) notify(0xf9daff70, *unit, location);
    return 1;
}

// Linux XP2 RVA 0x2344de0
bool AdjustBorderExpansion::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344e60
bool AdjustBorderExpansion::Apply(Record& city) const {
    city.EditCulture().ChangeBorderExpansionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2344e80
bool AdjustBorderExpansion::Remove(Record& city) const {
    city.EditCulture().ChangeBorderExpansionModifier(static_cast<Id>(0u - static_cast<Hash>(amount)));
    return true;
}

// Linux XP2 RVA 0x23dd480
bool NoCultureBorderExpansion::Initialize() { return true; }

// Linux XP2 RVA 0x23dd4a0
bool NoCultureBorderExpansion::Apply(Record& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(true);
    return true;
}

// Linux XP2 RVA 0x23dd4c0
bool NoCultureBorderExpansion::Remove(Record& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(false);
    return true;
}

// Linux XP2 RVA 0x23a4950
bool AdjustDisableSettling::Initialize(bool value) {
    disabled = value;
    return true;
}

// Linux XP2 RVA 0x23a49b0
bool AdjustDisableSettling::Apply(initialization::GrantPlayer& player) const {
    player.SetSettlingDisabled(disabled);
    return true;
}

// Linux XP2 RVA 0x23a49d0
bool AdjustDisableSettling::Remove(initialization::GrantPlayer& player) const {
    player.SetSettlingDisabled(!disabled);
    return true;
}

// Linux XP2 RVA 0x23a4a00
bool AdjustDisableSettling::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2347a80
bool AdjustCityReligionOnCapture::Initialize(bool value) {
    enable = value;
    return true;
}

// Linux XP2 RVA 0x2347af0
bool AdjustCityReligionOnCapture::Apply(StartingUnit& unit) const {
    unit.SetDominantOnConquer(enable);
    return false;
}

// Linux XP2 RVA 0x2347b10
bool AdjustCityReligionOnCapture::Remove(StartingUnit&) const { return false; }

// Linux XP2 RVA 0x2347b20
bool AdjustCityReligionOnCapture::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c560
bool GrantPlot::Apply(harvest::World& world, const StartingUnit& unit) const {
    auto& cities = world.build.game;
    const Id owner = unit.GetOwner();
    const auto* map = cities.grants.game.map;
    if (!map) return false;
    const auto* plot = unit.GetPlot(*map);
    if (plot) {
        if (auto* city = world.FindClosest(owner, *plot, true, owner))
            cities.AnnexPlot(*city, plot->location);
    }
    return false;
}

// Linux XP2 RVA 0x236c600
bool GrantPlot::Remove(const StartingUnit&) const { return false; }

// Linux XP2 RVA 0x236c610
bool GrantPlot::SupportsRemove() const { return false; }

// Borrow the live territory for one activation. Rules and yield overrides
// remain with the caller, and selection observes each ownership change.
BorderExpansion World::CultureBorders(Record& city) {
    BorderExpansion border{Geometry(), grants.game.gameplay};
    border.buyable_plots = [this, &city] { return buyable ? buyable(city) : BuyablePlots(city); };
    border.owner = [this](Id index) { return plots.at(index).owner; };
    border.annex = [this, &city](PlotCoord location) { AnnexPlot(city, location); };
    return border;
}

// Linux XP2 RVA 0x2881db0
void World::AnnexPlot(Record& city, Id index) {
    const auto* plot = Geometry().GetPlot(index);
    if (!plot) throw std::out_of_range("invalid annexation plot index");
    AnnexPlot(city, plot->location);
}

// Linux XP2 RVA 0x28805e0
void World::AnnexPlot(Record& city, PlotCoord location) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    auto& tile = plots.at(p->index);
    const auto prior = tile.purchased;
    SetPurchasedByCity(location, city.key.owner, city.key.id);
    SetWorkingCity(location, city.key.owner, city.key.id);
    const Id improvement = tile.improvement;
    const Id owner = city.key.owner;
    if (improvement != -1 && tile.GetImprovementOwner() != owner) {
        // Capturing is a removal followed by construction, including both
        // sets of builder subscribers and the reset of the pillage flag.
        const auto set = [&](Id type, Id player) {
            if (grants.entry) grants.entry->build.SetImprovementType(location.x, location.y, type, player, -1, false);
            else {
                tile.improvement = type;
                tile.improvement_owner = player;
                if (auto* rules = YieldRules()) {
                    auto& live = rules->plots.at(p->index);
                    live.improvement = static_cast<std::int16_t>(type);
                    live.pillaged = false;
                }
            }
        };
        set(-1, -1);
        if (capturable_improvements.contains(improvement)) set(improvement, owner);
    }
    if (grants.layer_zero_counts.contains(p->index) && grants.layer_zero_counts.at(p->index) > 0) {
        if (expel) {
            ExpelOptions options;
            options.filter = 0;
            options.failure = [this](StartingUnit* unit, PlotCoord at, ExpelOptions*) {
                return AnnexFailure(unit, at);
            };
            expel(location, options);
        }
        Signal(Step::expel, &city, nullptr, p->index);
    }
    if (grants.entry) grants.entry->UnitActivateImprovement(nullptr, p);
    else Signal(Step::activate_improvement, &city, nullptr, p->index);
    auto& culture = city.EditCulture();
    culture.next_plot = -1;
    culture.plots_acquired = add(culture.plots_acquired, 1);
    auto& recipient = culture.EditCity();
    recipient.EditCitizens().ReallocateCitizens(recipient.city, Workers(recipient));
    if (plot_report) plot_report(0xfb5f1edb, city.key, location);
    if (annex_signal) annex_signal(owner, culture.EditCity(), *p, prior);
    Signal(Step::annexed, &city, nullptr, p->index);
    if (!prior || !players.contains(prior->owner)) return;
    auto& previous = players.at(prior->owner);
    if (const auto* found = teleport_operations::FindCity(previous, prior->id)) {
        auto& old = previous.cities.at(found->key.id);
        auto& count = old.EditCulture().plots_acquired;
        count = add(count, -1);
        old.citizens.ReallocateCitizens(old.city, Workers(old));
        if (plot_report) plot_report(0xfb5f1edb, *prior, location);
    }
}

// Linux XP2 RVA 0x28826f0
void World::AcquireRingPlot(Record& city, const Map::Plot& p, Id& remaining) {
    const auto& tile = plots.at(p.index);
    if (tile.owner == -1 || (tile.owner == city.key.owner && tile.district == -1)) {
        AnnexPlot(city, p.location);
        remaining = add(remaining, -1);
    }
}

// Linux XP2 RVA 0x28800d0
void World::AcquirePlots(Record& city, Id count, bool include_ring) {
    const auto& map = Geometry();
    const auto location = city.identity.location;
    if (include_ring) {
        // No early exit, even with a zero starting count.
        map.IterateRing(location.x, location.y, 1, [&](const Map::Plot* p) {
            AcquireRingPlot(city, *p, count);
        });
    }
    const auto border = CultureBorders(city);
    for (Id i = 0; i < count; ++i) {
        if (const auto* p = city.turn.culture.GetNextBuyablePlot(border)) AnnexPlot(city, p->location);
    }
}

// Linux XP2 RVA 0x28801d0
void World::OnPlayerGaveInfluenceToken(Record* city, Id, Id count) {
    if (count <= 0 || !city) return;
    const auto& owner = players.at(city->key.owner);
    if (!owner.annex_with_tokens) return;
    const Id extra = static_cast<Id>(std::int64_t{owner.most_tokens} -
        city->turn.culture.plots_acquired + GetNumStartingPlots(city));
    if (extra > 0) AcquirePlots(*city, extra, false);
}

// Linux XP2 RVA 0x287ff20
void World::DoFoundCity(Record& city) {
    AcquirePlots(city, std::max(0, GetNumStartingPlots(&city)), true);
    const auto& tokens = players.at(city.key.owner).tokens;
    for (Id major : grants.game.lists.majors) {
        if (auto it = tokens.find(major); it != tokens.end() && it->second > 0) {
            OnPlayerGaveInfluenceToken(&city, major, it->second);
        }
    }
}

// Linux XP2 RVA 0x2894390
void World::Initialize(Record& city, const Parameters& params) {
    city.identity.location = city.view.location = initialization::invalid;
    city.trade.plot = -1;
    city.city.population = 0;
    auto* rules = YieldRules();
    const auto count = !rules ? 0 : rules->defs.yields.empty() ? 6 : rules->defs.yields.size();
    if (rules && (!city.yields || &city.yields->rules != rules)) {
        city.yields.emplace(CityYields{city.city, city.GetCitizens(), city.GetBuildQueue(), *rules, city.plot_state});
        city.yields->religion = &city.GetReligion();
    } else if (!rules) {
        city.yields.reset();
    }
    city.gold.rates = city.yields ? &*city.yields : nullptr;
    if (city.yields) {
        city.yields->gold = &city.gold;
        if (grants.game.player_lifecycle.diplomacy)
            city.yields->diplomacy = grants.game.players.at(city.key.owner).GetDiplomacy();
    }
    city.fallback = {};
    city.per_building_fallback = city.per_unit_fallback = city.per_terrain_class_fallback = 0;
    if (auto& yields = city.yields) {
        yields->cache.assign(count, std::nullopt);
        yields->effects.resize(count);
        for (auto& effect : yields->effects) {
            effect.modifier_percent = effect.follower_percent = effect.per_title_percent_q8 = 0;
            effect.change = effect.per_district = effect.extra_per_population_q8 = 0;
            effect.regional_stacking = effect.from_faith_percent = effect.project_q8 = 0;
            effect.powered_row_bonus = 0;
        }
        yields->happiness_modifiers.clear();
        yields->project = initialization::none;
        yields->terrain_yields.clear();
    }
    city.per_unit.assign(count, 0);
    city.per_building.assign(count, 0);
    city.per_wonder.assign(count, 0);
    city.per_terrain_class.assign(count, 0);
    const auto reset_plot_modifiers = [count](plot_yield::CityState& state) {
        state.center = -1;
        state.terrain_modifiers.clear();
        state.valid_terrains.clear();
        state.class_modifiers.clear();
        state.dynamic_adjacency.clear();
        state.per_flood.assign(count, 0);
        state.per_flood_fallback = 0;
        state.allowed_improvements.clear();
    };
    reset_plot_modifiers(city.plot_state);
    if (rules) {
        auto live = std::ranges::find(rules->cities, city.key, &plot_yield::CityState::key);
        if (live != rules->cities.end()) reset_plot_modifiers(*live);
    }
    if (!city.districts.world) city.districts.Initialize(city, *this);
    BindResourcePlots(city, plots);
    city.growth.housing.housing_per_district = 0;
    city.max_unit_level = 2;
    city.unit_experience_q8 = 0;
    city.turn.combat.attacks_per_turn = 1;
    city.great_person_bonus_percent = 0;
    city.settler_consume_pop = true;
    city.population_unit_created.assign(grants.types.size(), 0);
    city.espionage_defense = 0;
    city.turn.SetProjectProduction(false);
    city.prevent_bypass = city.prevent_melee = 0;
    city_transfer::SetLastTransferType(city, params.transfer);
    city.name.clear();
    city_transfer::SetOwnerBeforeOccupation(city, city.key.owner);
    city_transfer::SetLiberator(city, -1);
    if (transfers) {
        auto& activation = transfers->state(city).activation;
        activation.SetJustConqueredFrom(-1);
        activation.SetJustRebelledFrom(-1);
    }
    city.last_barbarian_invasion = -1;
    city.wonder_envoys = 0;
    // Without a component provider keep the existing presence flag.
    const auto component = create_city_build_ai ? create_city_build_ai(city, false)
        : city.has_city_build_ai ? std::optional{city.city_build_ai_id} : std::nullopt;
    city.has_city_build_ai = component.has_value();
    city.city_build_ai_id = component.value_or(initialization::none);
    city_transfer::SetTurnCityFounded(city, params.founded < 0 ? grants.game.GetCurrentGameTurn() : params.founded);
    city.last_warmonger_penalty.fill(0);
    Signal(Step::initialized, &city);
}

// Linux XP2 RVA 0x2a5d560
void Player::AddBlock() {
    if (slot_capacity > 0xffff) return;
    const auto first = slot_capacity;
    slot_capacity += 8;
    // Records supplied by a loading fixture may already occupy some slots.
    for (Hash i = first; i < slot_capacity; ++i) {
        if (!teleport_operations::FindSlot(cities, i))
            free_slots.push_front(static_cast<std::uint16_t>(i));
    }
}

// Linux XP2 RVA 0x2a5c640
Record* Player::Add(Id owner, const religion::PlayerReligion& faith, const CityConstruction& context) {
    while (free_slots.empty() && slot_capacity <= 0xffff) AddBlock();
    if (free_slots.empty()) return nullptr;
    const auto slot = free_slots.back();
    const auto id = ((serial + 1) << 16) | slot;
    auto& city = cities.try_emplace(id, WorkerCityID{owner, id}, faith, context).first->second;
    free_slots.pop_back();
    peak_slot = std::max(peak_slot, Hash(slot));
    ++serial;
    RefreshQueues();
    return &city;
}

// The native destructor runs gameplay callbacks. Use an explicit release at
// city erasure so ordinary C++ teardown never calls expired external bindings.
// Linux XP2 RVA 0x284d620
void ReleaseBuildQueue(CityBuildQueue& queue) {
    if (!queue.parent) return;
    queue.RemoveAllIncompleteBuildings();
    queue.RemoveAll();
    queue.Reset({queue.buildings_q8.size(), queue.units_q8.size(), queue.districts_q8.size(),
                 queue.projects_q8.size(), queue.valid_wonder_features.size()});
}

// Linux XP2 RVA 0x2a5cb90
void Player::Remove(Hash id) {
    const auto slot = static_cast<std::uint16_t>(id);
    const auto* city = teleport_operations::FindSlot(cities, slot);
    if (!city) return;
    while (slot >= slot_capacity) AddBlock();
    const Hash key = city->key.id;
    ReleaseCity(cities.at(key));
    cities.erase(key);
    free_slots.push_back(slot);
    RefreshQueues();
}

// Linux XP2 RVA 0x2a58e10
Record* World::Create(Id owner, const Parameters& params) {
    auto* parent = &grants.game.players.at(owner);
    auto& player = players.try_emplace(owner, parent).first->second;
    player.owner = parent;
    const auto* districts = player.owner->districts;
    const auto& counts = grants.game.player_lifecycle.definitions;
    auto* rules = YieldRules();
    const CityConstruction context{this, rules,
        {capital_buildings.size(), grants.types.size(),
         districts ? districts->definitions.size() : rules ? rules->defs.districts.size() : 0,
         counts.projects, rules ? rules->defs.features.size() : counts.features},
        unit_building_prerequisites, rules && !rules->defs.yields.empty() ? rules->defs.yields.size() : 6,
        transfers ? transfers->rules.start : 100};
    auto* record = player.Add(owner, grants.State(owner).religion, context);
    if (!record) return nullptr;
    auto& city = *record;
    player.peak = std::max(player.peak, static_cast<Hash>(player.cities.size()));
    city.SetComponentID(owner, city.key.id);
    auto& order = grants.game.players.at(owner).city_order;
    const auto slot = city.key.id & 0xffffu;
    const auto next = std::ranges::find_if(order, [slot](Id id) { return (id & 0xffffu) > slot; });
    order.insert(next, static_cast<Id>(city.key.id));
    city.identity.original_owner = params.original_owner == -1 ? owner : params.original_owner;
    city.original_capital = params.original_capital;
    // Preserve the existing unbound host convention for newly founded cities.
    if (!create_city_build_ai) city.has_city_build_ai = true;
    Initialize(city, params);
    return &city;
}

// Linux XP2 RVA 0x2894da0
void World::SetAsCapital(Record& city, bool value) {
    if (city.IsCapital() == value) return;
    city.identity.capital = value;
    if (city.yields) city.yields->capital = value;
    auto& capital = grants.game.players.at(city.key.owner).capital;
    if (value) capital = city.identity.location;
    else if (capital == city.identity.location) capital.reset();
    Signal(Step::capital_changed, &city);
    if (city_report) city_report(0x7bbbe6e0, city.GetComponentID());
}

// Linux XP2 RVA 0x2a59150
void World::AddPalace(Record& city) {
    BuildingWork work;
    work.center = Geometry().GetPlotIndex(city.identity.location);
    // When only capital flags are available, use ordinary completion inputs
    // for this call. A live production binding takes precedence.
    BuildingCompletion completion{city.buildings, game_era, stats};
    completion.work = &work;
    std::vector<BuildingDefinition> definitions;
    auto& binding = city.queue.effects.buildings;
    if (!binding) {
        definitions.resize(capital_buildings.size());
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            definitions[i].capital = capital_buildings[i];
            definitions[i].completion = &completion;
        }
    }
    BuildingProduction fallback{definitions};
    fallback.game = this;
    fallback.city = &city;
    struct Restore {
        CityBuildQueue& queue;
        const BuildingProduction* prior;
        ~Restore() { queue.effects.buildings = prior; }
    } restore{city.queue, binding};
    if (!binding) binding = &fallback;
    for (Id i = 0; i < std::ssize(binding->definitions); ++i) {
        if (binding->definitions[i].capital) city.queue.CreateBuilding(i, work.center, 100, false, false);
    }
}

// Linux XP2 RVA 0x2a5c7a0
bool World::Set(Record& city, PlotCoord location, bool transfer) {
    return Set(city, location.x, location.y, transfer);
}

void World::ClearFeature(const Map::Plot& p, Record* city, StartingUnit* unit) {
    if (!Removable(plots.at(p.index))) return;
    if (terrain_builder) terrain_builder->SetFeatureType(p, -1, -1);
    else {
        plots.at(p.index).feature = -1;
        if (auto* rules = YieldRules()) rules->plots.at(p.index).feature = -1;
    }
    Signal(Step::feature_removed, city, unit, p.index);
}

// Linux XP2 RVA 0x2b2c010
void World::StartingBuildings(Record& city, PlotCoord location, Id district) {
    const auto& config = grants.game.config;
    const auto start = std::ranges::find(config.eras, config.start_era, &initialization::Era::type);
    if (start == config.eras.end() || start->chronology <= 0) return;
    const auto* buildings = city.queue.effects.buildings;
    const auto* districts = city.GetDistricts().production;
    const auto owner = city.GetOwner();
    for (std::size_t i = 0; i < config.eras.size(); ++i) {
        if (config.eras[i].chronology > start->chronology) continue;
        const auto it = eras.find(static_cast<Id>(i));
        if (it == eras.end()) continue;
        for (const auto& row : it->second.buildings) {
            if (row.building == -1 || row.district == -1) continue;
            Id building = row.building;
            if (buildings && buildings->player) building = buildings->player->GetBuildBuilding(building);
            else if (buildings && buildings->build_building) building = buildings->build_building(building);
            const Id target = districts ? districts->player.GetBuildDistrict(row.district) : row.district;
            if (target != district) continue;
            if (row.difficulty && static_cast<Hash>(grants.game.players.at(owner).difficulty) <
                                  static_cast<Hash>(*row.difficulty)) continue;
            if (row.minor_only && !config.slots.at(owner).IsMinor()) continue;
            if (city.queue.CanConstruct(building, -1))
                city.queue.CreateBuilding(building, Geometry().GetPlotIndex(location), 100, false, false);
        }
    }
}

// Linux XP2 RVA 0x2ae17a0
void World::RecomputeAllCosts(PlayerDistrictProduction& player) {
    for (Id index = 0; index < std::ssize(player.definitions); ++index) player.RecomputeCost(index);
}

// Linux XP2 RVA 0x28bde20
void World::ReportMinimumDistance(const Record& city, const Map::Plot& plot) const {
    // Secondary reporting key 0xaa44375e.
    if (plots.at(plot.index).purchased != city.key && plot_report)
        plot_report(0x24a71ff8, city.key, plot.location);
}

// Linux XP2 RVA 0x2898760
bool World::HasDistrict(const Record& city) const {
    return city.GetDistricts().production ? city.GetDistrict() != nullptr : city.center_complete;
}

// Linux XP2 RVA 0x28bd1c0
bool World::Set(Record& city, Id x, Id y, bool transfer) {
    if (!IsValidLocation(city, x, y)) return false;
    const bool loading = unserializing;
    city.identity.location = city.view.location = {x, y};
    const auto* p = city.GetPlot(Geometry());
    const auto center = p->index;
    city.trade.plot = city.plot_state.center = center;
    auto* districts = city.EditDistricts().production;
    if (districts && !YieldRules()) BindPlotYields(districts->world);
    auto& tile = plots.at(center);
    SetPurchasedByCity(city.identity.location, city.key.owner, city.key.id);
    SetWorkingCity(city.identity.location, city.key.owner, city.key.id);
    ClearFeature(*p, &city, nullptr);
    if (plot_report) plot_report(0xfa5b1159, city.key, p->location);
    if (appeal) appeal->Update(p->location);
    Signal(Step::appeal, &city, nullptr, center);
    auto& player = players.at(city.key.owner);
    Id population = GetStartingOtherPopulation();
    if (player.cities.size() == 1) {
        population = GetStartingCapitalPopulation();
        city.ChangeHousingFromStartingEraModifier(GetStartingCapitalHousing());
        city.ChangeAmenitiesFromStartingEra(GetStartingCapitalAmenities());
    } else {
        city.ChangeHousingFromStartingEraModifier(GetStartingOtherHousing());
        city.ChangeAmenitiesFromStartingEra(GetStartingOtherAmenities());
    }
    city.trade.continent = city.identity.continent = tile.continent;
    if (tile.continent != -1 && player.home_continent != -1 &&
        tile.continent != player.home_continent) {
        population = add(population, player.GetExtraStartingPopulationOffHomeContinent());
    }
    if (center_district != -1) {
        const bool placed = !districts || (districts->sites
            ? districts->sites->world.SetDistrictType(p, center_district, city.key.owner)
            : districts->set_district_type && districts->set_district_type(center_district, center));
        if (placed && (!districts || HasDistrict(city))) {
            tile.district = center_district;
            tile.city = city.center_complete = true;
            if (districts) {
                auto& district = *city.EditDistrict();
                districts->world.plots.at(center).district = &district.state;
                if (districts->sites) districts->sites->world.SetComplete(&district, true, true);
                else district.SetComplete(true, true, nullptr);
                if (districts->completed) districts->completed(district);
            }
            Signal(Step::district_complete, &city, nullptr, center);
            SetValidDomains(*p);
            Signal(Step::valid_domains, &city, nullptr, center);
        }
    }
    if (!HasDistrict(city)) return false;

    PopulationEffects effects{city.citizens, Workers(city)};
    effects.faith = &city.faith;
    effects.religions = &religions;
    effects.signal = [&](const City&, Id) { Signal(Step::population, &city); };
    city.city.ChangePopulation(population, &effects);
    if (!loading) {
        city.EditGrowth().DoFoundCity();
        DoFoundCity(city);
        city.citizens.DoFoundCity(city.city, Workers(city));
        city.buildings.DoFoundCity();
        city.queue.DoFoundCity();
        city.EditTurnManager().DoFoundCity();
    }
    if (grants.entry) grants.entry->UnitActivateImprovement(nullptr, Geometry().GetPlot(center));
    else Signal(Step::activate_improvement, &city, nullptr, center);
    if (districts) RecomputeAllCosts(districts->player);
    Signal(Step::district_costs, &city);
    if (grants.game.effects.AIActive() && city.has_city_build_ai) Signal(Step::city_ai, &city);
    if (!loading && !transfer) {
        StartingBuildings(city, p->location, center_district);
        Signal(Step::starting_buildings, &city, nullptr, center);
    }
    EnumerateCityMinimumDistancePlots(&city, [&](const Map::Plot* plot) {
        ReportMinimumDistance(city, *plot);
    });
    city.citizens.AssignCitizens(city.city, Workers(city));
    if (auto* sight = grants.game.visibility; sight && !sight->AreVisibilityUpdateMessagesDisabled()) {
        const auto state = sight->GetVisibility(grants.game.local_observer).GetRevealedState(p->location);
        if (state != visibility::State::unknown && revealed_report)
            revealed_report(city.key, static_cast<Id>(state));
    }
    if (expel) {
        ExpelOptions options;
        options.SetFailureAction(1);
        expel(p->location, options);
    }
    Signal(Step::expel, &city, nullptr, center);
    if (plot_report) plot_report(0x2b1ba0f8, city.key, p->location);
    return true;
}

// Linux XP2 RVA 0x2a58ef0
Record* World::Create(Id owner, const Parameters& params, PlotCoord location, bool transfer) {
    auto* city = Create(owner, params);
    if (!city) return nullptr;
    std::string name = params.name;
    if (!name.empty()) {
        if (mark_name) mark_name(name);
    } else if (generate_name) {
        name = generate_name(owner, params.capital, location);
    }
    SetName(*city, name.c_str());
    auto& player = players.at(owner);
    const auto* p = grants.game.map ? grants.game.map->GetPlot(location) : nullptr;
    if (!Set(*city, location, transfer)) {
        Signal(Step::failed_placement, city);
        // The failure branch passes true to Destroy even for ordinary founding.
        if (transfers) transfers->Destroy(city, true);
        else {
            // No transfer state or borrowed views are bound. Remove the
            // placement and release the city without creating new views.
            city_transfer::World teardown{*this};
            teardown.effects.removed = plot_report;
            city->queue.effects.delayed_death = true;
            teardown.Remove(*city);
            const auto id = city->key.id;
            std::erase(grants.game.players.at(owner).city_order, static_cast<Id>(id));
            player.Remove(id);
        }
        return nullptr;
    }
    grants.game.GetSignals().city_built.Emit(city, transfer);
    Signal(Step::created, city);
    const Id continent = plots.at(p->index).continent;
    if (player.cities.size() == 1) player.SetHomeContinent(continent);
    if (std::ranges::find(player.continents, continent) == player.continents.end()) {
        player.continents.push_back(continent);
        if (!transfer) Signal(Step::new_continent, city);
    }
    if (params.capital && grants.game.config.slots.at(owner).level != initialization::free_cities) {
        SetAsCapital(*city, true);
        if (city->IsCapital()) AddPalace(*city);
    }
    if (identities) city->identity.DoCityCreated(*identities);
    Signal(Step::identity_created, city);
    city->queue.CheckProduction();
    return city;
}

// Placement removes the unit's sight while its old location is still valid.
// The formation retains its location.
// Linux XP2 RVA 0x2c42bb0
void World::Remove(StartingUnit& unit) {
    const auto location = unit.operations.location;
    if (!location.IsValid() || !grants.game.map) return;
    const initialization::Occupant key{unit.owner, unit.id};
    const bool present = grants.occupants.IsUnitAt(key, location.x, location.y, 0);
    if (grants.occupants.RemoveUnit(key, location, -1) == -1) return;
    const auto index = Geometry().GetPlotIndex(location);
    if (present) --grants.layer_zero_counts[index];
    if (grants.unit_sight) grants.unit_sight->UpdateMap(unit, location, false);
    else Signal(Step::remove_sight, nullptr, &unit, index);
    unit.operations.SetLocation(initialization::invalid);
    unit.trade.plot = -1;
    if (!removal_report) return;
    removal_report(0xd8adfd71, key, location);
    const auto* previous = Geometry().GetPlot(location);
    if (!previous) return;
    const auto& tile = plots.at(previous->index);
    if (tile.city) removal_report(0x8ee31e6f, key, location);
    else if (tile.district != -1) removal_report(0x4ce3627a, key, location);
}

// Linux XP2 RVA 0x293c5c0
void World::RemoveUnit(Id owner, movement::Id formation, movement::Id unit) {
    auto& player = grants.players.at(owner);
    auto& roster = player.movement;
    auto& group = roster.formations.at(formation);
    auto& members = group.members;
    // XP2 caches the old end, but reads each ID after the previous erase
    // shifted the suffix. The unsigned vector leaves its last word intact.
    auto scanned = members;
    for (std::size_t i = 0; i < scanned.size(); ++i) {
        if (i < members.size()) scanned[i] = members[i];
        if (scanned[i] != unit) continue;
        auto* removed = player.FindByID(unit);
        if (removed) initialization::AssignFormation(*removed, roster.units.at(removed->id), {});
        if (i < members.size()) members.erase(members.begin() + i);
        roster.UpdateAttributes(formation, grants.reports);
        const auto count = formation_commands::GetUnitCount(group);
        if (!removed || !count) continue;
        Signal(Step::formation_changed, nullptr, removed);
        const auto* partner = count == 1
            ? player.FindByID(formation_commands::GetUnitID(group, 0)) : nullptr;
        if (grants.formations && grants.formations->report) {
            grants.formations->report(0x45b4e4f8, unit_lifetime::GetComponentID(*removed),
                partner ? unit_lifetime::GetComponentID(*partner) : formation_commands::no_unit);
        }
    }
    for (auto id : scanned) {
        auto* member = player.FindByID(id);
        if (!member) continue;
        const auto current = roster.units.at(member->id).formation;
        if (current && roster.formations.contains(*current) && grants.formations && grants.formations->report)
            grants.formations->report(0xcc1b6864, unit_lifetime::GetComponentID(*member),
                                      formation_commands::no_unit);
    }
}

// Linux XP2 RVA 0x2b04ee0
void World::DestroyFormation(Id owner, std::optional<movement::Id> formation) {
    if (!formation) return;
    auto& player = grants.players.at(owner);
    auto& groups = player.movement.formations;
    if (groups.erase(*formation)) groups.slots.released.push_back(static_cast<std::uint16_t>(*formation));
}

// The caller supplies the destruction boundary and promotion lookup.
// Linux XP2 RVA 0x2ba5310
void World::Destroy(StartingUnit* unit) {
    if (!unit) return;
    if (!unit->operations.IsDelayedDeath()) {
        unit->trade.delayed_death = unit->health.delayed_death = unit->operations.delayed_death = true;
        Signal(Step::delayed_death, nullptr, unit);
    }
    const auto id = unit->id;
    auto& player = grants.players.at(unit->owner);
    Remove(*unit);
    if (const auto group = player.movement.units.at(id).formation) {
        RemoveUnit(unit->owner, *group, id);
        if (player.movement.formations.at(*group).members.empty()) {
            DestroyFormation(unit->owner, group);
        }
    }
    if (unit->IsHuman(grants.game) && find_promotion) {
        if (auto* notice = find_promotion(unit->owner)) {
            unit_lifetime::RemovePromotableUnit(*notice, unit_lifetime::GetComponentID(*unit));
        }
    }
    player.RemoveUnitSlot(id);
}

// Split a grouped unit now, but retain its own formation until disposal.
// Linux XP2 RVA 0x2ba54b0
void World::DelayedDestroy(StartingUnit* unit) {
    if (!unit || unit->operations.IsDelayedDeath()) return;
    unit->trade.delayed_death = unit->health.delayed_death = unit->operations.delayed_death = true;
    Signal(Step::delayed_death, nullptr, unit);
    auto& roster = grants.players.at(unit->owner).movement;
    auto& moving = roster.units.at(unit->id);
    if (moving.formation) {
        const auto id = *moving.formation;
        auto& members = roster.formations.at(id).members;
        if (members.size() >= 2) {
            RemoveUnit(unit->owner, id, unit->id);
            grants.CreateFormation(*unit);
        }
    }
    Remove(*unit);
}

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity(World& world, std::map<Hash, Id>* results)
    : BaseHandler(GetOperationHash()), world(world), results(results) {}

// Linux XP2 RVA 0x2d9e790
Hash FoundCity::GetOperationHash() {
    return 0x5733ac6c;
}

// Linux XP2 RVA 0x2d9e1a0
bool FoundCity::CanStart(const skip_turn::Manager& manager, const skip_turn::Operation&,
                         std::optional<PlotCoord> location, bool visible_only) const {
    const auto owner = manager.context.owner;
    const auto& units = world.grants.players.at(owner);
    if (units.IsSettlingDisabled()) return false;
    const auto& unit = units.GetList().at(manager.context.unit_id);
    if (static_cast<std::size_t>(unit.type) >= world.grants.types.size() ||
        !world.founders.contains(unit.type) || !manager.unit.CanMove() || !location) return false;
    const auto* p = world.grants.game.map ? world.grants.game.map->GetPlot(*location) : nullptr;
    if (!p || (!visible_only && !world.IsValidFoundLocation(unit.owner, p->location))) return false;
    const auto& tile = world.plots.at(p->index);
    if (world.Removable(tile) && results) (*results)[0x947248c1] = tile.feature;
    return true;
}

// Linux XP2 RVA 0x2d9e2b0
void FoundCity::Start(skip_turn::Manager& manager, const skip_turn::Node&,
                      skip_turn::StartData& data) const {
    const auto owner = manager.context.owner;
    auto& player = world.grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit) {
        throw std::invalid_argument("Found City requires a manager bound to the live roster");
    }
    const auto* p = world.Geometry().GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Found City requires a placed unit");
    using Event = skip_turn::EventType;
    if (world.Removable(world.plots.at(p->index))) {
        manager.Send({Event(0x878cd252), 0, 0, {}, p->location});
        world.ClearFeature(*p, nullptr, &unit);
    }
    const auto observer = world.grants.game.local_observer;
    if (observer == owner || observer == 1000)
        manager.Send({Event(0xb6b48d9c), 0, unit.operations.location.x, unit.operations.location.y});
    manager.Send({Event::started, hash, 0});
    const auto majority = player.religion.GetReligionInMajorityOfCities(world.religions);
    Parameters params;
    params.original_owner = owner;
    params.capital = world.players[owner].cities.empty();
    params.original_capital = params.capital && world.CanSetOriginalCapital(owner);
    params.transfer = 0x61723064;
    auto* city = world.Create(owner, params, unit.operations.location, false);
    if (majority != religion::none && world.religions.GetReligion(majority) &&
        world.auto_spread.contains(majority) && city) {
        const auto needed = city->faith.PressureNeededForMajority(majority);
        city->faith.AddReligiousPressure(majority, add(needed, needed), -1, world.religions);
    }
    const auto location = unit.operations.location;
    const auto& game = world.grants.game;
    const bool visible = game.visibility && game.visibility->GetVisibility(game.local_observer).IsVisible(location);
    manager.Send({Event(0x981a9186), 0x9308ffc2, visible, {}, location});
    manager.Send({Event(0xc1300ee7), 0, 0});
    world.DelayedDestroy(&unit);
    data.action = true;
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x28870a0
void EventManager::Construct() {
    /* XP2 assembly
    0x28870a0: add    rdi,0x8
    0x28870a4: jmp    1e7c580 <GameCore::Message::Handle::Handle()@plt>
    */
    ::xp2::unimplemented(0x28870a0);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x1fcd170
const GameCore::AI::CityBuild & Record::GetCityBuildAI() const {
    /* XP2 assembly
    0x1fcd170: mov    rax,QWORD PTR [rdi+0x1958]
    0x1fcd177: ret
    */
    ::xp2::unimplemented(0x1fcd170);
}

// XP2 pending 0x1fe4b70
void Record::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    /* XP2 assembly
    0x1fe4b70: mov    QWORD PTR [rdi+0x1958],rsi
    0x1fe4b77: ret
    */
    ::xp2::unimplemented(0x1fe4b70);
}

// XP2 pending 0x20214b0
GameCore::IDType Record::GetAiController() const {
    /* XP2 assembly
    0x20214b0: mov    eax,DWORD PTR [rdi+0x14c0]
    0x20214b6: ret
    */
    ::xp2::unimplemented(0x20214b0);
}

// XP2 pending 0x21274c0
GameCore::AI::CityBuild & Record::EditCityBuildAI() {
    /* XP2 assembly
    0x21274c0: mov    rax,QWORD PTR [rdi+0x1958]
    0x21274c7: ret
    */
    ::xp2::unimplemented(0x21274c0);
}

// XP2 pending 0x21d5240
int Record::GetYieldModifier(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x21d5240: push   rax
    0x21d5241: add    rdi,0x4b8
    0x21d5248: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21d524d: mov    eax,DWORD PTR [rax]
    0x21d524f: pop    rcx
    0x21d5250: ret
    */
    ::xp2::unimplemented(0x21d5240);
}

// XP2 pending 0x2422c30
void Record::ChangeMaxUnitLevel(int iDelta) {
    /* XP2 assembly
    0x2422c30: push   rax
    0x2422c31: add    esi,DWORD PTR [rdi+0x878]
    0x2422c37: add    rdi,0x868
    0x2422c3e: mov    DWORD PTR [rsp+0x4],esi
    0x2422c42: lea    rsi,[rsp+0x4]
    0x2422c47: call   1f40a30 <FAutoVariable<int, GameCore::City::Instance>::operator=(int&&)@plt>
    0x2422c4c: pop    rax
    0x2422c4d: ret
    */
    ::xp2::unimplemented(0x2422c30);
}

// XP2 pending 0x2717930
bool Record::HasCityBuildAI() const {
    /* XP2 assembly
    0x2717930: cmp    QWORD PTR [rdi+0x1958],0x0
    0x2717938: setne  al
    0x271793b: ret
    */
    ::xp2::unimplemented(0x2717930);
}

// XP2 pending 0x2894350
void Record::Destruct() {
    /* XP2 assembly
    0x2894350: push   rbx
    0x2894351: mov    rbx,rdi
    0x2894354: call   1f394f0 <GameCore::City::Instance::~Instance()@plt>
    0x2894359: mov    rdi,rbx
    0x289435c: pop    rbx
    0x289435d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2894350);
}

// XP2 pending 0x2894370
bool Record::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2894370: test   esi,esi
    0x2894372: sete   al
    0x2894375: ret
    */
    ::xp2::unimplemented(0x2894370);
}

// XP2 pending 0x2894380
bool Record::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2894380: test   esi,esi
    0x2894382: sete   al
    0x2894385: ret
    */
    ::xp2::unimplemented(0x2894380);
}

// XP2 pending 0x2894b30
const char * Record::GetName() const {
    /* XP2 assembly
    0x2894b30: add    rdi,0x8a8
    0x2894b37: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2894b30);
}

// XP2 pending 0x2894b40
const GameCore::LocalizationString & Record::GetLocalizedName() const {
    /* XP2 assembly
    0x2894b40: lea    rax,[rdi+0x8a8]
    0x2894b47: ret
    */
    ::xp2::unimplemented(0x2894b40);
}

// XP2 pending 0x2894c30
void Record::SetLocalizedName(const GameCore::LocalizationString & szName) {
    /* XP2 assembly
    0x2894c30: push   r15
    0x2894c32: push   r14
    0x2894c34: push   r12
    0x2894c36: push   rbx
    0x2894c37: sub    rsp,0x18
    0x2894c3b: mov    r12,rsi
    0x2894c3e: mov    r14,rdi
    0x2894c41: lea    r15,[r14+0x898]
    0x2894c48: lea    rbx,[r14+0x8a8]
    0x2894c4f: mov    rdi,rbx
    0x2894c52: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2894c57: test   rax,rax
    0x2894c5a: je     2894c96
    0x2894c5c: mov    rdi,rbx
    0x2894c5f: mov    rsi,r12
    0x2894c62: call   1e30400 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator!=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&) const@plt>
    0x2894c67: mov    ebx,eax
    0x2894c69: mov    rdi,r15
    0x2894c6c: mov    rsi,r12
    0x2894c6f: call   1e59e00 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2894c74: test   bl,bl
    0x2894c76: je     2894ca1
    0x2894c78: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2894c7d: mov    rdi,rax
    0x2894c80: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2894c85: lea    rdi,[rax+0x1908]
    0x2894c8c: mov    rsi,r14
    0x2894c8f: call   1eb9540 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::City::Instance const&)@plt>
    0x2894c94: jmp    2894ca1
    0x2894c96: mov    rdi,r15
    0x2894c99: mov    rsi,r12
    0x2894c9c: call   1e59e00 <void CopyAssignment<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance> >(FAutoVariable<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, GameCore::City::Instance>&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2894ca1: mov    rdi,r14
    0x2894ca4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2894ca9: mov    rdi,rax
    0x2894cac: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2894cb1: test   al,al
    0x2894cb3: je     2894ce1
    0x2894cb5: lea    rdi,[rsp+0x8]
    0x2894cba: mov    esi,0xd4820ab3
    0x2894cbf: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2894cc4: lea    rbx,[rsp+0x10]
    0x2894cc9: mov    rdi,rbx
    0x2894ccc: mov    rsi,r14
    0x2894ccf: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2894cd4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2894cd9: mov    rsi,rbx
    0x2894cdc: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2894ce1: add    rsp,0x18
    0x2894ce5: pop    rbx
    0x2894ce6: pop    r12
    0x2894ce8: pop    r14
    0x2894cea: pop    r15
    0x2894cec: ret
    */
    ::xp2::unimplemented(0x2894c30);
}

// XP2 pending 0x2897460
void Record::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x2897460: push   rbp
    0x2897461: push   r14
    0x2897463: push   rbx
    0x2897464: sub    rsp,0x10
    0x2897468: mov    r14d,edx
    0x289746b: mov    ebp,esi
    0x289746d: mov    rbx,rdi
    0x2897470: lea    rdi,[rbx+0x4a8]
    0x2897477: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x289747c: mov    rdi,rax
    0x289747f: mov    esi,ebp
    0x2897481: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897486: mov    DWORD PTR [rax],r14d
    0x2897489: mov    rdi,rsp
    0x289748c: mov    esi,0xef1e2348
    0x2897491: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2897496: lea    r14,[rsp+0x8]
    0x289749b: mov    rdi,r14
    0x289749e: mov    rsi,rbx
    0x28974a1: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28974a6: mov    rdi,QWORD PTR [rsp]
    0x28974aa: mov    rsi,r14
    0x28974ad: mov    edx,ebp
    0x28974af: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x28974b4: add    rsp,0x10
    0x28974b8: pop    rbx
    0x28974b9: pop    r14
    0x28974bb: pop    rbp
    0x28974bc: ret
    */
    ::xp2::unimplemented(0x2897460);
}

// XP2 pending 0x2897520
void Record::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x2897520: push   rbp
    0x2897521: push   r14
    0x2897523: push   rbx
    0x2897524: sub    rsp,0x10
    0x2897528: mov    r14d,edx
    0x289752b: mov    ebp,esi
    0x289752d: mov    rbx,rdi
    0x2897530: lea    rdi,[rbx+0x4d8]
    0x2897537: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x289753c: mov    rdi,rax
    0x289753f: mov    esi,ebp
    0x2897541: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897546: mov    DWORD PTR [rax],r14d
    0x2897549: mov    rdi,rsp
    0x289754c: mov    esi,0xef1e2348
    0x2897551: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2897556: lea    r14,[rsp+0x8]
    0x289755b: mov    rdi,r14
    0x289755e: mov    rsi,rbx
    0x2897561: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2897566: mov    rdi,QWORD PTR [rsp]
    0x289756a: mov    rsi,r14
    0x289756d: mov    edx,ebp
    0x289756f: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2897574: add    rsp,0x10
    0x2897578: pop    rbx
    0x2897579: pop    r14
    0x289757b: pop    rbp
    0x289757c: ret
    */
    ::xp2::unimplemented(0x2897520);
}

// XP2 pending 0x28975e0
void Record::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x28975e0: push   rbp
    0x28975e1: push   r14
    0x28975e3: push   rbx
    0x28975e4: sub    rsp,0x10
    0x28975e8: mov    r14,rdx
    0x28975eb: mov    ebp,esi
    0x28975ed: mov    rbx,rdi
    0x28975f0: lea    rdi,[rbx+0x508]
    0x28975f7: call   1f555a0 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x28975fc: mov    rdi,rax
    0x28975ff: mov    esi,ebp
    0x2897601: call   1f4aae0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2897606: mov    rdi,rax
    0x2897609: mov    rsi,r14
    0x289760c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2897611: mov    rdi,rsp
    0x2897614: mov    esi,0xef1e2348
    0x2897619: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x289761e: lea    r14,[rsp+0x8]
    0x2897623: mov    rdi,r14
    0x2897626: mov    rsi,rbx
    0x2897629: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x289762e: mov    rdi,QWORD PTR [rsp]
    0x2897632: mov    rsi,r14
    0x2897635: mov    edx,ebp
    0x2897637: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x289763c: add    rsp,0x10
    0x2897640: pop    rbx
    0x2897641: pop    r14
    0x2897643: pop    rbp
    0x2897644: ret
    */
    ::xp2::unimplemented(0x28975e0);
}

// XP2 pending 0x28976c0
void Record::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    /* XP2 assembly
    0x28976c0: push   rbp
    0x28976c1: push   r14
    0x28976c3: push   rbx
    0x28976c4: sub    rsp,0x10
    0x28976c8: mov    r14d,edx
    0x28976cb: mov    ebp,esi
    0x28976cd: mov    rbx,rdi
    0x28976d0: lea    rdi,[rbx+0x538]
    0x28976d7: call   1ef4b90 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>::edit()@plt>
    0x28976dc: mov    rdi,rax
    0x28976df: mov    esi,ebp
    0x28976e1: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x28976e6: mov    DWORD PTR [rax],r14d
    0x28976e9: mov    rdi,rsp
    0x28976ec: mov    esi,0xef1e2348
    0x28976f1: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x28976f6: lea    r14,[rsp+0x8]
    0x28976fb: mov    rdi,r14
    0x28976fe: mov    rsi,rbx
    0x2897701: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2897706: mov    rdi,QWORD PTR [rsp]
    0x289770a: mov    rsi,r14
    0x289770d: mov    edx,ebp
    0x289770f: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2897714: add    rsp,0x10
    0x2897718: pop    rbx
    0x2897719: pop    r14
    0x289771b: pop    rbp
    0x289771c: ret
    */
    ::xp2::unimplemented(0x28976c0);
}

// XP2 pending 0x2898500
bool Record::RestoreVisualState() {
    /* XP2 assembly
    0x2898500: push   rbp
    0x2898501: push   r15
    0x2898503: push   r14
    0x2898505: push   rbx
    0x2898506: sub    rsp,0x18
    0x289850a: mov    r14,rdi
    0x289850d: lea    rdi,[rsp+0x10]
    0x2898512: mov    esi,0xfa5b1159
    0x2898517: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x289851c: lea    rbx,[rsp+0x8]
    0x2898521: mov    rdi,rbx
    0x2898524: mov    rsi,r14
    0x2898527: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x289852c: mov    rdi,r14
    0x289852f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2898534: mov    rdi,QWORD PTR [rsp+0x10]
    0x2898539: mov    rsi,rbx
    0x289853c: mov    rdx,rax
    0x289853f: call   1f302f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&)@plt>
    0x2898544: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2898549: mov    rbx,rax
    0x289854c: mov    rdi,r14
    0x289854f: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2898554: mov    rdi,rbx
    0x2898557: mov    rsi,rax
    0x289855a: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x289855f: mov    ebx,eax
    0x2898561: test   ebx,ebx
    0x2898563: je     2898590
    0x2898565: mov    rdi,rsp
    0x2898568: mov    esi,0x1d355e83
    0x289856d: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2898572: lea    rbp,[rsp+0x8]
    0x2898577: mov    rdi,rbp
    0x289857a: mov    rsi,r14
    0x289857d: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2898582: mov    rdi,QWORD PTR [rsp]
    0x2898586: mov    rsi,rbp
    0x2898589: mov    edx,ebx
    0x289858b: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2898590: mov    rdi,r14
    0x2898593: call   1faab00 <GameCore::City::Instance::EditGrowth()@plt>
    0x2898598: mov    rdi,rax
    0x289859b: call   1ed1350 <GameCore::City::Growth::RestoreVisualState()@plt>
    0x28985a0: mov    rdi,r14
    0x28985a3: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x28985a8: mov    rbx,rax
    0x28985ab: mov    rdi,rbx
    0x28985ae: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x28985b3: mov    rbp,rax
    0x28985b6: mov    rdi,rbx
    0x28985b9: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28985be: mov    r15b,0x1
    0x28985c1: cmp    rbp,rax
    0x28985c4: jne    28985e1
    0x28985c6: jmp    28985fe
    0x28985c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x28985d0: add    rbp,0x4
    0x28985d4: mov    rdi,rbx
    0x28985d7: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28985dc: cmp    rbp,rax
    0x28985df: je     28985fe
    0x28985e1: mov    esi,DWORD PTR [rbp+0x0]
    0x28985e4: mov    rdi,rbx
    0x28985e7: call   1eeb780 <GameCore::City::Districts::EditDistrictByID(unsigned int)@plt>
    0x28985ec: test   rax,rax
    0x28985ef: je     28985d0
    0x28985f1: mov    rdi,rax
    0x28985f4: call   1efea00 <GameCore::District::Instance::RestoreVisualState()@plt>
    0x28985f9: and    r15b,al
    0x28985fc: jmp    28985d0
    0x28985fe: mov    rdi,r14
    0x2898601: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x2898606: mov    rdi,rax
    0x2898609: call   1f7a680 <GameCore::City::BuildQueue::RestoreVisualState()@plt>
    0x289860e: mov    rdi,r14
    0x2898611: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x2898616: mov    rdi,rax
    0x2898619: call   1f643a0 <GameCore::City::Buildings::RestoreVisualState()@plt>
    0x289861e: and    r15b,0x1
    0x2898622: mov    eax,r15d
    0x2898625: add    rsp,0x18
    0x2898629: pop    rbx
    0x289862a: pop    r14
    0x289862c: pop    r15
    0x289862e: pop    rbp
    0x289862f: ret
    */
    ::xp2::unimplemented(0x2898500);
}

// XP2 pending 0x2898630
bool Record::RestoreVisibility() {
    /* XP2 assembly
    0x2898630: push   rbp
    0x2898631: push   r15
    0x2898633: push   r14
    0x2898635: push   rbx
    0x2898636: sub    rsp,0x18
    0x289863a: mov    r14,rdi
    0x289863d: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2898642: mov    rbx,rax
    0x2898645: mov    rdi,r14
    0x2898648: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x289864d: mov    rdi,rbx
    0x2898650: mov    rsi,rax
    0x2898653: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2898658: mov    ebx,eax
    0x289865a: lea    rdi,[rsp+0x8]
    0x289865f: mov    esi,0x1d355e83
    0x2898664: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2898669: lea    rbp,[rsp+0x10]
    0x289866e: mov    rdi,rbp
    0x2898671: mov    rsi,r14
    0x2898674: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2898679: mov    rdi,QWORD PTR [rsp+0x8]
    0x289867e: mov    rsi,rbp
    0x2898681: mov    edx,ebx
    0x2898683: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2898688: mov    rdi,r14
    0x289868b: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2898690: mov    rbx,rax
    0x2898693: mov    rdi,rbx
    0x2898696: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x289869b: mov    rbp,rax
    0x289869e: mov    rdi,rbx
    0x28986a1: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28986a6: mov    r15b,0x1
    0x28986a9: cmp    rbp,rax
    0x28986ac: jne    28986c1
    0x28986ae: jmp    28986de
    0x28986b0: add    rbp,0x4
    0x28986b4: mov    rdi,rbx
    0x28986b7: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x28986bc: cmp    rbp,rax
    0x28986bf: je     28986de
    0x28986c1: mov    esi,DWORD PTR [rbp+0x0]
    0x28986c4: mov    rdi,rbx
    0x28986c7: call   1eeb780 <GameCore::City::Districts::EditDistrictByID(unsigned int)@plt>
    0x28986cc: test   rax,rax
    0x28986cf: je     28986b0
    0x28986d1: mov    rdi,rax
    0x28986d4: call   1f69450 <GameCore::District::Instance::RestoreVisibility()@plt>
    0x28986d9: and    r15b,al
    0x28986dc: jmp    28986b0
    0x28986de: mov    rdi,r14
    0x28986e1: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28986e6: mov    rdi,rax
    0x28986e9: call   1ea6a50 <GameCore::City::BuildQueue::RestoreVisibility()@plt>
    0x28986ee: mov    rdi,r14
    0x28986f1: call   1e85bc0 <GameCore::City::Instance::EditBuildings()@plt>
    0x28986f6: mov    rdi,rax
    0x28986f9: call   1e5f380 <GameCore::City::Buildings::RestoreVisibility()@plt>
    0x28986fe: and    r15b,0x1
    0x2898702: mov    eax,r15d
    0x2898705: add    rsp,0x18
    0x2898709: pop    rbx
    0x289870a: pop    r14
    0x289870c: pop    r15
    0x289870e: pop    rbp
    0x289870f: ret
    */
    ::xp2::unimplemented(0x2898630);
}

// XP2 pending 0x2898780
void Record::PostAutoArchiveCreate() {
    /* XP2 assembly
    0x2898780: push   r15
    0x2898782: push   r14
    0x2898784: push   rbx
    0x2898785: sub    rsp,0x10
    0x2898789: mov    rbx,rdi
    0x289878c: lea    r14,[rbx+0x8]
    0x2898790: lea    r15,[rsp+0x8]
    0x2898795: mov    rdi,r15
    0x2898798: mov    rsi,rbx
    0x289879b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28987a0: mov    rdi,r15
    0x28987a3: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x28987a8: mov    rdi,r14
    0x28987ab: mov    rsi,rax
    0x28987ae: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x28987b3: mov    edi,DWORD PTR [rbx+0xe0]
    0x28987b9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28987be: mov    rdi,rax
    0x28987c1: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x28987c6: mov    esi,DWORD PTR [rbx+0x258]
    0x28987cc: mov    rdi,rax
    0x28987cf: call   1e4b630 <GameCore::AI::CityManager::Find(unsigned int)@plt>
    0x28987d4: mov    QWORD PTR [rbx+0x1958],rax
    0x28987db: test   rax,rax
    0x28987de: je     28987e7
    0x28987e0: mov    QWORD PTR [rax+0x98],rbx
    0x28987e7: add    rsp,0x10
    0x28987eb: pop    rbx
    0x28987ec: pop    r14
    0x28987ee: pop    r15
    0x28987f0: ret
    */
    ::xp2::unimplemented(0x2898780);
}

// XP2 pending 0x28bcfb0
::xp2::Type<"FAutoArchive"> & Record::GetAutoArchive() {
    /* XP2 assembly
    0x28bcfb0: lea    rax,[rdi+0x8]
    0x28bcfb4: ret
    */
    ::xp2::unimplemented(0x28bcfb0);
}

// XP2 pending 0x2718770
Record::BuildingYields::~BuildingYields() {
    /* XP2 assembly
    0x2718770: add    rdi,0x8
    0x2718774: jmp    1fa1050 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    */
    ::xp2::unimplemented(0x2718770);
}

// XP2 pending 0x271bc90
Record::BuildingYields & Record::BuildingYields::Assign(const Record::BuildingYields &) {
    /* XP2 assembly
    0x271bc90: push   rbx
    0x271bc91: mov    rbx,rdi
    0x271bc94: mov    eax,DWORD PTR [rsi]
    0x271bc96: mov    DWORD PTR [rbx],eax
    0x271bc98: lea    rdi,[rbx+0x8]
    0x271bc9c: add    rsi,0x8
    0x271bca0: call   1ec6b90 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x271bca5: mov    rax,rbx
    0x271bca8: pop    rbx
    0x271bca9: ret
    */
    ::xp2::unimplemented(0x271bc90);
}

// XP2 pending 0x271bcb0
Record::BuildingYields::BuildingYields(const Record::BuildingYields &) {
    /* XP2 assembly
    0x271bcb0: mov    eax,DWORD PTR [rsi]
    0x271bcb2: mov    DWORD PTR [rdi],eax
    0x271bcb4: add    rdi,0x8
    0x271bcb8: add    rsi,0x8
    0x271bcbc: jmp    1e1b8a0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    */
    ::xp2::unimplemented(0x271bcb0);
}

// XP2 pending 0x28b8980
Record::BuildingYields::BuildingYields() {
    /* XP2 assembly
    0x28b8980: add    rdi,0x8
    0x28b8984: jmp    1f4cf00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    */
    ::xp2::unimplemented(0x28b8980);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x263d9b0
World::PlacementParameters::PlacementParameters() {
    /* XP2 assembly
    0x263d9b0: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    ::xp2::unimplemented(0x263d9b0);
}

// XP2 pending 0x28bcf00
World::PlacementParameters::PlacementParameters(const GameCore::PlotCoord & kWhere) {
    /* XP2 assembly
    0x28bcf00: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    ::xp2::unimplemented(0x28bcf00);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x28b2d10
GameCore::City::Resources & CityResources::Assign(const GameCore::City::Resources &) {
    /* XP2 assembly
    0x28b2d10: push   r14
    0x28b2d12: push   rbx
    0x28b2d13: push   rax
    0x28b2d14: mov    rbx,rsi
    0x28b2d17: mov    r14,rdi
    0x28b2d1a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b2d1f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x28b2d23: movups XMMWORD PTR [r14+0x8],xmm0
    0x28b2d28: lea    rdi,[r14+0x18]
    0x28b2d2c: lea    rsi,[rbx+0x18]
    0x28b2d30: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d35: lea    rdi,[r14+0x30]
    0x28b2d39: lea    rsi,[rbx+0x30]
    0x28b2d3d: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d42: lea    rdi,[r14+0x48]
    0x28b2d46: lea    rsi,[rbx+0x48]
    0x28b2d4a: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x28b2d4f: lea    rdi,[r14+0x68]
    0x28b2d53: add    rbx,0x68
    0x28b2d57: mov    rsi,rbx
    0x28b2d5a: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x28b2d5f: mov    rax,r14
    0x28b2d62: add    rsp,0x8
    0x28b2d66: pop    rbx
    0x28b2d67: pop    r14
    0x28b2d69: ret
    */
    ::xp2::unimplemented(0x28b2d10);
}

// XP2 pending 0x28c6740
void CityResources::Destruct() {
    /* XP2 assembly
    0x28c6740: push   rbx
    0x28c6741: mov    rbx,rdi
    0x28c6744: lea    rdi,[rbx+0x68]
    0x28c6748: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x28c674d: lea    rdi,[rbx+0x48]
    0x28c6751: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x28c6756: lea    rdi,[rbx+0x30]
    0x28c675a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28c675f: lea    rdi,[rbx+0x18]
    0x28c6763: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28c6768: mov    rdi,rbx
    0x28c676b: pop    rbx
    0x28c676c: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x28c6740);
}

// XP2 pending 0x28c6a40
void CityResources::GetLocalResourceTypes(::xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & resourceCounts, bool improved) const {
    /* XP2 assembly
    0x28c6a40: push   rbp
    0x28c6a41: push   r15
    0x28c6a43: push   r14
    0x28c6a45: push   r13
    0x28c6a47: push   r12
    0x28c6a49: push   rbx
    0x28c6a4a: sub    rsp,0x28
    0x28c6a4e: mov    DWORD PTR [rsp+0x10],edx
    0x28c6a52: mov    r14,rdi
    0x28c6a55: mov    QWORD PTR [rsp+0x8],rsi
    0x28c6a5a: mov    rdi,rsi
    0x28c6a5d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x28c6a62: mov    ebx,eax
    0x28c6a64: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x28c6a69: mov    rdi,rax
    0x28c6a6c: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x28c6a71: cmp    ebx,eax
    0x28c6a73: jne    28c6bac
    0x28c6a79: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x28c6a7e: mov    rdi,rax
    0x28c6a81: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x28c6a86: mov    DWORD PTR [rsp+0x14],0x0
    0x28c6a8e: lea    rdx,[rsp+0x14]
    0x28c6a93: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c6a98: mov    esi,eax
    0x28c6a9a: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x28c6a9f: mov    rdi,r14
    0x28c6aa2: call   1e2b310 <GameCore::City::Resources::GetCity() const@plt>
    0x28c6aa7: mov    rdi,rax
    0x28c6aaa: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28c6aaf: mov    edi,eax
    0x28c6ab1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28c6ab6: mov    QWORD PTR [rsp+0x18],rax
    0x28c6abb: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x28c6ac0: mov    r13d,eax
    0x28c6ac3: test   r13d,r13d
    0x28c6ac6: jle    28c6bac
    0x28c6acc: xor    ebx,ebx
    0x28c6ace: xchg   ax,ax
    0x28c6ad0: mov    rdi,r14
    0x28c6ad3: call   1e8da00 <GameCore::ParentPtr<GameCore::City::Instance>::get() const@plt>
    0x28c6ad8: mov    rdi,rax
    0x28c6adb: mov    esi,ebx
    0x28c6add: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x28c6ae2: mov    r15,rax
    0x28c6ae5: test   r15,r15
    0x28c6ae8: je     28c6ba0
    0x28c6aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28c6af3: mov    rdi,rax
    0x28c6af6: call   1eb30d0 <GameCore::Map::Instance::GetCityPlots() const@plt>
    0x28c6afb: mov    rbp,rax
    0x28c6afe: lea    r12,[rsp+0x20]
    0x28c6b03: mov    rdi,r12
    0x28c6b06: mov    rsi,r15
    0x28c6b09: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28c6b0e: mov    rdi,rbp
    0x28c6b11: mov    rsi,r12
    0x28c6b14: call   1ef1b50 <GameCore::Map::CityPlots::GetWorkingCity(GameCore::PlotCoord) const@plt>
    0x28c6b19: test   rax,rax
    0x28c6b1c: je     28c6ba0
    0x28c6b22: mov    rdi,rax
    0x28c6b25: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x28c6b2a: mov    ebp,eax
    0x28c6b2c: mov    rdi,r14
    0x28c6b2f: call   1e2b310 <GameCore::City::Resources::GetCity() const@plt>
    0x28c6b34: mov    rdi,rax
    0x28c6b37: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x28c6b3c: cmp    ebp,eax
    0x28c6b3e: jne    28c6ba0
    0x28c6b40: mov    rdi,QWORD PTR [rsp+0x18]
    0x28c6b45: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x28c6b4a: mov    rbp,rax
    0x28c6b4d: mov    rdi,r15
    0x28c6b50: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x28c6b55: mov    rdi,rbp
    0x28c6b58: mov    esi,eax
    0x28c6b5a: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x28c6b5f: mov    r12d,eax
    0x28c6b62: cmp    r12d,0xffffffff
    0x28c6b66: je     28c6ba0
    0x28c6b68: cmp    BYTE PTR [rsp+0x10],0x0
    0x28c6b6d: je     28c6b88
    0x28c6b6f: mov    rdi,r15
    0x28c6b72: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x28c6b77: cmp    eax,0xffffffff
    0x28c6b7a: je     28c6ba0
    0x28c6b7c: mov    rdi,r15
    0x28c6b7f: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x28c6b84: test   al,al
    0x28c6b86: jne    28c6ba0
    0x28c6b88: movsxd rsi,r12d
    0x28c6b8b: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c6b90: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x28c6b95: add    DWORD PTR [rax],0x1
    0x28c6b98: nop    DWORD PTR [rax+rax*1+0x0]
    0x28c6ba0: add    ebx,0x1
    0x28c6ba3: cmp    r13d,ebx
    0x28c6ba6: jne    28c6ad0
    0x28c6bac: add    rsp,0x28
    0x28c6bb0: pop    rbx
    0x28c6bb1: pop    r12
    0x28c6bb3: pop    r13
    0x28c6bb5: pop    r14
    0x28c6bb7: pop    r15
    0x28c6bb9: pop    rbp
    0x28c6bba: ret
    */
    ::xp2::unimplemented(0x28c6a40);
}

// XP2 pending 0x28c6d10
::xp2::Type<"AutoVariableString"> CityResources::toString() const {
    /* XP2 assembly
    0x28c6d10: push   r14
    0x28c6d12: push   rbx
    0x28c6d13: push   rax
    0x28c6d14: mov    rbx,rdi
    0x28c6d17: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c6d1c: lea    rsi,[rip+0x53602f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28c6d23: mov    rdi,rbx
    0x28c6d26: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28c6d2b: mov    rax,rbx
    0x28c6d2e: add    rsp,0x8
    0x28c6d32: pop    rbx
    0x28c6d33: pop    r14
    0x28c6d35: ret
    0x28c6d36: mov    r14,rax
    0x28c6d39: mov    rdi,rbx
    0x28c6d3c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c6d41: mov    rdi,r14
    0x28c6d44: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28c6d10);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x2426880
void Plot::Construct(const GameCore::Map::Plot::CityAttributes &) {
    /* XP2 assembly
    0x2426880: push   r14
    0x2426882: push   rbx
    0x2426883: push   rax
    0x2426884: mov    r14,rsi
    0x2426887: mov    rbx,rdi
    0x242688a: call   1e14550 <GameCore::Map::Plot::ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes const&)@plt>
    0x242688f: mov    rax,QWORD PTR [rip+0x16f5a82]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x2426896: add    rax,0x10
    0x242689a: mov    QWORD PTR [rbx],rax
    0x242689d: mov    rax,QWORD PTR [r14+0x18]
    0x24268a1: mov    QWORD PTR [rbx+0x18],rax
    0x24268a5: movups xmm0,XMMWORD PTR [r14+0x8]
    0x24268aa: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24268ae: add    rsp,0x8
    0x24268b2: pop    rbx
    0x24268b3: pop    r14
    0x24268b5: ret
    */
    ::xp2::unimplemented(0x2426880);
}

// XP2 pending 0x27bbae0
void Plot::Construct(GameCore::Map::Plot::CityAttributes &&) {
    /* XP2 assembly
    0x27bbae0: push   r14
    0x27bbae2: push   rbx
    0x27bbae3: push   rax
    0x27bbae4: mov    r14,rsi
    0x27bbae7: mov    rbx,rdi
    0x27bbaea: call   1e92e20 <GameCore::Map::Plot::ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes&&)@plt>
    0x27bbaef: mov    rax,QWORD PTR [rip+0x1360822]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x27bbaf6: add    rax,0x10
    0x27bbafa: mov    QWORD PTR [rbx],rax
    0x27bbafd: mov    rax,QWORD PTR [r14+0x18]
    0x27bbb01: mov    QWORD PTR [rbx+0x18],rax
    0x27bbb05: movups xmm0,XMMWORD PTR [r14+0x8]
    0x27bbb0a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x27bbb0e: add    rsp,0x8
    0x27bbb12: pop    rbx
    0x27bbb13: pop    r14
    0x27bbb15: ret
    */
    ::xp2::unimplemented(0x27bbae0);
}

// XP2 pending 0x27bbbf0
void Plot::Construct() {
    /* XP2 assembly
    0x27bbbf0: push   rbx
    0x27bbbf1: mov    rbx,rdi
    0x27bbbf4: call   1f622a0 <GameCore::Map::Plot::ICityAttributes::ICityAttributes()@plt>
    0x27bbbf9: mov    rax,QWORD PTR [rip+0x1360718]        # 3b1c318 <vtable for GameCore::Map::Plot::CityAttributes+0x39fc8>
    0x27bbc00: add    rax,0x10
    0x27bbc04: mov    QWORD PTR [rbx],rax
    0x27bbc07: mov    rdi,rbx
    0x27bbc0a: pop    rbx
    0x27bbc0b: jmp    1ed53f0 <GameCore::Map::Plot::CityAttributes::Initialize()@plt>
    */
    ::xp2::unimplemented(0x27bbbf0);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x2882f80
void ExpelOptions::Destruct() {
    /* XP2 assembly
    0x2882f80: push   rbx
    0x2882f81: mov    rbx,rdi
    0x2882f84: lea    rdi,[rbx+0x30]
    0x2882f88: call   1e45d90 <std::__1::function<bool (GameCore::Rules::Placement::ExpelOptions*, GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2882f8d: mov    rdi,rbx
    0x2882f90: pop    rbx
    0x2882f91: jmp    1e27bc0 <std::__1::function<GameCore::Rules::Placement::ExpelOptions::FailureAction (GameCore::Unit::Instance*, GameCore::PlotCoord, GameCore::Rules::Placement::ExpelOptions*)>::~function()@plt>
    */
    ::xp2::unimplemented(0x2882f80);
}

} // namespace c6::found_city

namespace c6::found_city {

// XP2 pending 0x2d9e140
GameCore::UnitOperationTypes FoundCity::GetOperationType() {
    /* XP2 assembly
    0x2d9e140: push   r14
    0x2d9e142: push   rbx
    0x2d9e143: push   rax
    0x2d9e144: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9e149: mov    rbx,rax
    0x2d9e14c: mov    rax,QWORD PTR [rbx]
    0x2d9e14f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9e156: call   1e2c6f0 <GameCore::Unit::Operations::FoundCity::GetOperationHash()@plt>
    0x2d9e15b: mov    rdi,rbx
    0x2d9e15e: mov    esi,eax
    0x2d9e160: mov    rax,r14
    0x2d9e163: add    rsp,0x8
    0x2d9e167: pop    rbx
    0x2d9e168: pop    r14
    0x2d9e16a: jmp    rax
    */
    ::xp2::unimplemented(0x2d9e140);
}

// XP2 pending 0x2d9e6f0
bool FoundCity::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2d9e6f0: push   r15
    0x2d9e6f2: push   r14
    0x2d9e6f4: push   rbx
    0x2d9e6f5: sub    rsp,0x20
    0x2d9e6f9: mov    r14,rsi
    0x2d9e6fc: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9e701: mov    rcx,QWORD PTR [rax]
    0x2d9e704: mov    esi,0x5733ac6c
    0x2d9e709: mov    rdi,rax
    0x2d9e70c: call   QWORD PTR [rcx+0x98]
    0x2d9e712: mov    rbx,rax
    0x2d9e715: test   rbx,rbx
    0x2d9e718: je     2d9e777
    0x2d9e71a: mov    rdi,rbx
    0x2d9e71d: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2d9e722: mov    DWORD PTR [r14],eax
    0x2d9e725: mov    rax,QWORD PTR [rbx]
    0x2d9e728: mov    r15,rsp
    0x2d9e72b: mov    rdi,r15
    0x2d9e72e: mov    rsi,rbx
    0x2d9e731: call   QWORD PTR [rax+0x80]
    0x2d9e737: mov    rax,QWORD PTR [rsp]
    0x2d9e73b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2d9e740: xorps  xmm0,xmm0
    0x2d9e743: movaps XMMWORD PTR [rsp],xmm0
    0x2d9e747: mov    rdx,QWORD PTR [r14+0x8]
    0x2d9e74b: mov    QWORD PTR [rsp+0x10],rdx
    0x2d9e750: mov    QWORD PTR [r14+0x8],rax
    0x2d9e754: mov    rax,QWORD PTR [r14+0x10]
    0x2d9e758: mov    QWORD PTR [rsp+0x18],rax
    0x2d9e75d: mov    QWORD PTR [r14+0x10],rcx
    0x2d9e761: lea    rdi,[rsp+0x10]
    0x2d9e766: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9e76b: mov    rdi,r15
    0x2d9e76e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2d9e773: mov    al,0x1
    0x2d9e775: jmp    2d9e779
    0x2d9e777: xor    eax,eax
    0x2d9e779: add    rsp,0x20
    0x2d9e77d: pop    rbx
    0x2d9e77e: pop    r14
    0x2d9e780: pop    r15
    0x2d9e782: ret
    */
    ::xp2::unimplemented(0x2d9e6f0);
}

// XP2 pending 0x2d9e7c0
void FoundCity::Destruct() {
    /* XP2 assembly
    0x2d9e7c0: push   rbx
    0x2d9e7c1: mov    rbx,rdi
    0x2d9e7c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9e7c9: mov    rdi,rbx
    0x2d9e7cc: pop    rbx
    0x2d9e7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d9e7c0);
}

} // namespace c6::found_city
