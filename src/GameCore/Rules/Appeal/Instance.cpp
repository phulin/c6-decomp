#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "Simulation/RuleListener.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int add(Int a, Int b) { return Int(std::uint32_t(a) + std::uint32_t(b)); }

template<class T>
const T* at(const std::vector<T>& rows, Int type) {
    return std::uint32_t(type) < rows.size() ? &rows[type] : nullptr;
}
} // namespace

namespace FoundCity {

// Linux XP2 RVA 0x28c93a0
const GameCore::Map::IInstance::Plot* CityHexspace::EditPlotFromCenterLocation(GameCore::Rules::Appeal::Instance& rules, PlotCoord center, Id index) {
    const auto* plot = GetPlotFromCenterLocation(rules.Yields().map, center, index);
    return plot ? rules.EditPlot(plot->GetLocation()) : nullptr;
}

// Linux XP2 RVA 0x28c9370
const GameCore::Map::IInstance::Plot* CityHexspace::EditPlotFromCityIndex(GameCore::Rules::Appeal::Instance& rules, const GameCore::City::Instance& city, Id index) {
    return EditPlotFromCenterLocation(rules, city.GetLocation(), index);
}

// Linux XP2 RVA 0x28c9590
const GameCore::Map::IInstance::Plot* CityHexspace::EditClosestCityPlot(GameCore::Rules::Appeal::Instance& rules, const GameCore::City::Instance& city,
    PlotCoord target) {
    if (!target.IsValid()) return nullptr;
    const auto& map = rules.Yields().map;
    const auto count = static_cast<Id>(GetNumPlots());
    Id best = std::numeric_limits<Id>::max();
    const GameCore::Map::IInstance::Plot* closest = nullptr;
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

} // namespace FoundCity

}

namespace GameCore::City {

// Linux XP2 RVA 0x286eb60
void Citizens::InitializePostLoad(GameCore::Rules::Appeal::Instance* rules) {
    if (!pending_post_load) return;
    pending_post_load = false;
    if (!rules) throw std::logic_error("missing post-load appeal rules");
    using Simulation::FoundCity::CityHexspace;
    for (std::uint32_t i = 0; i < Simulation::FoundCity::CityHexspace::GetNumPlots(); ++i) {
        if (const auto* plot = Simulation::FoundCity::CityHexspace::EditPlotFromCityIndex(*rules, GetCity(), i))
            rules->Update(plot);
    }
}

// Linux XP2 RVA 0x2bd3d00
Simulation::Int Growth::GetExtraAppeal() const { return extra_appeal; }

// Linux XP2 RVA 0x2420020
void Growth::ChangeExtraAppeal(Simulation::Int delta) { extra_appeal = Simulation::add(extra_appeal, delta); }

// Linux XP2 RVA 0x288c040
std::vector<Growth::FeatureAppeal>::const_iterator Growth::FindFeatureAppealModifier(
    Simulation::Int feature) const {
    return std::ranges::find(feature_appeal, feature, &FeatureAppeal::feature);
}

// Linux XP2 RVA 0x288c110
std::vector<Growth::FeatureAppeal>::iterator Growth::FindUpdateFeatureAppealModifier(
    Simulation::Int feature) {
    return std::ranges::find(feature_appeal, feature, &FeatureAppeal::feature);
}

// Linux XP2 RVA 0x288c010
Simulation::Int Growth::GetFeatureAppealModifier(Simulation::Int feature) const {
    auto it = FindFeatureAppealModifier(feature);
    return it == feature_appeal.end() ? 0 : it->amount;
}

// Linux XP2 RVA 0x288c160
void Growth::RemoveFeatureAppealModifier(Simulation::Int feature) {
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
void Growth::ChangeFeatureAppealModifier(Simulation::Int feature, Simulation::Int delta) {
    auto it = FindUpdateFeatureAppealModifier(feature);
    if (it == feature_appeal.end()) {
        feature_appeal.push_back({feature, delta});
    } else if (const auto amount = Simulation::add(it->amount, delta)) {
        it->amount = amount;
    } else {
        RemoveFeatureAppealModifier(feature);
    }
}

} // namespace GameCore::City

namespace GameCore::Governor {

// Linux XP2 RVA 0x2bd3e30
Simulation::Governors::Int Instance::GetFeatureNoImprovementAppealModifier() const {
    return feature_no_improvement_appeal;
}

// Linux XP2 RVA 0x242b720
void Instance::ChangeFeatureNoImprovementAppealModifier(Simulation::Governors::Int delta) {
    feature_no_improvement_appeal = Simulation::add(feature_no_improvement_appeal, delta);
}

} // namespace GameCore::Governor

namespace Simulation::PlotYield {
// Linux XP2 RVA 0x21d58e0
Index District::GetAppeal() const { return appeal; }

} // namespace Simulation::PlotYield

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6770
Simulation::PlotYield::Index Feature::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bd3e10
Simulation::PlotYield::Index Terrain::GetAppeal() const { return appeal; }

} // namespace GameCore::Definition

namespace Simulation {

namespace PlotYield {

// Linux XP2 RVA 0x2bd3e20
Index Improvement::GetAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bc96f0
Index Plot::GetCachedAppeal() const { return appeal; }

// Linux XP2 RVA 0x2bc9700
void Plot::SetAppeal(Index value) { appeal = std::int16_t(value); }
} // namespace PlotYield

}

namespace GameCore::Rules::Appeal {

GameCore::Map::Improvement::Yields& Instance::Yields() const { return planting.terrain.world.build.yields; }

// Linux XP2 RVA 0x2bd3570
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bd3de0
Simulation::Appeal::Hash Instance::GetID() const { return 0x997e7b28; }

// Linux XP2 RVA 0x2bd3d10
bool Instance::HasFeatureBeenAdded(const Simulation::Appeal::Plot& plot) const {
    const auto& plots = planting.terrain.world.feature_plots;
    const auto it = plots.find(plot.index);
    return it != plots.end() && it->second.added;
}

// Linux XP2 RVA 0x2bd3d20
Simulation::Appeal::Index Instance::GetAddCivicReference(Simulation::Appeal::Index feature) const {
    const auto it = planting.add_civic.find(feature);
    return it == planting.add_civic.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2bd3ab0
void Instance::AccumulateAdjacent(const Simulation::Appeal::Plot& plot, Simulation::Appeal::Index& total) const {
    const auto& defs = Yields().defs;
    const auto& tile = Yields().plots.at(plot.index);
    const auto* district = tile.district;
    const auto* city = planting.terrain.world.Find(tile.owner, tile.city_id);
    if (district && city) {
        if (const auto* def = Simulation::at(defs.districts, district->type)) {
            if (tile.wonder != -1) {
                if (city->buildings.HasBuilding(tile.wonder)) total = Simulation::add(total, def->GetAppeal());
            } else if (district->complete) {
                total = Simulation::add(total, def->GetAppeal());
                if (district->pillaged) total = Simulation::add(total, -1);
            }
        }
    }
    const Simulation::Appeal::Index feature = tile.feature;
    if (const auto* def = Simulation::at(defs.features, feature)) {
        total = Simulation::add(total, def->GetAppeal());
        if (city) total = Simulation::add(total, city->city.growth.GetFeatureAppealModifier(feature));
    }
    if (const auto* def = Simulation::at(defs.terrains, tile.terrain)) total = Simulation::add(total, def->GetAppeal());
    if (tile.IsImprovementPillaged()) total = Simulation::add(total, -1);
    const auto improvement = tile.GetImprovementType();
    if (const auto* def = Simulation::at(defs.improvements, improvement)) total = Simulation::add(total, def->GetAppeal());
    if (!city) return;
    const auto manager = governors_by_owner.find(city->key.owner);
    if (manager == governors_by_owner.end() || !manager->second) return;
    const auto* governor = manager->second->GetAssignedGovernor(city->key);
    if (!governor || !governor->IsEstablished()) return;
    const auto bonus = governor->GetFeatureNoImprovementAppealModifier();
    if (feature != -1 && improvement == -1 && bonus > 0)
        total = Simulation::add(total, governor->GetFeatureNoImprovementAppealModifier());
}

// Linux XP2 RVA 0x2bd35c0
Simulation::Appeal::Index Instance::GetAppeal(const Simulation::Appeal::Plot& plot) const {
    const auto& rules = Yields();
    const auto& tile = rules.plots.at(plot.index);
    const auto* city = planting.terrain.world.Find(tile.owner, tile.city_id);
    Simulation::Appeal::Index total = city ? city->city.growth.GetExtraAppeal() : 0;
    if (tile.IsNaturalWonder(rules.defs)) return Simulation::add(total, 5);
    if (tile.IsWater(rules.defs)) return 0;
    if (Simulation::Stats::IsMountain(tile)) return Simulation::add(total, 4);
    if (tile.river || planting.terrain.land.IsLake(plot)) total = Simulation::add(total, 1);
    if (city && tile.IsDistrictComplete() && tile.IsDistrictPillaged()) total = Simulation::add(total, -1);
    if (tile.IsImprovementPillaged()) total = Simulation::add(total, -1);
    rules.map.IterateRing(&plot, 1, [&](const Simulation::Appeal::Plot* other) { AccumulateAdjacent(*other, total); });

    if (HasFeatureBeenAdded(plot)) return total;
    const Simulation::Appeal::Index feature = tile.feature;
    const Simulation::Appeal::Index owner = tile.owner;
    if (owner == -1 || !Simulation::at(rules.defs.features, feature)) return total;
    const auto civic = GetAddCivicReference(feature);
    if (civic == -1) return total;
    const auto& grants = planting.terrain.world.build.game.grants;
    if (grants.players.at(owner).culture.HasCivic(grants.civics, civic) ||
        planting.HasFeaturesModifiedUnlock(owner, feature)) total = Simulation::add(total, 1);
    return total;
}

// Linux XP2 RVA 0x2a48ae0
const Simulation::Appeal::Plot* Instance::EditPlot(Simulation::PlotCoord location) const {
    const auto* plot = Yields().map.GetPlot(location);
    if (plot && track_plot_edit) track_plot_edit();
    return plot;
}

// Linux XP2 RVA 0x2bd37f0
void Instance::UpdateOnly(const Simulation::Appeal::Plot* plot) {
    if (!plot) return;
    const Simulation::Appeal::Index value = GetAppeal(*plot);
    auto& tile = Yields().plots.at(plot->index);
    if (value == tile.GetCachedAppeal()) return;
    tile.SetAppeal(value);
    changed.Emit(*plot, value);
    if (report) report(0x359703a2, plot->GetLocation());
}

// Linux XP2 RVA 0x2bd3870
void Instance::Update(const Simulation::Appeal::Plot* plot) {
    if (!plot) return;
    UpdateOnly(plot);
    const auto center = plot->GetLocation();
    for (Simulation::Appeal::Index direction = 0; direction < 6; ++direction) {
        const auto location = Yields().map.GetAdjacentPlotLocation(center, direction);
        if (location.IsValid()) UpdateOnly(EditPlot(location));
    }
}

// Linux XP2 RVA 0x2bd3900
void Instance::Update(Simulation::PlotCoord location) {
    if (location.IsValid()) Update(EditPlot(location));
}

// Linux XP2 RVA 0x2bd3930
void Instance::UpdateAndTestAdjacent(const Simulation::Appeal::Plot* plot, std::function<bool(const Simulation::Appeal::Plot&)> test) {
    if (!plot) return;
    const auto center = plot->GetLocation();
    for (Simulation::Appeal::Index direction = 0; direction < 6; ++direction) {
        const auto location = Yields().map.GetAdjacentPlotLocation(center, direction);
        if (!location.IsValid()) continue;
        const auto* other = EditPlot(location);
        if (!other) continue;
        UpdateOnly(other);
        if (test(*other)) UpdateOnly(other);
    }
}

// Linux XP2 RVA 0x2bd34e0
Instance* Instance::Get(const GameCore::City::Placement& world) { return world.appeal; }

void Instance::BindMap() {
    auto& world = planting.terrain.world;
    Simulation::Components::Connect(Yields().unowned_appeal, *this,
        [](Instance& rule, const Simulation::Appeal::Plot& plot) { return rule.GetAppeal(plot); });
    Simulation::Components::Connect(world.update_appeal, *this,
        [](Instance& rule, const Simulation::Appeal::Plot& plot) { rule.Update(plot.GetLocation()); });
    world.build.game.appeal = this;
}

std::function<void(Simulation::Appeal::Index)> Instance::CityUpdater() {
    return [this](Simulation::Appeal::Index index) {
        if (const auto* plot = Yields().map.GetPlot(index)) Update(plot->GetLocation());
    };
}

} // namespace GameCore::Rules::Appeal

namespace Simulation::Appeal {

namespace req = Requirements;

} // namespace Simulation::Appeal

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2539b40
PlotRequirement::PlotRequirement() = default;

PlotRequirement::PlotRequirement(Simulation::Appeal::PlotQueries queries) : queries_(std::move(queries)) {}

// Linux XP2 RVA 0x238f0b0
// Linux XP2 RVA 0x23f8b20
PlotRequirement::~PlotRequirement() {
    if (moved_) moved_();
}

// Linux XP2 RVA 0x238f0c0
bool PlotRequirement::OnInitialize(const RequirementParameters& parameters) {
    if (queries_.plot) return SimpleRequirement::OnInitialize(parameters);
    if (moved_) std::exchange(moved_, {})();
    const auto* unit = parameters.Subject ? parameters.Subject->TryQueryInterface<IUnitInterface>() : nullptr;
    fixed_ = !unit;
    if (unit) {
        moved_ = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2407320
            [this](const GameCore::Unit::Instance&, Simulation::PlotCoord, Simulation::PlotCoord) { Invalidate(); });
    }
    return PlotRequirement_OnInitialize(parameters);
}

bool PlotRequirement::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (moved_) std::exchange(moved_, {})();
    auto* moves = queries_.unit_moves ? queries_.unit_moves(GetSubject()) : nullptr;
    fixed_ = !moves;
    if (moves) {
        moved_ = moves->Subscribe(
            [this] { Invalidate(); });
    }
    return PlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x238f1c0
bool PlotRequirement::PlotRequirement_OnInitialize(const RequirementParameters&) { return true; }

bool PlotRequirement::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

const GameCore::Map::Plot::Instance* PlotRequirement::SubjectPlot() const {
    auto* subject = const_cast<IModifierObject*>(GetSubject().get());
    const auto* view = subject ? subject->QueryInterface<IPlotInterface>() : nullptr;
    return view ? view->GetPlot() : nullptr;
}

// Linux XP2 RVA 0x2373e70
bool PlotRequirement::IsFixedPlot() const { return fixed_; }

// Linux XP2 RVA 0x238f1d0
GameEffects::RequirementState PlotRequirement::Test() {
    const auto* live = queries_.plot ? nullptr : SubjectPlot();
    const auto* plot = live ? &live->plot : queries_.plot ? queries_.plot(GetSubject()) : nullptr;
    if (!plot) return GameEffects::RequirementState::NotMet;
    auto result = TestPlot(plot);
    if (!IsFixedPlot()) {
        if (result == GameEffects::RequirementState::AlwaysMet) return GameEffects::RequirementState::Met;
        if (result == GameEffects::RequirementState::NeverMet) return GameEffects::RequirementState::NotMet;
    }
    return result;
}

// Linux XP2 RVA 0x2545160
PlotIsAppealBetween::PlotIsAppealBetween(Simulation::Appeal::PlotQueries queries, GameCore::Rules::Appeal::Instance& rules,
                                         std::optional<Simulation::Appeal::Index> minimum_q8,
                                         std::optional<Simulation::Appeal::Index> maximum_q8)
    : PlotRequirement(std::move(queries)), rules_(rules),
      minimum_q8_(minimum_q8), maximum_q8_(maximum_q8) {}

// Linux XP2 RVA 0x238e400
// Linux XP2 RVA 0x238e460
PlotIsAppealBetween::~PlotIsAppealBetween() {
    if (changed_) changed_();
}

// Linux XP2 RVA 0x238e4a0
bool PlotIsAppealBetween::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    minimum_ = minimum_q8_.value_or(-1000 * 256) >> 8;
    maximum_ = maximum_q8_.value_or(1000 * 256) >> 8;
    if (changed_) changed_();
    changed_ = rules_.changed.Subscribe(
        // Linux XP2 RVA 0x2406f50
        [this](const Simulation::Appeal::Plot& plot, Simulation::Appeal::Index) { OnPlotAppealChanged(plot); });
    return true;
}

// Linux XP2 RVA 0x238e620
GameEffects::RequirementState PlotIsAppealBetween::TestPlot(const Simulation::Appeal::Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const Simulation::Appeal::Index value = rules_.Yields().GetAppeal(*plot);
    return value >= minimum_ && value <= maximum_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238e660
void PlotIsAppealBetween::OnPlotAppealChanged(const Simulation::Appeal::Plot& plot) {
    Simulation::Appeal::Index index = -1;
    if (queries_.plot_index) index = queries_.plot_index(GetSubject());
    else if (const auto* current = queries_.plot(GetSubject())) index = current->index;
    if (index == plot.GetIndex(rules_.Yields().map)) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Rules::Appeal {

// Linux XP2 RVA 0x2bd34f0
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2bd3510
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bd3520
Instance::Instance(const Simulation::Builder::Planting& source) : planting(source) {}

// XP2 pending 0x2bd3550
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd3550: lea    rax,[rdi+0x8]
    0x2bd3554: mov    rdi,rsi
    0x2bd3557: mov    rsi,rax
    0x2bd355a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bd3550);
}

// XP2 pending 0x2bd3560
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd3560: ret
    */
    ::xp2::unimplemented(0x2bd3560);
}

// Linux XP2 RVA 0x2bd3580
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bd3590
void Instance::Uninitialize() { ReleaseInstance(); }

// Linux XP2 RVA 0x2bd3dc0
Instance::~Instance() {
    auto& world = planting.terrain.world;
    if (world.build.game.appeal == this) world.build.game.appeal = nullptr;
    Simulation::Components::Disconnect(world.update_appeal, *this);
    Simulation::Components::Disconnect(Yields().unowned_appeal, *this);
}

} // namespace GameCore::Rules::Appeal

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e480
const char* PlotIsAppealBetween::GetTypeName() { return "REQUIREMENT_PLOT_IS_APPEAL_BETWEEN"; }

// Linux XP2 RVA 0x238e490
void PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
