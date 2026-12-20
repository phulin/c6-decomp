#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/YieldIndexList.hpp"

#include <stdexcept>
#include <utility>

namespace GameCore::City {

// Linux XP2 RVA 0x286e3b0
const GameCore::Map::Plot::CityAttributes& Placement::GetAttributes(const GameCore::Map::IInstance::Plot* plot) const {
    static const GameCore::Map::Plot::CityAttributes empty;
    return plot ? GetCityAttributes(*plot) : empty;
}

// Linux XP2 RVA 0x286e3d0
const GameCore::Map::Plot::CityAttributes& Placement::GetAttributes(Simulation::FoundCity::Id index) const { return GetAttributes(Geometry().GetPlot(index)); }

// Linux XP2 RVA 0x286e400
const GameCore::Map::Plot::CityAttributes& Placement::GetAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) const { return GetAttributes(Geometry().GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x286e430
const GameCore::Map::Plot::CityAttributes& Placement::GetAttributes(Simulation::PlotCoord location) const {
    return GetAttributes(Geometry().GetPlotIndex(location));
}

// Linux XP2 RVA 0x286e450
GameCore::Map::Plot::CityAttributes& Placement::EditAttributes(const GameCore::Map::IInstance::Plot* plot) {
    if (!plot) throw std::invalid_argument("city attribute edits require a plot");
    return EditCityAttributes(*plot);
}

// Linux XP2 RVA 0x286e460
GameCore::Map::Plot::CityAttributes& Placement::EditAttributes(Simulation::FoundCity::Id index) { return EditAttributes(Geometry().GetPlot(index)); }

// Linux XP2 RVA 0x286e480
GameCore::Map::Plot::CityAttributes& Placement::EditAttributes(Simulation::FoundCity::Id x, Simulation::FoundCity::Id y) { return EditAttributes(Geometry().GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x286e4b0
GameCore::Map::Plot::CityAttributes& Placement::EditAttributes(Simulation::PlotCoord location) { return EditAttributes(Geometry().GetPlotIndex(location)); }

// Linux XP2 RVA 0x286e590
std::string_view Placement::GetOwnerCivilizationAdjective(const Simulation::DistrictWork* district) const {
    const auto* rules = YieldRules();
    if (district && rules) {
        const auto owner = district->GetOwner(*rules);
        if (Simulation::FoundCity::Hash(owner) <= Simulation::Initialization::Initializer::scratch_id) {
            if (const auto* player = grants.game.GetPlayer(owner))
                return player->GetCivilizationAdjective(grants.game.config);
        }
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x286e620
std::string_view Placement::GetName(const Instance* city) {
    return city ? std::string_view(city->name) : "Unknown City";
}

// Linux XP2 RVA 0x286e710
Simulation::PlotCoord Placement::GetLocation(const Instance* city) {
    return city ? Simulation::PlotCoord::Copy(city->GetLocation()) : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x286e740
Simulation::PlotCoord Placement::GetLocation(const Simulation::DistrictWork* district, const GameCore::Map::IInstance& map) {
    return district ? Simulation::PlotCoord::Copy(district->GetLocation(map)) : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x286e770
GameCore::Player::ComponentID Placement::GetComponentID(const Instance* city) {
    return city ? city->GetComponentID() : GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), UINT32_MAX, GameCore::Player::ComponentID::CITY};
}

// Linux XP2 RVA 0x286e790
GameCore::Player::ComponentID Placement::GetComponentID(const Simulation::DistrictWork* district, const GameCore::Map::Improvement::Yields& rules) {
    return district ? district->GetComponentID(rules) : GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), UINT32_MAX, GameCore::Player::ComponentID::DISTRICT};
}

// Linux XP2 RVA 0x1fcd0d0
const BuildQueue& Instance::GetBuildQueue() const { return queue; }

// Linux XP2 RVA 0x1fe24a0
const Simulation::FoundCity::CityDistricts& Instance::GetDistricts() const { return districts; }

// Linux XP2 RVA 0x1fe26d0
const Buildings& Instance::GetBuildings() const { return buildings; }

// Linux XP2 RVA 0x1fe4ba0
const Growth& Instance::GetGrowth() const { return city.growth; }

// Linux XP2 RVA 0x241f9a0
Growth& Instance::EditGrowth() { MarkEdited(&city.growth); return city.growth; }

// Linux XP2 RVA 0x28bdee0
TurnManager& Instance::EditTurnManager() { return turn_manager; }

// Linux XP2 RVA 0x20bd090
bool Instance::IsDelayedDeath() const { return queue.effects.delayed_death; }

// Linux XP2 RVA 0x1fe4bd0
const Citizens& Instance::GetCitizens() const { return citizens; }

// Linux XP2 RVA 0x1fe5080
const Power& Instance::GetPower() const { return turn.power; }

// Linux XP2 RVA 0x1fe56d0
bool Instance::IsCapital() const { return identity.capital; }

// Linux XP2 RVA 0x1fe5be0
const CulturalIdentity& Instance::GetCulturalIdentity() const { return identity; }

// Linux XP2 RVA 0x2002a70
const Religion& Instance::GetReligion() const { return faith; }

// Linux XP2 RVA 0x2002be0
const Resources& Instance::GetResources() const { return resources; }

// Linux XP2 RVA 0x200de00
const Gold& Instance::GetGold() const { return gold; }

// Linux XP2 RVA 0x241fea0
Gold& Instance::EditGold() { MarkEdited(&gold); return gold; }

// Linux XP2 RVA 0x20de150
const Culture& Instance::GetCulture() const { return turn.culture; }

// Linux XP2 RVA 0x20e0360
const Trade& Instance::GetTrade() const { return m_kTrade.m_value; }

// Linux XP2 RVA 0x21d52f0
const Combat& Instance::GetCombat() const { return turn.combat; }

// Linux XP2 RVA 0x241f750
Combat& Instance::EditCombat() { MarkEdited(&turn.combat); return turn.combat; }

// Linux XP2 RVA 0x1fe2290
Simulation::FoundCity::Id Instance::GetOwner() const { return key.owner; }

// Linux XP2 RVA 0x1fe2720
Simulation::FoundCity::Hash Instance::GetID() const { return key.id; }

// Linux XP2 RVA 0x1fe2200
GameCore::Player::ComponentID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(key.owner), key.id, GameCore::Player::ComponentID::CITY};
}

// Linux XP2 RVA 0x28949a0
void Instance::SetComponentID(Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash id) {
    MarkEdited(&key.id);
    key.id = id;
    MarkEdited(&key.owner);
    key.owner = owner;
    archive.SetID(GetComponentID().GetBits());
    // Local views hold the owner or key that native children read from their parent.
    identity.owner = owner;
    plot_state.key = m_kTrade.m_value.key = key;
}

// Linux XP2 RVA 0x1fe29b0
const Simulation::PlotCoord& Instance::GetLocation() const { return identity.location; }

// Linux XP2 RVA 0x285fbf0
Simulation::FoundCity::Id Instance::GetX() const { return identity.location.x; }

// Linux XP2 RVA 0x285fc00
Simulation::FoundCity::Id Instance::GetY() const { return identity.location.y; }

// Linux XP2 RVA 0x288cee0
const GameCore::Map::IInstance::Plot* Instance::GetPlot(const GameCore::Map::IInstance& map) const {
    return map.GetPlot(GetX(), GetY());
}

// Linux XP2 RVA 0x2898710
const Simulation::DistrictWork* Instance::GetDistrict() const {
    const auto* roster = GetDistricts().production;
    return roster ? roster->GetDistrictAt(GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x28992e0
bool Instance::IsCityState(const Simulation::Initialization::Initializer& game) const {
    return game.GetConfiguration(GetOwner()).level == Simulation::Religion::minor_level;
}

// Linux XP2 RVA 0x288ce90
bool Instance::IsHuman(const Simulation::Initialization::Initializer& game) const {
    return game.GetConfiguration(GetOwner()).IsHuman();
}

// Linux XP2 RVA 0x288ceb0
bool Instance::IsAI(const Simulation::Initialization::Initializer& game) const {
    return !game.GetConfiguration(GetOwner()).IsHuman();
}

} // namespace GameCore::City

namespace Simulation::FoundCity {

// Linux XP2 RVA 0x289bdb0
bool IsGameStateLocked(const Initialization::Initializer& game) {
    return game.game_state_locks != 0;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2894940
bool Instance::IsStateLocked(const Simulation::Initialization::Initializer& game) const {
    return Simulation::FoundCity::IsGameStateLocked(game);
}

// Linux XP2 RVA 0x265afd0
const Simulation::PlotYield::PropertyMap& Instance::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2420350
Simulation::PlotYield::PropertyMap& Instance::EditDynamicProperties() { MarkEdited(&properties); return properties; }

// Linux XP2 RVA 0x288ce40
void Instance::Initialize(const Simulation::FoundCity::Parameters&) {
    identity.location = view.location = Simulation::Initialization::invalid;
    EditTrade().plot = -1;
    properties.clear();
    attributes.clear();
    attribute_arrays.clear();
}

// Linux XP2 RVA 0x2894300
void Instance::SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject> object) const {
    modifier = std::move(object);
}

// Linux XP2 RVA 0x2899300
std::shared_ptr<GameEffects::Objects::ModifierObject> Instance::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x28942c0
void Instance::UnsubscribeFromSignals(bool has_game) {
    if (!has_game) return;
    for (auto& handle : subscriptions) {
        if (auto unsubscribe = std::exchange(handle, {})) unsubscribe();
    }
}

// Linux XP2 RVA 0x20216e0
void Instance::SetAiController(Simulation::FoundCity::Hash id) { controller_id = id; }

// Linux XP2 RVA 0x2894b50
void Placement::SetName(Instance& city, const char* value) {
    const bool renamed = !city.name.empty() && city.name != value;
    city.name = value;
    if (renamed) Signal(Simulation::FoundCity::Step::renamed, &city);
    if (city.GetLocation().IsValid() && city_report)
        city_report(0xd4820ab3, city.GetComponentID());
}

// Linux XP2 RVA 0x2894e30
void Placement::SetAsOriginalCapital(Instance& city, bool value) {
    city.original_capital = value;
    Signal(Simulation::FoundCity::Step::capital_changed, &city);
    if (city_report) city_report(0x7bbbe6e0, city.GetComponentID());
}

} // namespace GameCore::City

namespace Simulation::FoundCity {

namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(std::int64_t{a} + b);
}

// Several native lists share one CityYields view in the simulator.
void mark_yield(GameCore::City::Instance& city, std::string_view field) {
    auto& variables = city.archive.variables;
    const auto it = std::ranges::find(variables, field, &FAutoArchive::Variable::name);
    if (it != variables.end()) it->dirty = true;
}

template<class CityRecord>
auto& effect(CityRecord& city, Id yield) {
    auto& rows = city.yields.value().effects;
    return static_cast<Hash>(yield) < rows.size() ? rows[yield] : city.fallback;
}

} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x288c6c0
Simulation::FoundCity::Id Instance::GetHousingPerDistrict() const { return growth.housing.housing_per_district; }

// Linux XP2 RVA 0x2428590
void Instance::ChangeHousingPerDistrict(Simulation::FoundCity::Id delta) {
    auto& amount = growth.housing.housing_per_district;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2420490
void Instance::ChangeEspionageDefenseBonus(Simulation::FoundCity::Id delta) {
    MarkEdited(&espionage_defense);
    espionage_defense = Simulation::FoundCity::add(espionage_defense, delta);
}

// Linux XP2 RVA 0x2bea3e0
Simulation::FoundCity::Id Instance::GetEspionageDefenseBonus() const { return espionage_defense; }

// Linux XP2 RVA 0x24286e0
void Instance::SetSettlerConsumePop(bool value) { settler_consume_pop = value; }

// Linux XP2 RVA 0x28214a0
bool Instance::GetSettlerConsumePop() const { return settler_consume_pop; }

// Linux XP2 RVA 0x242b3b0
void Instance::ChangePopulationUnitCreated(Simulation::FoundCity::Id delta, Simulation::FoundCity::Id unit) {
    auto& amount = population_unit_created.at(unit);
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x242b3f0
void Instance::SetPreventBypassOuterDefenses() {
    MarkEdited(&prevent_bypass);
    prevent_bypass = Simulation::FoundCity::add(prevent_bypass, 1);
}

// Linux XP2 RVA 0x242b410
void Instance::RemovePreventBypassOuterDefenses() {
    MarkEdited(&prevent_bypass);
    prevent_bypass = Simulation::FoundCity::add(prevent_bypass, -1);
}

// Linux XP2 RVA 0x242b440
void Instance::SetPreventMeleeAttackOuterDefenses() {
    MarkEdited(&prevent_melee);
    prevent_melee = Simulation::FoundCity::add(prevent_melee, 1);
}

// Linux XP2 RVA 0x242b460
void Instance::RemovePreventMeleeAttackOuterDefenses() {
    MarkEdited(&prevent_melee);
    prevent_melee = Simulation::FoundCity::add(prevent_melee, -1);
}

// Linux XP2 RVA 0x24202c0
void Instance::ChangeBuildingProductionBonus(Simulation::FoundCity::Id delta) {
    auto& bonus = city.m_iProductionBuildingChanges;
    MarkEdited(&bonus);
    bonus = Simulation::FoundCity::add(bonus, delta);
}

// Linux XP2 RVA 0x24202f0
void Instance::ChangeDistrictProductionBonus(Simulation::FoundCity::Id delta) {
    auto& bonus = city.m_iProductionDistrictChanges;
    MarkEdited(&bonus);
    bonus = Simulation::FoundCity::add(bonus, delta);
}

// Linux XP2 RVA 0x2420320
void Instance::ChangeUnitProductionBonus(Simulation::FoundCity::Id delta) {
    auto& bonus = city.m_iProductionUnitChanges;
    MarkEdited(&bonus);
    bonus = Simulation::FoundCity::add(bonus, delta);
}

// Linux XP2 RVA 0x289c2c0
Simulation::FoundCity::Id Instance::GetBuildingProductionBonus() const { return city.m_iProductionBuildingChanges; }

// Linux XP2 RVA 0x289c290
Simulation::FoundCity::Id Instance::GetDistrictProductionBonus() const { return city.m_iProductionDistrictChanges; }

// Linux XP2 RVA 0x289c260
Simulation::FoundCity::Id Instance::GetUnitProductionBonus() const { return city.m_iProductionUnitChanges; }

// Linux XP2 RVA 0x24207d0
void Instance::ChangeYieldModifierFromFaithCity(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    Simulation::FoundCity::mark_yield(*this, "m_aYieldModifierFromFaithCity");
    auto& amount = Simulation::FoundCity::effect(*this, yield).from_faith_percent;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x242b590
void Instance::ChangeYieldPerTerrainClassCities(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    MarkEdited(&per_terrain_class);
    auto& amount = static_cast<Simulation::FoundCity::Hash>(yield) < per_terrain_class.size()
        ? per_terrain_class[yield] : per_terrain_class_fallback;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2420810
void Instance::ChangeYieldPerDistrict(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    Simulation::FoundCity::mark_yield(*this, "m_aYieldPerDistrict");
    auto& amount = Simulation::FoundCity::effect(*this, yield).per_district;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2423b50
void Instance::ChangeYieldPerBuildingComplete(GameCore::YieldTypes type, int delta) {
    MarkEdited(&per_building);
    auto& amount = GameCore::YieldIndexList<int>::At(per_building, int(type), per_building_fallback);
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2860280
int Instance::GetYieldPerBuildingComplete(GameCore::YieldTypes type) {
    return GameCore::YieldIndexList<int>::At(per_building, int(type), per_building_fallback);
}

// Linux XP2 RVA 0x2423b80
void Instance::ChangeYieldPerWonderComplete(GameCore::YieldTypes type, int delta) {
    MarkEdited(&per_wonder);
    auto& amount = GameCore::YieldIndexList<int>::At(per_wonder, int(type), per_wonder_fallback);
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2860260
int Instance::GetYieldPerWonderComplete(GameCore::YieldTypes type) {
    return GameCore::YieldIndexList<int>::At(per_wonder, int(type), per_wonder_fallback);
}

// Linux XP2 RVA 0x242b550
void Instance::ChangeYieldPerFlood(GameCore::YieldTypes type, int delta) {
    MarkEdited(&plot_state.per_flood);
    auto& amount = GameCore::YieldIndexList<int>::At(plot_state.per_flood, int(type), plot_state.per_flood_fallback);
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2bf6b70
int Instance::GetYieldPerFlood(GameCore::YieldTypes type) const {
    return GameCore::YieldIndexList<int>::At(plot_state.per_flood, int(type), plot_state.per_flood_fallback);
}

// Linux XP2 RVA 0x2423bc0
void Instance::ChangeYieldPerUnitComplete(GameCore::YieldTypes type, int delta) {
    MarkEdited(&per_unit);
    auto& amount = GameCore::YieldIndexList<int>::At(per_unit, int(type), per_unit_fallback);
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x285fe40
int Instance::GetYieldPerUnitComplete(GameCore::YieldTypes type) {
    return GameCore::YieldIndexList<int>::At(per_unit, int(type), per_unit_fallback);
}

// Linux XP2 RVA 0x2428740
void Instance::ChangeExtraYieldPerPopulation(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta_q8) {
    auto& amount = Simulation::FoundCity::effect(*this, yield).extra_per_population_q8;
    amount = Simulation::FoundCity::add(amount, delta_q8);
}

// Linux XP2 RVA 0x289c490
Simulation::FoundCity::Id Instance::GetExtraYieldPerPopulation(Simulation::FoundCity::Id yield) const {
    return Simulation::FoundCity::effect(*this, yield).extra_per_population_q8;
}

// Linux XP2 RVA 0x242b510
void Instance::ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    Simulation::FoundCity::mark_yield(*this, "m_aYieldChangeBonusWithPowerModifier");
    auto& amount = Simulation::FoundCity::effect(*this, yield).powered_row_bonus;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x289c340
Simulation::FoundCity::Id Instance::GetYieldChangesBonusWithPowerModifier(Simulation::FoundCity::Id yield) const {
    return Simulation::FoundCity::effect(*this, yield).powered_row_bonus;
}

// Linux XP2 RVA 0x26adbc0
Simulation::FoundCity::Id Instance::GetYieldModifierFromFaithCity(Simulation::FoundCity::Id yield) const {
    return Simulation::FoundCity::effect(*this, yield).from_faith_percent;
}

// Linux XP2 RVA 0x2898800
void Instance::ChangeAllowIncomingRegionalStackingCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta) {
    if (yield == -1 || yield >= std::ssize(yields.value().effects)) return;
    auto& amount = Simulation::FoundCity::effect(*this, yield).regional_stacking;
    amount = Simulation::FoundCity::add(amount, delta);
}

// Linux XP2 RVA 0x2897460
void Instance::SetYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value) {
    Simulation::FoundCity::effect(*this, yield).modifier_percent = value;
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x2897520
void Instance::SetFollowerYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value) {
    Simulation::FoundCity::effect(*this, yield).follower_percent = value;
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x28975e0
void Instance::SetYieldModifierPerGovernorTitle(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value_q8) {
    Simulation::FoundCity::effect(*this, yield).per_title_percent_q8 = value_q8;
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x28976c0
void Instance::SetYieldChange(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value) {
    Simulation::FoundCity::effect(*this, yield).change = value;
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x21d5240
Simulation::FoundCity::Id Instance::GetYieldModifier(Simulation::FoundCity::Id yield) const {
    return Simulation::FoundCity::effect(*this, yield).modifier_percent;
}

// Linux XP2 RVA 0x2897580
void Instance::ChangeFollowerYieldModifier(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    Simulation::FoundCity::mark_yield(*this, "m_aFollowerYieldModifiers");
    auto& amount = Simulation::FoundCity::effect(*this, yield).follower_percent;
    amount = Simulation::FoundCity::add(amount, delta);
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x28974c0
void Instance::ChangeYieldModifier(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    auto& amount = Simulation::FoundCity::effect(*this, yield).modifier_percent;
    amount = Simulation::FoundCity::add(amount, delta);
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x2897720
void Instance::ChangeYieldChange(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    auto& amount = Simulation::FoundCity::effect(*this, yield).change;
    amount = Simulation::FoundCity::add(amount, delta);
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x2897780
void Instance::GetCityYields(std::vector<Simulation::GameAttribute>& result) const {
    const auto& rates = yields.value();
    result.resize(rates.effects.size());
    for (Simulation::FoundCity::Id yield = 0; yield < std::ssize(result); ++yield)
        result[yield] = rates.CalculateYield(yield);
}

// Linux XP2 RVA 0x2897840
void Instance::GetCityBuildingYields(std::vector<Simulation::FoundCity::BuildingYieldRow>& result) const {
    const auto& rates = yields.value();
    result.clear();
    result.reserve(rates.buildings.size());
    for (Simulation::FoundCity::Id type = 0; type < std::ssize(rates.buildings); ++type) {
        if (!GetBuildings().HasBuilding(type)) continue;
        auto& row = result.emplace_back(type, std::vector<Simulation::FoundCity::Id>(rates.effects.size()));
        for (Simulation::FoundCity::Id yield = 0; yield < std::ssize(row.amounts_q8); ++yield)
            row.amounts_q8[yield] = rates.CalculateYieldFromOwnedBuilding(type, yield);
    }
    result.shrink_to_fit();
}

// Linux XP2 RVA 0x28979d0
void Instance::GetCityBuildingPotentialYields(std::vector<Simulation::FoundCity::BuildingYieldRow>& result, bool powered) const {
    const auto& rates = yields.value();
    result.clear();
    result.reserve(rates.buildings.size());
    for (Simulation::FoundCity::Id type = 0; type < std::ssize(rates.buildings); ++type) {
        auto& row = result.emplace_back(type, std::vector<Simulation::FoundCity::Id>(rates.effects.size()));
        const auto& def = rates.buildings[type];
        if (!def.valid) continue;
        const Simulation::DistrictWork* live = nullptr;
        const Simulation::RegionalDistrict* regional = nullptr;
        const auto* roster = GetDistricts().production;
        if (def.regional_range > 0 && roster) {
            const auto* production = queue.effects.buildings;
            const Simulation::FoundCity::Id required = production && type < std::ssize(production->definitions)
                ? production->definitions[type].rules.prerequisite_district
                : def.prerequisite ? def.prerequisite->type : -1;
            if (const auto* district = required == -1 ? nullptr : roster->GetDistrict(required, false)) {
                live = district->state.instance;
                const auto it = rates.regional_districts.find(district->plot);
                if (it != rates.regional_districts.end()) regional = &it->second;
            }
        }
        for (Simulation::FoundCity::Id yield = 0; yield < std::ssize(row.amounts_q8); ++yield) {
            const auto base = rates.CalculateYieldFromBuildingType(type, yield, powered);
            auto& value = row.amounts_q8[yield];
            value = rates.ApplyYieldModifiers(base, type, yield);
            if (live) {
                value = Simulation::FoundCity::add(value, static_cast<Simulation::FoundCity::Id>(std::int64_t{live->GetExtraRegionalYield(yield)} * 256));
            } else if (regional) {
                for (const auto& extra : regional->extra) {
                    if (extra.yield == yield) value = Simulation::FoundCity::add(value, static_cast<Simulation::FoundCity::Id>(std::int64_t{extra.amount} * 256));
                }
            }
        }
    }
    result.shrink_to_fit();
}

} // namespace GameCore::City
