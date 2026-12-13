#include "c6/heroes.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/player_events.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/great_activation.hpp"
#include "c6/roster_lifetime.hpp"
#include "c6/appeal.hpp"
#include "c6/harvest.hpp"
#include "c6/city_transfer.hpp"
#include "c6/district_placement.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/plot_views.hpp"
#include "c6/map_instance.hpp"
#include "c6/resource_effects.hpp"
#include "c6/visibility.hpp"
#include "c6/found_city_effects.hpp"
#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/formation_commands.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/roster_lifetime.hpp"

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
    effects.religion = [&](City&, Id delta) { city.faith.DoPopulationChange(delta, religions); };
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

#if 0 // XP2 scaffold
// GameCore::City::CInstance
// XP2 pending 0x286d140
GameCore::City::CInstance::~CInstance() {
    throw "TODO: reconstruct 0x286d140";
}
// XP2 pending 0x286d170
GameCore::City::CInstance::~CInstance() {
    throw "TODO: reconstruct 0x286d170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::EventManager
// XP2 pending 0x28870a0
c6::found_city::EventManager::EventManager() {
    throw "TODO: reconstruct 0x28870a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::IInstance
// XP2 pending 0x288cdc0
GameCore::City::IInstance::~IInstance() {
    throw "TODO: reconstruct 0x288cdc0";
}
// XP2 pending 0x288ce30
GameCore::City::IInstance::~IInstance() {
    throw "TODO: reconstruct 0x288ce30";
}
// XP2 pending 0x288cf10
void GameCore::City::IInstance::InitializePostLoad() {
    throw "TODO: reconstruct 0x288cf10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Instance
// XP2 pending 0x2894350
c6::found_city::Record::~Record() {
    throw "TODO: reconstruct 0x2894350";
}
// XP2 pending 0x2894370
bool c6::found_city::Record::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2894370";
}
// XP2 pending 0x2894380
bool c6::found_city::Record::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2894380";
}
// XP2 pending 0x2894b30
const char * c6::found_city::Record::GetName() const {
    throw "TODO: reconstruct 0x2894b30";
}
// XP2 pending 0x2894b40
const GameCore::LocalizationString & c6::found_city::Record::GetLocalizedName() const {
    throw "TODO: reconstruct 0x2894b40";
}
// XP2 pending 0x2894c30
void c6::found_city::Record::SetLocalizedName(const GameCore::LocalizationString & szName) {
    throw "TODO: reconstruct 0x2894c30";
}
// XP2 pending 0x2898500
bool c6::found_city::Record::RestoreVisualState() {
    throw "TODO: reconstruct 0x2898500";
}
// XP2 pending 0x2898630
bool c6::found_city::Record::RestoreVisibility() {
    throw "TODO: reconstruct 0x2898630";
}
// XP2 pending 0x2897460
void c6::found_city::Record::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    throw "TODO: reconstruct 0x2897460";
}
// XP2 pending 0x21d5240
int c6::found_city::Record::GetYieldModifier(GameCore::YieldTypes eYield) const {
    throw "TODO: reconstruct 0x21d5240";
}
// XP2 pending 0x2897520
void c6::found_city::Record::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    throw "TODO: reconstruct 0x2897520";
}
// XP2 pending 0x28975e0
void c6::found_city::Record::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    throw "TODO: reconstruct 0x28975e0";
}
// XP2 pending 0x28976c0
void c6::found_city::Record::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    throw "TODO: reconstruct 0x28976c0";
}
// XP2 pending 0x2422c30
void c6::found_city::Record::ChangeMaxUnitLevel(int iDelta) {
    throw "TODO: reconstruct 0x2422c30";
}
// XP2 pending 0x21274c0
GameCore::AI::CityBuild & c6::found_city::Record::EditCityBuildAI() {
    throw "TODO: reconstruct 0x21274c0";
}
// XP2 pending 0x1fcd170
const GameCore::AI::CityBuild & c6::found_city::Record::GetCityBuildAI() const {
    throw "TODO: reconstruct 0x1fcd170";
}
// XP2 pending 0x2717930
bool c6::found_city::Record::HasCityBuildAI() const {
    throw "TODO: reconstruct 0x2717930";
}
// XP2 pending 0x1fe4b70
void c6::found_city::Record::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    throw "TODO: reconstruct 0x1fe4b70";
}
// XP2 pending 0x20214b0
GameCore::IDType c6::found_city::Record::GetAiController() const {
    throw "TODO: reconstruct 0x20214b0";
}
// XP2 pending 0x28bcfb0
FAutoArchive & c6::found_city::Record::GetAutoArchive() {
    throw "TODO: reconstruct 0x28bcfb0";
}
// XP2 pending 0x2898780
void c6::found_city::Record::PostAutoArchiveCreate() {
    throw "TODO: reconstruct 0x2898780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Placement::Parameters
// XP2 pending 0x263d9b0
GameCore::City::Placement::Parameters::Parameters() {
    throw "TODO: reconstruct 0x263d9b0";
}
// XP2 pending 0x28bcf00
GameCore::City::Placement::Parameters::Parameters(const GameCore::PlotCoord & kWhere) {
    throw "TODO: reconstruct 0x28bcf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Resources
// XP2 pending 0x28b2d10
GameCore::City::Resources & c6::found_city::CityResources::operator=(const GameCore::City::Resources &) {
    throw "TODO: reconstruct 0x28b2d10";
}
// XP2 pending 0x28c6740
c6::found_city::CityResources::~CityResources() {
    throw "TODO: reconstruct 0x28c6740";
}
// XP2 pending 0x28c6a40
void c6::found_city::CityResources::GetLocalResourceTypes(Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const {
    throw "TODO: reconstruct 0x28c6a40";
}
// XP2 pending 0x28c6d10
AutoVariableString c6::found_city::CityResources::toString() const {
    throw "TODO: reconstruct 0x28c6d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Placement::ExpelOptions
// XP2 pending 0x2882f80
c6::found_city::ExpelOptions::~ExpelOptions() {
    throw "TODO: reconstruct 0x2882f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::FoundCity
// XP2 pending 0x2d9e7c0
c6::found_city::FoundCity::~FoundCity() {
    throw "TODO: reconstruct 0x2d9e7c0";
}
// XP2 pending 0x2d9e140
GameCore::UnitOperationTypes c6::found_city::FoundCity::GetOperationType() {
    throw "TODO: reconstruct 0x2d9e140";
}
// XP2 pending 0x2d9e6f0
bool c6::found_city::FoundCity::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    throw "TODO: reconstruct 0x2d9e6f0";
}
#endif // XP2 scaffold
