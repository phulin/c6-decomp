#include "c6/plot_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>

namespace c6 {
namespace {

std::int32_t negate_amount(std::int32_t amount) {
    return static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(amount));
}

// Each native loop clears the list, then copies entries until the first match.
// Its matched flag also suppresses copying all subsequent entries.
template<class Row, class Match>
void retain_prefix(std::vector<Row>& rows, Match matches) {
    rows.erase(std::ranges::find_if(rows, matches), rows.end());
}

} // namespace

namespace plot_yield {

// Linux XP2 RVA 0x242b550
void CityState::ChangeYieldPerFlood(Index yield, Index amount) {
    auto& value = static_cast<Hash>(yield) < per_flood.size() ? per_flood[yield] : per_flood_fallback;
    value = static_cast<Index>(static_cast<Hash>(value) + amount);
}

// Linux XP2 RVA 0x2897f90
void CityState::AddCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount) {
    if (improvement != -1 && amount > 0) {
        terrain_modifiers.push_back({terrain, improvement, {yield, amount}});
    }
}

// Linux XP2 RVA 0x2897fd0
void CityState::RemoveCityTerrainModifier(Index terrain, Index improvement, Index, Index amount) {
    if (improvement == -1 || amount <= 0) return;
    // At 0x2898058 any one of these three comparisons stops the copy. Yield is unused.
    retain_prefix(terrain_modifiers, [&](const TerrainModifier& row) {
        return row.terrain == terrain || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x2898350
void CityState::AddYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield != -1 && improvement != -1) class_modifiers.push_back({improvement, {yield, amount}});
}

// Linux XP2 RVA 0x2898390
void CityState::RemoveYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield == -1 || improvement == -1) return;
    retain_prefix(class_modifiers, [&](const TerrainClassModifier& row) {
        return row.change.yield == yield || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x28981d0
void CityState::AddCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement != -1 && terrain != -1) valid_terrains.push_back({terrain, improvement});
}

// Linux XP2 RVA 0x2898200
void CityState::RemoveCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement == -1 || terrain == -1) return;
    retain_prefix(valid_terrains, [&](const ValidTerrain& row) {
        return row.terrain == terrain || row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x28982f0
bool CityState::HasCityValidTerrainImprovement(Index improvement, Index terrain) const {
    return std::ranges::any_of(valid_terrains, [&](const ValidTerrain& row) {
        return row.terrain == terrain && row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x2898eb0
void CityState::AddCityAllowedImprovement(Index improvement) {
    allowed_improvements.push_back(improvement);
}

// Linux XP2 RVA 0x2898ed0
void CityState::RemoveCityAllowedImprovement(Index improvement) {
    auto found = std::ranges::find(allowed_improvements, improvement);
    if (found != allowed_improvements.end()) allowed_improvements.erase(found);
}

// Linux XP2 RVA 0x2898fb0
bool CityState::GetCityAllowedImprovement(Index improvement) const {
    return std::ranges::find(allowed_improvements, improvement) != allowed_improvements.end();
}

// Linux XP2 RVA 0x2b12ef0
void Player::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    Index yield, Index person_class, Index resource, Index amount) {
    if (amount < 0) {
        retain_prefix(resource_modifiers, [&](const ResourceModifier& row) {
            return row.yield == yield && row.person_class == person_class && row.resource == resource
                && row.amount == negate_amount(amount);
        });
    } else if (yield != -1 && person_class != -1 && resource != -1) {
        resource_modifiers.push_back({yield, person_class, resource, amount});
    }
}

} // namespace plot_yield

namespace plot_effects {
namespace {

plot_yield::ImprovementInstance resolve(const PlotTarget& target) {
    if (target.rules && target.location && target.location().IsValid()) {
        if (const auto* plot = target.rules->map.GetPlot(target.location())) {
            return target.rules->plots.at(plot->index).EditImprovement();
        }
    }
    return plot_yield::ImprovementInstance(nullptr);
}

bool adjust(const PlotTarget& target, Hash key, Index amount) {
    auto instance = resolve(target);
    if (!instance.IsValid()) return false;
    const auto& properties = instance.GetProperties();
    const auto found = properties.find(key);
    const auto previous = found == properties.end() ? 0 : found->second.AsInt();
    auto* values = instance.EditProperties();
    if (!values) return false;
    (*values)[key].Set(static_cast<Index>(static_cast<Hash>(previous) + amount));
    return true;
}

} // namespace

// Linux XP2 RVA 0x234d830
bool AdjustImprovementProperty::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    key = initialization::MakeHash(args.key.c_str());
    return true;
}

// Linux XP2 RVA 0x234d920
bool AdjustImprovementProperty::Apply(const PlotTarget& target) const {
    return adjust(target, key, amount);
}

// Linux XP2 RVA 0x234da10
bool AdjustImprovementProperty::Remove(const PlotTarget& target) const {
    return adjust(target, key, negate_amount(amount));
}

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const Arguments& args) {
    scaling_factor = player_effects::AsInt(args.scaling_factor_q8);
    return true;
}

// Linux XP2 RVA 0x23ae2a0
bool GrantImprovementAdjacentYields::Apply(const PlotTarget& target) const {
    auto instance = resolve(target);
    if (!instance.IsValid() || !instance.EditProperties()) return false;
    Property changes = target.create_map ? target.create_map()
        : Property{.type = 10, .entries = std::make_shared<plot_yield::PropertyMap>()};
    if ((changes.type != 10 && changes.type != 22) || !changes.entries) return false;
    const auto& rules = *target.rules;
    for (Index direction = 0; direction < 6; ++direction) {
        const auto* neighbor = rules.map.GetAdjacentPlot(target.location(), direction);
        if (!neighbor) continue;
        for (Index yield = 0; static_cast<Hash>(yield) < rules.defs.yields.size(); ++yield) {
            const auto hash = rules.defs.yields[yield].hash;
            const auto found = changes.entries->find(hash);
            const auto previous = found == changes.entries->end() ? 0 : found->second.AsInt();
            const auto value = rules.GetPlotYield(*neighbor, yield);
            const auto delta = std::int64_t{value} * scaling_factor / 100;
            (*changes.entries)[hash].Set(static_cast<Index>(previous + delta));
        }
    }
    // Commit only after the entire scan. Neighbor queries can still see the old grant.
    auto* properties = instance.EditProperties();
    if (!properties) return false;
    (*properties)[plot_yield::yield_changes] = std::move(changes);
    return true;
}

// Linux XP2 RVA 0x23ae500
bool GrantImprovementAdjacentYields::Remove(const PlotTarget& target) const {
    auto instance = resolve(target);
    if (!instance.IsValid()) return false;
    auto* properties = instance.EditProperties();
    if (!properties) return false;
    const auto found = properties->find(plot_yield::yield_changes);
    if (found != properties->end()) found->second.Clear();
    return true;
}

// Linux XP2 RVA 0x23cf710
bool AdjustCityYieldPerFlood::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23cf7d0
bool AdjustCityYieldPerFlood::Apply(CityState& city) const {
    city.ChangeYieldPerFlood(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf7f0
bool AdjustCityYieldPerFlood::Remove(CityState& city) const {
    city.ChangeYieldPerFlood(yield, negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x23d6e30
bool AdjustTerrainYieldFromAdjacentImprovements::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    terrain = args.terrain;
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d6f60
bool AdjustTerrainYieldFromAdjacentImprovements::Apply(CityState& city) const {
    city.AddCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d6f80
bool AdjustTerrainYieldFromAdjacentImprovements::Remove(CityState& city) const {
    city.RemoveCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf950
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    yield = args.yield;
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23cfa40
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Apply(CityState& city) const {
    city.AddYieldPerTerrainClassCitiesImprovement(yield, improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23cfa60
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Remove(CityState& city) const {
    city.RemoveYieldPerTerrainClassCitiesImprovement(yield, improvement, negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x2352660
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    person_class = args.person_class;
    resource = args.resource;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2352790
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Apply(Player& player) const {
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23527c0
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Remove(Player& player) const {
    // 0x23527d5 reloads the same signed amount as Apply.
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d1bf0
bool AdjustImprovementValidTerrain::Initialize(const Arguments& args) {
    improvement = args.improvement;
    terrain = args.terrain;
    return true;
}

// Linux XP2 RVA 0x23d1ca0
bool AdjustImprovementValidTerrain::Apply(CityState& city) const {
    city.AddCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23d1cc0
bool AdjustImprovementValidTerrain::Remove(CityState& city) const {
    city.RemoveCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23a2760
bool AdjustCityAllowedImprovement::Initialize(const Arguments& args) {
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23a27d0
bool AdjustCityAllowedImprovement::Apply(CityState& city) const {
    city.AddCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x23a27f0
bool AdjustCityAllowedImprovement::Remove(CityState& city) const {
    city.RemoveCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x236f6b0
bool ImprovementAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    improvement = args.improvement;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x236f8a0
bool ImprovementAdjacency::Apply(CityState& city) const {
    city.AddImprovementAdjacencyBonus(district, improvement, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x236f920
bool ImprovementAdjacency::Remove(CityState& city) const {
    city.RemoveImprovementAdjacencyBonus(district, improvement, yield);
    return true;
}

// Linux XP2 RVA 0x23ad470
bool DistrictAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad620
bool DistrictAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad6b0
bool DistrictAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield);
    return true;
}

// Linux XP2 RVA 0x23ad710
bool FeatureAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    feature = args.feature;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad900
bool FeatureAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad990
bool FeatureAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af010
bool RiverAdjacency::Initialize(const Arguments& args) {
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af170
bool RiverAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield, 1, amount);
    return true;
}

// Linux XP2 RVA 0x23af200
bool RiverAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af350
bool TerrainAdjacency::Initialize(const Arguments& args) {
    tiles_required = player_effects::AsInt(args.tiles_required_q8);
    amount = player_effects::AsInt(args.amount_q8);
    district = args.district;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af540
bool TerrainAdjacency::Apply(CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23af5d0
bool TerrainAdjacency::Remove(CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield);
    return true;
}

} // namespace plot_effects
} // namespace c6

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedImprovement
// XP2 pending 0x24359b0
c6::plot_effects::AdjustCityAllowedImprovement::~AdjustCityAllowedImprovement() {
    /* XP2 assembly
    0x24359b0: push   rbx
    0x24359b1: mov    rbx,rdi
    0x24359b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24359b9: mov    rdi,rbx
    0x24359bc: pop    rbx
    0x24359bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24359b0";
}
// XP2 pending 0x25771f0
c6::plot_effects::AdjustCityAllowedImprovement::AdjustCityAllowedImprovement() {
    /* XP2 assembly
    0x25771f0: push   rbx
    0x25771f1: mov    rbx,rdi
    0x25771f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25771f9: mov    rax,QWORD PTR [rip+0x15a3e58]        # 3b1b058 <vtable for GameEffects::Effects::AdjustCityAllowedImprovement+0xcabc0>
    0x2577200: add    rax,0x10
    0x2577204: mov    QWORD PTR [rbx],rax
    0x2577207: pop    rbx
    0x2577208: ret
    */
    throw "TODO: reconstruct 0x25771f0";
}
// XP2 pending 0x23a2740
const char * c6::plot_effects::AdjustCityAllowedImprovement::GetTypeName() {
    /* XP2 assembly
    0x23a2740: lea    rax,[rip+0xafb679]        # 2e9ddc0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8690>
    0x23a2747: ret
    */
    throw "TODO: reconstruct 0x23a2740";
}
// XP2 pending 0x23a2750
void c6::plot_effects::AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2750: ret
    */
    throw "TODO: reconstruct 0x23a2750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerFlood
// XP2 pending 0x24377b0
c6::plot_effects::AdjustCityYieldPerFlood::~AdjustCityYieldPerFlood() {
    /* XP2 assembly
    0x24377b0: push   rbx
    0x24377b1: mov    rbx,rdi
    0x24377b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377b9: mov    rdi,rbx
    0x24377bc: pop    rbx
    0x24377bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24377b0";
}
// XP2 pending 0x25eea80
c6::plot_effects::AdjustCityYieldPerFlood::AdjustCityYieldPerFlood() {
    /* XP2 assembly
    0x25eea80: push   rbx
    0x25eea81: mov    rbx,rdi
    0x25eea84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eea89: mov    rax,QWORD PTR [rip+0x15254f8]        # 3b13f88 <vtable for GameEffects::Effects::AdjustCityYieldPerFlood+0xbacf0>
    0x25eea90: add    rax,0x10
    0x25eea94: mov    QWORD PTR [rbx],rax
    0x25eea97: pop    rbx
    0x25eea98: ret
    */
    throw "TODO: reconstruct 0x25eea80";
}
// XP2 pending 0x23cf6f0
const char * c6::plot_effects::AdjustCityYieldPerFlood::GetTypeName() {
    /* XP2 assembly
    0x23cf6f0: lea    rax,[rip+0xad2e18]        # 2ea250f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcddf>
    0x23cf6f7: ret
    */
    throw "TODO: reconstruct 0x23cf6f0";
}
// XP2 pending 0x23cf700
void c6::plot_effects::AdjustCityYieldPerFlood::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf700: ret
    */
    throw "TODO: reconstruct 0x23cf700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement
// XP2 pending 0x24377f0
c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::~AdjustCityYieldPerTerrainClassCitiesImprovement() {
    /* XP2 assembly
    0x24377f0: push   rbx
    0x24377f1: mov    rbx,rdi
    0x24377f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24377f9: mov    rdi,rbx
    0x24377fc: pop    rbx
    0x24377fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24377f0";
}
// XP2 pending 0x25ef540
c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::AdjustCityYieldPerTerrainClassCitiesImprovement() {
    /* XP2 assembly
    0x25ef540: push   rbx
    0x25ef541: mov    rbx,rdi
    0x25ef544: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ef549: mov    rax,QWORD PTR [rip+0x151be00]        # 3b0b350 <vtable for GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement+0xb1f78>
    0x25ef550: add    rax,0x10
    0x25ef554: mov    QWORD PTR [rbx],rax
    0x25ef557: pop    rbx
    0x25ef558: ret
    */
    throw "TODO: reconstruct 0x25ef540";
}
// XP2 pending 0x23cf930
const char * c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() {
    /* XP2 assembly
    0x23cf930: lea    rax,[rip+0xa4298a]        # 2e122c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x811>
    0x23cf937: ret
    */
    throw "TODO: reconstruct 0x23cf930";
}
// XP2 pending 0x23cf940
void c6::plot_effects::AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf940: ret
    */
    throw "TODO: reconstruct 0x23cf940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementProperty
// XP2 pending 0x2431ee0
c6::plot_effects::AdjustImprovementProperty::~AdjustImprovementProperty() {
    /* XP2 assembly
    0x2431ee0: push   rbx
    0x2431ee1: mov    rbx,rdi
    0x2431ee4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ee9: mov    rdi,rbx
    0x2431eec: pop    rbx
    0x2431eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ee0";
}
// XP2 pending 0x2490b80
c6::plot_effects::AdjustImprovementProperty::AdjustImprovementProperty() {
    /* XP2 assembly
    0x2490b80: push   rbx
    0x2490b81: mov    rbx,rdi
    0x2490b84: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2490b89: mov    rax,QWORD PTR [rip+0x1685448]        # 3b15fd8 <vtable for GameEffects::Effects::AdjustImprovementProperty+0xd7cd0>
    0x2490b90: add    rax,0x10
    0x2490b94: mov    QWORD PTR [rbx],rax
    0x2490b97: pop    rbx
    0x2490b98: ret
    */
    throw "TODO: reconstruct 0x2490b80";
}
// XP2 pending 0x234d810
const char * c6::plot_effects::AdjustImprovementProperty::GetTypeName() {
    /* XP2 assembly
    0x234d810: lea    rax,[rip+0xac4f12]        # 2e12729 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc79>
    0x234d817: ret
    */
    throw "TODO: reconstruct 0x234d810";
}
// XP2 pending 0x234d820
void c6::plot_effects::AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d820: ret
    */
    throw "TODO: reconstruct 0x234d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementValidTerrain
// XP2 pending 0x2437b20
c6::plot_effects::AdjustImprovementValidTerrain::~AdjustImprovementValidTerrain() {
    /* XP2 assembly
    0x2437b20: push   rbx
    0x2437b21: mov    rbx,rdi
    0x2437b24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b29: mov    rdi,rbx
    0x2437b2c: pop    rbx
    0x2437b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437b20";
}
// XP2 pending 0x25f7930
c6::plot_effects::AdjustImprovementValidTerrain::AdjustImprovementValidTerrain() {
    /* XP2 assembly
    0x25f7930: push   rbx
    0x25f7931: mov    rbx,rdi
    0x25f7934: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f7939: mov    rax,QWORD PTR [rip+0x151ca18]        # 3b14358 <vtable for GameEffects::Effects::AdjustImprovementValidTerrain+0xba090>
    0x25f7940: add    rax,0x10
    0x25f7944: mov    QWORD PTR [rbx],rax
    0x25f7947: pop    rbx
    0x25f7948: ret
    */
    throw "TODO: reconstruct 0x25f7930";
}
// XP2 pending 0x23d1bd0
const char * c6::plot_effects::AdjustImprovementValidTerrain::GetTypeName() {
    /* XP2 assembly
    0x23d1bd0: lea    rax,[rip+0xad10ca]        # 2ea2ca1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd571>
    0x23d1bd7: ret
    */
    throw "TODO: reconstruct 0x23d1bd0";
}
// XP2 pending 0x23d1be0
void c6::plot_effects::AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1be0: ret
    */
    throw "TODO: reconstruct 0x23d1be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource
// XP2 pending 0x24326e0
c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::~AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    /* XP2 assembly
    0x24326e0: push   rbx
    0x24326e1: mov    rbx,rdi
    0x24326e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24326e9: mov    rdi,rbx
    0x24326ec: pop    rbx
    0x24326ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24326e0";
}
// XP2 pending 0x24a50b0
c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() {
    /* XP2 assembly
    0x24a50b0: push   rbx
    0x24a50b1: mov    rbx,rdi
    0x24a50b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a50b9: mov    rax,QWORD PTR [rip+0x166e170]        # 3b13230 <vtable for GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource+0xd2a68>
    0x24a50c0: add    rax,0x10
    0x24a50c4: mov    QWORD PTR [rbx],rax
    0x24a50c7: pop    rbx
    0x24a50c8: ret
    */
    throw "TODO: reconstruct 0x24a50b0";
}
// XP2 pending 0x2352640
const char * c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeName() {
    /* XP2 assembly
    0x2352640: lea    rax,[rip+0xac06ec]        # 2e12d33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1283>
    0x2352647: ret
    */
    throw "TODO: reconstruct 0x2352640";
}
// XP2 pending 0x2352650
void c6::plot_effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352650: ret
    */
    throw "TODO: reconstruct 0x2352650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements
// XP2 pending 0x2438360
c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::~AdjustTerrainYieldFromAdjacentImprovements() {
    /* XP2 assembly
    0x2438360: push   rbx
    0x2438361: mov    rbx,rdi
    0x2438364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438369: mov    rdi,rbx
    0x243836c: pop    rbx
    0x243836d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438360";
}
// XP2 pending 0x260d7e0
c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::AdjustTerrainYieldFromAdjacentImprovements() {
    /* XP2 assembly
    0x260d7e0: push   rbx
    0x260d7e1: mov    rbx,rdi
    0x260d7e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x260d7e9: mov    rax,QWORD PTR [rip+0x1500ee8]        # 3b0e6d8 <vtable for GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements+0xb1b50>
    0x260d7f0: add    rax,0x10
    0x260d7f4: mov    QWORD PTR [rbx],rax
    0x260d7f7: pop    rbx
    0x260d7f8: ret
    */
    throw "TODO: reconstruct 0x260d7e0";
}
// XP2 pending 0x23d6e10
const char * c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() {
    /* XP2 assembly
    0x23d6e10: lea    rax,[rip+0xaccc19]        # 2ea3a30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe300>
    0x23d6e17: ret
    */
    throw "TODO: reconstruct 0x23d6e10";
}
// XP2 pending 0x23d6e20
void c6::plot_effects::AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6e20: ret
    */
    throw "TODO: reconstruct 0x23d6e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DistrictAdjacency
// XP2 pending 0x2436be0
c6::plot_effects::DistrictAdjacency::~DistrictAdjacency() {
    /* XP2 assembly
    0x2436be0: push   rbx
    0x2436be1: mov    rbx,rdi
    0x2436be4: mov    rax,QWORD PTR [rip+0x16e9d75]        # 3b20960 <vtable for GameEffects::Effects::DistrictAdjacency+0xcbae8>
    0x2436beb: add    rax,0x10
    0x2436bef: mov    QWORD PTR [rbx],rax
    0x2436bf2: lea    rdi,[rbx+0x18]
    0x2436bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436bfb: mov    rdi,rbx
    0x2436bfe: pop    rbx
    0x2436bff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436be0";
}
// XP2 pending 0x2436c10
c6::plot_effects::DistrictAdjacency::~DistrictAdjacency() {
    /* XP2 assembly
    0x2436c10: push   rbx
    0x2436c11: mov    rbx,rdi
    0x2436c14: call   1efd400 <GameEffects::Effects::DistrictAdjacency::~DistrictAdjacency()@plt>
    0x2436c19: mov    rdi,rbx
    0x2436c1c: pop    rbx
    0x2436c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436c10";
}
// XP2 pending 0x259e900
c6::plot_effects::DistrictAdjacency::DistrictAdjacency() {
    /* XP2 assembly
    0x259e900: push   r14
    0x259e902: push   rbx
    0x259e903: push   rax
    0x259e904: mov    rbx,rdi
    0x259e907: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x259e90c: mov    rax,QWORD PTR [rip+0x158204d]        # 3b20960 <vtable for GameEffects::Effects::DistrictAdjacency+0xcbae8>
    0x259e913: add    rax,0x10
    0x259e917: mov    QWORD PTR [rbx],rax
    0x259e91a: lea    rdi,[rbx+0x18]
    0x259e91e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x259e923: add    rsp,0x8
    0x259e927: pop    rbx
    0x259e928: pop    r14
    0x259e92a: ret
    0x259e92b: mov    r14,rax
    0x259e92e: mov    rdi,rbx
    0x259e931: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x259e936: mov    rdi,r14
    0x259e939: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259e900";
}
// XP2 pending 0x23ad3a0
const char * c6::plot_effects::DistrictAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23ad3a0: lea    rax,[rip+0xaf20a8]        # 2e9f44f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d1f>
    0x23ad3a7: ret
    */
    throw "TODO: reconstruct 0x23ad3a0";
}
// XP2 pending 0x23ad3b0
void c6::plot_effects::DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad3b0: push   r14
    0x23ad3b2: push   rbx
    0x23ad3b3: push   rax
    0x23ad3b4: mov    rbx,rdi
    0x23ad3b7: lea    rsi,[rip+0xaeb7f8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23ad3be: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad3c3: lea    rsi,[rip+0xbd3122]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23ad3ca: mov    rdi,rax
    0x23ad3cd: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad3d2: mov    rdi,rax
    0x23ad3d5: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad3da: lea    rsi,[rip+0xb616e3]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23ad3e1: mov    rdi,rbx
    0x23ad3e4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad3e9: lea    rsi,[rip+0xbd266d]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23ad3f0: mov    rdi,rax
    0x23ad3f3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad3f8: mov    rdi,rax
    0x23ad3fb: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad400: lea    rsi,[rip+0xae9d0d]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23ad407: mov    rdi,rbx
    0x23ad40a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad40f: lea    r14,[rip+0xaeb2c7]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23ad416: mov    rdi,rax
    0x23ad419: mov    rsi,r14
    0x23ad41c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad421: lea    rsi,[rip+0xaeb2be]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23ad428: mov    rdi,rax
    0x23ad42b: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ad430: mov    rdi,rax
    0x23ad433: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad438: lea    rsi,[rip+0xb83749]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23ad43f: mov    rdi,rbx
    0x23ad442: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad447: mov    rdi,rax
    0x23ad44a: mov    rsi,r14
    0x23ad44d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad452: lea    rsi,[rip+0xaee391]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23ad459: mov    rdi,rax
    0x23ad45c: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ad461: mov    rdi,rax
    0x23ad464: add    rsp,0x8
    0x23ad468: pop    rbx
    0x23ad469: pop    r14
    0x23ad46b: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23ad3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::FeatureAdjacency
// XP2 pending 0x2436c30
c6::plot_effects::FeatureAdjacency::~FeatureAdjacency() {
    /* XP2 assembly
    0x2436c30: push   rbx
    0x2436c31: mov    rbx,rdi
    0x2436c34: mov    rax,QWORD PTR [rip+0x16ddad5]        # 3b14710 <vtable for GameEffects::Effects::FeatureAdjacency+0xbf7f8>
    0x2436c3b: add    rax,0x10
    0x2436c3f: mov    QWORD PTR [rbx],rax
    0x2436c42: lea    rdi,[rbx+0x20]
    0x2436c46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436c4b: mov    rdi,rbx
    0x2436c4e: pop    rbx
    0x2436c4f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436c30";
}
// XP2 pending 0x2436c60
c6::plot_effects::FeatureAdjacency::~FeatureAdjacency() {
    /* XP2 assembly
    0x2436c60: push   rbx
    0x2436c61: mov    rbx,rdi
    0x2436c64: call   1f216d0 <GameEffects::Effects::FeatureAdjacency::~FeatureAdjacency()@plt>
    0x2436c69: mov    rdi,rbx
    0x2436c6c: pop    rbx
    0x2436c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436c60";
}
// XP2 pending 0x259eed0
c6::plot_effects::FeatureAdjacency::FeatureAdjacency() {
    /* XP2 assembly
    0x259eed0: push   r14
    0x259eed2: push   rbx
    0x259eed3: push   rax
    0x259eed4: mov    rbx,rdi
    0x259eed7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x259eedc: mov    rax,QWORD PTR [rip+0x157582d]        # 3b14710 <vtable for GameEffects::Effects::FeatureAdjacency+0xbf7f8>
    0x259eee3: add    rax,0x10
    0x259eee7: mov    QWORD PTR [rbx],rax
    0x259eeea: lea    rdi,[rbx+0x20]
    0x259eeee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x259eef3: add    rsp,0x8
    0x259eef7: pop    rbx
    0x259eef8: pop    r14
    0x259eefa: ret
    0x259eefb: mov    r14,rax
    0x259eefe: mov    rdi,rbx
    0x259ef01: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x259ef06: mov    rdi,r14
    0x259ef09: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259eed0";
}
// XP2 pending 0x23ad6f0
const char * c6::plot_effects::FeatureAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23ad6f0: lea    rax,[rip+0xa660f1]        # 2e137e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d38>
    0x23ad6f7: ret
    */
    throw "TODO: reconstruct 0x23ad6f0";
}
// XP2 pending 0x23ad700
void c6::plot_effects::FeatureAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad700: ret
    */
    throw "TODO: reconstruct 0x23ad700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantImprovementAdjacentYields
// XP2 pending 0x2436d50
c6::plot_effects::GrantImprovementAdjacentYields::~GrantImprovementAdjacentYields() {
    /* XP2 assembly
    0x2436d50: push   rbx
    0x2436d51: mov    rbx,rdi
    0x2436d54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d59: mov    rdi,rbx
    0x2436d5c: pop    rbx
    0x2436d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436d50";
}
// XP2 pending 0x25a14b0
c6::plot_effects::GrantImprovementAdjacentYields::GrantImprovementAdjacentYields() {
    /* XP2 assembly
    0x25a14b0: push   rbx
    0x25a14b1: mov    rbx,rdi
    0x25a14b4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25a14b9: mov    rax,QWORD PTR [rip+0x1575948]        # 3b16e08 <vtable for GameEffects::Effects::GrantImprovementAdjacentYields+0xc1a00>
    0x25a14c0: add    rax,0x10
    0x25a14c4: mov    QWORD PTR [rbx],rax
    0x25a14c7: pop    rbx
    0x25a14c8: ret
    */
    throw "TODO: reconstruct 0x25a14b0";
}
// XP2 pending 0x23ae1f0
const char * c6::plot_effects::GrantImprovementAdjacentYields::GetTypeName() {
    /* XP2 assembly
    0x23ae1f0: lea    rax,[rip+0xaf12f3]        # 2e9f4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9dba>
    0x23ae1f7: ret
    */
    throw "TODO: reconstruct 0x23ae1f0";
}
// XP2 pending 0x23ae200
void c6::plot_effects::GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae200: ret
    */
    throw "TODO: reconstruct 0x23ae200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ImprovementAdjacency
// XP2 pending 0x2434af0
c6::plot_effects::ImprovementAdjacency::~ImprovementAdjacency() {
    /* XP2 assembly
    0x2434af0: push   rbx
    0x2434af1: mov    rbx,rdi
    0x2434af4: mov    rax,QWORD PTR [rip+0x16d1645]        # 3b06140 <vtable for GameEffects::Effects::ImprovementAdjacency+0xbc458>
    0x2434afb: add    rax,0x10
    0x2434aff: mov    QWORD PTR [rbx],rax
    0x2434b02: lea    rdi,[rbx+0x20]
    0x2434b06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2434b0b: mov    rdi,rbx
    0x2434b0e: pop    rbx
    0x2434b0f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2434af0";
}
// XP2 pending 0x2434b20
c6::plot_effects::ImprovementAdjacency::~ImprovementAdjacency() {
    /* XP2 assembly
    0x2434b20: push   rbx
    0x2434b21: mov    rbx,rdi
    0x2434b24: call   1ea7b60 <GameEffects::Effects::ImprovementAdjacency::~ImprovementAdjacency()@plt>
    0x2434b29: mov    rdi,rbx
    0x2434b2c: pop    rbx
    0x2434b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434b20";
}
// XP2 pending 0x24f4630
c6::plot_effects::ImprovementAdjacency::ImprovementAdjacency() {
    /* XP2 assembly
    0x24f4630: push   r14
    0x24f4632: push   rbx
    0x24f4633: push   rax
    0x24f4634: mov    rbx,rdi
    0x24f4637: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f463c: mov    rax,QWORD PTR [rip+0x1611afd]        # 3b06140 <vtable for GameEffects::Effects::ImprovementAdjacency+0xbc458>
    0x24f4643: add    rax,0x10
    0x24f4647: mov    QWORD PTR [rbx],rax
    0x24f464a: lea    rdi,[rbx+0x20]
    0x24f464e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x24f4653: add    rsp,0x8
    0x24f4657: pop    rbx
    0x24f4658: pop    r14
    0x24f465a: ret
    0x24f465b: mov    r14,rax
    0x24f465e: mov    rdi,rbx
    0x24f4661: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24f4666: mov    rdi,r14
    0x24f4669: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f4630";
}
// XP2 pending 0x236f690
const char * c6::plot_effects::ImprovementAdjacency::GetTypeName() {
    /* XP2 assembly
    0x236f690: lea    rax,[rip+0xb2be18]        # 2e9b4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d7f>
    0x236f697: ret
    */
    throw "TODO: reconstruct 0x236f690";
}
// XP2 pending 0x236f6a0
void c6::plot_effects::ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f6a0: ret
    */
    throw "TODO: reconstruct 0x236f6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::RiverAdjacency
// XP2 pending 0x2436e50
c6::plot_effects::RiverAdjacency::~RiverAdjacency() {
    /* XP2 assembly
    0x2436e50: push   rbx
    0x2436e51: mov    rbx,rdi
    0x2436e54: mov    rax,QWORD PTR [rip+0x16d8a25]        # 3b0f880 <vtable for GameEffects::Effects::RiverAdjacency+0xba168>
    0x2436e5b: add    rax,0x10
    0x2436e5f: mov    QWORD PTR [rbx],rax
    0x2436e62: lea    rdi,[rbx+0x18]
    0x2436e66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436e6b: mov    rdi,rbx
    0x2436e6e: pop    rbx
    0x2436e6f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436e50";
}
// XP2 pending 0x2436e80
c6::plot_effects::RiverAdjacency::~RiverAdjacency() {
    /* XP2 assembly
    0x2436e80: push   rbx
    0x2436e81: mov    rbx,rdi
    0x2436e84: call   1f2ad20 <GameEffects::Effects::RiverAdjacency::~RiverAdjacency()@plt>
    0x2436e89: mov    rdi,rbx
    0x2436e8c: pop    rbx
    0x2436e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436e80";
}
// XP2 pending 0x25a2fd0
c6::plot_effects::RiverAdjacency::RiverAdjacency() {
    /* XP2 assembly
    0x25a2fd0: push   r14
    0x25a2fd2: push   rbx
    0x25a2fd3: push   rax
    0x25a2fd4: mov    rbx,rdi
    0x25a2fd7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a2fdc: mov    rax,QWORD PTR [rip+0x156c89d]        # 3b0f880 <vtable for GameEffects::Effects::RiverAdjacency+0xba168>
    0x25a2fe3: add    rax,0x10
    0x25a2fe7: mov    QWORD PTR [rbx],rax
    0x25a2fea: lea    rdi,[rbx+0x18]
    0x25a2fee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25a2ff3: add    rsp,0x8
    0x25a2ff7: pop    rbx
    0x25a2ff8: pop    r14
    0x25a2ffa: ret
    0x25a2ffb: mov    r14,rax
    0x25a2ffe: mov    rdi,rbx
    0x25a3001: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25a3006: mov    rdi,r14
    0x25a3009: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a2fd0";
}
// XP2 pending 0x23aef40
const char * c6::plot_effects::RiverAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23aef40: lea    rax,[rip+0xaf06b0]        # 2e9f5f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ec7>
    0x23aef47: ret
    */
    throw "TODO: reconstruct 0x23aef40";
}
// XP2 pending 0x23aef50
void c6::plot_effects::RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aef50: push   r14
    0x23aef52: push   rbx
    0x23aef53: push   rax
    0x23aef54: mov    rbx,rdi
    0x23aef57: lea    rsi,[rip+0xae9c58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23aef5e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aef63: lea    rsi,[rip+0xbd1582]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23aef6a: mov    rdi,rax
    0x23aef6d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aef72: mov    rdi,rax
    0x23aef75: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aef7a: lea    rsi,[rip+0xb5fb43]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23aef81: mov    rdi,rbx
    0x23aef84: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aef89: lea    rsi,[rip+0xbd0acd]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23aef90: mov    rdi,rax
    0x23aef93: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aef98: mov    rdi,rax
    0x23aef9b: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aefa0: lea    rsi,[rip+0xb81be1]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23aefa7: mov    rdi,rbx
    0x23aefaa: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aefaf: lea    r14,[rip+0xae9727]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23aefb6: mov    rdi,rax
    0x23aefb9: mov    rsi,r14
    0x23aefbc: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aefc1: lea    rsi,[rip+0xaec822]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23aefc8: mov    rdi,rax
    0x23aefcb: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23aefd0: mov    rdi,rax
    0x23aefd3: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aefd8: lea    rsi,[rip+0xae8135]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23aefdf: mov    rdi,rbx
    0x23aefe2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aefe7: mov    rdi,rax
    0x23aefea: mov    rsi,r14
    0x23aefed: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aeff2: lea    rsi,[rip+0xae96ed]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23aeff9: mov    rdi,rax
    0x23aeffc: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af001: mov    rdi,rax
    0x23af004: add    rsp,0x8
    0x23af008: pop    rbx
    0x23af009: pop    r14
    0x23af00b: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23aef50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TerrainAdjacency
// XP2 pending 0x2436ea0
c6::plot_effects::TerrainAdjacency::~TerrainAdjacency() {
    /* XP2 assembly
    0x2436ea0: push   rbx
    0x2436ea1: mov    rbx,rdi
    0x2436ea4: mov    rax,QWORD PTR [rip+0x16e5325]        # 3b1c1d0 <vtable for GameEffects::Effects::TerrainAdjacency+0xc6a18>
    0x2436eab: add    rax,0x10
    0x2436eaf: mov    QWORD PTR [rbx],rax
    0x2436eb2: lea    rdi,[rbx+0x20]
    0x2436eb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436ebb: mov    rdi,rbx
    0x2436ebe: pop    rbx
    0x2436ebf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436ea0";
}
// XP2 pending 0x2436ed0
c6::plot_effects::TerrainAdjacency::~TerrainAdjacency() {
    /* XP2 assembly
    0x2436ed0: push   rbx
    0x2436ed1: mov    rbx,rdi
    0x2436ed4: call   1e33370 <GameEffects::Effects::TerrainAdjacency::~TerrainAdjacency()@plt>
    0x2436ed9: mov    rdi,rbx
    0x2436edc: pop    rbx
    0x2436edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ed0";
}
// XP2 pending 0x25a35a0
c6::plot_effects::TerrainAdjacency::TerrainAdjacency() {
    /* XP2 assembly
    0x25a35a0: push   r14
    0x25a35a2: push   rbx
    0x25a35a3: push   rax
    0x25a35a4: mov    rbx,rdi
    0x25a35a7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a35ac: mov    rax,QWORD PTR [rip+0x1578c1d]        # 3b1c1d0 <vtable for GameEffects::Effects::TerrainAdjacency+0xc6a18>
    0x25a35b3: add    rax,0x10
    0x25a35b7: mov    QWORD PTR [rbx],rax
    0x25a35ba: lea    rdi,[rbx+0x20]
    0x25a35be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25a35c3: add    rsp,0x8
    0x25a35c7: pop    rbx
    0x25a35c8: pop    r14
    0x25a35ca: ret
    0x25a35cb: mov    r14,rax
    0x25a35ce: mov    rdi,rbx
    0x25a35d1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25a35d6: mov    rdi,r14
    0x25a35d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a35a0";
}
// XP2 pending 0x23af240
const char * c6::plot_effects::TerrainAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23af240: lea    rax,[rip+0xa6491c]        # 2e13b63 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20b3>
    0x23af247: ret
    */
    throw "TODO: reconstruct 0x23af240";
}
// XP2 pending 0x23af250
void c6::plot_effects::TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af250: push   r14
    0x23af252: push   rbx
    0x23af253: push   rax
    0x23af254: mov    rbx,rdi
    0x23af257: lea    rsi,[rip+0xae9958]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23af25e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af263: lea    rsi,[rip+0xbd1282]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23af26a: mov    rdi,rax
    0x23af26d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af272: mov    rdi,rax
    0x23af275: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af27a: lea    rsi,[rip+0xb5f843]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23af281: mov    rdi,rbx
    0x23af284: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af289: lea    rsi,[rip+0xbd07cd]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23af290: mov    rdi,rax
    0x23af293: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af298: mov    rdi,rax
    0x23af29b: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af2a0: lea    rsi,[rip+0xb818e1]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23af2a7: mov    rdi,rbx
    0x23af2aa: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af2af: lea    r14,[rip+0xae9427]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23af2b6: mov    rdi,rax
    0x23af2b9: mov    rsi,r14
    0x23af2bc: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af2c1: lea    rsi,[rip+0xaec522]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23af2c8: mov    rdi,rax
    0x23af2cb: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af2d0: mov    rdi,rax
    0x23af2d3: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af2d8: lea    rsi,[rip+0xb73edc]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x23af2df: mov    rdi,rbx
    0x23af2e2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af2e7: mov    rdi,rax
    0x23af2ea: mov    rsi,r14
    0x23af2ed: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af2f2: lea    rsi,[rip+0xaefc6b]        # 2e9ef64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9834>
    0x23af2f9: mov    rdi,rax
    0x23af2fc: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af301: mov    rdi,rax
    0x23af304: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af309: lea    rsi,[rip+0xae7e04]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23af310: mov    rdi,rbx
    0x23af313: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af318: mov    rdi,rax
    0x23af31b: mov    rsi,r14
    0x23af31e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af323: lea    rsi,[rip+0xae93bc]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23af32a: mov    rdi,rax
    0x23af32d: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af332: mov    rdi,rax
    0x23af335: add    rsp,0x8
    0x23af339: pop    rbx
    0x23af33a: pop    r14
    0x23af33c: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23af250";
}
#endif // XP2 scaffold
