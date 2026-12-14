#include "c6/parks.hpp"

#include "c6/culture_operations.hpp"
#include "c6/player_effects.hpp"
#include "c6/terrain.hpp"

namespace c6::culture_operations {
namespace {

// National park flags mirror the owned list in the simulator. Clearing the
// component does not run individual removal signals or reports.
void clear_parks(NationalParks& manager) {
    for (const auto& park : manager.parks)
        for (Id index : park.plots)
            if (Hash(index) < manager.world.tiles.size())
                manager.world.tiles[index].national_park = false;
    manager.parks.clear();
}

// Registration belongs to this game. Resolve its index without global storage.
Hash park_index(const components::Game& game) {
    const auto hash = initialization::MakeHash("GameNationalParks");
    const auto entry = std::ranges::find(game.factories, hash, &components::Entry::hash);
    return Hash(entry - game.factories.begin());
}

} // namespace

// Linux XP2 RVA 0x2a04bb0
const NationalParks* NationalParks::Get(const components::Game& game) {
    const auto index = park_index(game);
    return index < game.live.size() ? dynamic_cast<const NationalParks*>(game.live[index].instance.get()) : nullptr;
}

// Linux XP2 RVA 0x2a04bd0
NationalParks* NationalParks::Edit(components::Game& game) {
    return dynamic_cast<NationalParks*>(game.EditComponentByIndex(park_index(game)));
}

// Linux XP2 RVA 0x2a04c70
std::unique_ptr<NationalParks> NationalParks::CreateComponent(builder::World& world) {
    return std::make_unique<NationalParks>(world);
}

// Linux XP2 RVA 0x2a04ce0
NationalParks::NationalParks(builder::World& world) : world(world) {}

// Linux XP2 RVA 0x2a04e30
void NationalParks::Initialize() {
    game = &world.game.grants.game;
    clear_parks(*this);
}

// Linux XP2 RVA 0x2a04e50
void NationalParks::Uninitialize() { clear_parks(*this); }

// Linux XP2 RVA 0x2a04e70
void NationalParks::Reset() { clear_parks(*this); }

// Linux XP2 RVA 0x2a04e90
void NationalParks::DoTurn() {}

// Linux XP2 RVA 0x2a07c00
bool NationalParks::HigherAppeal(const PotentialPark& first, const PotentialPark& second) {
    return first.appeal > second.appeal;
}

// Linux XP2 RVA 0x2a08360
bool NationalParks::CloserCity(const Plot& base, WorkerCityID first, WorkerCityID second) const {
    const auto distance = [&](WorkerCityID key) {
        const auto& city = world.game.players.at(key.owner).cities.at(key.id);
        return world.yields.map.GetPlotDistance(base.location, city.identity.location);
    };
    const Id a = distance(first);
    return a < distance(second);
}

NationalParks* ResolveParks(harvest::World& world) {
    if (world.parks) return world.parks;
    auto* components = world.build.game.grants.game.components;
    return components ? NationalParks::Edit(*components) : nullptr;
}

} // namespace c6::culture_operations

namespace c6::requirements {

// Linux XP2 RVA 0x2634f00
UnitPlotHasNationalPark::UnitPlotHasNationalPark(PlotConditions& data) : PlotPairRequirement(data) {}

// Linux XP2 RVA 0x23f47f0
UnitPlotHasNationalPark::~UnitPlotHasNationalPark() { events_.Clear(); }

// Linux XP2 RVA 0x23f4520
std::string_view UnitPlotHasNationalPark::GetTypeName() { return "REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23f4540
bool UnitPlotHasNationalPark::OnInitialize(const Parameters& parameters) {
    const auto args = data_.arguments ? data_.arguments(parameters) : PlotArguments{};
    same_owner_ = args.same_owner;
    minimum_ = player_effects::AsInt(args.min_range_q8);
    maximum_ = player_effects::AsInt(args.max_range_q8);
    events_.Clear();
    if (auto* parks = culture_operations::ResolveParks(data_.terrain.world)) {
        // Linux XP2 RVA 0x241ac60
        auto changed = [this](Int owner, PlotCoord location) {
            OnNationalParkBuiltOrDestroyed(owner, PlotCoord::Copy(location));
        };
        events_.handles.push_back(parks->park_constructed.Subscribe(changed));
        events_.handles.push_back(parks->park_removed.Subscribe(changed));
    }
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x241ad60
        [this](const PlotUnit& unit, PlotCoord from, PlotCoord to) { OnUnitMoved(unit, from, to); }));
    return true;
}

// Linux XP2 RVA 0x23f48c0
State UnitPlotHasNationalPark::Test() {
    const auto* unit = data_.unit ? data_.unit(GetContext()) : nullptr;
    if (!unit) return NotMet;
    // XP2 queries the context plot interface but looks up the actual unit location.
    if (data_.HasPlot(GetContext())) (void)data_.Location(GetContext());
    auto& world = data_.terrain.world;
    const auto& map = world.build.yields.map;
    const auto* center = map.GetPlot(unit->GetLocation());
    if (!center || !world.build.game.grants.game.game_attached) return NotMet;
    // A negative maximum cannot admit a distance. Avoid unsigned radius rollover.
    if (maximum_ < 0) return NotMet;
    bool found = false;
    map.IterateNeighbors(center, maximum_, [&](const Map::Plot* plot) {
        VisitParkPlot(*unit, *center, *plot, found);
    });
    return found ? Met : NotMet;
}

// Linux XP2 RVA 0x241ae60
void UnitPlotHasNationalPark::VisitParkPlot(const PlotUnit& unit, const Map::Plot& center,
                                            const Map::Plot& plot, bool& found) const {
    const auto& world = data_.terrain.world;
    const auto* parks = world.parks;
    if (!parks && world.build.game.grants.game.components)
        parks = culture_operations::NationalParks::Get(*world.build.game.grants.game.components);
    if (!parks || !parks->IsNationalPark(plot.GetLocation())) return;
    if (!InRange(plot.GetLocation(), center.GetLocation())) return;
    if (!same_owner_ || world.build.yields.plots.at(plot.index).GetOwner() == unit.GetOwner())
        found = true;
}

// Linux XP2 RVA 0x23f4a60
void UnitPlotHasNationalPark::OnNationalParkBuiltOrDestroyed(Int, PlotCoord) {
    Invalidate();
}

// Linux XP2 RVA 0x23f4a70
void UnitPlotHasNationalPark::OnUnitMoved(const PlotUnit& unit, PlotCoord, PlotCoord) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitPlotHasNationalPark
// XP2 pending 0x23f48a0
c6::requirements::UnitPlotHasNationalPark::~UnitPlotHasNationalPark() {
    /* XP2 assembly
    0x23f48a0: push   rbx
    0x23f48a1: mov    rbx,rdi
    0x23f48a4: call   1f7a110 <GameEffects::Requirements::UnitPlotHasNationalPark::~UnitPlotHasNationalPark()@plt>
    0x23f48a9: mov    rdi,rbx
    0x23f48ac: pop    rbx
    0x23f48ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f48a0";
}
// XP2 pending 0x23f4530
void c6::requirements::UnitPlotHasNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f4530: ret
    */
    throw "TODO: reconstruct 0x23f4530";
}
#endif // XP2 scaffold
