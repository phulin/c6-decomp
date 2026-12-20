#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Requirements/PlotUnit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include "GameEffects/Requirements/City.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace Simulation::Requirements {

PlotPairRequirement::PlotPairRequirement(PlotConditions& data) : data_(data) {}

bool PlotConditions::HasPlot(const Object& o) const {
    return subject.plot && (!has_plot || has_plot(o));
}

PlotCoord PlotConditions::Location(const Object& o) const {
    if (location) return location(o);
    const auto* plot = subject.plot(o);
    return plot ? plot->location : PlotCoord::Default();
}

bool PlotConditions::Fixed(const Object& o) const {
    if (fixed_location) return fixed_location(o);
    return !subject.unit_moves || !subject.unit_moves(o);
}

bool PlotConditions::SameUnit(const Object& o, const Unit& moved) const {
    const auto* instance = unit ? unit(o) : nullptr;
    return instance && UnitLifetime::GetComponentID(*instance) == UnitLifetime::GetComponentID(moved);
}

void PlotPairRequirement::Range(const Parameters& parameters) {
    const auto args = data_.arguments ? data_.arguments(parameters) : PlotArguments{};
    minimum_ = PlayerEffects::AsInt(args.min_range_q8);
    maximum_ = PlayerEffects::AsInt(args.max_range_q8);
}

bool PlotPairRequirement::InRange(PlotCoord a, PlotCoord b) const {
    const auto distance = data_.terrain.world.build.yields.map.GetPlotDistance(a, b);
    return minimum_ <= distance && distance <= maximum_;
}

bool PlotPairRequirement::BothFixed() const {
    return data_.Fixed(GetContext()) && data_.Fixed(GetSubject());
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x253f490
PlotAdjacentToOwner::PlotAdjacentToOwner() = default;

// Linux XP2 RVA 0x238c130
// Linux XP2 RVA 0x238c1b0
PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    m_OnContextMovedEventHandle.Unsubscribe();
    m_OnSubjectMovedEventHandle.Unsubscribe();
}

PlotAdjacentToOwner::PlotAdjacentToOwner(Simulation::Requirements::PlotConditions& data) : data_(&data) {}

// Linux XP2 RVA 0x25d4310
PlotAdjacentToOwnerAtWar::PlotAdjacentToOwnerAtWar(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x25d32c0
PlotAdjacentFriendlyTerritory::PlotAdjacentFriendlyTerritory(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x25da120
PlotUnitCityHasAnyDistrict::PlotUnitCityHasAnyDistrict(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25da9d0
PlotUnitCityHasDistrictSameOwner::PlotUnitCityHasDistrictSameOwner(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25db230
PlotUnitEmbarked::PlotUnitEmbarked(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x253aba0
PlotAdjacentFriendlyUnitTagMatches::PlotAdjacentFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x253b9f0
PlotAdjacentFriendlyUnitTypeMatches::PlotAdjacentFriendlyUnitTypeMatches(
    Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x2540d00
PlotAdjacentUnitTypeMatches::PlotAdjacentUnitTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x254d5f0
PlotUnitTypeMatches::PlotUnitTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x25d98c0
PlotNearbyFriendlyUnitTagMatches::PlotNearbyFriendlyUnitTagMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x254cde0
PlotUnitFlanked::PlotUnitFlanked(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

bool PlotAdjacentToOwner::OnInitialize(const Simulation::Requirements::Parameters& p) {
    if (!data_) return false;
    ArgumentProcessor args(p.definition->GetArguments(), std::const_pointer_cast<IModifierObject>(p.context));
    m_MaxDistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxDistance", 256));
    m_MinDistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinDistance", 256));
    events_.Clear();
    if (data_->HasPlot(GetContext()) && data_->HasPlot(GetSubject()) && data_->unit && data_->subject.unit_moves) {
        for (const auto& object : {GetContext(), GetSubject()}) {
            if (!data_->unit(object)) continue;
            if (auto* moved = data_->subject.unit_moves(object))
                events_.handles.push_back(moved->Subscribe(
                    [this] { Invalidate(); }));
        }
    }
    return true;
}

namespace {
// WhenUnitMoves returns a weak disconnector in the simulator. Keep its
// endpoint alive for the native handle, even if the game shuts down first.
struct UnitMovementSubscription final : GameCore::Message::ISignal {
    Simulation::Requirements::Unsubscribe disconnect;
    bool Unsubscribe(GameCore::Message::Handle& handle) override {
        if (!handle.clear()) return false;
        disconnect();
        return true;
    }
};
} // namespace

// Linux XP2 RVA 0x238bdf0
bool PlotAdjacentToOwner::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_MaxDistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("MaxDistance", 256));
    m_MinDistance = GameCore::FixedPoint::AsInt(args.GetNumericValue("MinDistance", 256));
    const auto* context = parameters.Context->QueryInterface<IPlotInterface>();
    const auto* subject = parameters.Subject->QueryInterface<IPlotInterface>();
    if (!context || !subject) return true;
    const auto* first = parameters.Context->TryQueryInterface<IUnitInterface>();
    const auto* second = parameters.Subject->TryQueryInterface<IUnitInterface>();
    // Linux XP2 RVA 0x2405e60
    auto moved = [this](const GameCore::Unit::Instance&, Simulation::PlotCoord, Simulation::PlotCoord) {
        Invalidate();
    };
    const auto listen = [&](const IUnitInterface* unit, std::shared_ptr<GameCore::Message::ISignal>& endpoint,
                            GameCore::Message::Handle& handle) {
        if (!unit || !unit->GetUnit()) return;
        auto subscription = std::make_shared<UnitMovementSubscription>();
        subscription->disconnect = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
            unit->GetUnitComponentId(), moved);
        handle.Unsubscribe();
        endpoint = subscription;
        handle = GameCore::Message::Handle(reinterpret_cast<std::uintptr_t>(endpoint.get()), endpoint.get());
    };
    listen(first, context_signal_, m_OnContextMovedEventHandle);
    listen(second, subject_signal_, m_OnSubjectMovedEventHandle);
    return true;
}

// Linux XP2 RVA 0x238c1d0
GameEffects::RequirementState PlotAdjacentToOwner::Test() {
    bool match = false;
    bool fixed;
    if (data_) {
        if (!data_->HasPlot(GetContext()) || !data_->HasPlot(GetSubject())) return RequirementState::NeverMet;
        const auto a = data_->Location(GetContext()), b = data_->Location(GetSubject());
        if (a.IsValid() && b.IsValid()) {
            const auto distance = data_->terrain.world.build.yields.map.GetPlotDistance(a, b);
            match = m_MinDistance <= distance && distance <= m_MaxDistance;
        }
        fixed = data_->Fixed(GetContext()) && data_->Fixed(GetSubject());
    } else {
        const auto* context = std::const_pointer_cast<IModifierObject>(GetContext())->QueryInterface<IPlotInterface>();
        const auto* subject = std::const_pointer_cast<IModifierObject>(GetSubject())->QueryInterface<IPlotInterface>();
        if (!context || !subject) return RequirementState::NeverMet;
        const auto a = context->GetPlotLocation(), b = subject->GetPlotLocation();
        if (a.IsValid() && b.IsValid()) {
            if (const auto* map = GameCore::Context::Globals::GetMap()) {
                const auto distance = map->GetPlotDistance(a, b);
                match = m_MinDistance <= distance && distance <= m_MaxDistance;
            }
        }
        fixed = context->IsFixedLocation() && subject->IsFixedLocation();
    }
    if (fixed) return match ? RequirementState::AlwaysMet : RequirementState::NeverMet;
    return match ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c4fa0
bool PlotAdjacentToOwnerAtWar::OnInitialize(const Simulation::Requirements::Parameters& p) {
    Range(p);
    if (!data_.player || data_.player(GetContext()) == -1 || data_.player(GetSubject()) == -1 ||
        !data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject()) || !data_.relations) return false;
    events_.Clear();
    if (data_.unit && (data_.unit(GetContext()) || data_.unit(GetSubject()))) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x24173f0
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(u); }));
    }
    events_.handles.push_back(data_.relations->war.Subscribe(
        // Linux XP2 RVA 0x24174d0
        [this](const Simulation::Requirements::PlayerView& a, const Simulation::Requirements::PlayerView& b, Int, bool) { OnWarDeclared(a.player.id, b.player.id); }));
    events_.handles.push_back(data_.relations->peace.Subscribe(
        // Linux XP2 RVA 0x24175b0
        [this](const Simulation::Requirements::PlayerView& a, const Simulation::Requirements::PlayerView& b) { OnPeaceDeclared(a.player.id, b.player.id); }));
    return true;
}

// Linux XP2 RVA 0x23c53a0
GameEffects::RequirementState PlotAdjacentToOwnerAtWar::Test() {
    if (!data_.player) return GameEffects::RequirementState::NeverMet;
    const auto a = data_.player(GetContext()), b = data_.player(GetSubject());
    if (a == -1 || b == -1 || a == b || !data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject()))
        return GameEffects::RequirementState::NeverMet;
    if (!InRange(data_.Location(GetContext()), data_.Location(GetSubject())))
        return BothFixed() ? GameEffects::RequirementState::NeverMet : GameEffects::RequirementState::NotMet;
    return data_.relations && data_.relations->IsAtWarWith(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c54e0
void PlotAdjacentToOwnerAtWar::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c5590
void PlotAdjacentToOwnerAtWar::OnWarDeclared(Int first, Int second) {
    const auto player = data_.player(GetContext());
    if (player != -1 && (player == first || player == second)) Invalidate();
}

// Linux XP2 RVA 0x23c5600
void PlotAdjacentToOwnerAtWar::OnPeaceDeclared(Int first, Int second) {
    const auto player = data_.player(GetContext());
    if (player != -1 && (player == first || player == second)) Invalidate();
}

// Linux XP2 RVA 0x23c4b00
bool PlotAdjacentFriendlyTerritory::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.annexed.Subscribe(
        // Linux XP2 RVA 0x2417150
        [this](const Plot* plot) { OnPlotAnnexed(plot); }));
    return true;
}

// Linux XP2 RVA 0x23c4bb0
void PlotAdjacentFriendlyTerritory::OnPlotAnnexed(const Plot* plot) {
    if (plot) SetState(true);
}

// Linux XP2 RVA 0x23c4bc0
GameEffects::RequirementState PlotAdjacentFriendlyTerritory::TestAdjacentPlot(const Plot*, const Plot* plot) {
    const auto* unit = data_.unit ? data_.unit(GetContext()) : nullptr;
    if (!unit || !plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = data_.terrain.world.build.game.plots.at(plot->index);
    const Simulation::UnitUpgrade::Territory local{};
    const auto& territory = data_.territory ? *data_.territory : local;
    return territory.GetDiplomaticTerritory(unit->GetOwner(), &tile) == 1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c81c0
bool PlotUnitCityHasAnyDistrict::OnInitialize(const Simulation::Requirements::Parameters& p) {
    functioning_ = Arguments(p).must_be_functioning;
    if (!data_.HasPlot(GetSubject())) return false;
    events_.Clear();
    if (!data_.unit || !data_.unit(GetSubject())) return true;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2418c90
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(&district); },
        // Linux XP2 RVA 0x2418d70
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(&district); });
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2418bb0
        [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23c85d0
GameEffects::RequirementState PlotUnitCityHasAnyDistrict::Test() {
    if (!data_.HasPlot(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto location = data_.Location(GetContext());
    return location.IsValid() ? TestPlot(data_.terrain.world.build.yields.map.GetPlot(location)) : GameEffects::RequirementState::NotMet;
}

GameEffects::RequirementState PlotUnitCityHasAnyDistrict::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || (functioning_ && !Districts().IsFunctioning(district))) return GameEffects::RequirementState::NotMet;
    const auto type = Hash(district->GetType());
    const auto& defs = Definitions().districts;
    return type < defs.size() && !defs[type].internal_only ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c8680
void PlotUnitCityHasAnyDistrict::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c86f0
void PlotUnitCityHasAnyDistrict::OnDistrictUpdated(const Simulation::DistrictWork* district) {
    if (district) RefreshDistrict(*district);
}

// Linux XP2 RVA 0x23c8850
bool PlotUnitCityHasDistrictSameOwner::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), std::const_pointer_cast<IModifierObject>(p.context));
    district_ = int(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    exact_ = args.GetBooleanValue("ExactMatch", false);
    functioning_ = args.GetBooleanValue("MustBeFunctioning", true);
    if (!data_.HasPlot(GetSubject()) || district_ == -1) return false;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2418e50
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(&district); },
        // Linux XP2 RVA 0x2418f30
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(&district); });
    return true;
}

// Linux XP2 RVA 0x23c8c40
GameEffects::RequirementState PlotUnitCityHasDistrictSameOwner::TestPlot(const Plot* plot) {
    const auto* unit = data_.unit ? data_.unit(GetSubject()) : nullptr;
    if (!unit) return GameEffects::RequirementState::NeverMet;
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = Tile(*plot);
    if (tile.owner == -1 || tile.owner != unit->GetOwner()) return GameEffects::RequirementState::NotMet;
    const auto* city = data_.terrain.world.build.yields.FindCity(tile.owner, tile.city_id);
    return city && city->HasDistrict(Definitions(), district_, functioning_, !exact_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c8d10
void PlotUnitCityHasDistrictSameOwner::OnDistrictUpdated(const Simulation::DistrictWork* district) {
    if (!district || !data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    if (!plot) return;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* city = data_.terrain.world.Find(district->GetOwner(rules), district->GetCityID());
    const auto& tile = Tile(*plot);
    if (city && city->key == Simulation::WorkerCityID{tile.owner, tile.city_id}) Invalidate();
}

// Linux XP2 RVA 0x23c8dc0
bool PlotUnitEmbarked::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2419010
        [this](const Simulation::Requirements::PlotUnit&, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(); }));
    return true;
}

// Linux XP2 RVA 0x23c8ef0
GameEffects::RequirementState PlotUnitEmbarked::TestPlot(const Plot* plot) {
    const auto& grants = data_.terrain.world.build.game.grants;
    if (!plot || Simulation::Initialization::GetUnitCount(grants, *plot) <= 0) return GameEffects::RequirementState::NeverMet;
    // XP2 passes the sentinel layer, whose ordinary lookup returns the container's empty vector.
    for (const auto& key : grants.occupants.GetUnits(plot->location, -1)) {
        const auto& movement = grants.players.at(int(key.GetOwner())).movement;
        if (movement.units.at(key.GetID()).IsEmbarked()) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c8fd0
void PlotUnitEmbarked::OnUnitMoved() {
    if (!data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    const auto& grants = data_.terrain.world.build.game.grants;
    if (plot && Simulation::Initialization::GetUnitCount(grants, *plot) > 0 && Tile(*plot).IsWater(Definitions()) &&
        data_.SubjectAt(GetSubject(), plot)) Invalidate();
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace {

using Grants = Initialization::StartingGrants;
using Key = GameCore::Player::ComponentID;

const PlotUnit* Lookup(Grants& grants, Key key) {
    if (int(key.GetOwner()) == -1 || key.GetID() == UINT32_MAX) return nullptr;
    auto it = grants.players.find(int(key.GetOwner()));
    return it == grants.players.end() ? nullptr : it->second.FindByID(key.GetID());
}

bool Friendly(const UnitUpgrade::Territory* territory, int observer, int owner) {
    if (owner == observer) return true;
    return territory && ((territory->suzerain && territory->suzerain(owner) == observer) ||
                         (territory->allied && territory->allied(owner, observer)));
}

template<class Match>
GameEffects::RequirementState ScanNeighborhood(PlotConditions& data, PlotCoord center, bool include_center, Match matches) {
    if (!center.IsValid()) return GameEffects::RequirementState::NotMet;
    auto& build = data.terrain.world.build;
    auto& grants = build.game.grants;
    const auto layers = grants.occupants.GetLayerCount();
    const auto found = [&](PlotCoord location) {
        for (int layer = 0; layer < layers; ++layer) {
            for (auto key : grants.occupants.GetUnitsByIndex(location, layer)) {
                const auto* unit = Lookup(grants, key);
                if (unit && matches(*unit)) return true;
            }
        }
        return false;
    };
    if (include_center && found(center)) return GameEffects::RequirementState::Met;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = build.yields.map.GetAdjacentPlot(center, dir);
        if (plot && found(plot->location)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

bool HasBuildUnit(Grants& grants, std::span<const Key> keys, int type) {
    for (auto key : keys) {
        const auto* unit = Lookup(grants, key);
        if (unit && unit->GetType() == grants.players.at(unit->GetOwner()).GetBuildUnit(type)) return true;
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x24269d0
const PlotUnit* PlotPairRequirement::CascadeUnit() const {
    if (!data_.unit) return nullptr;
    const auto* unit = data_.unit(GetSubject());
    return unit ? unit : data_.unit(GetContext());
}

// Linux XP2 RVA 0x2426a00
std::int32_t PlotPairRequirement::CascadePlayer() const {
    if (!data_.player) return -1;
    auto player = data_.player(GetSubject());
    return player != -1 ? player : data_.player(GetContext());
}

const GameCore::Map::IInstance::Plot* PlotPairRequirement::ContextUnitPlot() const {
    if (!data_.HasPlot(GetContext()) || !data_.unit) return nullptr;
    const auto* unit = data_.unit(GetContext());
    return unit ? data_.terrain.world.build.yields.map.GetPlot(unit->GetLocation()) : nullptr;
}

void PlotPairRequirement::MovedInRange(PlotCoord from, PlotCoord to, bool include_center) {
    const auto center = data_.Location(GetSubject());
    if (!center.IsValid() || !to.IsValid()) return;
    if (to == center) {
        if (include_center) SetState(GameEffects::RequirementState::Met, true);
        else Invalidate();
        return;
    }
    bool leaving = false;
    for (int dir = 0; dir < 6; ++dir) {
        const auto neighbor = data_.terrain.world.build.yields.map.GetAdjacentPlotLocation(center, dir);
        if (from == neighbor) leaving = true;
        if (to == neighbor) return SetState(GameEffects::RequirementState::Met, true);
    }
    if (leaving || from == center) Invalidate();
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a5d0
bool PlotAdjacentFriendlyUnitTagMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : Simulation::Requirements::PlotArguments{};
    center_ = args.include_center.value_or(true);
    std::uint32_t tag = 0;
    if (args.tag.empty() || !data_.tags || !data_.HasPlot(GetSubject()) ||
        !data_.tags->GetTagLookupId(args.tag.c_str(), tag)) return false;
    const auto& defs = data_.terrain.world.build.game.grants.types;
    types_.clear();
    types_.reserve(defs.size());
    for (const auto& type : defs) types_.push_back(data_.tags->HasTag(type.hash, tag));
    events_.Clear();
    if (!data_.Fixed(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2405860
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord from, Simulation::PlotCoord to) { OnUnitMoved(u, from, to); }));
    }
    return true;
}

bool PlotAdjacentFriendlyUnitTagMatches::Tagged(const Simulation::Requirements::PlotUnit& unit) const {
    auto type = static_cast<std::uint32_t>(unit.GetType());
    return type < types_.size() && types_[type];
}

// Linux XP2 RVA 0x238a8f0
GameEffects::RequirementState PlotAdjacentFriendlyUnitTagMatches::Test() {
    if (!data_.HasPlot(GetContext()) || !data_.player) return GameEffects::RequirementState::NotMet;
    const auto observer = data_.player(GetContext());
    if (observer == -1) return GameEffects::RequirementState::NotMet;
    return Simulation::Requirements::ScanNeighborhood(data_, data_.Location(GetContext()), center_, [&](const Simulation::Requirements::PlotUnit& unit) {
        return unit.GetOwner() != -1 && Tagged(unit) && IsFriendlyUnit(observer, unit.GetOwner());
    });
}

// Linux XP2 RVA 0x238abd0
bool PlotAdjacentFriendlyUnitTagMatches::IsFriendlyUnit(Int observer, Int owner) const {
    return Simulation::Requirements::Friendly(data_.territory, observer, owner);
}

// Linux XP2 RVA 0x238ac20
void PlotAdjacentFriendlyUnitTagMatches::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit, Simulation::PlotCoord from, Simulation::PlotCoord to) {
    const auto* bound = CascadeUnit();
    if (bound && Simulation::UnitLifetime::GetComponentID(*bound) == Simulation::UnitLifetime::GetComponentID(unit))
        return Invalidate();
    const auto observer = CascadePlayer();
    if (observer == -1 || !data_.HasPlot(GetSubject()) || !Tagged(unit) ||
        !IsFriendlyUnit(observer, unit.GetOwner())) return;
    MovedInRange(from, to, center_);
}

// Linux XP2 RVA 0x238aec0
bool PlotAdjacentFriendlyUnitTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : Simulation::Requirements::PlotArguments{};
    type_ = args.unit_type;
    center_ = args.include_center.value_or(false);
    if (!data_.HasPlot(GetSubject()) || type_ == -1) return false;
    events_.Clear();
    if (!data_.Fixed(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2405940
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord from, Simulation::PlotCoord to) { OnUnitMoved(u, from, to); }));
    }
    return true;
}

// Linux XP2 RVA 0x238b0b0
GameEffects::RequirementState PlotAdjacentFriendlyUnitTypeMatches::Test() {
    if (!data_.HasPlot(GetSubject())) return GameEffects::RequirementState::NotMet;
    const auto observer = CascadePlayer();
    if (observer == -1) return GameEffects::RequirementState::NotMet;
    return Simulation::Requirements::ScanNeighborhood(data_, data_.Location(GetSubject()), center_,
        [&](const Simulation::Requirements::PlotUnit& unit) { return TestUnit(observer, unit); });
}

// Linux XP2 RVA 0x238b300
bool PlotAdjacentFriendlyUnitTypeMatches::TestUnit(Int observer, const Simulation::Requirements::PlotUnit& unit) const {
    const auto owner = unit.GetOwner();
    if (owner == -1) return false;
    const auto& grants = data_.terrain.world.build.game.grants;
    return (unit.GetType() == type_ || unit.GetType() == grants.players.at(owner).GetBuildUnit(type_)) &&
        IsFriendlyUnit(observer, owner);
}

// Linux XP2 RVA 0x238b3a0
void PlotAdjacentFriendlyUnitTypeMatches::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit, Simulation::PlotCoord from, Simulation::PlotCoord to) {
    const auto* bound = CascadeUnit();
    if (bound && Simulation::UnitLifetime::GetComponentID(*bound) == Simulation::UnitLifetime::GetComponentID(unit))
        return Invalidate();
    if (!data_.HasPlot(GetSubject())) return;
    const auto observer = CascadePlayer();
    if (observer == -1 || !TestUnit(observer, unit)) return;
    // Unlike the scan, the type callback always accepts arrival at the center.
    MovedInRange(from, to, true);
}

// Linux XP2 RVA 0x238b540
bool PlotAdjacentFriendlyUnitTypeMatches::IsFriendlyUnit(Int observer, Int owner) const {
    return Simulation::Requirements::Friendly(data_.territory, observer, owner);
}

// Linux XP2 RVA 0x238c820
bool PlotAdjacentUnitTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    type_ = data_.arguments ? data_.arguments(p).unit_type : -1;
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x24061e0
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x238c9d0
GameEffects::RequirementState PlotAdjacentUnitTypeMatches::Test() {
    const auto* center = ContextUnitPlot();
    if (!center) return GameEffects::RequirementState::NotMet;
    auto& build = data_.terrain.world.build;
    auto& grants = build.game.grants;
    for (Int dir = 0; dir < 6; ++dir) {
        const auto* plot = build.yields.map.GetAdjacentPlot(center->location, dir);
        if (plot && Simulation::Requirements::HasBuildUnit(grants, grants.occupants.GetUnits(plot->location), type_)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238cb70
void PlotAdjacentUnitTypeMatches::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2390470
bool PlotUnitTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : Simulation::Requirements::PlotArguments{};
    type_ = args.unit_type;
    layer_ = Simulation::PlayerEffects::AsInt(args.layer_q8);
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2407900
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x2390680
GameEffects::RequirementState PlotUnitTypeMatches::Test() {
    const auto* center = ContextUnitPlot();
    if (!center) return GameEffects::RequirementState::NotMet;
    auto& grants = data_.terrain.world.build.game.grants;
    return Simulation::Requirements::HasBuildUnit(grants, grants.occupants.GetUnits(center->location, layer_), type_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23907c0
void PlotUnitTypeMatches::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c7c10
bool PlotNearbyFriendlyUnitTagMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    matched_ = false;
    const auto args = data_.arguments ? data_.arguments(p) : Simulation::Requirements::PlotArguments{};
    tag_ = args.tag;
    minimum_ = Simulation::PlayerEffects::AsInt(args.min_range_q8);
    maximum_ = Simulation::PlayerEffects::AsInt(args.max_range_q8);
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2418ad0
            [this](const Simulation::Requirements::PlotUnit& u, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x23c7f20
GameEffects::RequirementState PlotNearbyFriendlyUnitTagMatches::Test() {
    if (!matched_) {
        const auto* unit = data_.unit ? data_.unit(GetSubject()) : nullptr;
        if (!unit) return GameEffects::RequirementState::NeverMet;
        if (const auto* row = unit->GetDefinition(data_.terrain.world.build.game.grants)) {
            if (!data_.tags || !data_.tags->HasTag(row->hash, tag_)) return GameEffects::RequirementState::NeverMet;
            matched_ = true;
        }
    }
    if (!data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject())) return GameEffects::RequirementState::NeverMet;
    const auto a = data_.Location(GetContext()), b = data_.Location(GetSubject());
    return a.IsValid() && b.IsValid() && InRange(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c80a0
void PlotNearbyFriendlyUnitTagMatches::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit) || data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2390090
bool PlotUnitFlanked::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2407820
        [this](const Simulation::Requirements::PlotUnit&, Simulation::PlotCoord, Simulation::PlotCoord) { OnUnitMoved(); }));
    return true;
}

// Linux XP2 RVA 0x23901c0
GameEffects::RequirementState PlotUnitFlanked::TestPlot(const Plot*) {
    if (!data_.HasPlot(GetContext()) || !data_.player || data_.player(GetContext()) == -1) return GameEffects::RequirementState::NeverMet;
    const auto center = data_.Location(GetContext());
    auto& build = data_.terrain.world.build;
    auto& grants = build.game.grants;
    const auto& occupants = grants.occupants.GetUnits(center);
    for (auto key : std::vector<Simulation::Requirements::Key>(occupants.begin(), occupants.end())) {
        const auto* target = Simulation::Requirements::Lookup(grants, key);
        if (!target) continue;
        int count = 0;
        for (Int dir = 0; dir < 6; ++dir) {
            const auto* plot = build.yields.map.GetAdjacentPlot(center, dir);
            if (!plot) continue;
            for (auto other : grants.occupants.GetUnits(plot->location)) {
                const auto* unit = Simulation::Requirements::Lookup(grants, other);
                if (!unit) continue;
                const auto& movement = grants.players.at(unit->GetOwner()).movement;
                if (Simulation::Fortify::IsCombat(movement.units.at(unit->GetID())) && !unit->operations.IsDelayedDeath() &&
                    unit->GetOwner() != target->GetOwner()) ++count;
            }
        }
        if (count >= 2) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23903e0
void PlotUnitFlanked::OnUnitMoved() {
    if (!data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    const auto& grants = data_.terrain.world.build.game.grants;
    if (plot && Simulation::Initialization::GetUnitCount(grants, *plot) > 0 && Tile(*plot).IsWater(Definitions()) &&
        data_.SubjectAt(GetSubject(), plot)) Invalidate();
}

// Linux XP2 RVA 0x238bdd0
const char* PlotAdjacentToOwner::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER"; }

// Linux XP2 RVA 0x23c4ae0
std::string_view PlotAdjacentFriendlyTerritory::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY"; }

// Linux XP2 RVA 0x23c4f80
std::string_view PlotAdjacentToOwnerAtWar::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR"; }

// Linux XP2 RVA 0x23c8150
std::string_view PlotUnitCityHasAnyDistrict::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT"; }

// Linux XP2 RVA 0x23c8750
std::string_view PlotUnitCityHasDistrictSameOwner::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER"; }

// Linux XP2 RVA 0x23c8da0
std::string_view PlotUnitEmbarked::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_EMBARKED"; }

// Linux XP2 RVA 0x238a530
std::string_view PlotAdjacentFriendlyUnitTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x238ae10
std::string_view PlotAdjacentFriendlyUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238c800
std::string_view PlotAdjacentUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2390450
std::string_view PlotUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c7bf0
std::string_view PlotNearbyFriendlyUnitTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x2390070
std::string_view PlotUnitFlanked::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_FLANKED"; }

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool PlotConditions::RegisterUnitPlot(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::PlotAdjacentToOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToOwner>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentFriendlyTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToOwnerAtWar::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>(*this); };
    else if (name == GameEffects::Requirements::PlotUnitCityHasAnyDistrict::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotUnitCityHasAnyDistrict>(*this); };
    else if (name == GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner>(*this); };
    else if (name == GameEffects::Requirements::PlotUnitEmbarked::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotUnitEmbarked>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotUnitTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotUnitFlanked::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotUnitFlanked>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4af0
void PlotAdjacentFriendlyTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238a540
void PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to match against.")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x238ae20
void PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("UnitType")
        .Description("The unit type to match against.  Includes replacement types but not base types.")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x238bde0
void PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c4f90
void PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238c810
void PlotAdjacentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c7c00
void PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c8160
void PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district. NOTE: This requirement will eventually be removed as it is a duplicate of REQUIREMENT_PLOT_HAS_ANY_DISTRICT.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c8760
void PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test a unit's current plot is owned by a city that contains the provided district (or suitable replacement) with the same owner as the unit.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("DistrictType")
        .Description("The type of the district to check for.")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("ExactMatch")
        .Description("Whether or not the district must be an exact match or if it can be a replacement district.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c8db0
void PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2390080
void PlotUnitFlanked::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2390460
void PlotUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
