#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Effects/Resources.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Validation.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::FoundCity {
namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(std::int64_t{a} + b);
}

} // namespace

}

namespace GameCore::City {

// The single message handle unsubscribes on destruction.
// Linux XP2 RVA 0x28870b0
EventManager::~EventManager() { Uninitialize(); }

// Linux XP2 RVA 0x28870c0
void EventManager::Initialize(Instance& city, GameCore::Game::Signals& signals) {
    parent = &city;
    auto next = signals.resource_traded.Subscribe([this](Simulation::FoundCity::Id type, Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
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
void EventManager::OnResourceTraded(Simulation::FoundCity::Id, const Simulation::WorkerCityID&, const Simulation::WorkerCityID&) {}

} // namespace GameCore::City

namespace Simulation::FoundCity {

// Linux XP2 RVA 0x288cb70
IInstance::IInstance() : key{0, UINT32_MAX}, identity{city, 0, PlotCoord::Default(), 0, 0, 0} {}

// Linux XP2 RVA 0x286d0b0
CInstance::CInstance() { queue.effects.delayed_death = false; }

}

namespace GameCore::City {

// Linux XP2 RVA 0x28c66b0
Resources::Resources(const Simulation::WorkerCityID& key, const std::optional<Simulation::CityYields>& yields)
    : city(key), rates(yields) {}

// Linux XP2 RVA 0x1fe4890
BuildQueue& Instance::EditBuildQueue() { MarkEdited(&queue); return queue; }

// Linux XP2 RVA 0x24200c0
Simulation::FoundCity::CityDistricts& Instance::EditDistricts() { MarkEdited(&districts); return districts; }

// Linux XP2 RVA 0x2898730
Simulation::DistrictWork* Instance::EditDistrict() {
    auto* roster = EditDistricts().production;
    return roster ? roster->EditDistrictAt(GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x2420430
Religion& Instance::EditReligion() { MarkEdited(&faith); return faith; }

// Linux XP2 RVA 0x2420510
Trade& Instance::EditTrade() { MarkEdited(&trade); return trade; }

// Linux XP2 RVA 0x2428490
CulturalIdentity& Instance::EditCulturalIdentity() { return identity; }

// Linux XP2 RVA 0x242b310
Power& Instance::EditPower() { MarkEdited(&turn.power); return turn.power; }

} // namespace GameCore::City

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2bf1080
void ExpelOptions::SetExpeller(GameCore::Player::ComponentID target) { expeller = target; }

// Linux XP2 RVA 0x2bf1090
void ExpelOptions::SetFailureAction(Simulation::FoundCity::Id action) { mode = action; }

} // namespace GameCore::Rules::Placement

namespace GameCore::City {

// Local convenience for standalone callers that supply a pre-initialized city.
Instance::Instance(Simulation::WorkerCityID key, const GameCore::Player::Religion& player, GameCore::Game::Signals* signals)
    : Instance(key, player, Simulation::FoundCity::CityConstruction{}) {
    identity.original_owner = identity.owner_before_occupation = identity.liberator = -1;
    transfer = Simulation::Initialization::none;
    founded = -1;
    max_unit_level = 2;
    turn.combat.attacks_per_turn = 1;
    settler_consume_pop = has_city_build_ai = true;
    citizens.focus.clear();
    citizens.plots.clear();
    if (signals) events.Initialize(*this, *signals);
}

} // namespace GameCore::City

namespace Simulation::FoundCity {

CityArchive::CityArchive(GameCore::City::Instance& owner, ArchiveSync* sync)
    : FAutoArchive(&owner, "City", sync), identity(owner.identity.archive) {}

void CityArchive::ReleasePowerAndIdentity() noexcept {
    if (!variables.empty() && variables.back().name == "m_kPower") ReleaseLast();
    identity.Close();
}

CityArchive::~CityArchive() { ReleasePowerAndIdentity(); }

}

namespace GameCore::City {

void Instance::MarkEdited(const void* field) {
    auto it = std::ranges::find(archive.variables, field, &FAutoArchive::Variable::value);
    if (it != archive.variables.end()) it->dirty = true;
}

bool Instance::ResetArchiveVariable(std::string_view name, Simulation::GoldResetScalars tail) {
    const auto field = std::ranges::find(archive.variables, name, &FAutoArchive::Variable::name);
    if (field == archive.variables.end() || field->value != &gold) return false;
    gold.Reset(tail);
    return true;
}

// Borrow the slot key for local child views until SetComponentID publishes
// the archive ID. The registration sequence includes both base classes.
// Linux XP2 RVA 0x2892010
Instance::Instance(Simulation::WorkerCityID key, const GameCore::Player::Religion& player, const Simulation::FoundCity::CityConstruction& context)
    : view{city, player, Simulation::Initialization::invalid}, has_city_build_ai(false),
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
        yields.emplace(Simulation::CityYields{city, citizens, queue, *rules, plot_state});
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
    EditTrade().Initialize(key, Simulation::FoundCity::Id(context.yield_count));
    EditCitizens().Initialize(this, context.yield_count);
    EditCulture().Initialize(*this);
    identity.culture_citizens_per_work = &turn.culture.citizens_per_work;
    EditResources().Initialize(*this, world ? std::span<const GameCore::Map::Plot::CityAttributes>(world->plots) : std::span<const GameCore::Map::Plot::CityAttributes>{});
    EditBuildQueue().Initialize(*this, rules ? static_cast<Simulation::PurchaseYield>(rules->defs.types.production)
                                             : Simulation::PurchaseYield::production, sizes);
    EditBuildings().Initialize(*this, sizes.buildings, context.prerequisites);
    EditReligion().Initialize(view);
    EditCulturalIdentity().Initialize(context.loyalty);
    EditPower().Initialize(*this);
    SubscribeToSignals(signals);
    archive.getHeader().SetPriority(2);
    archive.debug_full_payload_delta_union = true;
}

// Unpublished load nodes and standalone records can also leave scope. Only
// disconnect weak signal handles here. ReleaseCity runs live game callbacks.
Instance::~Instance() { UnsubscribeFromSignals(true); }

// Linux XP2 RVA 0x28939b0
void Instance::SubscribeToSignals(GameCore::Game::Signals* signals) {
    if (!signals) return;
    auto* world = districts.world;
    if (!world) throw std::logic_error("city signals require a city world");
    // A local rebind retires the previous weak handles. XP2 normally
    // subscribes once at construction, with both handles empty.
    auto token = signals->gave_influence_token.Subscribe(
        [this, world, signals](Simulation::FoundCity::Id sender, Simulation::FoundCity::Id recipient, Simulation::FoundCity::Id delta, Simulation::FoundCity::Id, bool) {
            if (signals->envoys) signals->envoys->OnCityToken(*world, *this, sender, recipient, delta);
        });
    if (subscriptions[0]) subscriptions[0]();
    subscriptions[0] = std::move(token);
    auto activated = signals->great_person_activated.Subscribe([this, world](const GameCore::Unit::Instance* unit, Simulation::FoundCity::Id person) {
        Simulation::GreatPeople::ActivationCity{*this}.OnActivation(*world, unit, person);
    });
    if (subscriptions[1]) subscriptions[1]();
    subscriptions[1] = std::move(activated);
}

// Linux XP2 RVA 0x241ff00
Buildings& Instance::EditBuildings() { MarkEdited(&buildings); return buildings; }

// Linux XP2 RVA 0x241f8b0
Culture& Instance::EditCulture() { MarkEdited(&turn.culture); return turn.culture; }

// Linux XP2 RVA 0x2819910
Citizens& Instance::EditCitizens() { MarkEdited(&citizens); return citizens; }

} // namespace GameCore::City

namespace Simulation::FoundCity {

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
const GameCore::Map::IInstance::Plot* CityHexspace::GetPlotFromCenterLocation(const GameCore::Map::IInstance& map, PlotCoord center, Id index) {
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
const GameCore::Map::IInstance::Plot* CityHexspace::GetPlotFromCityIndex(const GameCore::Map::IInstance& map, const GameCore::City::Instance& city, Id index) {
    return GetPlotFromCenterLocation(map, city.GetLocation(), index);
}

// Linux XP2 RVA 0x28c9030
Id CityHexspace::GetCityIndexFromPlot(const GameCore::Map::IInstance& map, const GameCore::City::Instance& city, PlotCoord target) {
    return GetCityIndexFromPlot(city.GetLocation(), target, map.GetGridWidth(),
        map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

// Linux XP2 RVA 0x28c90d0
Id CityHexspace::GetCityIndexFromPlot(PlotCoord center, PlotCoord target, Id width, Id height,
    bool wrap_x, bool wrap_y) {
    const Id dx = GameCore::Map::IInstance::WrapCoordDifference(target.x - center.x, width, wrap_x);
    const Id dr = GameCore::Map::IInstance::WrapCoordDifference(target.y - center.y, height, wrap_y);
    const Id dq = GameCore::Map::IInstance::WrapCoordDifference(dx + (center.y >> 1) - ((center.y + dr) >> 1), width, wrap_x);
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
Id CityHexspace::GetCityIndexFromPlot(const GameCore::Map::IInstance& map, const GameCore::City::Instance& city, const GameCore::Map::IInstance::Plot& plot) {
    return GetCityIndexFromPlot(city.GetLocation(), plot.location, map.GetGridWidth(),
        map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

// Linux XP2 RVA 0x28c94b0
const GameCore::Map::IInstance::Plot* CityHexspace::FindClosestCityPlot(const GameCore::Map::Improvement::Yields& rules, const GameCore::City::Instance& city,
    PlotCoord target) {
    if (!target.IsValid()) return nullptr;
    const auto owner = city.GetOwner();
    const auto count = static_cast<Id>(GetNumPlots());
    Id best = std::numeric_limits<Id>::max();
    const GameCore::Map::IInstance::Plot* closest = nullptr;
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

}

namespace GameCore::City {

const GameCore::Map::IInstance& Placement::Geometry() const {
    if (!grants.game.map) throw std::logic_error("founding requires a map");
    return *grants.game.map;
}

void Placement::Signal(Simulation::FoundCity::Step step, Instance* city, GameCore::Unit::Instance* unit, Simulation::FoundCity::Id plot) {
    if (step == Simulation::FoundCity::Step::delayed_death) grants.game.GetSignals().unit_destroyed.Emit(unit);
    if (dispatch) dispatch(step, city, unit, plot);
}

Simulation::WorkerInputs Placement::Workers(Instance& city) const {
    auto inputs = workers(city);
    inputs.city = city.key;
    if (inputs.yields.empty()) inputs.yields = city.citizens.focus;
    if (appeal) inputs.appeal = appeal;
    if (const auto* rules = YieldRules()) inputs.yield_rules = rules;
    return inputs;
}

const Simulation::FoundCity::Feature* Placement::Removable(const GameCore::Map::Plot::CityAttributes& plot) const {
    const auto it = features.find(plot.feature);
    if (plot.feature == -1 || it == features.end() || !it->second.removable) return nullptr;
    return &it->second;
}

const GameCore::Definition::StartEra* Placement::ConfiguredStartEra() const {
    const auto& config = grants.game.config;
    const auto it = std::ranges::find(config.start_eras, config.GetStartEra(), &GameCore::Definition::StartEra::GetEraTypeHash);
    return it == config.start_eras.end() ? nullptr : &*it;
}

const Simulation::FoundCity::Era* Placement::StartingEra() const {
    const auto& config = grants.game.config;
    const auto it = std::ranges::find(config.eras, config.start_era, &Simulation::Initialization::Era::type);
    if (it == config.eras.end()) return nullptr;
    const auto row = eras.find(static_cast<Simulation::FoundCity::Id>(it - config.eras.begin()));
    return row == eras.end() ? nullptr : &row->second;
}

// Linux XP2 RVA 0x2b2bcd0
Simulation::FoundCity::Id Placement::GetStartingCapitalPopulation() const {
    if (const auto* era = StartingEra()) return era->capital_population;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingPopulationCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd10
Simulation::FoundCity::Id Placement::GetStartingOtherPopulation() const {
    if (const auto* era = StartingEra()) return era->other_population;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingPopulationOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bd50
Simulation::FoundCity::Id Placement::GetStartingCapitalHousing() const {
    if (const auto* era = StartingEra()) return era->capital_housing;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingHousingCapital() : 1;
}

// Linux XP2 RVA 0x2b2bd90
Simulation::FoundCity::Id Placement::GetStartingOtherHousing() const {
    if (const auto* era = StartingEra()) return era->other_housing;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingHousingOtherCities() : 1;
}

// Linux XP2 RVA 0x2b2bdd0
Simulation::FoundCity::Id Placement::GetStartingCapitalAmenities() const {
    if (const auto* era = StartingEra()) return era->capital_amenities;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingAmenitiesCapital() : 0;
}

// Linux XP2 RVA 0x2b2be00
Simulation::FoundCity::Id Placement::GetStartingOtherAmenities() const {
    if (const auto* era = StartingEra()) return era->other_amenities;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetStartingAmenitiesOtherCities() : 0;
}

// Linux XP2 RVA 0x2b2be30
Simulation::FoundCity::Id Placement::GetNumTiles() const {
    if (const auto* era = StartingEra()) return era->tiles;
    const auto* row = ConfiguredStartEra();
    return row ? row->GetTiles() : 0;
}

// Linux XP2 RVA 0x28bdec0
void Instance::ChangeHousingFromStartingEraModifier(Simulation::FoundCity::Id delta) {
    auto& amount = growth.housing.starting_era;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x28bded0
void Instance::ChangeAmenitiesFromStartingEra(Simulation::FoundCity::Id delta) {
    auto& amount = growth.amenities.starting_era;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2a59a90
const Instance* Placement::GetOriginalCapitalCity(Simulation::FoundCity::Id owner) const {
    for (Simulation::FoundCity::Id id : grants.game.lists.ever_alive) {
        const auto player = players.find(id);
        if (player == players.end()) continue;
        const Instance* first = nullptr;
        for (const auto& [key, city] : player->second.cities) {
            if (city.original_capital && city.identity.original_owner == owner &&
                (!first || (key & 0xffffu) < (first->key.id & 0xffffu))) first = &city;
        }
        if (first) return first;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59ba0
Instance* Placement::EditOriginalCapitalCity(Simulation::FoundCity::Id owner) {
    for (Simulation::FoundCity::Id id : grants.game.lists.ever_alive) {
        auto player = players.find(id);
        if (player == players.end()) continue;
        for (auto& [key, city] : player->second.cities)
            if (city.original_capital && city.identity.original_owner == owner) return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28ba120
Simulation::FoundCity::Id Placement::GetGameAverageCitySize() const {
    Simulation::FoundCity::Id sum = 0, count = 0;
    for (Simulation::FoundCity::Id id : grants.game.lists.majors) {
        const auto player = players.find(id);
        if (player == players.end()) continue;
        for (const auto& [key, city] : player->second.cities) {
            sum = Simulation::FoundCity::add(sum, city.city.GetPopulation());
            ++count;
        }
    }
    return count ? sum / count : 0;
}

// Linux XP2 RVA 0x2bf1580
bool Placement::CanSetOriginalCapital(Simulation::FoundCity::Id owner) const {
    return owner != -1 && !GetOriginalCapitalCity(owner);
}

// Every same-landmass plot in range counts. A different landmass excludes
// the outermost ring only. The distance query takes the neighbor first.
const GameCore::Map::IInstance::Plot* Placement::Near(const GameCore::Map::IInstance::Plot& center, Simulation::FoundCity::Id dq, Simulation::FoundCity::Id dr) const {
    const auto& map = Geometry();
    const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, minimum_range);
    if (p && plots.at(p->index).landmass != plots.at(center.index).landmass &&
        map.GetPlotDistance(p->index, center.index) >= minimum_range) return nullptr;
    return p;
}

// Linux XP2 RVA 0x2bd57d0
std::optional<Simulation::WorkerCityID> Placement::FindCityWithinMinimumDistanceToCity(
    const GameCore::Map::IInstance::Plot& center) const {
    for (auto dq = -std::int64_t{minimum_range}; dq <= minimum_range; ++dq) {
        for (auto dr = -std::int64_t{minimum_range}; dr <= minimum_range; ++dr) {
            const auto* p = Near(center, dq, dr);
            if (p && plots.at(p->index).city) return plots.at(p->index).purchased;
        }
    }
    return {};
}

// Linux XP2 RVA 0x2bd5680
void Placement::EnumerateCityMinimumDistancePlots(const Instance* city, const GameCore::Map::IInstance::Visitor& visit) const {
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
bool Placement::IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const {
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
bool Placement::IsValidFoundLocation(Simulation::FoundCity::Id owner, Simulation::PlotCoord location) const {
    return IsValidFoundLocation(owner, location.x, location.y);
}

// Linux XP2 RVA 0x28bd7a0
bool Placement::IsValidLocation(const Instance& city, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const {
    return !city.identity.location.IsValid() && IsValidFoundLocation(city.key.owner, x, y);
}

// Linux XP2 RVA 0x287fff0
Simulation::FoundCity::Id Placement::GetNumStartingPlots(const Instance* city) const {
    if (!city || city->key.owner == -1) return 0;
    const auto& slot = grants.game.config.slots.at(city->key.owner);
    const auto row = starting_tiles.find(slot.level);
    Simulation::FoundCity::Id total = row == starting_tiles.end() ? 0 : row->second;
    total = Simulation::FoundCity::add(total, players.at(city->key.owner).modified_tiles);
    return slot.IsMajor() ? Simulation::FoundCity::add(total, GetNumTiles()) : total;
}

} // namespace GameCore::City

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc8390
void CityAttributes::SetDomainValid(Simulation::FoundCity::Id mask, bool enabled) {
    valid_domains = static_cast<std::int16_t>(enabled ? valid_domains | mask : valid_domains & ~mask);
}

} // namespace GameCore::Map::Plot

namespace GameCore::City {

// Linux XP2 RVA 0x2bc9710
bool Placement::IsCoastalLand(const GameCore::Map::IInstance::Plot& p, Simulation::FoundCity::Id minimum) const {
    if (plots.at(p.index).water) return false;
    if (minimum == -1) minimum = 10; // OCEAN_MIN_WATER_SIZE
    for (Simulation::FoundCity::Id direction = 0; direction < 6; ++direction) {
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
bool Placement::IsValidForDomain(const GameCore::Map::IInstance::Plot& p, Simulation::FoundCity::Id domain) const {
    const auto& tile = plots.at(p.index);
    switch (domain) {
    case 0: return tile.water || (tile.city && IsCoastalLand(p, 1));
    case 1: case 4: return true;
    case 2: return !tile.water;
    default: return false;
    }
}

// Linux XP2 RVA 0x2a41a80
void Placement::SetValidDomains(const GameCore::Map::IInstance::Plot& p) {
    auto& tile = EditCityAttributes(p);
    tile.valid_domains = 0;
    for (Simulation::FoundCity::Id domain : {0, 2, 4, 1}) {
        if (IsValidForDomain(p, domain)) tile.SetDomainTypeValid(domain, true);
    }
}

} // namespace GameCore::City

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca7b0
bool CityAttributes::HasCityAttributes() const {
    return attributes != 0;
}

// Linux XP2 RVA 0x2bcac40
void CityAttributes::SetOwningCity(Simulation::WorkerCityID key) {
    SetPlayer(key.owner);
    SetOwningCity(key.id);
}

// Linux XP2 RVA 0x2a42610
Simulation::FoundCity::Hash CityAttributes::GetPlotYieldEffect() const {
    return yield_effect;
}

// Linux XP2 RVA 0x2a42620
void CityAttributes::SetPlotYieldEffect(Simulation::FoundCity::Hash id) {
    yield_effect = id;
}

} // namespace GameCore::Map::Plot

namespace GameCore::City {

// Linux XP2 RVA 0x2bca790
GameCore::Map::Plot::CityAttributes& Placement::EditCityAttributes(const GameCore::Map::IInstance::Plot& p) {
    auto& tile = plots.at(p.index);
    if (!tile.HasCityAttributes()) tile.attributes = Simulation::PlotViews::AllocateAttributes(*this);
    return tile;
}

// Linux XP2 RVA 0x2bca7c0
void Placement::ClearCityAttributes(const GameCore::Map::IInstance::Plot& p) {
    auto& tile = plots.at(p.index);
    Simulation::PlotViews::DeallocateAttributes(*this, tile);
    tile.InitializeCityAttributes();
    Simulation::PlotYield::Plot detached;
    auto* rules = YieldRules();
    tile.Initialize(rules ? rules->plots.at(p.index) : detached);
}

// Linux XP2 RVA 0x2a41a10
void Placement::RestoreValidDomainData() {
    for (Simulation::FoundCity::Hash i = 0; i < Geometry().GetPlotCount(); ++i) {
        const auto* plot = Geometry().GetPlot(static_cast<Simulation::FoundCity::Id>(i));
        if (plot && plots.at(i).HasCityAttributes()) SetValidDomains(*plot);
    }
}

// Linux XP2 RVA 0x2bc8db0
void Placement::SetOwner(const GameCore::Map::IInstance::Plot& p, Simulation::FoundCity::Id player, Simulation::FoundCity::Hash city) {
    if (static_cast<Simulation::FoundCity::Hash>(player) >= 65 || !grants.players.contains(player)) player = -1;
    auto& tile = plots.at(p.index);
    const auto old = tile.purchased;
    const Simulation::FoundCity::Id before = tile.owner;
    if (before == player && (player == -1 || (old ? old->id : Simulation::Initialization::none) == city)) return;
    const auto sight = [&](Simulation::FoundCity::Id owner, Simulation::FoundCity::Id delta) {
        if (owner == -1) return;
        const auto change = [&](Simulation::FoundCity::Id plot) {
            if (auto* manager = grants.game.visibility) manager->ChangeVisibilityCount(owner, plot, delta, -1, true);
            else if (visibility) visibility(owner, plot, delta);
        };
        change(p.index);
        for (Simulation::FoundCity::Id direction = 0; direction < 6; ++direction) {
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
    constexpr Simulation::WorkerCityID invalid{-1, Simulation::Initialization::none};
    grants.game.GetSignals().plot_city_ownership_changed.Emit(
        p.location, current.value_or(invalid), old.value_or(invalid));
    if (owner_signal) owner_signal(p.location, current, old);
    if (before != player) sight(player, 1);
}

} // namespace GameCore::City

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23edd30
PlotYields::PlotYields(GameCore::City::Placement& world, Simulation::FoundCity::Id plot, Simulation::WorkerCityID city, Simulation::FoundCity::Id improvement)
    : ModifierObject(0), world(world), plot(plot), city(city), improvement(improvement) {
    if (const auto* map = world.grants.game.map) data.plot = map->GetPlot(plot);
    temporary = IsTemporary();
}

// Linux XP2 RVA 0x23ee240
bool PlotYields::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ee460
bool PlotYields::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ee1e0
bool PlotYields::Equal(const ModifierObject& other) const {
    return dynamic_cast<const PlotYields*>(&other) && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x23ee350
Simulation::FoundCity::Id PlotYields::GetPlayerId() const {
    const auto* location = GetPlot();
    if (!location) return -1;
    const auto& tile = world.plots.at(location->index);
    return tile.owner == -1 ? tile.GetImprovementOwner() : tile.owner;
}

// Linux XP2 RVA 0x23ee4e0
GameCore::Player::ComponentID PlotYields::GetCityComponentId() const {
    GameCore::Player::ComponentID key{-1, 2, UINT32_MAX};
    if (const auto* location = GetPlot()) {
        if (const auto& city = world.plots.at(location->index).purchased) key.Set(city->owner, city->id);
    }
    return key;
}

// Linux XP2 RVA 0x23edec0
Simulation::Modifiers::Events::ObjectInterface* PlotYields::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    using namespace Simulation::Modifiers::Events;
    if (type == GameEffects::IPlotYieldsInterface::GetInterfaceTypeId()) return static_cast<Simulation::FoundCity::PlotYieldInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::ICityInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::CityInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && world.plot_modifiers && world.plot_modifiers->unsupported_interface)
        world.plot_modifiers->unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ee250
Simulation::Initialization::Initializer* PlotYields::EditGame() { return &world.grants.game; }

// Linux XP2 RVA 0x23ee270
const Simulation::Initialization::Initializer* PlotYields::GetGame() const { return &world.grants.game; }

// Linux XP2 RVA 0x23ee290
GameEffects::PlotYieldData& PlotYields::EditPlotYields() { return data; }

// Linux XP2 RVA 0x23ee2b0
const GameEffects::PlotYieldData& PlotYields::GetPlotYields() const { return data; }

// Linux XP2 RVA 0x23ee2d0
const GameCore::Map::IInstance::Plot* PlotYields::GetPlot() const { return data.GetPlot(); }

// Linux XP2 RVA 0x23ee300
Simulation::FoundCity::Id PlotYields::GetPlotIndex() const {
    const auto* map = GetGame()->map;
    return map ? data.GetPlotIndex(*map) : -1;
}

// Linux XP2 RVA 0x23ee400
Simulation::PlotCoord PlotYields::GetPlotLocation() const { return data.GetPlotLocation(); }

// Linux XP2 RVA 0x23ee320
GameCore::Player::Instance* PlotYields::EditPlayer() {
    const Simulation::FoundCity::Id owner = GetPlayerId();
    return owner == -1 ? nullptr : EditGame()->GetPlayerManager().EditValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee3b0
const GameCore::Player::Instance* PlotYields::GetPlayer() const {
    const Simulation::FoundCity::Id owner = GetPlayerId();
    if (owner == -1) return nullptr;
    const auto& manager = GetGame()->GetPlayerManager();
    if (static_cast<Simulation::FoundCity::Hash>(owner) > Simulation::Initialization::Initializer::scratch_id ||
        manager.GetPlayerToIndex()[owner] == -1) return nullptr;
    return manager.GetPlayer(owner);
}

} // namespace GameEffects::Objects

namespace Simulation::FoundCity {

namespace {
GameCore::City::Instance* owning_city(GameCore::City::Placement& world, GameCore::Player::ComponentID key) {
    if (!key.IsValid()) return nullptr;
    const auto owner = world.players.find(key.GetOwner());
    if (owner == world.players.end()) return nullptr;
    auto& cities = owner->second.cities;
    const auto city = cities.find(key.GetID());
    return city == cities.end() ? nullptr : &city->second;
}
} // namespace

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee480
GameCore::City::Instance* PlotYields::EditCity() { return Simulation::FoundCity::owning_city(world, GetCityComponentId()); }

// Linux XP2 RVA 0x23ee550
GameCore::City::Instance* PlotYields::GetCity() const { return Simulation::FoundCity::owning_city(world, GetCityComponentId()); }

// Linux XP2 RVA 0x23ee5e0
Simulation::FoundCity::Id PlotYields::GetTeam() const {
    const auto* player = GetPlayer();
    return player ? GetGame()->GetTeam(player->GetID()) : -1;
}

// Linux XP2 RVA 0x23ee610
const std::vector<Simulation::FoundCity::Id>* PlotYields::GetTeamPlayers() const {
    const auto team = GetTeam();
    return team == -1 ? nullptr : GetGame()->GetPlayerManager().GetTeamPlayers(team);
}

// Linux XP2 RVA 0x23531c0
void PlotYields::ChangePlotYield(Simulation::FoundCity::Id type, Simulation::FoundCity::Id amount) {
    auto it = std::ranges::find(data.changes, type, &Simulation::PlotYield::Change::yield);
    if (it == data.changes.end()) data.changes.push_back({type, amount});
    else it->amount = Simulation::FoundCity::add(it->amount, amount);
}

} // namespace GameEffects::Objects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23fcaa0
Simulation::FoundCity::Id AdjustPlotYield::WholeAmount(Simulation::FoundCity::Id amount_q8) {
    return amount_q8 >> 8;
}

// Linux XP2 RVA 0x23fcab0
Simulation::FoundCity::Id AdjustPlotYield::YieldIndex(Simulation::FoundCity::Hash index) {
    return static_cast<Simulation::FoundCity::Id>(index);
}

// Linux XP2 RVA 0x2352f80
bool AdjustPlotYield::Initialize(std::span<const Simulation::FoundCity::Id> amounts_q8, std::span<const Simulation::FoundCity::Id> types) {
    // Inputs are the two resolved argument processor ranges, each with capacity 32.
    for (Simulation::FoundCity::Id value : amounts_q8) amounts.push_back(WholeAmount(value));
    for (Simulation::FoundCity::Id index : types) yields.push_back(YieldIndex(index));
    return !yields.empty() && (amounts.size() == 1 || amounts.size() == yields.size());
}

// Linux XP2 RVA 0x2353110
bool AdjustPlotYield::Apply(const Simulation::Modifiers::Object& subject, Simulation::FoundCity::Id) const {
    auto* object = dynamic_cast<GameEffects::Objects::PlotYields*>(subject.get());
    if (!object || amounts.empty() || yields.empty()) return false;
    for (std::size_t i = 0; i < yields.size(); ++i)
        object->ChangePlotYield(yields[i], amounts[i < amounts.size() ? i : 0]);
    return true;
}

// Linux XP2 RVA 0x2353270
bool AdjustPlotYield::Remove(const Simulation::Modifiers::Object& subject, Simulation::FoundCity::Id) const {
    auto* object = dynamic_cast<GameEffects::Objects::PlotYields*>(subject.get());
    if (!object || amounts.empty() || yields.empty()) return false;
    for (std::size_t i = 0; i < yields.size(); ++i) {
        const Simulation::FoundCity::Id amount = amounts[i < amounts.size() ? i : 0];
        object->ChangePlotYield(yields[i], static_cast<Simulation::FoundCity::Id>(0u - static_cast<Simulation::FoundCity::Hash>(amount)));
    }
    return true;
}

Simulation::Modifiers::Effect AdjustPlotYield::Bind() const {
    Simulation::Modifiers::Effect effect;
    effect.apply = [rule = *this](const auto& subject, Simulation::FoundCity::Id id) { return rule.Apply(subject, id); };
    effect.remove = [rule = *this](const auto& subject, Simulation::FoundCity::Id id) { return rule.Remove(subject, id); };
    return effect;
}

} // namespace GameEffects::Effects

namespace Simulation::FoundCity {

PlotYieldCollection::~PlotYieldCollection() {
    if (disconnect) disconnect();
}

bool PlotYieldCollection::Listen(bool valid) {
    if (disconnect) disconnect();
    disconnect = {};
    if (valid) disconnect = world.PlotModifiers().GetCollectionItemAddedEvent().Subscribe([this](const auto& item) { ItemAdded(item); });
    return valid;
}

bool PlotYieldCollection::AppendItems(Modifiers::Objects& out) {
    if (disconnect) {
        const auto& items = world.PlotModifiers().GetCollection(world);
        out.reserve(items.size());
        for (const auto& effect : items) {
            if (ObjectRelevant(effect.object)) out.push_back(effect.object);
        }
    }
    return true;
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f850
bool CityPlotYields::GetItems(Simulation::Modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x233f940
bool CityPlotYields::OnInitialize() {
    key.reset();
    if (city) key = city(GetOwner());
    else if (const auto* target = dynamic_cast<Simulation::Modifiers::Events::CityInterface*>(GetOwner().get())) {
        const auto component = target->GetCityComponentId();
        key = Simulation::WorkerCityID{component.GetOwner(), component.GetID()};
    }
    return Listen(key && key->owner != -1 && key->id != Simulation::Initialization::none);
}

// Linux XP2 RVA 0x233f8f0
bool CityPlotYields::ObjectRelevant(const Simulation::Modifiers::Object& item) const {
    const auto* object = dynamic_cast<GameEffects::Objects::PlotYields*>(item.get());
    if (!object || !key) return false;
    const auto city = object->GetCityComponentId();
    return city.GetOwner() == key->owner && city.GetID() == key->id;
}

// Linux XP2 RVA 0x23faaf0
void CityPlotYields::ItemAdded(const Simulation::Modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

// Linux XP2 RVA 0x2341df0
bool PlayerPlotYields::GetItems(Simulation::Modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x2341ec0
bool PlayerPlotYields::OnInitialize() {
    const auto* target = dynamic_cast<Simulation::Modifiers::Events::PlayerInterface*>(GetOwner().get());
    owner = player ? player(GetOwner()) : target ? target->GetPlayerId() : -1;
    return Listen(owner != -1);
}

// Linux XP2 RVA 0x2341e90
bool PlayerPlotYields::ObjectRelevant(const Simulation::Modifiers::Object& item) const {
    const auto* object = dynamic_cast<GameEffects::Objects::PlotYields*>(item.get());
    return object && object->GetPlayerId() == owner;
}

// Linux XP2 RVA 0x23fc080
void PlayerPlotYields::ItemAdded(const Simulation::Modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

// Linux XP2 RVA 0x23423b0
bool SinglePlotYields::GetItems(Simulation::Modifiers::Objects& out) {
    return AppendItems(out);
}

// Linux XP2 RVA 0x2342480
bool SinglePlotYields::OnInitialize() {
    // The missing-interface path retains the initial index of zero.
    const auto* target = dynamic_cast<Simulation::Modifiers::Events::PlotInterface*>(GetOwner().get());
    index = plot ? plot(GetOwner()).value_or(0) : target ? target->GetPlotIndex() : 0;
    return Listen(index >= 0);
}

// Linux XP2 RVA 0x2342450
bool SinglePlotYields::ObjectRelevant(const Simulation::Modifiers::Object& item) const {
    const auto* object = dynamic_cast<GameEffects::Objects::PlotYields*>(item.get());
    return object && object->GetPlotIndex() == index;
}

// Linux XP2 RVA 0x23fc420
void SinglePlotYields::ItemAdded(const Simulation::Modifiers::Object& item) {
    if (ObjectRelevant(item)) AddItem(item);
}

} // namespace GameEffects::Collections

namespace GameCore::City {

GameCore::Map::Improvement::Yields* Placement::YieldRules() const {
    return yield_rules ? yield_rules : grants.entry ? &grants.entry->build.yields : nullptr;
}

std::vector<Simulation::FoundCity::Id> Placement::BuyablePlots(const Instance& city) {
    const auto& grid = Geometry();
    const auto* rules = YieldRules();
    if (!rules || &rules->map != &grid) throw std::logic_error("border expansion requires matching plot rules");
    const auto* center = city.GetPlot(grid);
    if (!center) throw std::logic_error("border expansion requires a placed city");
    const Simulation::Map::CityPlotView purchases{*this};
    const Simulation::PlotInfluence::Live live{*rules, purchases};
    const Simulation::FoundCity::Id camp = grants.entry ? grants.entry->build.GetBarbarianCampImprovement() : barbarian_camp;
    const Simulation::PlotInfluence influence{{}, center->index, city.GetOwner(), city.GetID(), plot_influence, camp, &live};
    std::vector<Simulation::FoundCity::Id> candidates;
    city.GetCulture().GetBuyablePlotList(grid, influence, candidates);
    return candidates;
}

void Placement::BindPlotYields(GameCore::Map::Improvement::Yields& rules) {
    if (&rules.map != &Geometry()) throw std::invalid_argument("plot effects require the same map");
    yield_rules = &rules;
    if (!buyable) buyable = [this](const Instance& city) { return BuyablePlots(city); };
    preview_effects.add = [this](const GameCore::Map::IInstance::Plot& p, const Simulation::PlotYield::CityState* city, Simulation::FoundCity::Id improvement) {
        return AddPlotYields(p, city ? city->key : Simulation::WorkerCityID{-1, Simulation::Initialization::none}, improvement);
    };
    preview_effects.get = [this](Simulation::FoundCity::Hash id) -> const GameEffects::PlotYieldData& {
        const auto* data = GetPlotYields(id);
        if (!data) throw std::logic_error("missing preview plot yield object");
        return *data;
    };
    preview_effects.remove = [this](Simulation::FoundCity::Hash id) { RemovePlotYields(id); };
    rules.effects = &preview_effects;
    for (const auto& effect : yield_effects) {
        if (plots.at(effect.plot).yield_effect == effect.id)
            rules.plots.at(effect.plot).effects = &effect.object->data;
    }
}

} // namespace GameCore::City

namespace GameEffects {

// Linux XP2 RVA 0x233ec90
const std::vector<Simulation::FoundCity::PlotYieldEffect>& PlotYields::GetCollection(const GameCore::City::Placement& world) const {
    return world.yield_effects;
}

// Linux XP2 RVA 0x233ed30
Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>& PlotYields::GetCollectionItemAddedEvent() {
    return added;
}

// Linux XP2 RVA 0x2328850
void PlotYields::RemoveAllPlotYields(GameCore::City::Placement& world) {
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
PlotYields::PlotYields(ModifierSystem* effects) : system(effects), added{} {}

} // namespace GameEffects

namespace GameCore::City {

GameEffects::PlotYields& Placement::PlotModifiers() {
    if (!plot_modifiers) plot_modifiers = std::make_shared<GameEffects::PlotYields>(grants.game.GetGameEffects());
    return *plot_modifiers;
}

void Placement::PublishYield(const Simulation::FoundCity::PlotYieldEffect& effect) {
    PlotModifiers().GetCollectionItemAddedEvent().Emit(effect.object);
    if (yield_added) yield_added(effect);
}

// Linux XP2 RVA 0x23f1840
Simulation::FoundCity::Hash Placement::AddPlotYields(const GameCore::Map::IInstance::Plot& p, const Instance& city, Simulation::FoundCity::Id improvement) {
    return AddPlotYields(p, city.key, improvement);
}

// Linux XP2 RVA 0x23f1840
Simulation::FoundCity::Hash Placement::AddPlotYields(const GameCore::Map::IInstance::Plot& p, Simulation::WorkerCityID city, Simulation::FoundCity::Id improvement) {
    auto object = std::make_shared<GameEffects::Objects::PlotYields>(*this, p.index, city, improvement);
    object->SetInstanceId(static_cast<Simulation::FoundCity::Id>(++yield_serial));
    const Simulation::FoundCity::PlotYieldEffect effect{yield_serial, p.index, city, improvement, std::move(object)};
    yield_effects.push_back(effect);
    PublishYield(effect);
    return effect.id;
}

// Linux XP2 RVA 0x23f1c20
const GameEffects::PlotYieldData* Placement::GetPlotYields(Simulation::FoundCity::Hash id) const {
    const auto it = std::ranges::lower_bound(yield_effects, id, {}, &Simulation::FoundCity::PlotYieldEffect::id);
    if (it == yield_effects.end() || it->id != id || !it->object) return nullptr;
    return &it->object->GetPlotYields();
}

// Linux XP2 RVA 0x23f1970
void Placement::RemovePlotYields(Simulation::FoundCity::Hash id) {
    const auto it = std::ranges::lower_bound(yield_effects, id, {}, &Simulation::FoundCity::PlotYieldEffect::id);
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

void Placement::ReplacePlotYields(const GameCore::Map::IInstance::Plot& p, const Instance& city) {
    const auto effect = AddPlotYields(p, city, -1);
    auto& tile = EditCityAttributes(p);
    if (tile.GetPlotYieldEffect()) RemovePlotYields(tile.GetPlotYieldEffect());
    tile.SetPlotYieldEffect(effect);
    if (auto* rules = YieldRules()) rules->plots.at(p.index).effects = GetPlotYields(effect);
}

// Linux XP2 RVA 0x2a41e70
void Placement::SetPurchasedByCity(Simulation::PlotCoord location, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    SetOwner(*p, owner, city);
    if (static_cast<Simulation::FoundCity::Hash>(owner) >= 65 || !grants.players.contains(owner) || !players.contains(owner)) return;
    const auto* record = Simulation::TeleportOperations::FindCity(players.at(owner), city);
    if (!record) return;
    ReplacePlotYields(*p, *record);
    SetValidDomains(*p);
}

// Linux XP2 RVA 0x2a41ca0
void Placement::SetWorkingCity(Simulation::PlotCoord location, Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash city) {
    const auto* p = Geometry().GetPlot(location);
    if (p) EditCityAttributes(*p).SetWorkingCity(owner, city);
}

} // namespace GameCore::City

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2a42630
void CityAttributes::SetWorkingCity(Simulation::FoundCity::Id, Simulation::FoundCity::Hash city) {
    // Only the city ID is stored. The player comes from the owning city.
    SetWorkingCity(city);
}

} // namespace GameCore::Map::Plot

namespace GameCore::City {

// Linux XP2 RVA 0x2882a00
Simulation::FoundCity::Id Placement::AnnexFailure(const GameCore::Unit::Instance* unit, Simulation::PlotCoord location) const {
    if (!unit || grants.players.at(unit->owner).movement.units.at(unit->id).GetDomain() != 1) return 0;
    if (notify) notify(0xf9daff70, *unit, location);
    return 1;
}

} // namespace GameCore::City

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344de0
bool AdjustBorderExpansion::Initialize(Simulation::FoundCity::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344e60
bool AdjustBorderExpansion::Apply(GameCore::City::Instance& city) const {
    city.EditCulture().ChangeBorderExpansionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2344e80
bool AdjustBorderExpansion::Remove(GameCore::City::Instance& city) const {
    city.EditCulture().ChangeBorderExpansionModifier(static_cast<Simulation::FoundCity::Id>(0u - static_cast<Simulation::FoundCity::Hash>(amount)));
    return true;
}

// Linux XP2 RVA 0x23dd480
bool NoCultureBorderExpansion::Initialize() { return true; }

// Linux XP2 RVA 0x23dd4a0
bool NoCultureBorderExpansion::Apply(GameCore::City::Instance& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(true);
    return true;
}

// Linux XP2 RVA 0x23dd4c0
bool NoCultureBorderExpansion::Remove(GameCore::City::Instance& city) const {
    city.EditCulture().SetNoCultureBorderExpansion(false);
    return true;
}

// Linux XP2 RVA 0x23a4950
bool AdjustDisableSettling::Initialize(bool value) {
    disabled = value;
    return true;
}

// Linux XP2 RVA 0x23a49b0
bool AdjustDisableSettling::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.SetSettlingDisabled(disabled);
    return true;
}

// Linux XP2 RVA 0x23a49d0
bool AdjustDisableSettling::Remove(Simulation::Initialization::GrantPlayer& player) const {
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
bool AdjustCityReligionOnCapture::Apply(GameCore::Unit::Instance& unit) const {
    unit.SetDominantOnConquer(enable);
    return false;
}

// Linux XP2 RVA 0x2347b10
bool AdjustCityReligionOnCapture::Remove(GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x2347b20
bool AdjustCityReligionOnCapture::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c560
bool GrantPlot::Apply(Simulation::Harvest::World& world, const GameCore::Unit::Instance& unit) const {
    auto& cities = world.build.game;
    const Simulation::FoundCity::Id owner = unit.GetOwner();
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
bool GrantPlot::Remove(const GameCore::Unit::Instance&) const { return false; }

// Linux XP2 RVA 0x236c610
bool GrantPlot::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace GameCore::City {

// Borrow the live territory for one activation. Rules and yield overrides
// remain with the caller, and selection observes each ownership change.
Simulation::BorderExpansion Placement::CultureBorders(Instance& city) {
    Simulation::BorderExpansion border{Geometry(), grants.game.gameplay};
    border.buyable_plots = [this, &city] { return buyable ? buyable(city) : BuyablePlots(city); };
    border.owner = [this](Simulation::FoundCity::Id index) { return plots.at(index).owner; };
    border.annex = [this, &city](Simulation::PlotCoord location) { AnnexPlot(city, location); };
    return border;
}

// Linux XP2 RVA 0x2881db0
void Placement::AnnexPlot(Instance& city, Simulation::FoundCity::Id index) {
    const auto* plot = Geometry().GetPlot(index);
    if (!plot) throw std::out_of_range("invalid annexation plot index");
    AnnexPlot(city, plot->location);
}

// Linux XP2 RVA 0x28805e0
void Placement::AnnexPlot(Instance& city, Simulation::PlotCoord location) {
    const auto* p = Geometry().GetPlot(location);
    if (!p) return;
    auto& tile = plots.at(p->index);
    const auto prior = tile.purchased;
    SetPurchasedByCity(location, city.key.owner, city.key.id);
    SetWorkingCity(location, city.key.owner, city.key.id);
    const Simulation::FoundCity::Id improvement = tile.improvement;
    const Simulation::FoundCity::Id owner = city.key.owner;
    if (improvement != -1 && tile.GetImprovementOwner() != owner) {
        // Capturing is a removal followed by construction, including both
        // sets of builder subscribers and the reset of the pillage flag.
        const auto set = [&](Simulation::FoundCity::Id type, Simulation::FoundCity::Id player) {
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
            GameCore::Rules::Placement::ExpelOptions options;
            options.filter = 0;
            options.failure = [this](GameCore::Unit::Instance* unit, Simulation::PlotCoord at, GameCore::Rules::Placement::ExpelOptions*) {
                return AnnexFailure(unit, at);
            };
            expel(location, options);
        }
        Signal(Simulation::FoundCity::Step::expel, &city, nullptr, p->index);
    }
    if (grants.entry) grants.entry->UnitActivateImprovement(nullptr, p);
    else Signal(Simulation::FoundCity::Step::activate_improvement, &city, nullptr, p->index);
    auto& culture = city.EditCulture();
    culture.next_plot = -1;
    culture.plots_acquired = Simulation::FoundCity::add(culture.plots_acquired, 1);
    auto& recipient = culture.EditCity();
    recipient.EditCitizens().ReallocateCitizens(recipient.city, Workers(recipient));
    if (plot_report) plot_report(0xfb5f1edb, city.key, location);
    grants.game.GetSignals().plot_annexed.Emit(owner, &culture.EditCity(), p,
                                              prior.value_or(Simulation::WorkerCityID{-1, UINT32_MAX}));
    if (annex_signal) annex_signal(owner, culture.EditCity(), *p, prior);
    Signal(Simulation::FoundCity::Step::annexed, &city, nullptr, p->index);
    if (!prior || !players.contains(prior->owner)) return;
    auto& previous = players.at(prior->owner);
    if (const auto* found = Simulation::TeleportOperations::FindCity(previous, prior->id)) {
        auto& old = previous.cities.at(found->key.id);
        auto& count = old.EditCulture().plots_acquired;
        count = Simulation::FoundCity::add(count, -1);
        old.citizens.ReallocateCitizens(old.city, Workers(old));
        if (plot_report) plot_report(0xfb5f1edb, *prior, location);
    }
}

// Linux XP2 RVA 0x28826f0
void Placement::AcquireRingPlot(Instance& city, const GameCore::Map::IInstance::Plot& p, Simulation::FoundCity::Id& remaining) {
    const auto& tile = plots.at(p.index);
    if (tile.owner == -1 || (tile.owner == city.key.owner && tile.district == -1)) {
        AnnexPlot(city, p.location);
        remaining = Simulation::FoundCity::add(remaining, -1);
    }
}

// Linux XP2 RVA 0x28800d0
void Placement::AcquirePlots(Instance& city, Simulation::FoundCity::Id count, bool include_ring) {
    const auto& map = Geometry();
    const auto location = city.identity.location;
    if (include_ring) {
        // No early exit, even with a zero starting count.
        map.IterateRing(location.x, location.y, 1, [&](const GameCore::Map::IInstance::Plot* p) {
            AcquireRingPlot(city, *p, count);
        });
    }
    const auto border = CultureBorders(city);
    for (Simulation::FoundCity::Id i = 0; i < count; ++i) {
        if (const auto* p = city.turn.culture.GetNextBuyablePlot(border)) AnnexPlot(city, p->location);
    }
}

// Linux XP2 RVA 0x28801d0
void Placement::OnPlayerGaveInfluenceToken(Instance* city, Simulation::FoundCity::Id, Simulation::FoundCity::Id count) {
    if (count <= 0 || !city) return;
    const auto& owner = players.at(city->key.owner);
    if (!owner.annex_with_tokens) return;
    const Simulation::FoundCity::Id extra = static_cast<Simulation::FoundCity::Id>(std::int64_t{owner.most_tokens} -
        city->turn.culture.plots_acquired + GetNumStartingPlots(city));
    if (extra > 0) AcquirePlots(*city, extra, false);
}

// Linux XP2 RVA 0x287ff20
void Placement::DoFoundCity(Instance& city) {
    AcquirePlots(city, std::max(0, GetNumStartingPlots(&city)), true);
    const auto& tokens = players.at(city.key.owner).tokens;
    for (Simulation::FoundCity::Id major : grants.game.lists.majors) {
        if (auto it = tokens.find(major); it != tokens.end() && it->second > 0) {
            OnPlayerGaveInfluenceToken(&city, major, it->second);
        }
    }
}

// Linux XP2 RVA 0x2894390
void Placement::Initialize(Instance& city, const Simulation::FoundCity::Parameters& params) {
    city.identity.location = city.view.location = Simulation::Initialization::invalid;
    city.trade.plot = -1;
    city.city.population = 0;
    auto* rules = YieldRules();
    const auto count = !rules ? 0 : rules->defs.yields.empty() ? 6 : rules->defs.yields.size();
    if (rules && (!city.yields || &city.yields->rules != rules)) {
        city.yields.emplace(Simulation::CityYields{city.city, city.GetCitizens(), city.GetBuildQueue(), *rules, city.plot_state});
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
        yields->project = Simulation::Initialization::none;
        yields->terrain_yields.clear();
    }
    city.per_unit.assign(count, 0);
    city.per_building.assign(count, 0);
    city.per_wonder.assign(count, 0);
    city.per_terrain_class.assign(count, 0);
    const auto reset_plot_modifiers = [count](Simulation::PlotYield::CityState& state) {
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
        auto live = std::ranges::find(rules->cities, city.key, &Simulation::PlotYield::CityState::key);
        if (live != rules->cities.end()) reset_plot_modifiers(*live);
    }
    if (!city.districts.world) city.districts.Initialize(city, *this);
    Simulation::FoundCity::BindResourcePlots(city, plots);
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
    Simulation::CityTransfer::SetLastTransferType(city, params.transfer);
    city.name.clear();
    Simulation::CityTransfer::SetOwnerBeforeOccupation(city, city.key.owner);
    Simulation::CityTransfer::SetLiberator(city, -1);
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
    city.city_build_ai_id = component.value_or(Simulation::Initialization::none);
    Simulation::CityTransfer::SetTurnCityFounded(city, params.founded < 0 ? grants.game.GetCurrentGameTurn() : params.founded);
    city.last_warmonger_penalty.fill(0);
    Signal(Simulation::FoundCity::Step::initialized, &city);
}

} // namespace GameCore::City

namespace Simulation::FoundCity {

// Linux XP2 RVA 0x2a5d560
void Player::AddBlock() {
    if (slot_capacity > 0xffff) return;
    const auto first = slot_capacity;
    slot_capacity += 8;
    // Records supplied by a loading fixture may already occupy some slots.
    for (Hash i = first; i < slot_capacity; ++i) {
        if (!TeleportOperations::FindSlot(cities, i))
            free_slots.push_front(static_cast<std::uint16_t>(i));
    }
}

// Linux XP2 RVA 0x2a5c640
GameCore::City::Instance* Player::Add(Id owner, const GameCore::Player::Religion& faith, const CityConstruction& context) {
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
void ReleaseBuildQueue(GameCore::City::BuildQueue& queue) {
    if (!queue.parent) return;
    queue.RemoveAllIncompleteBuildings();
    queue.RemoveAll();
    queue.Reset({queue.buildings_q8.size(), queue.units_q8.size(), queue.districts_q8.size(),
                 queue.projects_q8.size(), queue.valid_wonder_features.size()});
}

// Linux XP2 RVA 0x2a5cb90
void Player::Remove(Hash id) {
    const auto slot = static_cast<std::uint16_t>(id);
    const auto* city = TeleportOperations::FindSlot(cities, slot);
    if (!city) return;
    while (slot >= slot_capacity) AddBlock();
    const Hash key = city->key.id;
    ReleaseCity(cities.at(key));
    cities.erase(key);
    free_slots.push_back(slot);
    RefreshQueues();
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2a58e10
Instance* Placement::Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters& params) {
    auto* parent = &grants.game.players.at(owner);
    auto& player = players.try_emplace(owner, parent).first->second;
    player.owner = parent;
    const auto* districts = player.owner->districts;
    const auto& counts = grants.game.player_lifecycle.definitions;
    auto* rules = YieldRules();
    const Simulation::FoundCity::CityConstruction context{this, rules,
        {capital_buildings.size(), grants.types.size(),
         districts ? districts->definitions.size() : rules ? rules->defs.districts.size() : 0,
         counts.projects, rules ? rules->defs.features.size() : counts.features},
        unit_building_prerequisites, rules && !rules->defs.yields.empty() ? rules->defs.yields.size() : 6,
        transfers ? transfers->rules.start : 100};
    auto* record = player.Add(owner, grants.State(owner).religion, context);
    if (!record) return nullptr;
    auto& city = *record;
    player.peak = std::max(player.peak, static_cast<Simulation::FoundCity::Hash>(player.cities.size()));
    city.SetComponentID(owner, city.key.id);
    auto& order = grants.game.players.at(owner).city_order;
    const auto slot = city.key.id & 0xffffu;
    const auto next = std::ranges::find_if(order, [slot](Simulation::FoundCity::Id id) { return (id & 0xffffu) > slot; });
    order.insert(next, static_cast<Simulation::FoundCity::Id>(city.key.id));
    city.identity.original_owner = params.original_owner == -1 ? owner : params.original_owner;
    city.original_capital = params.original_capital;
    // Preserve the existing unbound host convention for newly founded cities.
    if (!create_city_build_ai) city.has_city_build_ai = true;
    Initialize(city, params);
    return &city;
}

// Linux XP2 RVA 0x2894da0
void Placement::SetAsCapital(Instance& city, bool value) {
    if (city.IsCapital() == value) return;
    city.identity.capital = value;
    if (city.yields) city.yields->capital = value;
    auto& capital = grants.game.players.at(city.key.owner).capital;
    if (value) capital = city.identity.location;
    else if (capital == city.identity.location) capital.reset();
    Signal(Simulation::FoundCity::Step::capital_changed, &city);
    if (city_report) city_report(0x7bbbe6e0, city.GetComponentID());
}

// Linux XP2 RVA 0x2a59150
void Placement::AddPalace(Instance& city) {
    Simulation::BuildingWork work;
    work.center = Geometry().GetPlotIndex(city.identity.location);
    // When only capital flags are available, use ordinary completion inputs
    // for this call. A live production binding takes precedence.
    Simulation::BuildingCompletion completion{city.buildings, game_era, stats};
    completion.work = &work;
    std::vector<Simulation::BuildingDefinition> definitions;
    auto& binding = city.queue.effects.buildings;
    if (!binding) {
        definitions.resize(capital_buildings.size());
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            definitions[i].capital = capital_buildings[i];
            definitions[i].completion = &completion;
        }
    }
    Simulation::BuildingProduction fallback{definitions};
    fallback.game = this;
    fallback.city = &city;
    struct Restore {
        BuildQueue& queue;
        const Simulation::BuildingProduction* prior;
        ~Restore() { queue.effects.buildings = prior; }
    } restore{city.queue, binding};
    if (!binding) binding = &fallback;
    for (Simulation::FoundCity::Id i = 0; i < std::ssize(binding->definitions); ++i) {
        if (binding->definitions[i].capital) city.queue.CreateBuilding(i, work.center, 100, false, false);
    }
}

// Linux XP2 RVA 0x2a5c7a0
bool Placement::Set(Instance& city, Simulation::PlotCoord location, bool transfer) {
    return Set(city, location.x, location.y, transfer);
}

void Placement::ClearFeature(const GameCore::Map::IInstance::Plot& p, Instance* city, GameCore::Unit::Instance* unit) {
    if (!Removable(plots.at(p.index))) return;
    if (terrain_builder) terrain_builder->SetFeatureType(p, -1, -1);
    else {
        plots.at(p.index).feature = -1;
        if (auto* rules = YieldRules()) rules->plots.at(p.index).feature = -1;
    }
    Signal(Simulation::FoundCity::Step::feature_removed, city, unit, p.index);
}

// Linux XP2 RVA 0x2b2c010
void Placement::StartingBuildings(Instance& city, Simulation::PlotCoord location, Simulation::FoundCity::Id district) {
    const auto& config = grants.game.config;
    const auto start = std::ranges::find(config.eras, config.start_era, &Simulation::Initialization::Era::type);
    if (start == config.eras.end() || start->chronology <= 0) return;
    const auto* buildings = city.queue.effects.buildings;
    const auto* districts = city.GetDistricts().production;
    const auto owner = city.GetOwner();
    for (std::size_t i = 0; i < config.eras.size(); ++i) {
        if (config.eras[i].chronology > start->chronology) continue;
        const auto it = eras.find(static_cast<Simulation::FoundCity::Id>(i));
        if (it == eras.end()) continue;
        for (const auto& row : it->second.buildings) {
            if (row.building == -1 || row.district == -1) continue;
            Simulation::FoundCity::Id building = row.building;
            if (buildings && buildings->player) building = buildings->player->GetBuildBuilding(building);
            else if (buildings && buildings->build_building) building = buildings->build_building(building);
            const Simulation::FoundCity::Id target = districts ? districts->player.GetBuildDistrict(row.district) : row.district;
            if (target != district) continue;
            if (row.difficulty && static_cast<Simulation::FoundCity::Hash>(grants.game.players.at(owner).difficulty) <
                                  static_cast<Simulation::FoundCity::Hash>(*row.difficulty)) continue;
            if (row.minor_only && !config.slots.at(owner).IsMinor()) continue;
            if (city.queue.CanConstruct(building, -1))
                city.queue.CreateBuilding(building, Geometry().GetPlotIndex(location), 100, false, false);
        }
    }
}

// Linux XP2 RVA 0x2ae17a0
void Placement::RecomputeAllCosts(GameCore::Player::Districts& player) {
    for (Simulation::FoundCity::Id index = 0; index < std::ssize(player.definitions); ++index) player.RecomputeCost(index);
}

// Linux XP2 RVA 0x28bde20
void Placement::ReportMinimumDistance(const Instance& city, const GameCore::Map::IInstance::Plot& plot) const {
    // Secondary reporting key 0xaa44375e.
    if (plots.at(plot.index).purchased != city.key && plot_report)
        plot_report(0x24a71ff8, city.key, plot.location);
}

// Linux XP2 RVA 0x2898760
bool Placement::HasDistrict(const Instance& city) const {
    return city.GetDistricts().production ? city.GetDistrict() != nullptr : city.center_complete;
}

// Linux XP2 RVA 0x28bd1c0
bool Placement::Set(Instance& city, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, bool transfer) {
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
    GameCore::Reporting::Event::Send(0xfa5b1159, city.GetComponentID(), p->location);
    if (plot_report) plot_report(0xfa5b1159, city.key, p->location);
    if (appeal) appeal->Update(p->location);
    Signal(Simulation::FoundCity::Step::appeal, &city, nullptr, center);
    auto& player = players.at(city.key.owner);
    Simulation::FoundCity::Id population = GetStartingOtherPopulation();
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
        population = Simulation::FoundCity::add(population, player.GetExtraStartingPopulationOffHomeContinent());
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
            Signal(Simulation::FoundCity::Step::district_complete, &city, nullptr, center);
            SetValidDomains(*p);
            Signal(Simulation::FoundCity::Step::valid_domains, &city, nullptr, center);
        }
    }
    if (!HasDistrict(city)) return false;

    Simulation::PopulationEffects effects{city.citizens, Workers(city)};
    effects.faith = &city.faith;
    effects.religions = &religions;
    effects.signal = [&](const Simulation::City&, Simulation::FoundCity::Id) { Signal(Simulation::FoundCity::Step::population, &city); };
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
    else Signal(Simulation::FoundCity::Step::activate_improvement, &city, nullptr, center);
    if (districts) RecomputeAllCosts(districts->player);
    Signal(Simulation::FoundCity::Step::district_costs, &city);
    if (grants.game.effects.AIActive() && city.has_city_build_ai) Signal(Simulation::FoundCity::Step::city_ai, &city);
    if (!loading && !transfer) {
        StartingBuildings(city, p->location, center_district);
        Signal(Simulation::FoundCity::Step::starting_buildings, &city, nullptr, center);
    }
    EnumerateCityMinimumDistancePlots(&city, [&](const GameCore::Map::IInstance::Plot* plot) {
        ReportMinimumDistance(city, *plot);
    });
    city.citizens.AssignCitizens(city.city, Workers(city));
    if (auto* sight = grants.game.visibility; sight && !sight->AreVisibilityUpdateMessagesDisabled()) {
        const auto state = sight->GetVisibility(grants.game.local_observer).GetRevealedState(p->location);
        if (state != Simulation::Visibility::State::unknown && revealed_report)
            revealed_report(city.key, static_cast<Simulation::FoundCity::Id>(state));
    }
    if (expel) {
        GameCore::Rules::Placement::ExpelOptions options;
        options.SetFailureAction(1);
        expel(p->location, options);
    }
    Signal(Simulation::FoundCity::Step::expel, &city, nullptr, center);
    if (plot_report) plot_report(0x2b1ba0f8, city.key, p->location);
    return true;
}

Instance* Placement::Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters& params, Simulation::PlotCoord location, bool transfer) {
    return Create(owner, params, PlacementParameters(location), transfer);
}

// Linux XP2 RVA 0x2a59720
Instance* Placement::Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters& params, Simulation::FoundCity::Id x, Simulation::FoundCity::Id y, const PlacementParameters* source) {
    PlacementParameters placement;
    if (source) placement = *source;
    placement.m_kWhere = Simulation::PlotCoord::FromXY(x, y);
    return Create(owner, params, placement, false);
}

// Linux XP2 RVA 0x2a58ef0
Instance* Placement::Create(Simulation::FoundCity::Id owner, const Simulation::FoundCity::Parameters& params, const PlacementParameters& placement, bool transfer) {
    const auto location = placement.m_kWhere;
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
        Signal(Simulation::FoundCity::Step::failed_placement, city);
        // The failure branch passes true to Destroy even for ordinary founding.
        if (transfers) transfers->Destroy(city, true);
        else {
            // No transfer state or borrowed views are bound. Remove the
            // placement and release the city without creating new views.
            Simulation::CityTransfer::World teardown{*this};
            teardown.effects.removed = plot_report;
            city->queue.effects.delayed_death = true;
            teardown.Remove(*city);
            const auto id = city->key.id;
            std::erase(grants.game.players.at(owner).city_order, static_cast<Simulation::FoundCity::Id>(id));
            player.Remove(id);
        }
        return nullptr;
    }
    grants.game.GetSignals().city_built.Emit(city, transfer);
    Signal(Simulation::FoundCity::Step::created, city);
    const Simulation::FoundCity::Id continent = plots.at(p->index).continent;
    if (player.cities.size() == 1) player.SetHomeContinent(continent);
    if (std::ranges::find(player.continents, continent) == player.continents.end()) {
        player.continents.push_back(continent);
        if (!transfer) Signal(Simulation::FoundCity::Step::new_continent, city);
    }
    if (params.capital && grants.game.config.slots.at(owner).level != Simulation::Initialization::free_cities) {
        SetAsCapital(*city, true);
        if (city->IsCapital()) AddPalace(*city);
    }
    if (identities) city->identity.DoCityCreated(*identities);
    Signal(Simulation::FoundCity::Step::identity_created, city);
    city->queue.CheckProduction();
    return city;
}

// Placement removes the unit's sight while its old location is still valid.
// The formation retains its location.
// Linux XP2 RVA 0x2c42bb0
void Placement::Remove(GameCore::Unit::Instance& unit) {
    const auto location = unit.operations.location;
    if (!location.IsValid() || !grants.game.map) return;
    const Simulation::Initialization::Occupant key{unit.owner, unit.id};
    const bool present = grants.occupants.IsUnitAt(key, location.x, location.y, 0);
    if (grants.occupants.RemoveUnit(key, location, -1) == -1) return;
    const auto index = Geometry().GetPlotIndex(location);
    if (present) --grants.layer_zero_counts[index];
    if (grants.unit_sight) grants.unit_sight->UpdateMap(unit, location, false);
    else Signal(Simulation::FoundCity::Step::remove_sight, nullptr, &unit, index);
    unit.operations.SetLocation(Simulation::Initialization::invalid);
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
void Placement::RemoveUnit(Simulation::FoundCity::Id owner, Simulation::Movement::Id formation, Simulation::Movement::Id unit) {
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
        if (removed) Simulation::Initialization::AssignFormation(*removed, roster.units.at(removed->id), {});
        if (i < members.size()) members.erase(members.begin() + i);
        roster.UpdateAttributes(formation, grants.reports);
        const auto count = Simulation::FormationCommands::GetUnitCount(group);
        if (!removed || !count) continue;
        Signal(Simulation::FoundCity::Step::formation_changed, nullptr, removed);
        const auto* partner = count == 1
            ? player.FindByID(Simulation::FormationCommands::GetUnitID(group, 0)) : nullptr;
        if (grants.formations && grants.formations->report) {
            grants.formations->report(0x45b4e4f8, Simulation::UnitLifetime::GetComponentID(*removed),
                partner ? Simulation::UnitLifetime::GetComponentID(*partner) : Simulation::FormationCommands::no_unit);
        }
    }
    for (auto id : scanned) {
        auto* member = player.FindByID(id);
        if (!member) continue;
        const auto current = roster.units.at(member->id).formation;
        if (current && roster.formations.contains(*current) && grants.formations && grants.formations->report)
            grants.formations->report(0xcc1b6864, Simulation::UnitLifetime::GetComponentID(*member),
                                      Simulation::FormationCommands::no_unit);
    }
}

// Linux XP2 RVA 0x2b04ee0
void Placement::DestroyFormation(Simulation::FoundCity::Id owner, std::optional<Simulation::Movement::Id> formation) {
    if (!formation) return;
    auto& player = grants.players.at(owner);
    auto& groups = player.movement.formations;
    if (groups.erase(*formation)) groups.slots.released.push_back(static_cast<std::uint16_t>(*formation));
}

// The caller supplies the destruction boundary and promotion lookup.
// Linux XP2 RVA 0x2ba5310
void Placement::Destroy(GameCore::Unit::Instance* unit) {
    if (!unit) return;
    if (!unit->operations.IsDelayedDeath()) {
        unit->trade.delayed_death = unit->health.delayed_death = unit->operations.delayed_death = true;
        Signal(Simulation::FoundCity::Step::delayed_death, nullptr, unit);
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
            Simulation::UnitLifetime::RemovePromotableUnit(*notice, Simulation::UnitLifetime::GetComponentID(*unit));
        }
    }
    player.RemoveUnitSlot(id);
}

// Split a grouped unit now, but retain its own formation until disposal.
// Linux XP2 RVA 0x2ba54b0
void Placement::DelayedDestroy(GameCore::Unit::Instance* unit) {
    if (!unit || unit->operations.IsDelayedDeath()) return;
    unit->trade.delayed_death = unit->health.delayed_death = unit->operations.delayed_death = true;
    Signal(Simulation::FoundCity::Step::delayed_death, nullptr, unit);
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

} // namespace GameCore::City

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e170
FoundCity::FoundCity(GameCore::City::Placement& world, std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id>* results)
    : BaseHandler(GetOperationHash()), world(world), results(results) {}

// Linux XP2 RVA 0x2d9e790
Simulation::FoundCity::Hash FoundCity::GetOperationHash() {
    return 0x5733ac6c;
}

// Linux XP2 RVA 0x2d9e1a0
bool FoundCity::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                         std::optional<Simulation::PlotCoord> location, bool visible_only) const {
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
void FoundCity::Start(Manager& manager, const Node&,
                      Simulation::SkipTurn::StartData& data) const {
    const auto owner = manager.context.owner;
    auto& player = world.grants.players.at(owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit) {
        throw std::invalid_argument("Found City requires a manager bound to the live roster");
    }
    const auto* p = world.Geometry().GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Found City requires a placed unit");
    using Event = Simulation::SkipTurn::EventType;
    if (world.Removable(world.plots.at(p->index))) {
        manager.Send({Event(0x878cd252), 0, 0, {}, p->location});
        world.ClearFeature(*p, nullptr, &unit);
    }
    const auto observer = world.grants.game.local_observer;
    if (observer == owner || observer == 1000)
        manager.Send({Event(0xb6b48d9c), 0, unit.operations.location.x, unit.operations.location.y});
    manager.Send({Event::started, hash, 0});
    const auto majority = player.religion.GetReligionInMajorityOfCities(world.religions);
    Simulation::FoundCity::Parameters params;
    GameCore::City::Placement::PlacementParameters placement;
    placement.m_kWhere = unit.operations.location;
    params.original_owner = owner;
    params.capital = world.players[owner].cities.empty();
    params.original_capital = params.capital && world.CanSetOriginalCapital(owner);
    params.transfer = 0x61723064;
    auto* city = world.Create(owner, params, placement, false);
    if (majority != Simulation::Religion::none && world.religions.GetReligion(majority) &&
        world.auto_spread.contains(majority) && city) {
        const auto needed = city->faith.PressureNeededForMajority(majority);
        city->faith.AddReligiousPressure(majority, Simulation::FoundCity::add(needed, needed), -1, world.religions);
    }
    const auto location = unit.operations.location;
    const auto& game = world.grants.game;
    const bool visible = game.visibility && game.visibility->GetVisibility(game.local_observer).IsVisible(location);
    manager.Send({Event(0x981a9186), 0x9308ffc2, visible, {}, location});
    manager.Send({Event(0xc1300ee7), 0, 0});
    world.DelayedDestroy(&unit);
    data.action = true;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::City {

// XP2 pending 0x28870a0
void EventManager::Construct() {
    /* XP2 assembly
    0x28870a0: add    rdi,0x8
    0x28870a4: jmp    1e7c580 <GameCore::Message::Handle::Handle()@plt>
    */
    ::xp2::unimplemented(0x28870a0);
}

// XP2 pending 0x1fcd170
const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    /* XP2 assembly
    0x1fcd170: mov    rax,QWORD PTR [rdi+0x1958]
    0x1fcd177: ret
    */
    ::xp2::unimplemented(0x1fcd170);
}

// XP2 pending 0x1fe4b70
void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    /* XP2 assembly
    0x1fe4b70: mov    QWORD PTR [rdi+0x1958],rsi
    0x1fe4b77: ret
    */
    ::xp2::unimplemented(0x1fe4b70);
}

// Linux XP2 RVA 0x20214b0
Simulation::FoundCity::Hash Instance::GetAiController() const { return controller_id; }

// XP2 pending 0x21274c0
GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    /* XP2 assembly
    0x21274c0: mov    rax,QWORD PTR [rdi+0x1958]
    0x21274c7: ret
    */
    ::xp2::unimplemented(0x21274c0);
}

// Linux XP2 RVA 0x2422c30
void Instance::ChangeMaxUnitLevel(int iDelta) {
    max_unit_level = Simulation::FoundCity::Id(Simulation::FoundCity::Hash(max_unit_level) + Simulation::FoundCity::Hash(iDelta));
}

// Linux XP2 RVA 0x2717930
bool Instance::HasCityBuildAI() const {
    return has_city_build_ai;
}

// XP2 pending 0x2894350
void Instance::Destruct() {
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

// Linux XP2 RVA 0x2894370
bool Instance::IsKindOf(unsigned int type) const { return type == 0; }

// Linux XP2 RVA 0x2894380
bool Instance::IsFinalKindOf(unsigned int type) const { return type == 0; }

// XP2 pending 0x2894b30
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2894b30: add    rdi,0x8a8
    0x2894b37: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2894b30);
}

// XP2 pending 0x2894b40
const GameCore::LocalizationString & Instance::GetLocalizedName() const {
    /* XP2 assembly
    0x2894b40: lea    rax,[rdi+0x8a8]
    0x2894b47: ret
    */
    ::xp2::unimplemented(0x2894b40);
}

// XP2 pending 0x2894c30
void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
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

// XP2 pending 0x2898500
bool Instance::RestoreVisualState() {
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
bool Instance::RestoreVisibility() {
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

// Linux XP2 RVA 0x2898780
void Instance::PostAutoArchiveCreate() {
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
    archive.SetID(GetComponentID().GetBits());
    // City build components are loaded independently. An ID alone is not a binding.
    has_city_build_ai = false;
}

// Linux XP2 RVA 0x28bcfb0
FAutoArchive& Instance::GetAutoArchive() {
    return archive;
}

// Linux XP2 RVA 0x263d9b0
Placement::PlacementParameters::PlacementParameters() : m_kWhere(Simulation::PlotCoord::Default()) {}

// Linux XP2 RVA 0x28bcf00
Placement::PlacementParameters::PlacementParameters(const Simulation::PlotCoord& where) : m_kWhere(Simulation::PlotCoord::Copy(where)) {}

// XP2 pending 0x28b2d10
GameCore::City::Resources & Resources::Assign(const GameCore::City::Resources &) {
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
void Resources::Destruct() {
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
void Resources::GetLocalResourceTypes(std::vector<int> & resourceCounts, bool improved) const {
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
AutoVariableString Resources::toString() const {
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

} // namespace GameCore::City

namespace GameCore::Map::Plot {

// XP2 pending 0x2426880
void CityAttributes::Construct(const GameCore::Map::Plot::CityAttributes &) {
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
void CityAttributes::Construct(GameCore::Map::Plot::CityAttributes &&) {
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
void CityAttributes::Construct() {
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

} // namespace GameCore::Map::Plot

namespace GameCore::Rules::Placement {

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

} // namespace GameCore::Rules::Placement

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e140
Simulation::FoundCity::Id FoundCity::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e6f0
bool FoundCity::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::SkipTurn::Request& request) {
    // XP2 never reads kWho. Only the type and shared parameter handle change.
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    request.runtime_id = handler->GetType();
    request.parameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x2d9e7c0
FoundCity::~FoundCity() = default;

} // namespace GameCore::Unit::Operations
