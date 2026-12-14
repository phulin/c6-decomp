#include "GameEffects/Effects/Plot.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>

namespace Simulation {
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

namespace PlotYield {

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

} // namespace PlotYield

namespace PlotEffects {
namespace {

PlotYield::Plot* resolve(const PlotTarget& target) {
    if (target.rules && target.location && target.location().IsValid()) {
        if (const auto* plot = target.rules->map.GetPlot(target.location())) {
            return &target.rules->plots.at(plot->index);
        }
    }
    return nullptr;
}

bool adjust(const PlotTarget& target, Hash key, Index amount) {
    auto* plot = resolve(target);
    if (!plot) return false;
    const auto* value = plot->GetDynamicProperties(PlotYield::improvement_properties).FindVariant(key);
    const auto previous = value ? value->AsInt() : 0;
    auto* values = plot->EditDynamicProperties(PlotYield::improvement_properties);
    if (!values) return false;
    (*values)[key].Set(static_cast<Index>(static_cast<Hash>(previous) + amount));
    return true;
}

} // namespace

} // namespace PlotEffects
} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d830
bool AdjustImprovementProperty::Initialize(const Simulation::PlotEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    key = GameCore::Utilities::MakeHash(args.key.c_str());
    return true;
}

// Linux XP2 RVA 0x234d920
bool AdjustImprovementProperty::Apply(const Simulation::PlotEffects::PlotTarget& target) const {
    return Simulation::PlotEffects::adjust(target, key, amount);
}

// Linux XP2 RVA 0x234da10
bool AdjustImprovementProperty::Remove(const Simulation::PlotEffects::PlotTarget& target) const {
    return Simulation::PlotEffects::adjust(target, key, Simulation::negate_amount(amount));
}

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const Simulation::PlotEffects::Arguments& args) {
    scaling_factor = Simulation::PlayerEffects::AsInt(args.scaling_factor_q8);
    return true;
}

// Linux XP2 RVA 0x23ae2a0
bool GrantImprovementAdjacentYields::Apply(const Simulation::PlotEffects::PlotTarget& target) const {
    auto* plot = Simulation::PlotEffects::resolve(target);
    if (!plot || !plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties)) return false;
    Simulation::PlotEffects::Property changes = target.create_map ? target.create_map()
        : Simulation::PlotEffects::Property{.type = 10, .entries = std::make_shared<Simulation::PlotYield::PropertyMap>()};
    if ((changes.type != 10 && changes.type != 22) || !changes.entries) return false;
    const auto& rules = *target.rules;
    for (Simulation::PlotEffects::Index direction = 0; direction < 6; ++direction) {
        const auto* neighbor = rules.map.GetAdjacentPlot(target.location(), direction);
        if (!neighbor) continue;
        for (Simulation::PlotEffects::Index yield = 0; static_cast<Simulation::PlotEffects::Hash>(yield) < rules.defs.yields.size(); ++yield) {
            const auto hash = rules.defs.yields[yield].hash;
            const auto found = changes.entries->find(hash);
            const auto previous = found == changes.entries->end() ? 0 : found->second.AsInt();
            const auto value = rules.GetPlotYield(*neighbor, yield);
            const auto delta = std::int64_t{value} * scaling_factor / 100;
            (*changes.entries)[hash].Set(static_cast<Simulation::PlotEffects::Index>(previous + delta));
        }
    }
    // Commit only after the entire scan. Neighbor queries can still see the old grant.
    auto* properties = plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties);
    if (!properties) return false;
    (*properties)[Simulation::PlotYield::yield_changes] = std::move(changes);
    return true;
}

// Linux XP2 RVA 0x23ae500
bool GrantImprovementAdjacentYields::Remove(const Simulation::PlotEffects::PlotTarget& target) const {
    auto* plot = Simulation::PlotEffects::resolve(target);
    if (!plot) return false;
    auto* properties = plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties);
    if (!properties) return false;
    const auto found = properties->find(Simulation::PlotYield::yield_changes);
    if (found != properties->end()) found->second.Clear();
    return true;
}

// Linux XP2 RVA 0x23cf710
bool AdjustCityYieldPerFlood::Initialize(const Simulation::PlotEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23cf7d0
bool AdjustCityYieldPerFlood::Apply(Simulation::PlotYield::CityState& city) const {
    city.ChangeYieldPerFlood(yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf7f0
bool AdjustCityYieldPerFlood::Remove(Simulation::PlotYield::CityState& city) const {
    city.ChangeYieldPerFlood(yield, Simulation::negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x23d6e30
bool AdjustTerrainYieldFromAdjacentImprovements::Initialize(const Simulation::PlotEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    terrain = args.terrain;
    improvement = args.improvement;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23d6f60
bool AdjustTerrainYieldFromAdjacentImprovements::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d6f80
bool AdjustTerrainYieldFromAdjacentImprovements::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveCityTerrainModifier(terrain, improvement, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23cf950
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(const Simulation::PlotEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23cfa40
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddYieldPerTerrainClassCitiesImprovement(yield, improvement, amount);
    return true;
}

// Linux XP2 RVA 0x23cfa60
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveYieldPerTerrainClassCitiesImprovement(yield, improvement, Simulation::negate_amount(amount));
    return true;
}

// Linux XP2 RVA 0x2352660
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Initialize(const Simulation::PlotEffects::Arguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    person_class = args.person_class;
    resource = args.resource;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x2352790
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Apply(Simulation::PlotYield::Player& player) const {
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23527c0
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Remove(Simulation::PlotYield::Player& player) const {
    // 0x23527d5 reloads the same signed amount as Apply.
    player.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(yield, person_class, resource, amount);
    return true;
}

// Linux XP2 RVA 0x23d1bf0
bool AdjustImprovementValidTerrain::Initialize(const Simulation::PlotEffects::Arguments& args) {
    improvement = args.improvement;
    terrain = args.terrain;
    return true;
}

// Linux XP2 RVA 0x23d1ca0
bool AdjustImprovementValidTerrain::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23d1cc0
bool AdjustImprovementValidTerrain::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveCityValidTerrainImprovement(improvement, terrain);
    return true;
}

// Linux XP2 RVA 0x23a2760
bool AdjustCityAllowedImprovement::Initialize(const Simulation::PlotEffects::Arguments& args) {
    improvement = args.improvement;
    return true;
}

// Linux XP2 RVA 0x23a27d0
bool AdjustCityAllowedImprovement::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x23a27f0
bool AdjustCityAllowedImprovement::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveCityAllowedImprovement(improvement);
    return true;
}

// Linux XP2 RVA 0x236f6b0
bool ImprovementAdjacency::Initialize(const Simulation::PlotEffects::Arguments& args) {
    description = args.description;
    tiles_required = Simulation::PlayerEffects::AsInt(args.tiles_required_q8);
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    improvement = args.improvement;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x236f8a0
bool ImprovementAdjacency::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddImprovementAdjacencyBonus(district, improvement, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x236f920
bool ImprovementAdjacency::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveImprovementAdjacencyBonus(district, improvement, yield);
    return true;
}

// Linux XP2 RVA 0x23ad470
bool DistrictAdjacency::Initialize(const Simulation::PlotEffects::Arguments& args) {
    description = args.description;
    tiles_required = Simulation::PlayerEffects::AsInt(args.tiles_required_q8);
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad620
bool DistrictAdjacency::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad6b0
bool DistrictAdjacency::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, false, -1, true, yield);
    return true;
}

// Linux XP2 RVA 0x23ad710
bool FeatureAdjacency::Initialize(const Simulation::PlotEffects::Arguments& args) {
    description = args.description;
    tiles_required = Simulation::PlayerEffects::AsInt(args.tiles_required_q8);
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    feature = args.feature;
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23ad900
bool FeatureAdjacency::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23ad990
bool FeatureAdjacency::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, feature, false, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af010
bool RiverAdjacency::Initialize(const Simulation::PlotEffects::Arguments& args) {
    description = args.description;
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    district = args.district;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af170
bool RiverAdjacency::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield, 1, amount);
    return true;
}

// Linux XP2 RVA 0x23af200
bool RiverAdjacency::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, -1, -1, true, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23af350
bool TerrainAdjacency::Initialize(const Simulation::PlotEffects::Arguments& args) {
    description = args.description;
    tiles_required = Simulation::PlayerEffects::AsInt(args.tiles_required_q8);
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    district = args.district;
    terrain = args.terrain;
    yield = args.yield;
    return true;
}

// Linux XP2 RVA 0x23af540
bool TerrainAdjacency::Apply(Simulation::PlotYield::CityState& city) const {
    city.AddDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield, tiles_required, amount);
    return true;
}

// Linux XP2 RVA 0x23af5d0
bool TerrainAdjacency::Remove(Simulation::PlotYield::CityState& city) const {
    city.RemoveDynamicAdjacencyBonus(district, terrain, -1, false, -1, false, yield);
    return true;
}

// Linux XP2 RVA 0x23a2740
const char* AdjustCityAllowedImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_IMPROVEMENT"; }

// Linux XP2 RVA 0x23a2750
void AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25771f0
void AdjustCityAllowedImprovement::Construct() {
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
    ::xp2::unimplemented(0x25771f0);
}

// Linux XP2 RVA 0x23cf6f0
const char* AdjustCityYieldPerFlood::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_FLOOD"; }

// Linux XP2 RVA 0x23cf700
void AdjustCityYieldPerFlood::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25eea80
void AdjustCityYieldPerFlood::Construct() {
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
    ::xp2::unimplemented(0x25eea80);
}

// Linux XP2 RVA 0x23cf930
const char* AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT"; }

// Linux XP2 RVA 0x23cf940
void AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ef540
void AdjustCityYieldPerTerrainClassCitiesImprovement::Construct() {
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
    ::xp2::unimplemented(0x25ef540);
}

// Linux XP2 RVA 0x234d810
const char* AdjustImprovementProperty::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_PROPERTY"; }

// Linux XP2 RVA 0x234d820
void AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2490b80
void AdjustImprovementProperty::Construct() {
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
    ::xp2::unimplemented(0x2490b80);
}

// Linux XP2 RVA 0x23d1bd0
const char* AdjustImprovementValidTerrain::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_VALID_TERRAIN"; }

// Linux XP2 RVA 0x23d1be0
void AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f7930
void AdjustImprovementValidTerrain::Construct() {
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
    ::xp2::unimplemented(0x25f7930);
}

// Linux XP2 RVA 0x2352640
const char* AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE"; }

// Linux XP2 RVA 0x2352650
void AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a50b0
void AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Construct() {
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
    ::xp2::unimplemented(0x24a50b0);
}

// Linux XP2 RVA 0x23d6e10
const char* AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() { return "EFFECT_ADJUST_TERRAIN_YIELD_FROM_ADJACENT_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23d6e20
void AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260d7e0
void AdjustTerrainYieldFromAdjacentImprovements::Construct() {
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
    ::xp2::unimplemented(0x260d7e0);
}

// Linux XP2 RVA 0x23ad3a0
const char* DistrictAdjacency::GetTypeName() { return "EFFECT_DISTRICT_ADJACENCY"; }

// Linux XP2 RVA 0x23ad3b0
void DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
}

// XP2 pending 0x259e900
void DistrictAdjacency::Construct() {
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
    ::xp2::unimplemented(0x259e900);
}

// Linux XP2 RVA 0x23ad6f0
const char* FeatureAdjacency::GetTypeName() { return "EFFECT_FEATURE_ADJACENCY"; }

// Linux XP2 RVA 0x23ad700
void FeatureAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259eed0
void FeatureAdjacency::Construct() {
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
    ::xp2::unimplemented(0x259eed0);
}

// Linux XP2 RVA 0x23ae1f0
const char* GrantImprovementAdjacentYields::GetTypeName() { return "EFFECT_GRANT_IMPROVEMENT_ADJACENT_YIELDS"; }

// Linux XP2 RVA 0x23ae200
void GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a14b0
void GrantImprovementAdjacentYields::Construct() {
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
    ::xp2::unimplemented(0x25a14b0);
}

// Linux XP2 RVA 0x236f690
const char* ImprovementAdjacency::GetTypeName() { return "EFFECT_IMPROVEMENT_ADJACENCY"; }

// Linux XP2 RVA 0x236f6a0
void ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f4630
void ImprovementAdjacency::Construct() {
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
    ::xp2::unimplemented(0x24f4630);
}

// Linux XP2 RVA 0x23aef40
const char* RiverAdjacency::GetTypeName() { return "EFFECT_RIVER_ADJACENCY"; }

// Linux XP2 RVA 0x23aef50
void RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// XP2 pending 0x25a2fd0
void RiverAdjacency::Construct() {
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
    ::xp2::unimplemented(0x25a2fd0);
}

// Linux XP2 RVA 0x23af240
const char* TerrainAdjacency::GetTypeName() { return "EFFECT_TERRAIN_ADJACENCY"; }

// Linux XP2 RVA 0x23af250
void TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("TerrainType")
        .ArgumentType("database")
        .DatabaseKind("KIND_TERRAIN")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// XP2 pending 0x25a35a0
void TerrainAdjacency::Construct() {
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
    ::xp2::unimplemented(0x25a35a0);
}

} // namespace GameEffects::Effects
