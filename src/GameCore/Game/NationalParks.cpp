#include "GameCore/Game/NationalParks.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace Simulation::CultureOperations {
namespace {

// National park flags mirror the owned list in the simulator. Clearing the
// component does not run individual removal signals or reports.
void clear_parks(GameCore::Game::NationalParks& manager) {
    for (const auto& park : manager.parks)
        for (Id index : park.plots)
            if (Hash(index) < manager.world.tiles.size())
                manager.world.tiles[index].national_park = false;
    manager.parks.clear();
}

// Registration belongs to this game. Resolve its index without global storage.
Hash park_index(const Components::Game& game) {
    const auto hash = GameCore::Utilities::MakeHash("GameNationalParks");
    const auto entry = std::ranges::find(game.factories, hash, &Components::Entry::hash);
    return Hash(entry - game.factories.begin());
}

} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04bb0
const NationalParks* NationalParks::Get(const Simulation::Components::Game& game) {
    const auto index = Simulation::CultureOperations::park_index(game);
    return index < game.live.size() ? dynamic_cast<const NationalParks*>(game.live[index].instance.get()) : nullptr;
}

// Linux XP2 RVA 0x2a04bd0
NationalParks* NationalParks::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<NationalParks*>(game.EditComponentByIndex(Simulation::CultureOperations::park_index(game)));
}

// Linux XP2 RVA 0x2a04c70
std::unique_ptr<NationalParks> NationalParks::CreateComponent(GameCore::Map::Improvement::Builder& world) {
    return std::make_unique<NationalParks>(world);
}

// Linux XP2 RVA 0x2a04ce0
NationalParks::NationalParks(GameCore::Map::Improvement::Builder& world) : world(world) {}

// Linux XP2 RVA 0x2a04e30
void NationalParks::Initialize() {
    game = &world.game.grants.game;
    Simulation::CultureOperations::clear_parks(*this);
}

// Linux XP2 RVA 0x2a04e50
void NationalParks::Uninitialize() { Simulation::CultureOperations::clear_parks(*this); }

// Linux XP2 RVA 0x2a04e70
void NationalParks::Reset() { Simulation::CultureOperations::clear_parks(*this); }

// Linux XP2 RVA 0x2a04e90
void NationalParks::DoTurn() {}

// Linux XP2 RVA 0x2a07c00
bool NationalParks::HigherAppeal(const Simulation::CultureOperations::PotentialPark& first, const Simulation::CultureOperations::PotentialPark& second) {
    return first.appeal > second.appeal;
}

// Linux XP2 RVA 0x2a08360
bool NationalParks::CloserCity(const Simulation::CultureOperations::Plot& base, Simulation::WorkerCityID first, Simulation::WorkerCityID second) const {
    const auto distance = [&](Simulation::WorkerCityID key) {
        const auto& city = world.game.players.at(key.owner).cities.at(key.id);
        return world.yields.map.GetPlotDistance(base.location, city.identity.location);
    };
    const Simulation::CultureOperations::Id a = distance(first);
    return a < distance(second);
}

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

GameCore::Game::NationalParks* ResolveParks(Harvest::World& world) {
    if (world.parks) return world.parks;
    auto* components = world.build.game.grants.game.components;
    return components ? GameCore::Game::NationalParks::Edit(*components) : nullptr;
}

} // namespace Simulation::CultureOperations

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2634f00
UnitPlotHasNationalPark::UnitPlotHasNationalPark(Simulation::Requirements::PlotConditions& data) : Simulation::Requirements::PlotPairRequirement(data) {}

// Linux XP2 RVA 0x23f47f0
// Linux XP2 RVA 0x23f48a0
UnitPlotHasNationalPark::~UnitPlotHasNationalPark() { events_.Clear(); }

// Linux XP2 RVA 0x23f4520
std::string_view UnitPlotHasNationalPark::GetTypeName() { return "REQUIREMENT_UNIT_PLOT_HAS_NATIONAL_PARK"; }

// Linux XP2 RVA 0x23f4540
bool UnitPlotHasNationalPark::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.arguments ? data_.arguments(parameters) : Simulation::Requirements::PlotArguments{};
    same_owner_ = args.same_owner;
    minimum_ = Simulation::PlayerEffects::AsInt(args.min_range_q8);
    maximum_ = Simulation::PlayerEffects::AsInt(args.max_range_q8);
    events_.Clear();
    if (auto* parks = Simulation::CultureOperations::ResolveParks(data_.terrain.world)) {
        // Linux XP2 RVA 0x241ac60
        auto changed = [this](Int owner, Simulation::PlotCoord location) {
            OnNationalParkBuiltOrDestroyed(owner, Simulation::PlotCoord::Copy(location));
        };
        events_.handles.push_back(parks->park_constructed.Subscribe(changed));
        events_.handles.push_back(parks->park_removed.Subscribe(changed));
    }
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x241ad60
        [this](const Simulation::Requirements::PlotUnit& unit, Simulation::PlotCoord from, Simulation::PlotCoord to) { OnUnitMoved(unit, from, to); }));
    return true;
}

// Linux XP2 RVA 0x23f48c0
GameEffects::RequirementState UnitPlotHasNationalPark::Test() {
    const auto* unit = data_.unit ? data_.unit(GetContext()) : nullptr;
    if (!unit) return GameEffects::RequirementState::NotMet;
    // XP2 queries the context plot interface but looks up the actual unit location.
    if (data_.HasPlot(GetContext())) (void)data_.Location(GetContext());
    auto& world = data_.terrain.world;
    const auto& map = world.build.yields.map;
    const auto* center = map.GetPlot(unit->GetLocation());
    if (!center || !world.build.game.grants.game.game_attached) return GameEffects::RequirementState::NotMet;
    // A negative maximum cannot admit a distance. Avoid unsigned radius rollover.
    if (maximum_ < 0) return GameEffects::RequirementState::NotMet;
    bool found = false;
    map.IterateNeighbors(center, maximum_, [&](const GameCore::Map::IInstance::Plot* plot) {
        VisitParkPlot(*unit, *center, *plot, found);
    });
    return found ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x241ae60
void UnitPlotHasNationalPark::VisitParkPlot(const Simulation::Requirements::PlotUnit& unit, const GameCore::Map::IInstance::Plot& center,
                                            const GameCore::Map::IInstance::Plot& plot, bool& found) const {
    const auto& world = data_.terrain.world;
    const auto* parks = world.parks;
    if (!parks && world.build.game.grants.game.components)
        parks = GameCore::Game::NationalParks::Get(*world.build.game.grants.game.components);
    if (!parks || !parks->IsNationalPark(plot.GetLocation())) return;
    if (!InRange(plot.GetLocation(), center.GetLocation())) return;
    if (!same_owner_ || world.build.yields.plots.at(plot.index).GetOwner() == unit.GetOwner())
        found = true;
}

// Linux XP2 RVA 0x23f4a60
void UnitPlotHasNationalPark::OnNationalParkBuiltOrDestroyed(Int, Simulation::PlotCoord) {
    Invalidate();
}

// Linux XP2 RVA 0x23f4a70
void UnitPlotHasNationalPark::OnUnitMoved(const Simulation::Requirements::PlotUnit& unit, Simulation::PlotCoord, Simulation::PlotCoord) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23f4530
void UnitPlotHasNationalPark::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
