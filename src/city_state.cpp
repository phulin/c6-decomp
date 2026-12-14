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
CityGrowth& Record::EditGrowth() { MarkEdited(&city.growth); return city.growth; }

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
CityGold& Record::EditGold() { MarkEdited(&gold); return gold; }

// Linux XP2 RVA 0x20de150
const CityCulture& Record::GetCulture() const { return turn.culture; }

// Linux XP2 RVA 0x20e0360
const trade::CityTrade& Record::GetTrade() const { return trade; }

// Linux XP2 RVA 0x21d52f0
const CityCombat& Record::GetCombat() const { return turn.combat; }

// Linux XP2 RVA 0x241f750
CityCombat& Record::EditCombat() { MarkEdited(&turn.combat); return turn.combat; }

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
    MarkEdited(&key.id);
    key.id = id;
    MarkEdited(&key.owner);
    key.owner = owner;
    archive.SetID(GetComponentID().GetBits());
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
plot_yield::PropertyMap& Record::EditDynamicProperties() { MarkEdited(&properties); return properties; }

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
// GameCore::City::Instance::BuildingYields
// XP2 pending 0x2718770
GameCore::City::Instance::BuildingYields::~BuildingYields() {
    /* XP2 assembly
    0x2718770: add    rdi,0x8
    0x2718774: jmp    1fa1050 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    */
    throw "TODO: reconstruct 0x2718770";
}
// XP2 pending 0x271bc90
GameCore::City::Instance::BuildingYields & GameCore::City::Instance::BuildingYields::operator=(const GameCore::City::Instance::BuildingYields &) {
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
    throw "TODO: reconstruct 0x271bc90";
}
// XP2 pending 0x271bcb0
GameCore::City::Instance::BuildingYields::BuildingYields(const GameCore::City::Instance::BuildingYields &) {
    /* XP2 assembly
    0x271bcb0: mov    eax,DWORD PTR [rsi]
    0x271bcb2: mov    DWORD PTR [rdi],eax
    0x271bcb4: add    rdi,0x8
    0x271bcb8: add    rsi,0x8
    0x271bcbc: jmp    1e1b8a0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    */
    throw "TODO: reconstruct 0x271bcb0";
}
// XP2 pending 0x28b8980
GameCore::City::Instance::BuildingYields::BuildingYields() {
    /* XP2 assembly
    0x28b8980: add    rdi,0x8
    0x28b8984: jmp    1f4cf00 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    */
    throw "TODO: reconstruct 0x28b8980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Manager
// XP2 pending 0x28bc470
FAutoArchive * GameCore::City::Manager::CreateCity(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x28bc470: push   r15
    0x28bc472: push   r14
    0x28bc474: push   rbx
    0x28bc475: sub    rsp,0x10
    0x28bc479: mov    r14,rsi
    0x28bc47c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc481: lea    r15,[rsp+0x8]
    0x28bc486: mov    rdi,r15
    0x28bc489: mov    rsi,rax
    0x28bc48c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc491: mov    rdi,r15
    0x28bc494: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc499: mov    edi,eax
    0x28bc49b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc4a0: mov    rdi,rax
    0x28bc4a3: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x28bc4a8: mov    rbx,rax
    0x28bc4ab: mov    rdi,r15
    0x28bc4ae: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28bc4b3: mov    rdi,rbx
    0x28bc4b6: mov    esi,eax
    0x28bc4b8: call   1f59ea0 <GameCore::Player::Cities::CreateAt(unsigned int)@plt>
    0x28bc4bd: mov    rbx,rax
    0x28bc4c0: test   rbx,rbx
    0x28bc4c3: je     28bc4f2
    0x28bc4c5: mov    rdi,rbx
    0x28bc4c8: call   1f620e0 <GameCore::City::Instance::GetAutoArchive()@plt>
    0x28bc4cd: mov    rdi,rax
    0x28bc4d0: mov    rsi,r14
    0x28bc4d3: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x28bc4d8: mov    rdi,rbx
    0x28bc4db: call   1e66ff0 <GameCore::City::Instance::PostAutoArchiveCreate()@plt>
    0x28bc4e0: mov    rdi,rbx
    0x28bc4e3: call   1e8d1b0 <GameCore::City::Instance::RestoreVisualState()@plt>
    0x28bc4e8: mov    rdi,rbx
    0x28bc4eb: call   1f620e0 <GameCore::City::Instance::GetAutoArchive()@plt>
    0x28bc4f0: jmp    28bc4f4
    0x28bc4f2: xor    eax,eax
    0x28bc4f4: add    rsp,0x10
    0x28bc4f8: pop    rbx
    0x28bc4f9: pop    r14
    0x28bc4fb: pop    r15
    0x28bc4fd: ret
    */
    throw "TODO: reconstruct 0x28bc470";
}
// XP2 pending 0x28bc500
bool GameCore::City::Manager::DestroyCity(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x28bc500: push   rbx
    0x28bc501: sub    rsp,0x10
    0x28bc505: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc50a: lea    rbx,[rsp+0x8]
    0x28bc50f: mov    rdi,rbx
    0x28bc512: mov    rsi,rax
    0x28bc515: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc51a: mov    rdi,rbx
    0x28bc51d: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x28bc522: test   rax,rax
    0x28bc525: je     28bc538
    0x28bc527: mov    esi,0x1
    0x28bc52c: mov    rdi,rax
    0x28bc52f: call   1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x28bc534: mov    al,0x1
    0x28bc536: jmp    28bc53a
    0x28bc538: xor    eax,eax
    0x28bc53a: add    rsp,0x10
    0x28bc53e: pop    rbx
    0x28bc53f: ret
    */
    throw "TODO: reconstruct 0x28bc500";
}
// XP2 pending 0x28bc600
FAutoArchive * GameCore::City::Manager::CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x28bc600: push   r15
    0x28bc602: push   r14
    0x28bc604: push   rbx
    0x28bc605: sub    rsp,0x10
    0x28bc609: mov    r14,rsi
    0x28bc60c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc611: lea    r15,[rsp+0x8]
    0x28bc616: mov    rdi,r15
    0x28bc619: mov    rsi,rax
    0x28bc61c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc621: mov    rdi,r15
    0x28bc624: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc629: mov    edi,eax
    0x28bc62b: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc630: mov    rdi,rax
    0x28bc633: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x28bc638: mov    rbx,rax
    0x28bc63b: mov    rdi,r15
    0x28bc63e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28bc643: mov    rdi,rbx
    0x28bc646: mov    esi,eax
    0x28bc648: call   1e155a0 <GameCore::Player::Districts::CreateAt(unsigned int)@plt>
    0x28bc64d: mov    rbx,rax
    0x28bc650: test   rbx,rbx
    0x28bc653: je     28bc67a
    0x28bc655: mov    rdi,rbx
    0x28bc658: call   1eaf030 <GameCore::District::Instance::GetAutoArchive()@plt>
    0x28bc65d: mov    rdi,rax
    0x28bc660: mov    rsi,r14
    0x28bc663: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x28bc668: mov    rdi,rbx
    0x28bc66b: call   1efea00 <GameCore::District::Instance::RestoreVisualState()@plt>
    0x28bc670: mov    rdi,rbx
    0x28bc673: call   1eaf030 <GameCore::District::Instance::GetAutoArchive()@plt>
    0x28bc678: jmp    28bc67c
    0x28bc67a: xor    eax,eax
    0x28bc67c: add    rsp,0x10
    0x28bc680: pop    rbx
    0x28bc681: pop    r14
    0x28bc683: pop    r15
    0x28bc685: ret
    */
    throw "TODO: reconstruct 0x28bc600";
}
// XP2 pending 0x28bc690
bool GameCore::City::Manager::DestroyDistrict(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x28bc690: push   r14
    0x28bc692: push   rbx
    0x28bc693: push   rax
    0x28bc694: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x28bc699: mov    r14,rsp
    0x28bc69c: mov    rdi,r14
    0x28bc69f: mov    rsi,rax
    0x28bc6a2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x28bc6a7: mov    rdi,r14
    0x28bc6aa: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28bc6af: mov    edi,eax
    0x28bc6b1: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x28bc6b6: mov    rdi,rax
    0x28bc6b9: call   1f4cde0 <GameCore::Player::Instance::EditDistricts()@plt>
    0x28bc6be: mov    rbx,rax
    0x28bc6c1: mov    rdi,r14
    0x28bc6c4: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x28bc6c9: test   rax,rax
    0x28bc6cc: je     28bc6dd
    0x28bc6ce: mov    rdi,rbx
    0x28bc6d1: mov    rsi,rax
    0x28bc6d4: call   1e6e070 <GameCore::Player::Districts::Destroy(GameCore::District::Instance*)@plt>
    0x28bc6d9: mov    al,0x1
    0x28bc6db: jmp    28bc6df
    0x28bc6dd: xor    eax,eax
    0x28bc6df: add    rsp,0x8
    0x28bc6e3: pop    rbx
    0x28bc6e4: pop    r14
    0x28bc6e6: ret
    */
    throw "TODO: reconstruct 0x28bc690";
}
// XP2 pending 0x28ba220
uint GameCore::City::Manager::GetNumOriginalAICities(bool neverHuman) {
    /* XP2 assembly
    0x28ba220: push   rbp
    0x28ba221: push   r15
    0x28ba223: push   r14
    0x28ba225: push   r13
    0x28ba227: push   r12
    0x28ba229: push   rbx
    0x28ba22a: sub    rsp,0x28
    0x28ba22e: mov    DWORD PTR [rsp+0x4],edi
    0x28ba232: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x28ba237: mov    QWORD PTR [rsp+0x10],rax
    0x28ba23c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28ba241: mov    rdi,rax
    0x28ba244: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x28ba249: mov    rbp,rax
    0x28ba24c: mov    rdi,rbp
    0x28ba24f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28ba254: mov    rbx,rax
    0x28ba257: mov    rdi,rbp
    0x28ba25a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28ba25f: mov    QWORD PTR [rsp+0x18],rax
    0x28ba264: cmp    rbx,rax
    0x28ba267: je     28ba371
    0x28ba26d: mov    DWORD PTR [rsp],0x0
    0x28ba274: lea    rbp,[rsp+0x20]
    0x28ba279: lea    r14,[rsp+0x8]
    0x28ba27e: xchg   ax,ax
    0x28ba280: mov    rdi,QWORD PTR [rbx]
    0x28ba283: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28ba288: mov    rdi,rax
    0x28ba28b: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x28ba290: mov    r15,rax
    0x28ba293: mov    rdi,r15
    0x28ba296: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x28ba29b: mov    QWORD PTR [rsp+0x20],rax
    0x28ba2a0: jmp    28ba2b8
    0x28ba2a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28ba2b0: mov    rdi,rbp
    0x28ba2b3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x28ba2b8: mov    rdi,r15
    0x28ba2bb: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x28ba2c0: mov    QWORD PTR [rsp+0x8],rax
    0x28ba2c5: mov    rdi,rbp
    0x28ba2c8: mov    rsi,r14
    0x28ba2cb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x28ba2d0: test   al,al
    0x28ba2d2: je     28ba360
    0x28ba2d8: mov    rdi,rbp
    0x28ba2db: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28ba2e0: mov    rdi,rax
    0x28ba2e3: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x28ba2e8: test   al,al
    0x28ba2ea: jne    28ba2b0
    0x28ba2ec: mov    rdi,rbp
    0x28ba2ef: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28ba2f4: mov    rdi,rax
    0x28ba2f7: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x28ba2fc: mov    r12d,eax
    0x28ba2ff: cmp    r12d,0xffffffff
    0x28ba303: je     28ba2b0
    0x28ba305: mov    edi,r12d
    0x28ba308: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28ba30d: mov    r13,rax
    0x28ba310: mov    rdi,r13
    0x28ba313: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x28ba318: test   al,al
    0x28ba31a: je     28ba2b0
    0x28ba31c: mov    rdi,r13
    0x28ba31f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x28ba324: test   al,al
    0x28ba326: je     28ba2b0
    0x28ba328: cmp    BYTE PTR [rsp+0x4],0x0
    0x28ba32d: je     28ba352
    0x28ba32f: mov    rdi,QWORD PTR [rsp+0x10]
    0x28ba334: mov    esi,r12d
    0x28ba337: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x28ba33c: mov    rdi,rax
    0x28ba33f: call   1fb87c8 <GameCore::Configuration::Player::Instance::GetNickName() const@plt>
    0x28ba344: test   rax,rax
    0x28ba347: je     28ba352
    0x28ba349: cmp    BYTE PTR [rax],0x0
    0x28ba34c: jne    28ba2b0
    0x28ba352: add    DWORD PTR [rsp],0x1
    0x28ba356: jmp    28ba2b0
    0x28ba35b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28ba360: add    rbx,0x8
    0x28ba364: cmp    rbx,QWORD PTR [rsp+0x18]
    0x28ba369: jne    28ba280
    0x28ba36f: jmp    28ba378
    0x28ba371: mov    DWORD PTR [rsp],0x0
    0x28ba378: mov    eax,DWORD PTR [rsp]
    0x28ba37b: add    rsp,0x28
    0x28ba37f: pop    rbx
    0x28ba380: pop    r12
    0x28ba382: pop    r13
    0x28ba384: pop    r14
    0x28ba386: pop    r15
    0x28ba388: pop    rbp
    0x28ba389: ret
    */
    throw "TODO: reconstruct 0x28ba220";
}
#endif // XP2 scaffold
