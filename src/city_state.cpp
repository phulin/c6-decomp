#include "c6/found_city.hpp"

#include <stdexcept>
#include <utility>

namespace c6::found_city {

// Linux XP2 RVA 0x286e3b0
const Plot& World::GetAttributes(const Map::Plot* plot) const {
    static const Plot empty;
    return plot ? GetCityAttributes(*plot) : empty;
}

// Linux XP2 RVA 0x286e3d0
const Plot& World::GetAttributes(Id index) const { return GetAttributes(Geometry().GetPlot(index)); }

// Linux XP2 RVA 0x286e400
const Plot& World::GetAttributes(Id x, Id y) const { return GetAttributes(Geometry().GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x286e430
const Plot& World::GetAttributes(PlotCoord location) const {
    return GetAttributes(Geometry().GetPlotIndex(location));
}

// Linux XP2 RVA 0x286e450
Plot& World::EditAttributes(const Map::Plot* plot) {
    if (!plot) throw std::invalid_argument("city attribute edits require a plot");
    return EditCityAttributes(*plot);
}

// Linux XP2 RVA 0x286e460
Plot& World::EditAttributes(Id index) { return EditAttributes(Geometry().GetPlot(index)); }

// Linux XP2 RVA 0x286e480
Plot& World::EditAttributes(Id x, Id y) { return EditAttributes(Geometry().GetPlotIndex(x, y)); }

// Linux XP2 RVA 0x286e4b0
Plot& World::EditAttributes(PlotCoord location) { return EditAttributes(Geometry().GetPlotIndex(location)); }

// Linux XP2 RVA 0x286e590
std::string_view World::GetOwnerCivilizationAdjective(const DistrictWork* district) const {
    const auto* rules = YieldRules();
    if (district && rules) {
        const auto owner = district->GetOwner(*rules);
        if (Hash(owner) <= initialization::Initializer::scratch_id) {
            if (const auto* player = grants.game.GetPlayer(owner))
                return player->GetCivilizationAdjective(grants.game.config);
        }
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x286e620
std::string_view World::GetName(const Record* city) {
    return city ? std::string_view(city->name) : "Unknown City";
}

// Linux XP2 RVA 0x286e710
PlotCoord World::GetLocation(const Record* city) {
    return city ? PlotCoord::Copy(city->GetLocation()) : PlotCoord::Default();
}

// Linux XP2 RVA 0x286e740
PlotCoord World::GetLocation(const DistrictWork* district, const Map& map) {
    return district ? PlotCoord::Copy(district->GetLocation(map)) : PlotCoord::Default();
}

// Linux XP2 RVA 0x286e770
NotificationTarget World::GetComponentID(const Record* city) {
    return city ? city->GetComponentID() : NotificationTarget{-1, 2, UINT32_MAX};
}

// Linux XP2 RVA 0x286e790
NotificationTarget World::GetComponentID(const DistrictWork* district, const plot_yield::Rules& rules) {
    return district ? district->GetComponentID(rules) : NotificationTarget{-1, 3, UINT32_MAX};
}

// Linux XP2 RVA 0x1fcd0d0
const CityBuildQueue& Record::GetBuildQueue() const { return queue; }

// Linux XP2 RVA 0x1fe24a0
const CityDistricts& Record::GetDistricts() const { return districts; }

// Linux XP2 RVA 0x1fe26d0
const CityBuildings& Record::GetBuildings() const { return buildings; }

// Linux XP2 RVA 0x1fe4ba0
const CityGrowth& Record::GetGrowth() const { return city.growth; }

// Linux XP2 RVA 0x241f9a0
CityGrowth& Record::EditGrowth() { return city.growth; }

// Linux XP2 RVA 0x28bdee0
CityTurnManager& Record::EditTurnManager() { return turn_manager; }

// Linux XP2 RVA 0x20bd090
bool Record::IsDelayedDeath() const { return queue.effects.delayed_death; }

// Linux XP2 RVA 0x1fe4bd0
const CityCitizens& Record::GetCitizens() const { return citizens; }

// Linux XP2 RVA 0x1fe5080
const CityPower& Record::GetPower() const { return turn.power; }

// Linux XP2 RVA 0x1fe56d0
bool Record::IsCapital() const { return identity.capital; }

// Linux XP2 RVA 0x1fe5be0
const identity::CulturalIdentity& Record::GetCulturalIdentity() const { return identity; }

// Linux XP2 RVA 0x2002a70
const religion::CityReligion& Record::GetReligion() const { return faith; }

// Linux XP2 RVA 0x2002be0
const CityResources& Record::GetResources() const { return resources; }

// Linux XP2 RVA 0x200de00
const CityGold& Record::GetGold() const { return gold; }

// Linux XP2 RVA 0x241fea0
CityGold& Record::EditGold() { return gold; }

// Linux XP2 RVA 0x20de150
const CityCulture& Record::GetCulture() const { return turn.culture; }

// Linux XP2 RVA 0x20e0360
const trade::CityTrade& Record::GetTrade() const { return trade; }

// Linux XP2 RVA 0x21d52f0
const CityCombat& Record::GetCombat() const { return turn.combat; }

// Linux XP2 RVA 0x241f750
CityCombat& Record::EditCombat() { return turn.combat; }

// Linux XP2 RVA 0x1fe2290
Id Record::GetOwner() const { return key.owner; }

// Linux XP2 RVA 0x1fe2720
Hash Record::GetID() const { return key.id; }

// Linux XP2 RVA 0x1fe2200
NotificationTarget Record::GetComponentID() const {
    return {static_cast<std::int16_t>(key.owner), 2, key.id};
}

// Linux XP2 RVA 0x28949a0
void Record::SetComponentID(Id owner, Hash id) {
    key.id = id;
    key.owner = owner;
    archive_id = GetComponentID().GetBits();
    // Local views hold the owner or key that native children read from their parent.
    identity.owner = owner;
    plot_state.key = trade.key = key;
}

// Linux XP2 RVA 0x1fe29b0
const PlotCoord& Record::GetLocation() const { return identity.location; }

// Linux XP2 RVA 0x285fbf0
Id Record::GetX() const { return identity.location.x; }

// Linux XP2 RVA 0x285fc00
Id Record::GetY() const { return identity.location.y; }

// Linux XP2 RVA 0x288cee0
const Map::Plot* Record::GetPlot(const Map& map) const {
    return map.GetPlot(GetX(), GetY());
}

// Linux XP2 RVA 0x2898710
const DistrictWork* Record::GetDistrict() const {
    const auto* roster = GetDistricts().production;
    return roster ? roster->GetDistrictAt(GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x28992e0
bool Record::IsCityState(const initialization::Initializer& game) const {
    return game.GetConfiguration(GetOwner()).level == religion::minor_level;
}

// Linux XP2 RVA 0x288ce90
bool Record::IsHuman(const initialization::Initializer& game) const {
    return game.GetConfiguration(GetOwner()).IsHuman();
}

// Linux XP2 RVA 0x288ceb0
bool Record::IsAI(const initialization::Initializer& game) const {
    return !game.GetConfiguration(GetOwner()).IsHuman();
}

// Linux XP2 RVA 0x289bdb0
bool IsGameStateLocked(const initialization::Initializer& game) {
    return game.game_state_locks != 0;
}

// Linux XP2 RVA 0x2894940
bool Record::IsStateLocked(const initialization::Initializer& game) const {
    return IsGameStateLocked(game);
}

// Linux XP2 RVA 0x265afd0
const plot_yield::PropertyMap& Record::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2420350
plot_yield::PropertyMap& Record::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x288ce40
void Record::Initialize(const Parameters&) {
    identity.location = view.location = initialization::invalid;
    trade.plot = -1;
    properties.clear();
    attributes.clear();
    attribute_arrays.clear();
}

// Linux XP2 RVA 0x2894300
void Record::SetModifierObject(std::shared_ptr<modifiers::ModifierObject> object) const {
    modifier = std::move(object);
}

// Linux XP2 RVA 0x2899300
std::shared_ptr<modifiers::ModifierObject> Record::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x28942c0
void Record::UnsubscribeFromSignals(bool has_game) {
    if (!has_game) return;
    for (auto& handle : subscriptions) {
        if (auto unsubscribe = std::exchange(handle, {})) unsubscribe();
    }
}

// Linux XP2 RVA 0x20216e0
void Record::SetAiController(Hash id) { controller_id = id; }

// Linux XP2 RVA 0x2894b50
void World::SetName(Record& city, const char* value) {
    const bool renamed = !city.name.empty() && city.name != value;
    city.name = value;
    if (renamed) Signal(Step::renamed, &city);
    if (city.GetLocation().IsValid() && city_report)
        city_report(0xd4820ab3, city.GetComponentID());
}

// Linux XP2 RVA 0x2894e30
void World::SetAsOriginalCapital(Record& city, bool value) {
    city.original_capital = value;
    Signal(Step::capital_changed, &city);
    if (city_report) city_report(0x7bbbe6e0, city.GetComponentID());
}

namespace {

Id add(Id a, Id b) {
    return static_cast<Id>(std::int64_t{a} + b);
}

template<class CityRecord>
auto& effect(CityRecord& city, Id yield) {
    auto& rows = city.yields.value().effects;
    return static_cast<Hash>(yield) < rows.size() ? rows[yield] : city.fallback;
}

} // namespace

// Linux XP2 RVA 0x288c6c0
Id Record::GetHousingPerDistrict() const { return growth.housing.housing_per_district; }

// Linux XP2 RVA 0x2428590
void Record::ChangeHousingPerDistrict(Id delta) {
    auto& amount = growth.housing.housing_per_district;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2420490
void Record::ChangeEspionageDefenseBonus(Id delta) {
    espionage_defense = add(espionage_defense, delta);
}

// Linux XP2 RVA 0x2bea3e0
Id Record::GetEspionageDefenseBonus() const { return espionage_defense; }

// Linux XP2 RVA 0x24286e0
void Record::SetSettlerConsumePop(bool value) { settler_consume_pop = value; }

// Linux XP2 RVA 0x28214a0
bool Record::GetSettlerConsumePop() const { return settler_consume_pop; }

// Linux XP2 RVA 0x242b3b0
void Record::ChangePopulationUnitCreated(Id delta, Id unit) {
    auto& amount = population_unit_created.at(unit);
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x242b3f0
void Record::SetPreventBypassOuterDefenses() { prevent_bypass = add(prevent_bypass, 1); }

// Linux XP2 RVA 0x242b410
void Record::RemovePreventBypassOuterDefenses() { prevent_bypass = add(prevent_bypass, -1); }

// Linux XP2 RVA 0x242b440
void Record::SetPreventMeleeAttackOuterDefenses() { prevent_melee = add(prevent_melee, 1); }

// Linux XP2 RVA 0x242b460
void Record::RemovePreventMeleeAttackOuterDefenses() { prevent_melee = add(prevent_melee, -1); }

// Linux XP2 RVA 0x24202c0
void Record::ChangeBuildingProductionBonus(Id delta) {
    auto& bonus = yields.value().building.bonus;
    bonus = add(bonus, delta);
}

// Linux XP2 RVA 0x24202f0
void Record::ChangeDistrictProductionBonus(Id delta) {
    auto& bonus = yields.value().district.bonus;
    bonus = add(bonus, delta);
}

// Linux XP2 RVA 0x2420320
void Record::ChangeUnitProductionBonus(Id delta) {
    auto& bonus = yields.value().unit.bonus;
    bonus = add(bonus, delta);
}

// Linux XP2 RVA 0x289c2c0
Id Record::GetBuildingProductionBonus() const { return yields.value().building.bonus; }

// Linux XP2 RVA 0x289c290
Id Record::GetDistrictProductionBonus() const { return yields.value().district.bonus; }

// Linux XP2 RVA 0x289c260
Id Record::GetUnitProductionBonus() const { return yields.value().unit.bonus; }

// Linux XP2 RVA 0x24207d0
void Record::ChangeYieldModifierFromFaithCity(Id yield, Id delta) {
    auto& amount = effect(*this, yield).from_faith_percent;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x242b590
void Record::ChangeYieldPerTerrainClassCities(Id yield, Id delta) {
    auto& amount = static_cast<Hash>(yield) < per_terrain_class.size()
        ? per_terrain_class[yield] : per_terrain_class_fallback;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2420810
void Record::ChangeYieldPerDistrict(Id yield, Id delta) {
    auto& amount = effect(*this, yield).per_district;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2423b50
void Record::ChangeYieldPerBuildingComplete(Id yield, Id delta) {
    auto& amount = static_cast<Hash>(yield) < per_building.size() ? per_building[yield] : per_building_fallback;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x285fe40
Id Record::GetYieldPerUnitComplete(Id yield) const {
    return static_cast<Hash>(yield) < per_unit.size() ? per_unit[yield] : per_unit_fallback;
}

// Linux XP2 RVA 0x2428740
void Record::ChangeExtraYieldPerPopulation(Id yield, Id delta_q8) {
    auto& amount = effect(*this, yield).extra_per_population_q8;
    amount = add(amount, delta_q8);
}

// Linux XP2 RVA 0x289c490
Id Record::GetExtraYieldPerPopulation(Id yield) const {
    return effect(*this, yield).extra_per_population_q8;
}

// Linux XP2 RVA 0x242b510
void Record::ChangeYieldChangesBonusWithPowerModifier(Id yield, Id delta) {
    auto& amount = effect(*this, yield).powered_row_bonus;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x289c340
Id Record::GetYieldChangesBonusWithPowerModifier(Id yield) const {
    return effect(*this, yield).powered_row_bonus;
}

// Linux XP2 RVA 0x26adbc0
Id Record::GetYieldModifierFromFaithCity(Id yield) const {
    return effect(*this, yield).from_faith_percent;
}

// Linux XP2 RVA 0x2898800
void Record::ChangeAllowIncomingRegionalStackingCount(Id yield, Id delta) {
    if (yield == -1 || yield >= std::ssize(yields.value().effects)) return;
    auto& amount = effect(*this, yield).regional_stacking;
    amount = add(amount, delta);
}

// Linux XP2 RVA 0x2897580
void Record::ChangeFollowerYieldModifier(Id yield, Id delta) {
    auto& amount = effect(*this, yield).follower_percent;
    amount = add(amount, delta);
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x2897720
void Record::ChangeYieldChange(Id yield, Id delta) {
    auto& amount = effect(*this, yield).change;
    amount = add(amount, delta);
    if (yield_report) yield_report(0xef1e2348, GetComponentID(), yield);
}

// Linux XP2 RVA 0x2897780
void Record::GetCityYields(std::vector<GameAttribute>& result) const {
    const auto& rates = yields.value();
    result.resize(rates.effects.size());
    for (Id yield = 0; yield < std::ssize(result); ++yield)
        result[yield] = rates.CalculateYield(yield);
}

// Linux XP2 RVA 0x2897840
void Record::GetCityBuildingYields(std::vector<BuildingYieldRow>& result) const {
    const auto& rates = yields.value();
    result.clear();
    result.reserve(rates.buildings.size());
    for (Id type = 0; type < std::ssize(rates.buildings); ++type) {
        if (!GetBuildings().HasBuilding(type)) continue;
        auto& row = result.emplace_back(type, std::vector<Id>(rates.effects.size()));
        for (Id yield = 0; yield < std::ssize(row.amounts_q8); ++yield)
            row.amounts_q8[yield] = rates.CalculateYieldFromOwnedBuilding(type, yield);
    }
    result.shrink_to_fit();
}

// Linux XP2 RVA 0x28979d0
void Record::GetCityBuildingPotentialYields(std::vector<BuildingYieldRow>& result, bool powered) const {
    const auto& rates = yields.value();
    result.clear();
    result.reserve(rates.buildings.size());
    for (Id type = 0; type < std::ssize(rates.buildings); ++type) {
        auto& row = result.emplace_back(type, std::vector<Id>(rates.effects.size()));
        const auto& def = rates.buildings[type];
        if (!def.valid) continue;
        const DistrictWork* live = nullptr;
        const RegionalDistrict* regional = nullptr;
        const auto* roster = GetDistricts().production;
        if (def.regional_range > 0 && roster) {
            const auto* production = queue.effects.buildings;
            const Id required = production && type < std::ssize(production->definitions)
                ? production->definitions[type].rules.prerequisite_district
                : def.prerequisite ? def.prerequisite->type : -1;
            if (const auto* district = required == -1 ? nullptr : roster->GetDistrict(required, false)) {
                live = district->state.instance;
                const auto it = rates.regional_districts.find(district->plot);
                if (it != rates.regional_districts.end()) regional = &it->second;
            }
        }
        for (Id yield = 0; yield < std::ssize(row.amounts_q8); ++yield) {
            const auto base = rates.CalculateYieldFromBuildingType(type, yield, powered);
            auto& value = row.amounts_q8[yield];
            value = rates.ApplyYieldModifiers(base, type, yield);
            if (live) {
                value = add(value, static_cast<Id>(std::int64_t{live->GetExtraRegionalYield(yield)} * 256));
            } else if (regional) {
                for (const auto& extra : regional->extra) {
                    if (extra.yield == yield) value = add(value, static_cast<Id>(std::int64_t{extra.amount} * 256));
                }
            }
        }
    }
    result.shrink_to_fit();
}

} // namespace c6::found_city

#if 0 // XP2 scaffold
// GameCore::City::CManager
// XP2 pending 0x286e4d0
const char * GameCore::City::CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    throw "TODO: reconstruct 0x286e4d0";
}
// XP2 pending 0x286e520
const char * GameCore::City::CManager::GetTypeName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e520";
}
// XP2 pending 0x286e550
const char * GameCore::City::CManager::GetOwnerName(const GameCore::District::Instance * pkDistrict) {
    throw "TODO: reconstruct 0x286e550";
}
// XP2 pending 0x286e650
const char * GameCore::City::CManager::GetName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e650";
}
// XP2 pending 0x286e680
const char * GameCore::City::CManager::GetOwnerName(const GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x286e680";
}
// XP2 pending 0x286e6c0
const char * GameCore::City::CManager::GetOwnerName(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e6c0";
}
// XP2 pending 0x286e5d0
const char * GameCore::City::CManager::GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID) {
    throw "TODO: reconstruct 0x286e5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Instance::BuildingYields
// XP2 pending 0x2718770
GameCore::City::Instance::BuildingYields::~BuildingYields() {
    throw "TODO: reconstruct 0x2718770";
}
// XP2 pending 0x271bc90
GameCore::City::Instance::BuildingYields & GameCore::City::Instance::BuildingYields::operator=(const GameCore::City::Instance::BuildingYields &) {
    throw "TODO: reconstruct 0x271bc90";
}
// XP2 pending 0x271bcb0
GameCore::City::Instance::BuildingYields::BuildingYields(const GameCore::City::Instance::BuildingYields &) {
    throw "TODO: reconstruct 0x271bcb0";
}
// XP2 pending 0x28b8980
GameCore::City::Instance::BuildingYields::BuildingYields() {
    throw "TODO: reconstruct 0x28b8980";
}
#endif // XP2 scaffold
