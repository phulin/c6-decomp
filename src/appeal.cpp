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

void Instance::BindMap() {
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
// GameCore::Definition::District
// XP2 pending 0x222e470
GameCore::Definition::District::District() {
    throw "TODO: reconstruct 0x222e470";
}
// XP2 pending 0x227ad20
GameCore::Definition::District::~District() {
    throw "TODO: reconstruct 0x227ad20";
}
// XP2 pending 0x227ae70
GameCore::Definition::District::~District() {
    throw "TODO: reconstruct 0x227ae70";
}
// XP2 pending 0x21127d0
int32 GameCore::Definition::District::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x21127d0";
}
// XP2 pending 0x222e6c0
void GameCore::Definition::District::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x222e6c0";
}
// XP2 pending 0x1fcccf0
uint32 GameCore::Definition::District::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fcccf0";
}
// XP2 pending 0x22c2b60
void GameCore::Definition::District::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22c2b60";
}
// XP2 pending 0x1fe5b80
uint32 GameCore::Definition::District::GetTypeHash() const {
    throw "TODO: reconstruct 0x1fe5b80";
}
// XP2 pending 0x20e2c10
const char * GameCore::Definition::District::GetTypeName() const {
    throw "TODO: reconstruct 0x20e2c10";
}
// XP2 pending 0x2a3e280
bool GameCore::Definition::District::IsAdjacentToLand() const {
    throw "TODO: reconstruct 0x2a3e280";
}
// XP2 pending 0x222e6d0
void GameCore::Definition::District::SetIsAdjacentToLand(bool adjacentToLand) {
    throw "TODO: reconstruct 0x222e6d0";
}
// XP2 pending 0x21f4860
void GameCore::Definition::District::SetAdvisorType(const char * advisorType) {
    throw "TODO: reconstruct 0x21f4860";
}
// XP2 pending 0x2849be0
int32 GameCore::Definition::District::GetAirSlots() const {
    throw "TODO: reconstruct 0x2849be0";
}
// XP2 pending 0x222e6f0
void GameCore::Definition::District::SetAirSlots(int32 airSlots) {
    throw "TODO: reconstruct 0x222e6f0";
}
// XP2 pending 0x2883220
bool GameCore::Definition::District::IsAllowsHolyCity() const {
    throw "TODO: reconstruct 0x2883220";
}
// XP2 pending 0x222e700
void GameCore::Definition::District::SetIsAllowsHolyCity(bool allowsHolyCity) {
    throw "TODO: reconstruct 0x222e700";
}
// XP2 pending 0x222e720
void GameCore::Definition::District::SetAppeal(int32 appeal) {
    throw "TODO: reconstruct 0x222e720";
}
// XP2 pending 0x21d58d0
bool GameCore::Definition::District::IsAqueduct() const {
    throw "TODO: reconstruct 0x21d58d0";
}
// XP2 pending 0x222e730
void GameCore::Definition::District::SetIsAqueduct(bool aqueduct) {
    throw "TODO: reconstruct 0x222e730";
}
// XP2 pending 0x222e750
void GameCore::Definition::District::SetIsCanAttack(bool canAttack) {
    throw "TODO: reconstruct 0x222e750";
}
// XP2 pending 0x28e1180
bool GameCore::Definition::District::IsCaptureRemovesBuildings() const {
    throw "TODO: reconstruct 0x28e1180";
}
// XP2 pending 0x222e770
void GameCore::Definition::District::SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) {
    throw "TODO: reconstruct 0x222e770";
}
// XP2 pending 0x28e11a0
bool GameCore::Definition::District::IsCaptureRemovesCityDefenses() const {
    throw "TODO: reconstruct 0x28e11a0";
}
// XP2 pending 0x222e790
void GameCore::Definition::District::SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) {
    throw "TODO: reconstruct 0x222e790";
}
// XP2 pending 0x28bcf20
bool GameCore::Definition::District::IsCaptureRemovesDistrict() const {
    throw "TODO: reconstruct 0x28bcf20";
}
// XP2 pending 0x222e7b0
void GameCore::Definition::District::SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) {
    throw "TODO: reconstruct 0x222e7b0";
}
// XP2 pending 0x2870fa0
GameCore::Optional<int> GameCore::Definition::District::GetCitizenSlots() const {
    throw "TODO: reconstruct 0x2870fa0";
}
// XP2 pending 0x222e7d0
void GameCore::Definition::District::SetCitizenSlots(const GameCore::Optional<int> & citizenSlots) {
    throw "TODO: reconstruct 0x222e7d0";
}
// XP2 pending 0x20a1000
bool GameCore::Definition::District::IsCityCenter() const {
    throw "TODO: reconstruct 0x20a1000";
}
// XP2 pending 0x222e7e0
void GameCore::Definition::District::SetIsCityCenter(bool cityCenter) {
    throw "TODO: reconstruct 0x222e7e0";
}
// XP2 pending 0x2921a80
int32 GameCore::Definition::District::GetCityStrengthModifier() const {
    throw "TODO: reconstruct 0x2921a80";
}
// XP2 pending 0x222e800
void GameCore::Definition::District::SetCityStrengthModifier(int32 cityStrengthModifier) {
    throw "TODO: reconstruct 0x222e800";
}
// XP2 pending 0x21d5710
bool GameCore::Definition::District::IsCoast() const {
    throw "TODO: reconstruct 0x21d5710";
}
// XP2 pending 0x222e810
void GameCore::Definition::District::SetIsCoast(bool coast) {
    throw "TODO: reconstruct 0x222e810";
}
// XP2 pending 0x2003810
int32 GameCore::Definition::District::GetCost() const {
    throw "TODO: reconstruct 0x2003810";
}
// XP2 pending 0x222e830
void GameCore::Definition::District::SetCost(int32 cost) {
    throw "TODO: reconstruct 0x222e830";
}
// XP2 pending 0x2ae42f0
uint32 GameCore::Definition::District::GetCostProgressionModelHash() const {
    throw "TODO: reconstruct 0x2ae42f0";
}
// XP2 pending 0x21f48d0
void GameCore::Definition::District::SetCostProgressionModel(const char * costProgressionModel) {
    throw "TODO: reconstruct 0x21f48d0";
}
// XP2 pending 0x2ae4300
int32 GameCore::Definition::District::GetCostProgressionParam1() const {
    throw "TODO: reconstruct 0x2ae4300";
}
// XP2 pending 0x222e840
void GameCore::Definition::District::SetCostProgressionParam1(int32 costProgressionParam1) {
    throw "TODO: reconstruct 0x222e840";
}
// XP2 pending 0x21f4910
void GameCore::Definition::District::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21f4910";
}
// XP2 pending 0x200dcb0
const char * GameCore::Definition::District::GetDistrictType() const {
    throw "TODO: reconstruct 0x200dcb0";
}
// XP2 pending 0x21d56f0
uint32 GameCore::Definition::District::GetDistrictTypeHash() const {
    throw "TODO: reconstruct 0x21d56f0";
}
// XP2 pending 0x21f4980
void GameCore::Definition::District::SetDistrictType(const char * districtType) {
    throw "TODO: reconstruct 0x21f4980";
}
// XP2 pending 0x284bfa0
int32 GameCore::Definition::District::GetEntertainment() const {
    throw "TODO: reconstruct 0x284bfa0";
}
// XP2 pending 0x222e850
void GameCore::Definition::District::SetEntertainment(int32 entertainment) {
    throw "TODO: reconstruct 0x222e850";
}
// XP2 pending 0x2beefb0
bool GameCore::Definition::District::IsFreeEmbark() const {
    throw "TODO: reconstruct 0x2beefb0";
}
// XP2 pending 0x222e860
void GameCore::Definition::District::SetIsFreeEmbark(bool freeEmbark) {
    throw "TODO: reconstruct 0x222e860";
}
// XP2 pending 0x1fe4c70
GameCore::Optional<int> GameCore::Definition::District::GetHitPoints() const {
    throw "TODO: reconstruct 0x1fe4c70";
}
// XP2 pending 0x222e880
void GameCore::Definition::District::SetHitPoints(const GameCore::Optional<int> & hitPoints) {
    throw "TODO: reconstruct 0x222e880";
}
// XP2 pending 0x21d5970
int32 GameCore::Definition::District::GetHousing() const {
    throw "TODO: reconstruct 0x21d5970";
}
// XP2 pending 0x222e890
void GameCore::Definition::District::SetHousing(int32 housing) {
    throw "TODO: reconstruct 0x222e890";
}
// XP2 pending 0x1fe2500
bool GameCore::Definition::District::IsInternalOnly() const {
    throw "TODO: reconstruct 0x1fe2500";
}
// XP2 pending 0x222e8a0
void GameCore::Definition::District::SetIsInternalOnly(bool internalOnly) {
    throw "TODO: reconstruct 0x222e8a0";
}
// XP2 pending 0x21d5910
int32 GameCore::Definition::District::GetMaintenance() const {
    throw "TODO: reconstruct 0x21d5910";
}
// XP2 pending 0x222e8c0
void GameCore::Definition::District::SetMaintenance(int32 maintenance) {
    throw "TODO: reconstruct 0x222e8c0";
}
// XP2 pending 0x285fd10
float GameCore::Definition::District::GetMaxPerPlayer() const {
    throw "TODO: reconstruct 0x285fd10";
}
// XP2 pending 0x222e8d0
void GameCore::Definition::District::SetMaxPerPlayer(float maxPerPlayer) {
    throw "TODO: reconstruct 0x222e8d0";
}
// XP2 pending 0x21d58f0
const char * GameCore::Definition::District::GetMilitaryDomain() const {
    throw "TODO: reconstruct 0x21d58f0";
}
// XP2 pending 0x200dd20
uint32 GameCore::Definition::District::GetMilitaryDomainHash() const {
    throw "TODO: reconstruct 0x200dd20";
}
// XP2 pending 0x21f49c0
void GameCore::Definition::District::SetMilitaryDomain(const char * militaryDomain) {
    throw "TODO: reconstruct 0x21f49c0";
}
// XP2 pending 0x284bfb0
const char * GameCore::Definition::District::GetName() const {
    throw "TODO: reconstruct 0x284bfb0";
}
// XP2 pending 0x21f4a00
void GameCore::Definition::District::SetName(const char * name) {
    throw "TODO: reconstruct 0x21f4a00";
}
// XP2 pending 0x26ad830
bool GameCore::Definition::District::IsNoAdjacentCity() const {
    throw "TODO: reconstruct 0x26ad830";
}
// XP2 pending 0x222e8e0
void GameCore::Definition::District::SetIsNoAdjacentCity(bool noAdjacentCity) {
    throw "TODO: reconstruct 0x222e8e0";
}
// XP2 pending 0x1fe24f0
bool GameCore::Definition::District::IsOnePerCity() const {
    throw "TODO: reconstruct 0x1fe24f0";
}
// XP2 pending 0x222e900
void GameCore::Definition::District::SetIsOnePerCity(bool onePerCity) {
    throw "TODO: reconstruct 0x222e900";
}
// XP2 pending 0x20e08d0
int32 GameCore::Definition::District::GetPlunderAmount() const {
    throw "TODO: reconstruct 0x20e08d0";
}
// XP2 pending 0x222e920
void GameCore::Definition::District::SetPlunderAmount(int32 plunderAmount) {
    throw "TODO: reconstruct 0x222e920";
}
// XP2 pending 0x28e0b40
uint32 GameCore::Definition::District::GetPlunderTypeHash() const {
    throw "TODO: reconstruct 0x28e0b40";
}
// XP2 pending 0x21f4a20
void GameCore::Definition::District::SetPlunderType(const char * plunderType) {
    throw "TODO: reconstruct 0x21f4a20";
}
// XP2 pending 0x2a81250
const char * GameCore::Definition::District::GetPrereqCivic() const {
    throw "TODO: reconstruct 0x2a81250";
}
// XP2 pending 0x21f4a60
void GameCore::Definition::District::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x21f4a60";
}
// XP2 pending 0x2b8e800
const char * GameCore::Definition::District::GetPrereqTech() const {
    throw "TODO: reconstruct 0x2b8e800";
}
// XP2 pending 0x21f4ad0
void GameCore::Definition::District::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x21f4ad0";
}
// XP2 pending 0x28601b0
bool GameCore::Definition::District::IsRequiresPlacement() const {
    throw "TODO: reconstruct 0x28601b0";
}
// XP2 pending 0x222e930
void GameCore::Definition::District::SetIsRequiresPlacement(bool requiresPlacement) {
    throw "TODO: reconstruct 0x222e930";
}
// XP2 pending 0x1fe2af0
bool GameCore::Definition::District::IsRequiresPopulation() const {
    throw "TODO: reconstruct 0x1fe2af0";
}
// XP2 pending 0x222e950
void GameCore::Definition::District::SetIsRequiresPopulation(bool requiresPopulation) {
    throw "TODO: reconstruct 0x222e950";
}
// XP2 pending 0x2c10d70
bool GameCore::Definition::District::IsTradeEmbark() const {
    throw "TODO: reconstruct 0x2c10d70";
}
// XP2 pending 0x222e970
void GameCore::Definition::District::SetIsTradeEmbark(bool tradeEmbark) {
    throw "TODO: reconstruct 0x222e970";
}
// XP2 pending 0x21f4b40
void GameCore::Definition::District::SetTraitType(const char * traitType) {
    throw "TODO: reconstruct 0x21f4b40";
}
// XP2 pending 0x222e990
void GameCore::Definition::District::SetTravelTime(int32 travelTime) {
    throw "TODO: reconstruct 0x222e990";
}
// XP2 pending 0x26f91a0
GameCore::Optional<bool> GameCore::Definition::District::IsZOC() const {
    throw "TODO: reconstruct 0x26f91a0";
}
// XP2 pending 0x222e9a0
void GameCore::Definition::District::SetIsZOC(const GameCore::Optional<bool> & zOC) {
    throw "TODO: reconstruct 0x222e9a0";
}
// XP2 pending 0x2bf6ae0
const GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection & GameCore::Definition::District::GetAdjacencyAppealYieldChanges() const {
    throw "TODO: reconstruct 0x2bf6ae0";
}
// XP2 pending 0x228d4d0
void GameCore::Definition::District::SetAdjacencyAppealYieldChanges(GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    throw "TODO: reconstruct 0x228d4d0";
}
// XP2 pending 0x21d57f0
const GameCore::Definition::District_AdjacencyReferenceCollection & GameCore::Definition::District::GetAdjacencyYieldChanges() const {
    throw "TODO: reconstruct 0x21d57f0";
}
// XP2 pending 0x228d850
void GameCore::Definition::District::SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    throw "TODO: reconstruct 0x228d850";
}
// XP2 pending 0x288c6d0
const GameCore::Definition::AppealHousingChangeReferenceCollection & GameCore::Definition::District::GetAppealHousingChangeReference() const {
    throw "TODO: reconstruct 0x288c6d0";
}
// XP2 pending 0x228dbd0
void GameCore::Definition::District::SetAppealHousingChangeReference(GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    throw "TODO: reconstruct 0x228dbd0";
}
// XP2 pending 0x20dd970
const GameCore::Definition::BuildingReferenceCollection & GameCore::Definition::District::GetBuildingCollectionReference() const {
    throw "TODO: reconstruct 0x20dd970";
}
// XP2 pending 0x228dc90
void GameCore::Definition::District::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    throw "TODO: reconstruct 0x228dc90";
}
// XP2 pending 0x228df80
void GameCore::Definition::District::SetCitizenGreatPersonPointsReference(GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    throw "TODO: reconstruct 0x228df80";
}
// XP2 pending 0x2bf6910
const GameCore::Definition::District_CitizenYieldChangeReferenceCollection & GameCore::Definition::District::GetCitizenYieldChangesReference() const {
    throw "TODO: reconstruct 0x2bf6910";
}
// XP2 pending 0x228e300
void GameCore::Definition::District::SetCitizenYieldChangesReference(GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    throw "TODO: reconstruct 0x228e300";
}
// XP2 pending 0x2ae47f0
const GameCore::Definition::ExcludedDistrictReferenceCollection & GameCore::Definition::District::GetExclusionReference() const {
    throw "TODO: reconstruct 0x2ae47f0";
}
// XP2 pending 0x228e680
void GameCore::Definition::District::SetExclusionReference(GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference) {
    throw "TODO: reconstruct 0x228e680";
}
// XP2 pending 0x21d5920
const GameCore::Definition::District_GreatPersonPointReferenceCollection & GameCore::Definition::District::GetGreatPersonPointsReference() const {
    throw "TODO: reconstruct 0x21d5920";
}
// XP2 pending 0x228ea00
void GameCore::Definition::District::SetGreatPersonPointsReference(GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    throw "TODO: reconstruct 0x228ea00";
}
// XP2 pending 0x285fca0
const GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection & GameCore::Definition::District::GetMutuallyExclusiveDistrictReference() const {
    throw "TODO: reconstruct 0x285fca0";
}
// XP2 pending 0x228ed80
void GameCore::Definition::District::SetMutuallyExclusiveDistrictReference(GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    throw "TODO: reconstruct 0x228ed80";
}
// XP2 pending 0x1fe2570
const GameCore::Definition::Civic * GameCore::Definition::District::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x1fe2570";
}
// XP2 pending 0x228ee40
void GameCore::Definition::District::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x228ee40";
}
// XP2 pending 0x1fe2550
const GameCore::Definition::Technology * GameCore::Definition::District::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x1fe2550";
}
// XP2 pending 0x228ee70
void GameCore::Definition::District::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x228ee70";
}
// XP2 pending 0x21d5a50
const GameCore::Definition::ProjectReferenceCollection & GameCore::Definition::District::GetProjectCollection() const {
    throw "TODO: reconstruct 0x21d5a50";
}
// XP2 pending 0x228f100
void GameCore::Definition::District::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    throw "TODO: reconstruct 0x228f100";
}
// XP2 pending 0x20f3280
const GameCore::Definition::DistrictReplaceReferenceCollection & GameCore::Definition::District::GetReplacedByCollection() const {
    throw "TODO: reconstruct 0x20f3280";
}
// XP2 pending 0x228f480
void GameCore::Definition::District::SetReplacedByCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection) {
    throw "TODO: reconstruct 0x228f480";
}
// XP2 pending 0x20dd920
const GameCore::Definition::DistrictReplaceReferenceCollection & GameCore::Definition::District::GetReplacesCollection() const {
    throw "TODO: reconstruct 0x20dd920";
}
// XP2 pending 0x228f540
void GameCore::Definition::District::SetReplacesCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection) {
    throw "TODO: reconstruct 0x228f540";
}
// XP2 pending 0x21d5a90
const GameCore::Definition::FeatureReferenceCollection & GameCore::Definition::District::GetRequiredFeatures() const {
    throw "TODO: reconstruct 0x21d5a90";
}
// XP2 pending 0x228f570
void GameCore::Definition::District::SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    throw "TODO: reconstruct 0x228f570";
}
// XP2 pending 0x228f5a0
void GameCore::Definition::District::SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    throw "TODO: reconstruct 0x228f5a0";
}
// XP2 pending 0x228f890
void GameCore::Definition::District::SetTradeRouteYieldChanges(GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    throw "TODO: reconstruct 0x228f890";
}
// XP2 pending 0x20a0ff0
const GameCore::Definition::Trait * GameCore::Definition::District::GetTraitReference() const {
    throw "TODO: reconstruct 0x20a0ff0";
}
// XP2 pending 0x228f950
void GameCore::Definition::District::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    throw "TODO: reconstruct 0x228f950";
}
// XP2 pending 0x2a3e2a0
const GameCore::Definition::TerrainReferenceCollection & GameCore::Definition::District::GetValidTerrains() const {
    throw "TODO: reconstruct 0x2a3e2a0";
}
// XP2 pending 0x228f980
void GameCore::Definition::District::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    throw "TODO: reconstruct 0x228f980";
}
// XP2 pending 0x231ba30
void GameCore::Definition::District::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231ba30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Appeal::Instance
// XP2 pending 0x2bd3dc0
c6::appeal::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bd3dc0";
}
// XP2 pending 0x2bd3520
c6::appeal::Instance::Instance() {
    throw "TODO: reconstruct 0x2bd3520";
}
// XP2 pending 0x2bd34f0
bool c6::appeal::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd34f0";
}
// XP2 pending 0x2bd3510
bool c6::appeal::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd3510";
}
// XP2 pending 0x2bd3580
void c6::appeal::Instance::InitializePostLoad() {
    throw "TODO: reconstruct 0x2bd3580";
}
// XP2 pending 0x2bd3590
void c6::appeal::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2bd3590";
}
// XP2 pending 0x2bd3550
void c6::appeal::Instance::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bd3550";
}
// XP2 pending 0x2bd3560
void c6::appeal::Instance::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bd3560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAppeal
// XP2 pending 0x24311f0
c6::appeal::AdjustCityAppeal::~AdjustCityAppeal() {
    throw "TODO: reconstruct 0x24311f0";
}
// XP2 pending 0x2471ca0
c6::appeal::AdjustCityAppeal::AdjustCityAppeal() {
    throw "TODO: reconstruct 0x2471ca0";
}
// XP2 pending 0x23462c0
const char * c6::appeal::AdjustCityAppeal::GetTypeName() {
    throw "TODO: reconstruct 0x23462c0";
}
// XP2 pending 0x23462d0
void c6::appeal::AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23462d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureAppealModifier
// XP2 pending 0x2431c10
c6::appeal::AdjustFeatureAppealModifier::~AdjustFeatureAppealModifier() {
    throw "TODO: reconstruct 0x2431c10";
}
// XP2 pending 0x24894e0
c6::appeal::AdjustFeatureAppealModifier::AdjustFeatureAppealModifier() {
    throw "TODO: reconstruct 0x24894e0";
}
// XP2 pending 0x234c050
const char * c6::appeal::AdjustFeatureAppealModifier::GetTypeName() {
    throw "TODO: reconstruct 0x234c050";
}
// XP2 pending 0x234c060
void c6::appeal::AdjustFeatureAppealModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsAppealBetween
// XP2 pending 0x2545160
c6::appeal::PlotIsAppealBetween::PlotIsAppealBetween() {
    throw "TODO: reconstruct 0x2545160";
}
// XP2 pending 0x238e400
c6::appeal::PlotIsAppealBetween::~PlotIsAppealBetween() {
    throw "TODO: reconstruct 0x238e400";
}
// XP2 pending 0x238e460
c6::appeal::PlotIsAppealBetween::~PlotIsAppealBetween() {
    throw "TODO: reconstruct 0x238e460";
}
// XP2 pending 0x238e480
const char * c6::appeal::PlotIsAppealBetween::GetTypeName() {
    throw "TODO: reconstruct 0x238e480";
}
// XP2 pending 0x238e490
void c6::appeal::PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotRequirement
// XP2 pending 0x2539b40
c6::appeal::PlotRequirement::PlotRequirement() {
    throw "TODO: reconstruct 0x2539b40";
}
// XP2 pending 0x238f0b0
c6::appeal::PlotRequirement::~PlotRequirement() {
    throw "TODO: reconstruct 0x238f0b0";
}
// XP2 pending 0x23f8b20
c6::appeal::PlotRequirement::~PlotRequirement() {
    throw "TODO: reconstruct 0x23f8b20";
}
#endif // XP2 scaffold
