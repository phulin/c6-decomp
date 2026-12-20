#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/CleanupOrders.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "Simulation/Components/Game.hpp"

#include <stdexcept>

namespace Simulation::CleanupOrders {
namespace {
GameCore::Unit::Instance& actor(World& world, const GameCore::Unit::Operations::Manager& manager) {
    auto& player = world.build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Clear Contamination requires the live unit and queue");
    return unit;
}

const Property empty_property{};

const Property* section_value(const Property* section, Hash key) {
    const auto* container = section ? static_cast<const Data::TypedVariantKeyedContainer*>(*section) : nullptr;
    return container ? container->FindVariant(key) : nullptr;
}

const GameCore::Player::Instance* valid_player(const World& world, Id id) {
    if (!world.build.yields.players.GetValidPlayer(id)) return nullptr;
    return world.build.game.grants.game.GetPlayer(id);
}
} // namespace

// Linux XP2 RVA 0x2b52eb0
const Property* World::FindDefaultProperty(Hash key) const {
    return defaults.FindVariant(key);
}

// Linux XP2 RVA 0x2b52e70
const Property* World::FindProperty(Id player, Hash key) const {
    const auto* owner = valid_player(*this, player);
    return owner ? owner->GetDynamicProperties().FindVariant(key) : FindDefaultProperty(key);
}

// Linux XP2 RVA 0x2b52ec0
const Property* World::FindProperty(Id player, Hash section, Hash key) const {
    if (const auto* owner = valid_player(*this, player)) {
        const auto* value = owner->GetDynamicProperties().FindVariant(section);
        if (value) {
            const auto* map = static_cast<const Data::TypedVariantKeyedContainer*>(*value);
            if (map) return map->FindVariant(key);
        }
    }
    return FindDefaultProperty(section, key);
}

// Linux XP2 RVA 0x2b52f20
const Property* World::FindDefaultProperty(Hash section, Hash key) const {
    return section_value(defaults.FindVariant(section), key);
}

// Linux XP2 RVA 0x2b52f60
const Property& World::GetProperty(Id player, Hash key) const {
    const auto* value = FindProperty(player, key);
    return value ? *value : empty_property;
}

// Linux XP2 RVA 0x2b52f80
const Property& World::GetProperty(Id player, Hash section, Hash key) const {
    const auto* value = FindProperty(player, section, key);
    return value ? *value : empty_property;
}

// Linux XP2 RVA 0x2b52fa0
const Property& World::GetDefaultProperty(Hash key) const {
    const auto* value = FindDefaultProperty(key);
    return value ? *value : empty_property;
}

// Linux XP2 RVA 0x2b52fc0
const Property& World::GetDefaultProperty(Hash section, Hash key) const {
    const auto* value = FindDefaultProperty(section, key);
    return value ? *value : empty_property;
}

// Linux XP2 RVA 0x2b52fe0
Data::TypedVariantKeyedContainer& World::EditDefaultProperties() { return defaults; }

// Linux XP2 RVA 0x2bf19d0
bool World::IsAllowedToWorkFallout(Id player, Id index) const {
    if (!fallout.GetFalloutPreventsWork(index)) return true;
    const auto* owner = valid_player(*this, player);
    if (!owner) return false;
    const auto enabled = [&](Hash key) {
        const auto* value = owner->GetDynamicProperties().FindVariant(key);
        return value && bool(*value);
    };
    // XP2 keeps the true result even on the path that reads the improvement.
    if (!enabled(0x231d1d4e) && enabled(0xb88c66f5) && fallout.map.GetPlot(index))
        (void)build.yields.plots.at(index).GetImprovementType();
    return true;
}

// Linux XP2 RVA 0x290ba60
bool World::ObserverCanSeePlayer(Id player) const {
    const auto observer = build.game.grants.game.local_observer;
    return observer == player || observer == 1000;
}

void World::BindBuilder() const {
    if (&build.yields.map != &fallout.map) throw std::invalid_argument("fallout map mismatch");
    build.fallout = &fallout;
    build.cleanup = this;
}

void World::RefreshWorker(WorkerPlot& worker) const {
    const auto* plot = fallout.map.GetPlot(worker.location);
    worker.fallout = plot && fallout.HasFallout(plot->index);
    worker.allowed_to_work_fallout = worker.fallout && IsAllowedToWorkFallout(worker.owner, plot->index);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d670
bool PlotHasFallout::OnInitialize(const Simulation::Requirements::Parameters&) {
    auto* game = GameCore::Context::Globals::GetGame();
    if (!game || !game->effects) return false;
    auto& signals = game->effects->GetSignals();
    m_OnFalloutChangedHandle.Unsubscribe();
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnFalloutChangedHandle = signals.fallout_changed.SubscribeHandle(
        // Linux XP2 RVA 0x2406830
        [this](GameCore::PlotCoord location, int turns, int prevents) {
            OnFalloutChanged(location, turns, prevents);
        });
    m_OnUnitMovedEventHandle = signals.unit_moved.SubscribeHandle(
        // Linux XP2 RVA 0x2406930
        [this](GameCore::Unit::Instance* actor, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(actor, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x238d7b0
// Linux XP2 RVA 0x238d830
PlotHasFallout::~PlotHasFallout() {
    m_OnFalloutChangedHandle.Unsubscribe();
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d850
GameEffects::RequirementState PlotHasFallout::Test() {
    const auto subject = std::const_pointer_cast<IModifierObject>(GetSubject());
    const auto* plot = subject ? subject->TryQueryInterface<IPlotInterface>() : nullptr;
    if (!plot) return RequirementState::NotMet;
    const auto context = std::const_pointer_cast<IModifierObject>(GetContext());
    const auto* view = context ? context->QueryInterface<IGameInterface>() : nullptr;
    if (!view) return RequirementState::NotMet;
    const auto index = plot->GetPlotIndex();
    const auto* game = view->GetGame();
    const auto* fallout = game && game->components ? GameCore::Game::Fallout::Manager::Get(*game->components) : nullptr;
    return fallout && fallout->HasFallout(index) ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x238d8d0
void PlotHasFallout::OnFalloutChanged(Simulation::PlotCoord location, Simulation::CleanupOrders::Id, Simulation::CleanupOrders::Id) {
    const auto subject = std::const_pointer_cast<IModifierObject>(GetSubject());
    const auto* plot = subject ? subject->TryQueryInterface<IPlotInterface>() : nullptr;
    if (plot && plot->GetPlotLocation() == location) Invalidate();
}

// Linux XP2 RVA 0x238d930
void PlotHasFallout::OnUnitMoved(GameCore::Unit::Instance* moved, const Simulation::PlotCoord&, const Simulation::PlotCoord&) {
    if (!moved) return;
    const auto refresh = [this, moved](const Simulation::Requirements::Object& object) {
        const auto target = std::const_pointer_cast<IModifierObject>(object);
        const auto* unit = target ? target->TryQueryInterface<IUnitInterface>() : nullptr;
        if (unit && unit->GetUnitComponentId() == Simulation::UnitLifetime::GetComponentID(*moved)) Invalidate();
    };
    refresh(GetContext());
    refresh(GetSubject());
}

} // namespace GameEffects::Requirements

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99f20
Simulation::CleanupOrders::Hash ClearContamination::GetOperationHash() { return 0x9582ab1e; }

// Linux XP2 RVA 0x2d99c60
ClearContamination::ClearContamination(Simulation::CleanupOrders::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d99bf0
std::unique_ptr<ClearContamination> ClearContamination::Create(Simulation::CleanupOrders::World& world) {
    return std::make_unique<ClearContamination>(world);
}

// Linux XP2 RVA 0x2d99bc0
bool ClearContamination::Register(Simulation::UnitOperations::Registry& registry, Simulation::CleanupOrders::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d99c30
Simulation::CleanupOrders::Id ClearContamination::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d99f00
Simulation::SkipTurn::Request ClearContamination::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2d99c90
bool ClearContamination::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                                   std::optional<Simulation::PlotCoord> location, bool) const {
    const auto& unit = Simulation::CleanupOrders::actor(world, manager);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove())
        return false;
    const auto* plot = location ? world.fallout.map.GetPlot(*location) : nullptr;
    if (!plot || !world.fallout.HasFallout(plot->index)) return false;
    const auto* property = world.FindProperty(unit.owner, 0x457dea47);
    return !property || bool(*property);
}

// Linux XP2 RVA 0x2d99d20
void ClearContamination::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = Simulation::CleanupOrders::actor(world, manager);
    if (world.ObserverCanSeePlayer(unit.owner))
        manager.Send({Simulation::SkipTurn::EventType(0xb6b48d9c), 0, unit.operations.location.x, unit.operations.location.y});
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    const auto owner = unit.owner;
    const auto* plot = world.fallout.map.GetPlot(unit.operations.location);
    if (!plot) throw std::invalid_argument("Clear Contamination requires a placed unit");
    if (world.fallout.GetFalloutTurnsRemaining(plot->index) <= 0) return;

    world.fallout.RemoveFallout(plot->index);
    if (world.local_visibility.IsVisible(unit.operations.location)) {
        manager.Send({Simulation::SkipTurn::EventType(0x981a9186), 0x4250ab4f});
        if (world.cleared) world.cleared(unit, *plot, owner);
    }
    Simulation::Builder::ChangeBuildCharges(unit, -1, manager.effects);
    if (Simulation::Builder::GetBuildCharges(unit) > 0) {
        auto& grants = world.build.game.grants;
        grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    } else if (!Simulation::Fortify::IsCombat(manager.unit)) {
        manager.Send({Simulation::SkipTurn::EventType(0xc1300ee7), 0, 0});
        world.build.game.DelayedDestroy(&unit);
    }
    data.action = true;
}

// Linux XP2 RVA 0x2dab330
Simulation::CleanupOrders::Hash Retrain::GetOperationHash() { return 0x41df0e9f; }

// Linux XP2 RVA 0x2dab290
Retrain::Retrain() : BaseHandler(GetOperationHash()) {}

// Linux XP2 RVA 0x2dab220
std::unique_ptr<Retrain> Retrain::Create() { return std::make_unique<Retrain>(); }

// Linux XP2 RVA 0x2dab1f0
bool Retrain::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2dab260
Simulation::CleanupOrders::Id Retrain::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab2c0
bool Retrain::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2dab2d0
void Retrain::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    if (!manager.moves) throw std::invalid_argument("Retrain requires movement services");
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    data.remove = data.action = true;
}

// Linux XP2 RVA 0x2d99fd0
ClearContamination::~ClearContamination() = default;

// Linux XP2 RVA 0x2dab340
Retrain::~Retrain() = default;

} // namespace GameCore::Unit::Operations

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d650
const char* PlotHasFallout::GetTypeName() { return "REQUIREMENT_PLOT_HAS_FALLOUT"; }

// Linux XP2 RVA 0x238d660
void PlotHasFallout::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
