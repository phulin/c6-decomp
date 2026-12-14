#include "c6/appeal.hpp"

#include "c6/builder_operations.hpp"
#include "c6/stats.hpp"
#include "c6/terrain.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace c6 {
namespace {
using Int = std::int32_t;

Int add(Int a, Int b) { return Int(std::uint32_t(a) + std::uint32_t(b)); }
Int negative(Int n) { return Int(0u - std::uint32_t(n)); }

template<class T>
const T* at(const std::vector<T>& rows, Int type) {
    return std::uint32_t(type) < rows.size() ? &rows[type] : nullptr;
}
} // namespace

namespace found_city {

// Linux XP2 RVA 0x28c93a0
const Map::Plot* CityHexspace::EditPlotFromCenterLocation(appeal::Instance& rules, PlotCoord center, Id index) {
    const auto* plot = GetPlotFromCenterLocation(rules.Yields().map, center, index);
    return plot ? rules.EditPlot(plot->GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x28c9370
const Map::Plot* CityHexspace::EditPlotFromCityIndex(appeal::Instance& rules, const Record& city, Id index) {
    return EditPlotFromCenterLocation(rules, city.GetLocation(), index);
}

// Linux XP2 RVA 0x28c9590
const Map::Plot* CityHexspace::EditClosestCityPlot(appeal::Instance& rules, const Record& city,
    PlotCoord target) {
    if (!target.IsValid()) return nullptr;
    const auto& map = rules.Yields().map;
    const auto count = static_cast<Id>(GetNumPlots());
    Id best = std::numeric_limits<Id>::max();
    const Map::Plot* closest = nullptr;
    // The edit path visits every plot, regardless of ownership or an earlier exact hit.
    for (Id i = 0; i < count; ++i) {
        const auto* plot = EditPlotFromCityIndex(rules, city, i);
        if (!plot) continue;
        const auto distance = map.GetPlotDistance(target, plot->GetLocation());
        if (distance < best) {
            best = distance;
            closest = plot;
        }
    }
    return closest;
}

} // namespace found_city

// Linux XP2 RVA 0x286eb60
void CityCitizens::InitializePostLoad(appeal::Instance* rules) {
    if (!pending_post_load) return;
    pending_post_load = false;
    if (!rules) throw std::logic_error("missing post-load appeal rules");
    using found_city::CityHexspace;
    for (std::uint32_t i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        if (const auto* plot = CityHexspace::EditPlotFromCityIndex(*rules, GetCity(), i))
            rules->Update(plot);
    }
}

// Linux XP2 RVA 0x2bd3d00
Int CityGrowth::GetExtraAppeal() const { return extra_appeal; }

// Linux XP2 RVA 0x2420020
void CityGrowth::ChangeExtraAppeal(Int delta) { extra_appeal = add(extra_appeal, delta); }

// Linux XP2 RVA 0x288c040
std::vector<CityGrowth::FeatureAppeal>::const_iterator CityGrowth::FindFeatureAppealModifier(
    Int feature) const {
    return std::ranges::find(feature_appeal, feature, &FeatureAppeal::feature);
}

// Linux XP2 RVA 0x288c110
std::vector<CityGrowth::FeatureAppeal>::iterator CityGrowth::FindUpdateFeatureAppealModifier(
    Int feature) {
    return std::ranges::find(feature_appeal, feature, &FeatureAppeal::feature);
}

// Linux XP2 RVA 0x288c010
Int CityGrowth::GetFeatureAppealModifier(Int feature) const {
    auto it = FindFeatureAppealModifier(feature);
    return it == feature_appeal.end() ? 0 : it->amount;
}

// Linux XP2 RVA 0x288c160
void CityGrowth::RemoveFeatureAppealModifier(Int feature) {
    auto it = FindUpdateFeatureAppealModifier(feature);
    if (feature_appeal.size() == 1) {
        feature_appeal.clear();
        return;
    }
    if (it == feature_appeal.end()) throw std::invalid_argument("missing feature appeal modifier");
    *it = feature_appeal.back();
    feature_appeal.pop_back();
}

// Linux XP2 RVA 0x288c090
void CityGrowth::ChangeFeatureAppealModifier(Int feature, Int delta) {
    auto it = FindUpdateFeatureAppealModifier(feature);
    if (it == feature_appeal.end()) {
        feature_appeal.push_back({feature, delta});
    } else if (const auto amount = add(it->amount, delta)) {
        it->amount = amount;
    } else {
        RemoveFeatureAppealModifier(feature);
    }
}

namespace governors {
// Linux XP2 RVA 0x2bd3e30
Int Instance::GetFeatureNoImprovementAppealModifier() const {
    return feature_no_improvement_appeal;
}

// Linux XP2 RVA 0x242b720
void Instance::ChangeFeatureNoImprovementAppealModifier(Int delta) {
    feature_no_improvement_appeal = add(feature_no_improvement_appeal, delta);
}

// Linux XP2 RVA 0x23d03e0
bool AdjustFeatureNoImprovementAppealGovernor::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0460
bool AdjustFeatureNoImprovementAppealGovernor::Apply(Governors&, Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d0480
bool AdjustFeatureNoImprovementAppealGovernor::Remove(Governors&, Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(negative(amount));
    return true;
}
} // namespace governors

namespace plot_yield {
// Linux XP2 RVA 0x21d58e0
Index District::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x21d6770
Index Feature::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bd3e10
Index Terrain::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bd3e20
Index Improvement::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bc96f0
Index Plot::GetCachedAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bc9700
void Plot::SetAppeal(Index value) { appeal = std::int16_t(value); }
} // namespace plot_yield

namespace appeal {
// Linux XP2 RVA 0x23462e0
bool AdjustCityAppeal::Initialize(std::optional<Index> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2346360
bool AdjustCityAppeal::Apply(City& city) const {
    city.growth.ChangeExtraAppeal(amount);
    return true;
}

// Linux XP2 RVA 0x2346380
bool AdjustCityAppeal::Remove(City& city) const {
    city.growth.ChangeExtraAppeal(negative(amount));
    return true;
}

// Linux XP2 RVA 0x234c070
bool AdjustFeatureAppealModifier::Initialize(std::optional<Index> amount_q8,
                                            std::optional<Index> resolved_feature) {
    amount = amount_q8.value_or(0) >> 8;
    feature = resolved_feature.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x234c130
bool AdjustFeatureAppealModifier::Apply(City& city) const {
    city.growth.ChangeFeatureAppealModifier(feature, amount);
    return true;
}

// Linux XP2 RVA 0x234c150
bool AdjustFeatureAppealModifier::Remove(City& city) const {
    city.growth.ChangeFeatureAppealModifier(feature, negative(amount));
    return true;
}

plot_yield::Rules& Instance::Yields() const { return planting.terrain.world.build.yields; }

// Linux XP2 RVA 0x2bd3570
void Instance::Initialize() { state = 0; }

// Linux XP2 RVA 0x2bd3de0
Hash Instance::GetID() const { return 0x997e7b28; }

// Linux XP2 RVA 0x2bd3d10
bool Instance::HasFeatureBeenAdded(const Plot& plot) const {
    const auto& plots = planting.terrain.world.feature_plots;
    const auto it = plots.find(plot.index);
    return it != plots.end() && it->second.added;
}

// Linux XP2 RVA 0x2bd3d20
Index Instance::GetAddCivicReference(Index feature) const {
    const auto it = planting.add_civic.find(feature);
    return it == planting.add_civic.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2bd3ab0
void Instance::AccumulateAdjacent(const Plot& plot, Index& total) const {
    const auto& defs = Yields().defs;
    const auto& tile = Yields().plots.at(plot.index);
    const auto* district = tile.district;
    const auto* city = planting.terrain.world.Find(tile.owner, tile.city_id);
    if (district && city) {
        if (const auto* def = at(defs.districts, district->type)) {
            if (tile.wonder != -1) {
                if (city->buildings.HasBuilding(tile.wonder)) total = add(total, def->GetAppeal());
            } else if (district->complete) {
                total = add(total, def->GetAppeal());
                if (district->pillaged) total = add(total, -1);
            }
        }
    }
    const Index feature = tile.feature;
    if (const auto* def = at(defs.features, feature)) {
        total = add(total, def->GetAppeal());
        if (city) total = add(total, city->city.growth.GetFeatureAppealModifier(feature));
    }
    if (const auto* def = at(defs.terrains, tile.terrain)) total = add(total, def->GetAppeal());
    if (tile.IsImprovementPillaged()) total = add(total, -1);
    const auto improvement = tile.GetImprovementType();
    if (const auto* def = at(defs.improvements, improvement)) total = add(total, def->GetAppeal());
    if (!city) return;
    const auto manager = governors_by_owner.find(city->key.owner);
    if (manager == governors_by_owner.end() || !manager->second) return;
    const auto* governor = manager->second->GetAssignedGovernor(city->key);
    if (!governor || !governor->IsEstablished()) return;
    const auto bonus = governor->GetFeatureNoImprovementAppealModifier();
    if (feature != -1 && improvement == -1 && bonus > 0)
        total = add(total, governor->GetFeatureNoImprovementAppealModifier());
}

// Linux XP2 RVA 0x2bd35c0
Index Instance::GetAppeal(const Plot& plot) const {
    const auto& rules = Yields();
    const auto& tile = rules.plots.at(plot.index);
    const auto* city = planting.terrain.world.Find(tile.owner, tile.city_id);
    Index total = city ? city->city.growth.GetExtraAppeal() : 0;
    if (tile.IsNaturalWonder(rules.defs)) return add(total, 5);
    if (tile.IsWater(rules.defs)) return 0;
    if (stats::IsMountain(tile)) return add(total, 4);
    if (tile.river || planting.terrain.land.IsLake(plot)) total = add(total, 1);
    if (city && tile.IsDistrictComplete() && tile.IsDistrictPillaged()) total = add(total, -1);
    if (tile.IsImprovementPillaged()) total = add(total, -1);
    rules.map.IterateRing(&plot, 1, [&](const Plot* other) { AccumulateAdjacent(*other, total); });

    if (HasFeatureBeenAdded(plot)) return total;
    const Index feature = tile.feature;
    const Index owner = tile.owner;
    if (owner == -1 || !at(rules.defs.features, feature)) return total;
    const auto civic = GetAddCivicReference(feature);
    if (civic == -1) return total;
    const auto& grants = planting.terrain.world.build.game.grants;
    if (grants.players.at(owner).culture.HasCivic(grants.civics, civic) ||
        planting.HasFeaturesModifiedUnlock(owner, feature)) total = add(total, 1);
    return total;
}

// Linux XP2 RVA 0x2a48ae0
const Plot* Instance::EditPlot(PlotCoord location) const {
    const auto* plot = Yields().map.GetPlot(location);
    if (plot && track_plot_edit) track_plot_edit();
    return plot;
}

// Linux XP2 RVA 0x2bd37f0
void Instance::UpdateOnly(const Plot* plot) {
    if (!plot) return;
    const Index value = GetAppeal(*plot);
    auto& tile = Yields().plots.at(plot->index);
    if (value == tile.GetCachedAppeal()) return;
    tile.SetAppeal(value);
    changed.Emit(*plot, value);
    if (report) report(0x359703a2, plot->GetLocation());
}

// Linux XP2 RVA 0x2bd3870
void Instance::Update(const Plot* plot) {
    if (!plot) return;
    UpdateOnly(plot);
    const auto center = plot->GetLocation();
    for (Index direction = 0; direction < 6; ++direction) {
        const auto location = Yields().map.GetAdjacentPlotLocation(center, direction);
        if (location.IsValid()) UpdateOnly(EditPlot(location));
    }
}

// Linux XP2 RVA 0x2bd3900
void Instance::Update(PlotCoord location) {
    if (location.IsValid()) Update(EditPlot(location));
}

// Linux XP2 RVA 0x2bd3930
void Instance::UpdateAndTestAdjacent(const Plot* plot, std::function<bool(const Plot&)> test) {
    if (!plot) return;
    const auto center = plot->GetLocation();
    for (Index direction = 0; direction < 6; ++direction) {
        const auto location = Yields().map.GetAdjacentPlotLocation(center, direction);
        if (!location.IsValid()) continue;
        const auto* other = EditPlot(location);
        if (!other) continue;
        UpdateOnly(other);
        if (test(*other)) UpdateOnly(other);
    }
}

// Linux XP2 RVA 0x2bd34e0
Instance* Instance::Get(const found_city::World& world) { return world.appeal; }

void Instance::BindMap() {
    planting.terrain.world.build.game.appeal = this;
    Yields().unowned_appeal = [this](const Plot& plot) { return GetAppeal(plot); };
    planting.terrain.world.update_appeal = [this](const Plot& plot) { Update(plot.GetLocation()); };
}

std::function<void(Index)> Instance::CityUpdater() {
    return [this](Index index) {
        if (const auto* plot = Yields().map.GetPlot(index)) Update(plot->GetLocation());
    };
}

void Instance::BindWorkers(WorkerInputs& inputs) {
    inputs.update_appeal = [this, plots = inputs.plots](Index index, OtherOwningCity other) {
        if (Hash(index) >= plots.size() || !plots[index].present) return;
        UpdateAndTestAdjacent(EditPlot(plots[index].location), [&](const Plot& adjacent) {
            const auto& tile = Yields().plots.at(adjacent.index);
            return other({tile.owner, tile.city_id});
        });
    };
}

namespace req = requirements;

// Linux XP2 RVA 0x2539b40
PlotRequirement::PlotRequirement(PlotQueries queries) : queries_(std::move(queries)) {}

PlotRequirement::~PlotRequirement() {
    if (moved_) moved_();
}

// Linux XP2 RVA 0x238f0c0
bool PlotRequirement::OnInitialize(const req::Parameters& parameters) {
    if (moved_) std::exchange(moved_, {})();
    auto* moves = queries_.unit_moves ? queries_.unit_moves(GetSubject()) : nullptr;
    fixed_ = !moves;
    if (moves) {
        moved_ = moves->Subscribe(
            // Linux XP2 RVA 0x2407320
            [this] { Invalidate(); });
    }
    return PlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x238f1c0
bool PlotRequirement::PlotRequirement_OnInitialize(const req::Parameters&) { return true; }

// Linux XP2 RVA 0x2373e70
bool PlotRequirement::IsFixedPlot() const { return fixed_; }

// Linux XP2 RVA 0x238f1d0
req::State PlotRequirement::Test() {
    const auto* plot = queries_.plot(GetSubject());
    if (!plot) return req::NotMet;
    auto result = TestPlot(plot);
    if (!IsFixedPlot()) {
        if (result == req::AlwaysMet) return req::Met;
        if (result == req::NeverMet) return req::NotMet;
    }
    return result;
}

// Linux XP2 RVA 0x2545160
PlotIsAppealBetween::PlotIsAppealBetween(PlotQueries queries, Instance& rules,
                                         std::optional<Index> minimum_q8,
                                         std::optional<Index> maximum_q8)
    : PlotRequirement(std::move(queries)), rules_(rules),
      minimum_q8_(minimum_q8), maximum_q8_(maximum_q8) {}

PlotIsAppealBetween::~PlotIsAppealBetween() {
    if (changed_) changed_();
}

// Linux XP2 RVA 0x238e4a0
bool PlotIsAppealBetween::PlotRequirement_OnInitialize(const req::Parameters&) {
    minimum_ = minimum_q8_.value_or(-1000 * 256) >> 8;
    maximum_ = maximum_q8_.value_or(1000 * 256) >> 8;
    if (changed_) changed_();
    changed_ = rules_.changed.Subscribe(
        // Linux XP2 RVA 0x2406f50
        [this](const Plot& plot, Index) { OnPlotAppealChanged(plot); });
    return true;
}

// Linux XP2 RVA 0x238e620
req::State PlotIsAppealBetween::TestPlot(const Plot* plot) {
    if (!plot) return req::NotMet;
    const Index value = rules_.Yields().GetAppeal(*plot);
    return value >= minimum_ && value <= maximum_ ? req::Met : req::NotMet;
}

// Linux XP2 RVA 0x238e660
void PlotIsAppealBetween::OnPlotAppealChanged(const Plot& plot) {
    Index index = -1;
    if (queries_.plot_index) index = queries_.plot_index(GetSubject());
    else if (const auto* current = queries_.plot(GetSubject())) index = current->index;
    if (index == plot.GetIndex(rules_.Yields().map)) Invalidate();
}

} // namespace appeal
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Rules::Appeal::Instance
// XP2 pending 0x2bd3dc0
c6::appeal::Instance::~Instance() {
    /* XP2 assembly
    0x2bd3dc0: push   rbx
    0x2bd3dc1: mov    rbx,rdi
    0x2bd3dc4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bd3dc9: mov    rdi,rbx
    0x2bd3dcc: pop    rbx
    0x2bd3dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bd3dc0";
}
// XP2 pending 0x2bd3520
c6::appeal::Instance::Instance() {
    /* XP2 assembly
    0x2bd3520: push   rbx
    0x2bd3521: mov    rbx,rdi
    0x2bd3524: call   1f82550 <GameCore::Rules::Appeal::Shared::Instance::Instance()@plt>
    0x2bd3529: mov    rdi,rbx
    0x2bd352c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bd3531: mov    rax,QWORD PTR [rip+0xf4d0b0]        # 3b205e8 <vtable for GameCore::Rules::Appeal::Instance+0x3df68>
    0x2bd3538: add    rax,0x10
    0x2bd353c: mov    QWORD PTR [rbx],rax
    0x2bd353f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bd3546: pop    rbx
    0x2bd3547: ret
    */
    throw "TODO: reconstruct 0x2bd3520";
}
// XP2 pending 0x2bd34f0
bool c6::appeal::Instance::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bd34f0: mov    al,0x1
    0x2bd34f2: cmp    esi,0x997e7b28
    0x2bd34f8: je     2bd34fe
    0x2bd34fa: test   esi,esi
    0x2bd34fc: jne    2bd34ff
    0x2bd34fe: ret
    0x2bd34ff: xor    eax,eax
    0x2bd3501: ret
    */
    throw "TODO: reconstruct 0x2bd34f0";
}
// XP2 pending 0x2bd3510
bool c6::appeal::Instance::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bd3510: cmp    esi,0x997e7b28
    0x2bd3516: sete   al
    0x2bd3519: ret
    */
    throw "TODO: reconstruct 0x2bd3510";
}
// XP2 pending 0x2bd3580
void c6::appeal::Instance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd3580: ret
    */
    throw "TODO: reconstruct 0x2bd3580";
}
// XP2 pending 0x2bd3590
void c6::appeal::Instance::Uninitialize() {
    /* XP2 assembly
    0x2bd3590: mov    rdi,QWORD PTR [rip+0x10331a1]        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd3597: test   rdi,rdi
    0x2bd359a: je     2bd35a7
    0x2bd359c: push   rax
    0x2bd359d: mov    rax,QWORD PTR [rdi]
    0x2bd35a0: call   QWORD PTR [rax+0x8]
    0x2bd35a3: add    rsp,0x8
    0x2bd35a7: mov    QWORD PTR [rip+0x1033186],0x0        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd35b2: ret
    */
    throw "TODO: reconstruct 0x2bd3590";
}
// XP2 pending 0x2bd3550
void c6::appeal::Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd3550: lea    rax,[rdi+0x8]
    0x2bd3554: mov    rdi,rsi
    0x2bd3557: mov    rsi,rax
    0x2bd355a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2bd3550";
}
// XP2 pending 0x2bd3560
void c6::appeal::Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd3560: ret
    */
    throw "TODO: reconstruct 0x2bd3560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAppeal
// XP2 pending 0x24311f0
c6::appeal::AdjustCityAppeal::~AdjustCityAppeal() {
    /* XP2 assembly
    0x24311f0: push   rbx
    0x24311f1: mov    rbx,rdi
    0x24311f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311f9: mov    rdi,rbx
    0x24311fc: pop    rbx
    0x24311fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24311f0";
}
// XP2 pending 0x2471ca0
c6::appeal::AdjustCityAppeal::AdjustCityAppeal() {
    /* XP2 assembly
    0x2471ca0: push   rbx
    0x2471ca1: mov    rbx,rdi
    0x2471ca4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2471ca9: mov    rax,QWORD PTR [rip+0x16aeed0]        # 3b20b80 <vtable for GameEffects::Effects::AdjustCityAppeal+0xe6168>
    0x2471cb0: add    rax,0x10
    0x2471cb4: mov    QWORD PTR [rbx],rax
    0x2471cb7: pop    rbx
    0x2471cb8: ret
    */
    throw "TODO: reconstruct 0x2471ca0";
}
// XP2 pending 0x23462c0
const char * c6::appeal::AdjustCityAppeal::GetTypeName() {
    /* XP2 assembly
    0x23462c0: lea    rax,[rip+0xb51082]        # 2e97349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c19>
    0x23462c7: ret
    */
    throw "TODO: reconstruct 0x23462c0";
}
// XP2 pending 0x23462d0
void c6::appeal::AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23462d0: ret
    */
    throw "TODO: reconstruct 0x23462d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureAppealModifier
// XP2 pending 0x2431c10
c6::appeal::AdjustFeatureAppealModifier::~AdjustFeatureAppealModifier() {
    /* XP2 assembly
    0x2431c10: push   rbx
    0x2431c11: mov    rbx,rdi
    0x2431c14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c19: mov    rdi,rbx
    0x2431c1c: pop    rbx
    0x2431c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431c10";
}
// XP2 pending 0x24894e0
c6::appeal::AdjustFeatureAppealModifier::AdjustFeatureAppealModifier() {
    /* XP2 assembly
    0x24894e0: push   rbx
    0x24894e1: mov    rbx,rdi
    0x24894e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24894e9: mov    rax,QWORD PTR [rip+0x167ca80]        # 3b05f70 <vtable for GameEffects::Effects::AdjustFeatureAppealModifier+0xc8a48>
    0x24894f0: add    rax,0x10
    0x24894f4: mov    QWORD PTR [rbx],rax
    0x24894f7: pop    rbx
    0x24894f8: ret
    */
    throw "TODO: reconstruct 0x24894e0";
}
// XP2 pending 0x234c050
const char * c6::appeal::AdjustFeatureAppealModifier::GetTypeName() {
    /* XP2 assembly
    0x234c050: lea    rax,[rip+0xb4bb1b]        # 2e97b72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2442>
    0x234c057: ret
    */
    throw "TODO: reconstruct 0x234c050";
}
// XP2 pending 0x234c060
void c6::appeal::AdjustFeatureAppealModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c060: ret
    */
    throw "TODO: reconstruct 0x234c060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsAppealBetween
// XP2 pending 0x238e400
c6::appeal::PlotIsAppealBetween::~PlotIsAppealBetween() {
    /* XP2 assembly
    0x238e400: push   r15
    0x238e402: push   r14
    0x238e404: push   rbx
    0x238e405: mov    rbx,rdi
    0x238e408: mov    rax,QWORD PTR [rip+0x178ebd1]        # 3b1cfe0 <vtable for GameEffects::Requirements::PlotIsAppealBetween+0xee260>
    0x238e40f: add    rax,0x10
    0x238e413: mov    QWORD PTR [rbx],rax
    0x238e416: lea    r14,[rbx+0xa8]
    0x238e41d: mov    rdi,r14
    0x238e420: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e425: mov    rdi,r14
    0x238e428: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e42d: mov    rdi,rbx
    0x238e430: pop    rbx
    0x238e431: pop    r14
    0x238e433: pop    r15
    0x238e435: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e43a: mov    r15,rax
    0x238e43d: mov    rdi,r14
    0x238e440: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e445: mov    rdi,rbx
    0x238e448: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e44d: mov    rdi,r15
    0x238e450: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238e400";
}
// XP2 pending 0x238e460
c6::appeal::PlotIsAppealBetween::~PlotIsAppealBetween() {
    /* XP2 assembly
    0x238e460: push   rbx
    0x238e461: mov    rbx,rdi
    0x238e464: call   1e2c060 <GameEffects::Requirements::PlotIsAppealBetween::~PlotIsAppealBetween()@plt>
    0x238e469: mov    rdi,rbx
    0x238e46c: pop    rbx
    0x238e46d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238e460";
}
// XP2 pending 0x238e480
const char * c6::appeal::PlotIsAppealBetween::GetTypeName() {
    /* XP2 assembly
    0x238e480: lea    rax,[rip+0xa8610f]        # 2e14596 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2ae6>
    0x238e487: ret
    */
    throw "TODO: reconstruct 0x238e480";
}
// XP2 pending 0x238e490
void c6::appeal::PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e490: ret
    */
    throw "TODO: reconstruct 0x238e490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotRequirement
// XP2 pending 0x238f0b0
c6::appeal::PlotRequirement::~PlotRequirement() {
    /* XP2 assembly
    0x238f0b0: ud2
    */
    throw "TODO: reconstruct 0x238f0b0";
}
// XP2 pending 0x23f8b20
c6::appeal::PlotRequirement::~PlotRequirement() {
    /* XP2 assembly
    0x23f8b20: push   r15
    0x23f8b22: push   r14
    0x23f8b24: push   rbx
    0x23f8b25: mov    rbx,rdi
    0x23f8b28: mov    rax,QWORD PTR [rip+0x1724321]        # 3b1ce50 <vtable for GameEffects::Requirements::PlotRequirement+0xede40>
    0x23f8b2f: add    rax,0x10
    0x23f8b33: mov    QWORD PTR [rbx],rax
    0x23f8b36: lea    r14,[rbx+0x90]
    0x23f8b3d: mov    rdi,r14
    0x23f8b40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f8b45: mov    rdi,r14
    0x23f8b48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8b4d: mov    rdi,rbx
    0x23f8b50: pop    rbx
    0x23f8b51: pop    r14
    0x23f8b53: pop    r15
    0x23f8b55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8b5a: mov    r15,rax
    0x23f8b5d: mov    rdi,r14
    0x23f8b60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f8b65: mov    rdi,rbx
    0x23f8b68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f8b6d: mov    rdi,r15
    0x23f8b70: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f8b20";
}
#endif // XP2 scaffold
