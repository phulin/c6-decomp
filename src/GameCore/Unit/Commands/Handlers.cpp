#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/Unit/Commands/Relocation.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "Serialization/MessageStream.hpp"
#include <algorithm>
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d7bfb0
Manager::Manager() = default;

// Linux XP2 RVA 0x2d8b5d0
void Manager::Reset() {}

// Linux XP2 RVA 0x2d8b3c0
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_commands_index));
}

// Linux XP2 RVA 0x2d8b3e0
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_commands_index));
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2021b80
Command::Command() : runtime_id(-1), parameters(), flags(0) {}

// Linux XP2 RVA 0x20214d0
Request::Request() : from_user(false) {}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

// Linux XP2 RVA 0x2d51cb0
Parameters::Parameters() : modifiers(0) {}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d1f0
Simulation::UnitCommands::Hash BaseHandler::GetHash() const { return hash; }

// Linux XP2 RVA 0x2d7e720
void BaseHandler::Register(Simulation::UnitCommands::Int id) { runtime_id = id; }

} // namespace GameCore::Unit::Commands

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d8bc30
void Manager::Register(std::unique_ptr<GameCore::Unit::Commands::BaseHandler> handler) {
    if (!handler) throw std::invalid_argument("missing unit command handler");
    for (std::size_t i = 0; i < handlers.size(); ++i) {
        if (handlers[i]->GetHash() != handler->GetHash()) continue;
        handlers[i].reset();
        handlers[i] = std::move(handler);
        handlers[i]->Register(static_cast<Simulation::UnitCommands::Int>(i));
        return;
    }
    const auto id = static_cast<Simulation::UnitCommands::Int>(handlers.size());
    handler->Register(id);
    handlers.push_back(std::move(handler));
    ids[handlers.back()->GetHash()] = id;
}

// Linux XP2 RVA 0x2d8b650
GameCore::Unit::Commands::BaseHandler* Manager::GetHandler(Simulation::UnitCommands::Int id) {
    return static_cast<Simulation::UnitCommands::Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b680
const GameCore::Unit::Commands::BaseHandler* Manager::GetHandler(Simulation::UnitCommands::Int id) const {
    return static_cast<Simulation::UnitCommands::Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b710
Simulation::UnitCommands::Int Manager::GetHandlerIDFromHash(Simulation::UnitCommands::Hash hash) const {
    const auto found = ids.find(hash);
    return found == ids.end() ? -1 : found->second;
}

// Linux XP2 RVA 0x2d8b6b0
GameCore::Unit::Commands::BaseHandler* Manager::GetHandlerFromHash(Simulation::UnitCommands::Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2d8b6e0
const GameCore::Unit::Commands::BaseHandler* Manager::GetHandlerFromHash(Simulation::UnitCommands::Hash hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2d8b5f0
void Manager::UnregisterCommands() {
    for (auto& handler : handlers) handler.reset();
    handlers.clear();
    ids.clear();
}

// Linux XP2 RVA 0x2d8b5c0
void Manager::Uninitialize() { UnregisterCommands(); }

} // namespace GameCore::XP2::Unit::Commands

namespace Simulation::UnitCommands {

namespace {
struct Unbound final : GameCore::Unit::Commands::BaseHandler {
    using GameCore::Unit::Commands::BaseHandler::BaseHandler;
    [[noreturn]] void Missing() const {
        throw std::logic_error("unbound unit command at runtime ID " + std::to_string(runtime_id));
    }
    bool CanStart(const Actor&, const GameCore::Unit::Commands::Command&, bool, Values*) override { Missing(); }
    bool GetResults(const Actor&, const GameCore::Unit::Commands::Command&, bool, Values*) override { Missing(); }
    void Start(Actor&, const GameCore::Unit::Commands::Command&) override { Missing(); }
    std::shared_ptr<Parameters> MakeParameters() const override { Missing(); }
};
}

bool RegisterHeroCommand(GameCore::XP2::Unit::Commands::Manager&, HeroCommands&, Hash);

}

namespace GameCore::XP2::Unit::Commands {

bool Manager::RegisterBound(Simulation::UnitCommands::Hash hash, bool expansion) {
    if (worlds.heroes && Simulation::UnitCommands::RegisterHeroCommand(*this, *worlds.heroes, hash)) return true;
    if (auto* state = worlds.dismissal) {
        switch (hash) {
        case Simulation::DismissalCommands::delete_unit: GameCore::Unit::Commands::Delete::Register(*this, *state); return true;
        case Simulation::DismissalCommands::unlevy: GameCore::Unit::Commands::Unlevy::Register(*this, *state); return true;
        }
    }
    if (auto* state = worlds.formation) {
        using namespace Simulation::FormationCommands;
        switch (hash) {
        case Simulation::FormationCommands::enter: GameCore::Unit::Commands::EnterFormation::Register(*this, *state); return true;
        case Simulation::FormationCommands::exit_formation: GameCore::Unit::Commands::ExitFormation::Register(*this, *state); return true;
        case Simulation::FormationCommands::form_corps: GameCore::Unit::Commands::FormCorps::Register(*this, *state); return true;
        case Simulation::FormationCommands::form_army: GameCore::Unit::Commands::FormArmy::Register(*this, *state); return true;
        }
    }
    if (worlds.great_people && hash == Simulation::GreatPeople::activate_great_person) {
        GameCore::Unit::Commands::ActivateGreatPerson::Register(*this, *worlds.great_people);
        return true;
    }
    if (auto* state = worlds.production) {
        using namespace Simulation::ProductionCommands;
        switch (hash) {
        case Simulation::ProductionCommands::district:
            if (expansion) GameCore::Unit::Commands::XP2::DistrictProduction::Register(*this, *state);
            else GameCore::Unit::Commands::DistrictProduction::Register(*this, *state);
            return true;
        case Simulation::ProductionCommands::building: GameCore::Unit::Commands::BuildingProduction::Register(*this, *state); return true;
        case Simulation::ProductionCommands::wonder: GameCore::Unit::Commands::WonderProduction::Register(*this, *state); return true;
        case Simulation::ProductionCommands::harvest_wonder: GameCore::Unit::Commands::HarvestWonder::Register(*this, *state); return true;
        case Simulation::ProductionCommands::project: GameCore::Unit::Commands::ProjectProduction::Register(*this, *state); return true;
        }
    }
    if (hash == Simulation::UnitCommands::priority_target) {
        GameCore::Unit::Commands::PriorityTarget::Register(*this);
        return true;
    }
    if (auto* state = worlds.relocation) {
        using namespace Simulation::RelocationCommands;
        if (&state->registry != this) throw std::invalid_argument("relocation registry mismatch");
        switch (hash) {
        case Simulation::RelocationCommands::airlift: GameCore::Unit::Commands::Airlift::Register(*this, *state); return true;
        case Simulation::RelocationCommands::jump: GameCore::Unit::Commands::Jump::Register(*this, *state); return true;
        case Simulation::RelocationCommands::paradrop: GameCore::Unit::Commands::Paradrop::Register(*this, *state); return true;
        }
    }
    if (auto* rules = worlds.religious) {
        using namespace Simulation::ReligiousActions;
        if (&rules->commands != this) throw std::invalid_argument("religious command registry mismatch");
        if (hash == Simulation::ReligiousActions::condemn) {
            if (expansion) GameCore::Unit::Commands::XP2::CondemnHeretic::Register(*rules);
            else GameCore::Unit::Commands::CondemnHeretic::Register(*rules);
            return true;
        }
        if (hash == Simulation::ReligiousActions::dissent) {
            GameCore::Unit::Commands::SpreadDissent::Register(*rules);
            return true;
        }
    }
    if (worlds.trade && expansion && hash == Simulation::TradeOperations::plunder_route) {
        GameCore::Unit::Commands::XP2::PlunderTradeRoute::Register(*this, *worlds.trade);
        return true;
    }
    return false;
}

void Manager::RegisterExternal(Simulation::UnitCommands::Hash hash, bool expansion) {
    auto handler = factory ? factory(hash, expansion) : nullptr;
    if (!handler && RegisterBound(hash, expansion)) return;
    if (!handler && hash == Simulation::UnitCommands::upgrade) {
        if (expansion) handler = GameCore::Unit::Commands::XP2::Upgrade::Create();
        else handler = GameCore::Unit::Commands::Upgrade::Create();
    }
    if (!handler && clans && hash == Simulation::UnitCommands::raid_clan) handler = GameCore::Unit::Commands::RaidClan::Create(*clans);
    if (!handler && clans && hash == Simulation::UnitCommands::disperse_clan) handler = GameCore::Unit::Commands::DisperseClan::Create(*clans);
    if (!handler) handler = std::make_unique<Simulation::UnitCommands::Unbound>(hash);
    if (handler->GetHash() != hash) throw std::invalid_argument("unit command factory hash mismatch");
    Register(std::move(handler));
}

// Linux XP2 RVA 0x2d7bed0
void Manager::RegisterCommands() {
    Register(std::make_unique<GameCore::Unit::Commands::Wake>());
    Register(std::make_unique<GameCore::Unit::Commands::Cancel>());
    RegisterExternal(0x73cd1698); // Delete
    RegisterExternal(0xc9903c80); // EnterFormation
    RegisterExternal(0xfcfe4c4d); // ExitFormation
    RegisterExternal(0x165502d8); // ActivateGreatPerson
    RegisterExternal(0xb8e60f7f); // DistrictProduction
    RegisterExternal(0x1d13421d); // FormCorps
    RegisterExternal(0xae2337d1); // FormArmy
    RegisterExternal(0xdc60e164); // CondemnHeretic
    RegisterExternal(0xad2ecad4); // NameUnit
    RegisterExternal(0x666d2d87); // WonderProduction
    RegisterExternal(0x0f423544); // HarvestWonder
    Register(std::make_unique<GameCore::Unit::Commands::Promote>());
    RegisterExternal(0x2a50a9d8); // Airlift
    RegisterUpgrade();
    RegisterExternal(0x9ff82652); // Jump
    RegisterExternal(0x4d75cf01); // ExecuteScript
    RegisterExternal(0xfd1bd244); // BuildingProduction
    RegisterExternal(0x19d6e65c); // HeroKillWeakerUnit
    RegisterExternal(0xa46efbb1); // HeroTransformUnit
    RegisterExternal(0xa3acd12f); // HeroGrantRandomTechBoost
    RegisterExternal(0xbd267d77); // HeroGrantEnvoy
    RegisterExternal(0xe6a84cbe); // HeroForceLevyMilitary
    RegisterExternal(0xcc3352ac); // HeroCompleteDistrict
    RegisterExternal(0x55fbb654); // HeroDestroyDevelopment
    RegisterExternal(0x5fb835b2); // HeroRestoreUnitMoves
    RegisterExternal(0x9b988476); // HeroNavalGoldRaid
    RegisterExternal(0x5ea3895f); // HeroResourceInspire
    RegisterExternal(0x2b5d4664); // HeroAreaDamageHeal
    RegisterExternal(0xdfda903b); // HeroCreateRandomResource
    RegisterDisperseClan();
    RegisterRaidClan();
    RegisterExternal(0xa366b090); // Unlevy
    RegisterExternal(0xba044881); // PetTheDog
    RegisterExternal(0xb3ec17d3); // ProjectProduction
    RegisterExternal(0xd854f833); // Paradrop
    RegisterExternal(Simulation::UnitCommands::priority_target);
    RegisterExternal(0xb45e3413); // SpreadDissent
    RegisterExternal(0xdc60e164, true); // XP2 CondemnHeretic
    RegisterExternal(0xb8e60f7f, true); // XP2 DistrictProduction
    RegisterExternal(0xad2ecad4, true); // XP2 NameUnit
    RegisterExternal(0x5ea751e8, true); // XP2 PlunderTradeRoute
}

// Linux XP2 RVA 0x2d917b0
void Manager::RegisterUpgrade() { RegisterExternal(Simulation::UnitCommands::upgrade); }

// Linux XP2 RVA 0x2d90480
void Manager::RegisterRaidClan() { RegisterExternal(Simulation::UnitCommands::raid_clan); }

// Linux XP2 RVA 0x2d7fca0
void Manager::RegisterDisperseClan() { RegisterExternal(Simulation::UnitCommands::disperse_clan); }

// Called at the end of XP2 InitializeComponents, after the component pass.
// Linux XP2 RVA 0x2d94120
void Manager::RegisterXP2Upgrade() { RegisterExternal(Simulation::UnitCommands::upgrade, true); }

// Linux XP2 RVA 0x2d8b590
void Manager::Initialize() {
    Uninitialize();
    handlers.reserve(16);
    RegisterCommands();
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7e870
std::shared_ptr<Simulation::UnitCommands::Parameters> BaseHandler::MakeParameters() const { return {}; }

// Linux XP2 RVA 0x2d7e7a0
bool BaseHandler::MakeRequest(const Simulation::UnitCommands::Values& values, Request& out) const {
    out.parameters = MakeParameters();
    if (const auto i = values.scalars.find(0xc65a8ea6); i != values.scalars.end())
        out.flags = i->second;
    if (out.parameters) {
        if (const auto i = values.scalars.find(0x97b20a17); i != values.scalars.end())
            out.parameters->modifiers = i->second;
        out.parameters->Read(values);
    }
    return true;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d8ba30
bool Manager::MakeRequest(Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values, GameCore::Unit::Commands::Request& out) const {
    out.runtime_id = GetHandlerIDFromHash(hash);
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    return handler && handler->MakeRequest(values, out);
}

// Linux XP2 RVA 0x2d8ba80
bool Manager::MakeParameters(GameCore::Unit::Commands::Request& out) const {
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    if (!handler) return false;
    out.parameters = handler->MakeParameters();
    return true;
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d200
bool BaseHandler::GetResults(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) { return false; }

// Linux XP2 RVA 0x2d7e730
void BaseHandler::Start(Simulation::UnitCommands::Actor& actor, const Command&) {
    const auto local = actor.turns ? actor.turns->local_player : actor.operations.context.local_player;
    if (actor.unit.owner == local) actor.operations.Send({Simulation::UnitCommands::command_started, GetHash()});
}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

bool TryUpgradeCommand(GameCore::Unit::Upgrade::Manager& upgrades, GameCore::Unit::Instance& unit,
                       const GameCore::Unit::Commands::Request& request) {
    auto& grants = upgrades.live.grants;
    auto& game = grants.game;
    auto& movement = grants.players.at(unit.owner).movement.units.at(unit.id);
    SkipTurn::Context context{};
    context.owner = unit.owner;
    context.unit_id = unit.id;
    context.registry = game.operations;
    context.skip_id = context.move_to_id = -1;
    GameCore::Unit::Operations::Manager operations{movement, unit.operations, nullptr, context, upgrades.effects};
    Actor actor{operations, unit, nullptr, &game.processor, false, &upgrades};
    if (!game.commands->CanStart(actor, request, false, nullptr)) return false;
    game.commands->Start(actor, request);
    return true;
}

namespace {
bool human_owner(const Actor& actor) {
    return actor.turns ? actor.turns->players.at(actor.unit.owner).human
                       : actor.operations.context.player_human;
}

bool eligible(const Actor& actor, bool preview) {
    const auto& manager = actor.operations;
    const auto& context = manager.context;
    if (!preview) {
        const auto owner = actor.unit.owner;
        if (actor.turns) {
            if (!actor.turns->IsAllowTacticalCommands(owner) ||
                !actor.turns->players.at(owner).IsTurnActive()) return false;
        } else if (!context.tactical_commands || !context.turn_active) return false;
        if (human_owner(actor) && context.paused) return false;
    }
    if (!manager.operations.queue.empty() && !manager.CanCurrentOperationBeInterrupted(-1)) return false;
    return !actor.unit.health.IsDead() && !manager.operations.IsDelayedDeath();
}
}

}

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d8b7b0
bool Manager::CanStart(const Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command& command, bool preview, Simulation::UnitCommands::Values* results) {
    if (!Simulation::UnitCommands::eligible(actor, preview)) return false;
    auto* handler = GetHandler(command.runtime_id);
    if (!handler) throw std::invalid_argument("CanStart requires a registered unit command");
    return handler->CanStart(actor, command, preview, results);
}

// Linux XP2 RVA 0x2d8b8d0
bool Manager::GetResults(const Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command& command, bool preview, Simulation::UnitCommands::Values* results) {
    if (!Simulation::UnitCommands::eligible(actor, preview)) return false;
    auto* handler = GetHandler(command.runtime_id);
    if (!handler) throw std::invalid_argument("GetResults requires a registered unit command");
    return handler->GetResults(actor, command, preview, results);
}

// Linux XP2 RVA 0x2d8b770
void Manager::Start(Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Request& request) {
    if (auto* handler = GetHandler(request.runtime_id)) handler->Start(actor, request);
}

// Linux XP2 RVA 0x2d8b9f0
void Manager::Execute(Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Request& request) {
    if (CanStart(actor, request, false, nullptr)) Start(actor, request);
}

// Linux XP2 RVA 0x2d8bb00
bool Manager::HoldCycling(const Simulation::UnitCommands::Actor& actor) {
    for (const auto& handler : handlers) {
        const auto def = hold_cycling.find(handler->GetHash());
        if (def == hold_cycling.end() || !def->second) continue;
        GameCore::Unit::Commands::Command command;
        Simulation::UnitCommands::Values results;
        command.runtime_id = GetHandlerIDFromHash(handler->GetHash());
        if (CanStart(actor, command, false, &results)) return true;
    }
    return false;
}

// ClansManager calls vtable slots 0x50 and 0x60. Its own final check
// precedes Start, so Execute would validate the selected order twice.
void Manager::Bind(Simulation::ClanEntry& entry, std::function<Simulation::UnitCommands::Actor(Simulation::TurnUnit&)> resolve) {
    entry.command_index = [this](Simulation::UnitCommands::Hash hash) { return GetHandlerIDFromHash(hash); };
    entry.can_start = [this, resolve](Simulation::TurnUnit& unit, Simulation::UnitCommands::Int id) {
        GameCore::Unit::Commands::Request request;
        request.runtime_id = id;
        return CanStart(resolve(unit), request);
    };
    entry.execute = [this, resolve](Simulation::TurnUnit& unit, Simulation::UnitCommands::Int id) {
        GameCore::Unit::Commands::Request request;
        request.runtime_id = id;
        auto actor = resolve(unit);
        Start(actor, request);
    };
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ead0
PriorityTarget::PriorityTarget(GameCore::Combat::Manager* state) : BaseHandler(Simulation::UnitCommands::priority_target), world(state) {}

// Linux XP2 RVA 0x2d8ea90
std::unique_ptr<PriorityTarget> PriorityTarget::Create(GameCore::Combat::Manager* state) {
    return std::make_unique<PriorityTarget>(state);
}

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    manager.Register(Create(manager.worlds.ranged));
}

// Linux XP2 RVA 0x2d8f0d0
Request PriorityTarget::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(Simulation::UnitCommands::priority_target);
    return request;
}

// Linux XP2 RVA 0x2d8f120
std::shared_ptr<Simulation::UnitCommands::Parameters> PriorityTarget::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d8f3d0
const PriorityTarget::Location* PriorityTarget::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& params) {
    return static_cast<const Location*>(params.get());
}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

namespace {
bool in_range(const GameCore::Map::IInstance& map, PlotCoord from, PlotCoord target, Int range) {
    return GameCore::Map::IInstance::GetPlotDistance(from, target, map.GetGridWidth(), map.GetGridHeight(),
                                map.IsWrapX(), map.IsWrapY()) <= range;
}
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8f2a0
void PriorityTarget::VisitNeighbor(const Simulation::RangedOperations::Actor& a, Simulation::PlotCoord origin, Simulation::UnitCommands::Int range,
                                   const GameCore::Map::IInstance::Plot& plot, Targets& out) const {
    if (!world) throw std::logic_error("Priority Target requires ranged combat bindings");
    const auto owner = a.orders.unit.owner;
    const auto target = plot.location;
    if (!world->sight.visibility.GetVisibility(owner).IsVisible(target) ||
        (range <= 2 && !world->sight.CanSeePlot(&a.xp.state.unit, owner, range, origin, target)) ||
        !Simulation::UnitCommands::in_range(world->placement(a).map, origin, target, range)) return;
    out.plots.push_back(plot.index);
    const bool legal = world->TestPriorityTargetAttackInto(a, target);
    out.types.push_back(legal ? 0x34fec04d : 0);
    out.any |= legal;
}

// Linux XP2 RVA 0x2d8eaf0
bool PriorityTarget::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& command, bool preview, Simulation::UnitCommands::Values* out) {
    if (!world) throw std::logic_error("Priority Target requires ranged combat bindings");
    const auto& manager = actor.operations;
    const auto& unit = manager.unit;
    if (!unit.formation || !manager.formation || unit.GetMovesRemaining() <= 0) return false;
    const auto& a = world->actor(unit);
    if ((!a.GetCanAttackAfterMoving() && unit.HasMoved()) ||
        (unit.domain == 2 && unit.embarked && !Simulation::RangedOperations::CanFightWhileEmbarked(unit)) ||
        !Simulation::RangedOperations::CanBypassCombatUnits(unit) ||
        (unit.ranged_combat <= 0 && unit.bombard_combat <= 0)) return false;
    if (preview) return true;

    const auto& rules = world->placement(a);
    const auto origin = manager.operations.location;
    if (rules.GetFriendlyUnitsOfTypeCount(rules.occupants(origin, unit.layer), false) >
        manager.context.plot_unit_limit) return false;
    const auto range = a.GetRange();
    const auto* params = GetParameters(command.parameters);
    if (params && params->target.IsValid()) {
        const auto target = params->target;
        return Simulation::UnitCommands::in_range(rules.map, origin, target, range) &&
               world->sight.visibility.GetVisibility(unit.owner).GetRevealedState(target) ==
                   Simulation::Visibility::State::visible &&
               (range > 2 || world->sight.CanSeePlot(&actor.unit, unit.owner, range, origin, target)) &&
               world->TestPriorityTargetAttackInto(a, target);
    }
    if (!out) return true;
    if (range < 0) return false;
    Targets targets;
    rules.map.IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
        VisitNeighbor(a, origin, range, *plot, targets);
    });
    if (!targets.plots.empty()) {
        out->arrays[0x7341ab55] = std::move(targets.plots);
        out->arrays[0x257d8b5f] = std::move(targets.types);
    }
    return targets.any;
}

// Linux XP2 RVA 0x2d8efd0
void PriorityTarget::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    if (!world) throw std::logic_error("Priority Target requires ranged combat bindings");
    const auto* params = GetParameters(command.parameters);
    if (!params) throw std::invalid_argument("Priority Target requires location parameters");
    auto& a = world->actor(actor.operations.unit);
    if (world->TestPriorityTargetAttackInto(a, params->target))
        world->PriorityTargetAttackInto(a, GetParameters(command.parameters)->target);
    auto& player = world->sight.units.players.at(actor.unit.owner).movement;
    player.FinishUnitMoves(actor.unit.id, world->reports);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d91890
Upgrade::Upgrade() : BaseHandler(Simulation::UnitCommands::upgrade) {}

// Linux XP2 RVA 0x2d91830
std::unique_ptr<Upgrade> Upgrade::Create() {
    return std::make_unique<Upgrade>();
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94210
Upgrade::Upgrade() : GameCore::Unit::Commands::Upgrade() {}

// Linux XP2 RVA 0x2d941a0
std::unique_ptr<Upgrade> Upgrade::Create() {
    return std::make_unique<Upgrade>();
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d91870
Simulation::UnitCommands::Int Upgrade::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::UnitCommands::upgrade);
}

// Linux XP2 RVA 0x2d92030
Upgrade::Location& Upgrade::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<Location&>(*parameters);
}

// Linux XP2 RVA 0x281acb0
void Upgrade::Location::SetAsLocation(Simulation::PlotCoord location) {
    target = location;
}

bool Upgrade::Location::Read(const Simulation::UnitCommands::Values& values) {
    const Simulation::UnitOperations::Arguments args(values.scalars.begin(), values.scalars.end());
    return GameCore::SharedParameters::SingleLocation::Read(args, Simulation::UnitOperations::Key::x, Simulation::UnitOperations::Key::y, target);
}

// Linux XP2 RVA 0x2d91fa0
std::shared_ptr<Simulation::UnitCommands::Parameters> Upgrade::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d91f10
bool Upgrade::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::PlotCoord location, Request& request) {
    request.runtime_id = GetCommandType(manager);
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    EditParameters(request.parameters).SetAsLocation(location);
    return true;
}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

namespace {
GameCore::Unit::Upgrade::Manager& upgrades(const Actor& actor) {
    if (!actor.upgrades) throw std::logic_error("missing upgrade rules");
    return *actor.upgrades;
}

TurnUnit turn_unit(const Actor& actor) {
    auto& unit = actor.unit;
    return {actor.operations.unit, unit.health, unit.operations, {}, nullptr,
            unit.operations.location, unit.type, -1, human_owner(actor)};
}
}

}

namespace GameCore::Unit::Commands {

bool Upgrade::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool preview, Simulation::UnitCommands::Values* results) {
    Simulation::UnitUpgrade::Details details;
    const bool valid = Simulation::UnitCommands::upgrades(actor).CanStart(&actor.unit, preview, results ? &details : nullptr);
    if (results && details.target != -1) results->scalars[0x3c0dec5b] = details.target;
    return valid;
}

void Upgrade::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    auto& rules = Simulation::UnitCommands::upgrades(actor);
    if (rules.Start(actor.unit) && !rules.base_start) BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

void Upgrade::Start(Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command& cmd) {
    auto& rules = Simulation::UnitCommands::upgrades(actor);
    if (rules.StartXP2(actor.unit) && !rules.base_start) GameCore::Unit::Commands::BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90570
RaidClan::RaidClan(Simulation::ClanDispersal& rules)
    : BaseHandler(Simulation::UnitCommands::raid_clan), clans(rules), camp(rules.rules.world.GetBarbarianCampImprovement()) {}

// Linux XP2 RVA 0x2d90500
std::unique_ptr<RaidClan> RaidClan::Create(Simulation::ClanDispersal& rules) {
    return std::make_unique<RaidClan>(rules);
}

bool RaidClan::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool preview, Simulation::UnitCommands::Values*) {
    return clans.rules.CanStartRaid(Simulation::UnitCommands::turn_unit(actor), preview, camp);
}

void RaidClan::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    auto unit = Simulation::UnitCommands::turn_unit(actor);
    if (clans.rules.StartRaid(&unit) && !clans.rules.base_start) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7fd90
DisperseClan::DisperseClan(Simulation::ClanDispersal& rules)
    : BaseHandler(Simulation::UnitCommands::disperse_clan), clans(rules), camp(rules.rules.world.GetBarbarianCampImprovement()),
      xp(rules.GetDispersalXPReward()) {}

// Linux XP2 RVA 0x2d7fd20
std::unique_ptr<DisperseClan> DisperseClan::Create(Simulation::ClanDispersal& rules) {
    return std::make_unique<DisperseClan>(rules);
}

bool DisperseClan::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    return clans.CanStart(actor.unit, camp);
}

void DisperseClan::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    if (clans.Start(&actor.unit) && !clans.base_start) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d92120
Wake::Wake() : BaseHandler(Simulation::UnitCommands::wake) {}

// Linux XP2 RVA 0x2d92140
bool Wake::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    const auto& manager = actor.operations;
    return manager.unit.activity != Simulation::SkipTurn::intercept && !actor.escaping_spy &&
        !manager.operations.IsAutomated() && Simulation::Fortify::IsWaiting(manager.unit);
}

// Linux XP2 RVA 0x2d92190
void Wake::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    auto& manager = actor.operations;
    if (manager.operations.HasPendingOperations()) manager.Clear();
    manager.SetActivityType(Simulation::SkipTurn::awake);
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7f030
Cancel::Cancel() : BaseHandler(Simulation::UnitCommands::cancel) {}

// Linux XP2 RVA 0x2d7f050
bool Cancel::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool, Simulation::UnitCommands::Values*) {
    const auto& ops = actor.operations.operations;
    return !ops.IsAutomated() && ops.HasPendingOperations();
}

// Linux XP2 RVA 0x2d7f080
void Cancel::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    actor.operations.Clear();
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7f0c0
Request Cancel::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(Simulation::UnitCommands::cancel);
    return request;
}

// Linux XP2 RVA 0x2d8faa0
Promote::Promote() : BaseHandler(Simulation::UnitCommands::promote) {}

// Storage is zero-filled by MakeParameters before construction.
// Linux XP2 RVA 0x2d90180
Promote::ClassParameters::ClassParameters() : promotion(0) {}

// Linux XP2 RVA 0x2d8fa50
bool Promote::ClassParameters::Read(const Simulation::UnitCommands::Values& values) {
    if (const auto i = values.scalars.find(0xc8b78a39); i != values.scalars.end())
        promotion = i->second;
    return true;
}

// Linux XP2 RVA 0x2d8ff70
std::shared_ptr<Simulation::UnitCommands::Parameters> Promote::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// Linux XP2 RVA 0x2d8fa80
Simulation::UnitCommands::Int Promote::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::UnitCommands::promote);
}

// Linux XP2 RVA 0x2d8fef0
bool Promote::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::UnitCommands::Int promotion, Request& request) {
    request.runtime_id = manager.GetHandlerIDFromHash(Simulation::UnitCommands::promote);
    if (!manager.MakeParameters(request) || !request.parameters)
        throw std::logic_error("missing Promote registration");
    EditParameters(request.parameters)->promotion = promotion;
    return true;
}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

namespace {
Promotions& promotions(const Actor& actor) {
    if (!actor.promotions) throw std::logic_error("missing promotion bindings");
    return *actor.promotions;
}

bool choices(const GameCore::Unit::Experience& xp, const GameCore::Unit::Commands::Command& cmd, Values* results) {
    if (!results) {
        if (!cmd.parameters) return false;
        const auto id = GameCore::Unit::Commands::Promote::GetParameters(cmd.parameters)->promotion;
        return id != -1 && xp.CanEarnPromotion(id, false);
    }
    std::vector<Int> available;
    for (std::size_t i = 0; i < xp.player.definitions.size(); ++i) {
        const auto id = static_cast<Int>(i);
        if (xp.CanEarnPromotion(id, false)) available.push_back(id);
    }
    const bool found = !available.empty();
    results->arrays[0x315247e7] = std::move(available);
    return found;
}
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8fac0
bool Promote::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool, Simulation::UnitCommands::Values* results) {
    const auto& xp = Simulation::UnitCommands::promotions(actor).xp;
    return actor.operations.unit.CanMove() && xp.can_promote &&
        !actor.operations.operations.HasPendingOperations() && Simulation::UnitCommands::choices(xp, cmd, results);
}

// Linux XP2 RVA 0x2d8fc70
bool Promote::GetResults(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool, Simulation::UnitCommands::Values* results) {
    const auto xp = Simulation::UnitCommands::promotions(actor).xp;
    return Simulation::UnitCommands::choices(xp, cmd, results);
}

} // namespace GameCore::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(std::optional<bool> no_finish_moves) {
    enabled = no_finish_moves.value_or(false);
    return true;
}

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(GameCore::Unit::Experience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(GameCore::Unit::Experience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x235a920
bool AdjustUnitPromoteNoFinishMoves::SupportsRemove() const { return true; }

} // namespace GameEffects::Effects

namespace Simulation::UnitCommands {

// Linux XP2 RVA 0x2d90160
bool Promotions::GetPromoteNoFinishMoves() const { return xp.no_finish_moves > 0; }

// Linux XP2 RVA 0x2c184c0
void Promotions::Promote(const Actor& actor, Int promotion) {
    if (!xp.can_promote) return;
    auto& unit = xp.unit;
    if (promotion != -1 && xp.CanEarnPromotion(promotion, false)) {
        xp.SetPromotion(promotion);
        if (Fortify::IsCombat(actor.operations.unit))
            unit.health.ChangeDamage(static_cast<Int>(0u - static_cast<Hash>(heal_amount)), health_effects);
        xp.level = static_cast<Int>(static_cast<Hash>(xp.level) + 1);
        xp.can_promote = false;
        if (xp.player.types[unit.type].random_choices > 0)
            xp.player.SetPromotionSelected(unit.id, promotion, true);
        xp.notify_needed = false;
        if (human_owner(actor) && find_notification) {
            if (auto* notice = find_notification(unit.owner))
                UnitLifetime::RemovePromotableUnit(*notice, UnitLifetime::GetComponentID(unit));
        }
        if (signals) signals->unit_promoted.Emit(&unit, xp.level);
        if (level_changed) level_changed(xp.level);
        if (xp.report) xp.report(0xa038d885, xp.level);
        if (unit.stored_promotions > 0) {
            const auto delta = static_cast<Hash>(xp.GetExperienceForNextLevel()) - xp.GetExperiencePoints();
            xp.at_threshold = false;
            xp.ChangeExperience(static_cast<Int>(delta));
            CityTraining::ChangeStoredPromotions(unit, -1);
        }
    }
    xp.at_threshold = false;
    if (promotion_signal) promotion_signal(promotion);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8fe30
void Promote::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    if (!cmd.parameters) throw std::invalid_argument("Promote requires a promotion");
    const auto id = GetParameters(cmd.parameters)->promotion;
    auto& manager = actor.operations;
    manager.Send({Simulation::UnitCommands::command_started, GetHash(), id});
    auto& state = Simulation::UnitCommands::promotions(actor);
    state.Promote(actor, id);
    if (!state.GetPromoteNoFinishMoves()) {
        if (!manager.moves) throw std::logic_error("Promote requires movement services");
        manager.moves->player.FinishUnitMoves(actor.unit.id, manager.moves->reports);
    }
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d287d0
std::string_view UnitCommand::GetInstanceName() {
    return "UnitCommand";
}

// Linux XP2 RVA 0x2d285c0
UnitCommand::UnitCommand() : type(0x493830af), name(GetInstanceName()) {}

// Linux XP2 RVA 0x2d28800
std::unique_ptr<UnitCommand> UnitCommand::CreateMessage() {
    return std::make_unique<UnitCommand>();
}

// Linux XP2 RVA 0x2d28620
void UnitCommand::Init(Simulation::UnitCommands::Int player, Simulation::Movement::Id id, const GameCore::Unit::Commands::Request& order) {
    owner = player;
    unit = id;
    component_type = 1;
    request = order;
}

// Linux XP2 RVA 0x2d28870
bool UnitCommand::GetUnreadiesTurn() const {
    return true;
}

// Linux XP2 RVA 0x2d28650
void UnitCommand::Execute(const GameCore::Cache::Unit::Manager& cache) const {
    if (Simulation::UnitCommands::Hash(owner) >= 64) return;
    auto* actor = cache.find(owner, unit);
    if (!actor || !cache.registry.CanStart(*actor, request)) return;
    auto& effects = actor->operations.effects;
    cache.registry.Start(*actor, request);
    effects.UpdateEndTurnBlockingState(owner);
}

} // namespace GameCore::Messages

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2806280
bool Manager::CanStartCommand(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values,
                            bool preview, Simulation::UnitCommands::Values* results) const {
    if (Simulation::UnitCommands::Hash(owner) >= 64) return false;
    if (lock) lock(true);
    struct Unlock {
        const std::function<void(bool)>& lock;
        ~Unlock() { if (lock) lock(false); }
    } guard{lock};
    const auto* actor = find(owner, unit);
    GameCore::Unit::Commands::Request request;
    return actor && registry.MakeRequest(hash, values, request) &&
           registry.CanStart(*actor, request, preview, results);
}

// Linux XP2 RVA 0x2806380
bool Manager::GetCommandResults(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values,
                              bool preview, Simulation::UnitCommands::Values* results) const {
    if (Simulation::UnitCommands::Hash(owner) >= 64) return false;
    const auto* actor = find(owner, unit);
    GameCore::Unit::Commands::Request request;
    return actor && registry.MakeRequest(hash, values, request) &&
           registry.GetResults(*actor, request, preview, results);
}

// Linux XP2 RVA 0x2806550
void Manager::RequestCommand(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values) const {
    if (Simulation::UnitCommands::Hash(owner) >= 64 || !cached_turn_active(owner)) return;
    GameCore::Unit::Commands::Request request;
    if (!registry.MakeRequest(hash, values, request)) return;
    GameCore::Messages::UnitCommand message;
    message.Init(owner, unit, request);
    broadcast(message);
}

// Linux XP2 RVA 0x2806630
void Manager::RequestCommandImmediate(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values) const {
    if (Simulation::UnitCommands::Hash(owner) >= 64 || !live_turn_active(owner)) return;
    auto* actor = find(owner, unit);
    GameCore::Unit::Commands::Request request;
    if (actor && registry.MakeRequest(hash, values, request) && registry.CanStart(*actor, request))
        registry.Start(*actor, request);
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93ea0
bool UnitCommands::CanStart(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values,
                            bool preview, Simulation::UnitCommands::Values* results) const {
    return cache.CanStartCommand(owner, unit, hash, values, preview, results);
}

// Linux XP2 RVA 0x2c93ec0
void UnitCommands::Request(Simulation::UnitCommands::Int owner, Simulation::Movement::Id unit, Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values) const {
    cache.RequestCommand(owner, unit, hash, values);
}

} // namespace GameCore::Exports

namespace Simulation::UnitCommands {

namespace wire = MessageStream;

// Linux XP2 RVA 0x2d516e0
Hash Codec::IndexToHash(Int value) const {
    if (Hash(value) < promotions.size()) return promotions[value];
    return HashToIndex(Hash(value)) == -1 ? UINT32_MAX : Hash(value);
}

// Linux XP2 RVA 0x2c19290
Int Codec::HashToIndex(Hash hash) const {
    if (hash < promotions.size()) return Int(hash);
    if (hash == UINT32_MAX) return -1;
    const auto row = std::ranges::find(promotions, hash);
    return row == promotions.end() ? -1 : static_cast<Int>(row - promotions.begin());
}

// Linux XP2 RVA 0x2d51050
void Codec::WriteIndexToHash(std::ostream& out, Int index) const {
    wire::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4ecc0
void Codec::WritePromotion(std::ostream& out, Int index) const {
    WriteIndexToHash(out, index);
}

// Linux XP2 RVA 0x2d4ecf0
Int Codec::ReadPromotion(std::istream& in) const {
    Hash hash;
    wire::Read(in, hash);
    return HashToIndex(hash);
}

// Linux XP2 RVA 0x2d8f9d0
void Codec::WritePromote(std::ostream& out, const GameCore::Unit::Commands::Promote::ClassParameters& params) const {
    wire::Write(out, Int{1});
    wire::Write(out, params.modifiers);
    WritePromotion(out, params.promotion);
}

// Linux XP2 RVA 0x2d8fa10
void Codec::ReadPromote(std::istream& in, GameCore::Unit::Commands::Promote::ClassParameters& params) const {
    Int version;
    wire::Read(in, version);
    wire::Read(in, params.modifiers);
    params.promotion = ReadPromotion(in);
}

// Linux XP2 RVA 0x2c9adc0
void Codec::WriteUnitID(std::ostream& out, const GameCore::Player::ComponentID& target) {
    wire::Write(out, target.owner);
    wire::Write(out, target.type);
    wire::Write(out, target.id);
}

// Linux XP2 RVA 0x2c9ae20
void Codec::ReadUnitID(std::istream& in, GameCore::Player::ComponentID& target) {
    GameCore::Player::ComponentID next;
    wire::Read(in, next.owner);
    wire::Read(in, next.type);
    wire::Read(in, next.id);
    target = next;
}

// Linux XP2 RVA 0x2d51e50
void Codec::WriteUnit(std::ostream& out, const GameCore::Player::ComponentID& target, Int modifiers) {
    wire::Write(out, Int{1});
    WriteUnitID(out, target);
    wire::Write(out, modifiers);
}

// Linux XP2 RVA 0x2d51e90
void Codec::ReadUnit(std::istream& in, GameCore::Player::ComponentID& target, Int& modifiers) {
    Int version;
    wire::Read(in, version);
    ReadUnitID(in, target);
    wire::Read(in, modifiers);
}

// Linux XP2 RVA 0x2d51ce0
void Codec::WriteLocation(std::ostream& out, PlotCoord location, Int modifiers) {
    wire::Write(out, Int{1});
    wire::Write(out, location);
    wire::Write(out, modifiers);
}

// Linux XP2 RVA 0x2d51d20
void Codec::ReadLocation(std::istream& in, PlotCoord& location, Int& modifiers) {
    Int version;
    wire::Read(in, version);
    wire::Read(in, location);
    wire::Read(in, modifiers);
}

// Linux XP2 RVA 0x2d28790
void Codec::WriteType(std::ostream& out, Int id) {
    wire::Write(out, id);
}

// Linux XP2 RVA 0x2d287b0
Int Codec::ReadType(std::istream& in) {
    Int id;
    wire::Read(in, id);
    return id;
}

}

namespace GameCore::Unit::Commands {

// Adapters preserve the handler's payload type and the caller's table of promotions.
void Promote::ClassParameters::WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec& codec) const {
    codec.WritePromote(out, *this);
}

void Promote::ClassParameters::ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec& codec) {
    codec.ReadPromote(in, *this);
}

void Upgrade::Location::WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec& codec) const {
    codec.WriteLocation(out, target, modifiers);
}

void Upgrade::Location::ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec& codec) {
    codec.ReadLocation(in, target, modifiers);
}

} // namespace GameCore::Unit::Commands

namespace Simulation::UnitCommands {

// Linux XP2 RVA 0x2d28530
std::ostream& Codec::WriteRequest(std::ostream& out, const GameCore::Unit::Commands::Request& order) const {
    WriteType(out, order.runtime_id);
    wire::Write(out, order.flags);
    if (order.parameters) order.parameters->WritePayload(out, *this);
    return out;
}

// Linux XP2 RVA 0x2d28570
std::istream& Codec::ReadRequest(std::istream& in, GameCore::Unit::Commands::Request& order) const {
    order.runtime_id = ReadType(in);
    wire::Read(in, order.flags);
    registry.MakeParameters(order);
    // A missing slot leaves an existing payload in place. XP2 still reads it.
    if (order.parameters) order.parameters->ReadPayload(in, *this);
    return in;
}

// Linux XP2 RVA 0x2d28710
void Codec::PutInBufferBody(std::ostream& out, const GameCore::Messages::UnitCommand& message) const {
    wire::Write(out, GameCore::Player::ComponentID{static_cast<std::int16_t>(message.owner),
                                        message.component_type, message.unit});
    WriteRequest(out, message.request);
}

// Linux XP2 RVA 0x2d28740
void Codec::SetFromBufferBody(std::istream& in, GameCore::Messages::UnitCommand& message) const {
    GameCore::Player::ComponentID target;
    wire::Read(in, target);
    message.owner = target.owner;
    message.component_type = target.type;
    message.unit = target.id;
    ReadRequest(in, message.request);
}

} // namespace Simulation::UnitCommands

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d900c0
const Promote::ClassParameters* Promote::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const Promote::ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d90170
Promote::ClassParameters* Promote::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<Promote::ClassParameters*>(parameters.get());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Cache::Unit {

// XP2 pending 0x2805fd0
const GameCore::Cache::Unit::Instance * Manager::GetUnit(const GameCore::Player::ComponentID & kUnitID) {
    /* XP2 assembly
    0x2805fd0: push   r14
    0x2805fd2: push   rbx
    0x2805fd3: push   rax
    0x2805fd4: mov    rbx,rdi
    0x2805fd7: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2805fdc: test   al,al
    0x2805fde: je     2806013
    0x2805fe0: mov    rdi,rbx
    0x2805fe3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2805fe8: mov    edi,eax
    0x2805fea: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2805fef: mov    rdi,rax
    0x2805ff2: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x2805ff7: mov    r14,rax
    0x2805ffa: mov    rdi,rbx
    0x2805ffd: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806002: mov    rdi,r14
    0x2806005: mov    esi,eax
    0x2806007: add    rsp,0x8
    0x280600b: pop    rbx
    0x280600c: pop    r14
    0x280600e: jmp    1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x2806013: xor    eax,eax
    0x2806015: add    rsp,0x8
    0x2806019: pop    rbx
    0x280601a: pop    r14
    0x280601c: ret
    */
    ::xp2::unimplemented(0x2805fd0);
}

// XP2 pending 0x2806470
Localization::String Manager::GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2806470: push   rbp
    0x2806471: push   r15
    0x2806473: push   r14
    0x2806475: push   r12
    0x2806477: push   rbx
    0x2806478: sub    rsp,0x80
    0x280647f: mov    rbx,rcx
    0x2806482: mov    r14d,edx
    0x2806485: mov    ebp,esi
    0x2806487: mov    r15,rdi
    0x280648a: lea    rsi,[rip+0x5f68c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2806491: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2806496: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x280649b: mov    rcx,QWORD PTR [rax]
    0x280649e: mov    rdi,rax
    0x28064a1: mov    esi,ebp
    0x28064a3: call   QWORD PTR [rcx+0x88]
    0x28064a9: mov    rbp,rax
    0x28064ac: test   rbp,rbp
    0x28064af: je     280650c
    0x28064b1: test   rbx,rbx
    0x28064b4: je     28064e7
    0x28064b6: mov    rdi,rbx
    0x28064b9: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28064be: mov    edi,eax
    0x28064c0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28064c5: mov    rdi,rax
    0x28064c8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28064cd: mov    r12,rax
    0x28064d0: mov    rdi,rbx
    0x28064d3: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28064d8: mov    rdi,r12
    0x28064db: mov    esi,eax
    0x28064dd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28064e2: mov    rcx,rax
    0x28064e5: jmp    28064e9
    0x28064e7: xor    ecx,ecx
    0x28064e9: mov    rax,QWORD PTR [rbp+0x0]
    0x28064ed: mov    rdi,rsp
    0x28064f0: mov    rsi,rbp
    0x28064f3: mov    edx,r14d
    0x28064f6: call   QWORD PTR [rax+0x40]
    0x28064f9: mov    rsi,rsp
    0x28064fc: mov    rdi,r15
    0x28064ff: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2806504: mov    rdi,rsp
    0x2806507: call   1e2f960 <Localization::String::~String()@plt>
    0x280650c: mov    rax,r15
    0x280650f: add    rsp,0x80
    0x2806516: pop    rbx
    0x2806517: pop    r12
    0x2806519: pop    r14
    0x280651b: pop    r15
    0x280651d: pop    rbp
    0x280651e: ret
    0x280651f: mov    rbx,rax
    0x2806522: mov    rdi,rsp
    0x2806525: call   1e2f960 <Localization::String::~String()@plt>
    0x280652a: jmp    2806533
    0x280652c: jmp    2806530
    0x280652e: jmp    2806530
    0x2806530: mov    rbx,rax
    0x2806533: mov    rdi,r15
    0x2806536: call   1e2f960 <Localization::String::~String()@plt>
    0x280653b: mov    rdi,rbx
    0x280653e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2806470);
}

// XP2 pending 0x2806730
void Manager::GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, std::vector<std::string> & OutAbilitySummaries) {
    /* XP2 assembly
    0x2806730: push   rbp
    0x2806731: push   r15
    0x2806733: push   r14
    0x2806735: push   r13
    0x2806737: push   r12
    0x2806739: push   rbx
    0x280673a: sub    rsp,0xc8
    0x2806741: mov    r14,rsi
    0x2806744: mov    ebp,edi
    0x2806746: mov    rdi,r14
    0x2806749: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280674e: cmp    ebp,0xffffffff
    0x2806751: je     280685e
    0x2806757: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x280675c: mov    rdi,rax
    0x280675f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2806764: mov    rbx,rax
    0x2806767: test   rbx,rbx
    0x280676a: je     280685e
    0x2806770: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2806775: mov    rdi,rax
    0x2806778: mov    esi,ebp
    0x280677a: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x280677f: mov    rbp,rax
    0x2806782: test   rbp,rbp
    0x2806785: je     280685e
    0x280678b: mov    rdi,rbx
    0x280678e: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x2806793: mov    QWORD PTR [rsp+0x8],rax
    0x2806798: mov    rdi,rbx
    0x280679b: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x28067a0: mov    r15,rax
    0x28067a3: call   1e5c2b0 <GameEffects::DatabaseUtility::GetUnitAbilityModifiersSql()@plt>
    0x28067a8: mov    rbx,rax
    0x28067ab: mov    rdi,rbp
    0x28067ae: call   1e88260 <GameCore::Definition::UnitAbility::GetUnitAbilityType() const@plt>
    0x28067b3: lea    rdi,[rsp+0x18]
    0x28067b8: mov    rsi,r15
    0x28067bb: mov    rdx,rbx
    0x28067be: mov    rcx,rax
    0x28067c1: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x28067c6: mov    rbx,QWORD PTR [rsp+0x18]
    0x28067cb: mov    rbp,QWORD PTR [rsp+0x20]
    0x28067d0: cmp    rbx,rbp
    0x28067d3: je     2806854
    0x28067d5: lea    r15,[rsp+0x30]
    0x28067da: lea    r12,[rsp+0x48]
    0x28067df: lea    r13,[rsp+0x10]
    0x28067e4: mov    rdi,QWORD PTR [rbx]
    0x28067e7: mov    rax,QWORD PTR [rdi]
    0x28067ea: call   QWORD PTR [rax+0x10]
    0x28067ed: mov    rdi,r15
    0x28067f0: mov    rsi,rax
    0x28067f3: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x28067f8: mov    rdi,r12
    0x28067fb: mov    rsi,QWORD PTR [rsp+0x8]
    0x2806800: mov    rdx,r15
    0x2806803: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x2806808: mov    rdi,r12
    0x280680b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2806810: mov    rdi,r13
    0x2806813: mov    rsi,rax
    0x2806816: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280681b: mov    rdi,r12
    0x280681e: call   1e2f960 <Localization::String::~String()@plt>
    0x2806823: mov    rdi,r15
    0x2806826: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280682b: mov    rdi,r13
    0x280682e: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2806833: test   rax,rax
    0x2806836: je     2806843
    0x2806838: mov    rdi,r14
    0x280683b: mov    rsi,r13
    0x280683e: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2806843: mov    rdi,r13
    0x2806846: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280684b: add    rbx,0x10
    0x280684f: cmp    rbp,rbx
    0x2806852: jne    28067e4
    0x2806854: lea    rdi,[rsp+0x18]
    0x2806859: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x280685e: add    rsp,0xc8
    0x2806865: pop    rbx
    0x2806866: pop    r12
    0x2806868: pop    r13
    0x280686a: pop    r14
    0x280686c: pop    r15
    0x280686e: pop    rbp
    0x280686f: ret
    0x2806870: mov    rbx,rax
    0x2806873: jmp    2806891
    0x2806875: mov    rbx,rax
    0x2806878: lea    rdi,[rsp+0x10]
    0x280687d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2806882: jmp    28068a0
    0x2806884: mov    rbx,rax
    0x2806887: lea    rdi,[rsp+0x48]
    0x280688c: call   1e2f960 <Localization::String::~String()@plt>
    0x2806891: lea    rdi,[rsp+0x30]
    0x2806896: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280689b: jmp    28068a0
    0x280689d: mov    rbx,rax
    0x28068a0: lea    rdi,[rsp+0x18]
    0x28068a5: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x28068aa: mov    rdi,rbx
    0x28068ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2806730);
}

// XP2 pending 0x28068c0
const char * Manager::GetTypeName(GameCore::UnitTypes eType) {
    /* XP2 assembly
    0x28068c0: jmp    1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    */
    ::xp2::unimplemented(0x28068c0);
}

// XP2 pending 0x28068d0
int Manager::GetQueuedDestination(const GameCore::Player::ComponentID & kUnit) {
    /* XP2 assembly
    0x28068d0: push   rbp
    0x28068d1: push   r15
    0x28068d3: push   r14
    0x28068d5: push   r13
    0x28068d7: push   r12
    0x28068d9: push   rbx
    0x28068da: push   rax
    0x28068db: mov    rbx,rdi
    0x28068de: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28068e3: mov    r14,rax
    0x28068e6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28068eb: mov    rcx,QWORD PTR [rax]
    0x28068ee: mov    rdi,rax
    0x28068f1: call   QWORD PTR [rcx+0x40]
    0x28068f4: mov    rdi,rbx
    0x28068f7: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28068fc: mov    edi,eax
    0x28068fe: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806903: mov    rdi,rax
    0x2806906: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x280690b: mov    rbp,rax
    0x280690e: mov    rdi,rbx
    0x2806911: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806916: mov    rdi,rbp
    0x2806919: mov    esi,eax
    0x280691b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806920: mov    r12,rax
    0x2806923: mov    r15d,0xffffffff
    0x2806929: test   r12,r12
    0x280692c: je     28069b3
    0x2806932: mov    rdi,r12
    0x2806935: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x280693a: mov    r13,rax
    0x280693d: mov    rdi,r13
    0x2806940: call   1ee89d0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const@plt>
    0x2806945: mov    rbp,rax
    0x2806948: jmp    2806954
    0x280694a: nop    WORD PTR [rax+rax*1+0x0]
    0x2806950: add    rbp,0x28
    0x2806954: mov    rdi,r13
    0x2806957: call   1f24720 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::End() const@plt>
    0x280695c: cmp    rbp,rax
    0x280695f: je     28069b3
    0x2806961: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2806966: mov    rcx,QWORD PTR [rax]
    0x2806969: mov    esi,DWORD PTR [rbp+0x0]
    0x280696c: mov    rdi,rax
    0x280696f: call   QWORD PTR [rcx+0x88]
    0x2806975: mov    rbx,rax
    0x2806978: mov    rax,QWORD PTR [rbx]
    0x280697b: mov    rdi,rbx
    0x280697e: call   QWORD PTR [rax+0x10]
    0x2806981: cmp    eax,0x580f2f68
    0x2806986: jne    2806950
    0x2806988: mov    rax,QWORD PTR [rbx]
    0x280698b: mov    rdi,rbx
    0x280698e: mov    rsi,r12
    0x2806991: mov    rdx,rbp
    0x2806994: call   QWORD PTR [rax+0x70]
    0x2806997: mov    rbx,rsp
    0x280699a: mov    rdi,rbx
    0x280699d: mov    rsi,rax
    0x28069a0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28069a5: mov    rdi,r14
    0x28069a8: mov    rsi,rbx
    0x28069ab: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x28069b0: mov    r15d,eax
    0x28069b3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28069b8: mov    rcx,QWORD PTR [rax]
    0x28069bb: mov    rdi,rax
    0x28069be: call   QWORD PTR [rcx+0x38]
    0x28069c1: mov    eax,r15d
    0x28069c4: add    rsp,0x8
    0x28069c8: pop    rbx
    0x28069c9: pop    r12
    0x28069cb: pop    r13
    0x28069cd: pop    r14
    0x28069cf: pop    r15
    0x28069d1: pop    rbp
    0x28069d2: ret
    */
    ::xp2::unimplemented(0x28068d0);
}

// XP2 pending 0x28069e0
bool Manager::GetMoveToPath(const GameCore::Player::ComponentID & kUnit, unsigned int nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles) {
    /* XP2 assembly
    0x28069e0: push   rbp
    0x28069e1: push   r15
    0x28069e3: push   r14
    0x28069e5: push   r13
    0x28069e7: push   r12
    0x28069e9: push   rbx
    0x28069ea: sub    rsp,0x88
    0x28069f1: mov    rbp,rcx
    0x28069f4: mov    rbx,rdx
    0x28069f7: mov    r14d,esi
    0x28069fa: mov    r13,rdi
    0x28069fd: mov    rdi,rbp
    0x2806a00: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x2806a05: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806a0a: mov    r15,rax
    0x2806a0d: mov    rdi,r15
    0x2806a10: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2806a15: cmp    eax,r14d
    0x2806a18: jbe    2806e7b
    0x2806a1e: mov    QWORD PTR [rsp+0x68],rbp
    0x2806a23: mov    QWORD PTR [rsp+0x48],rbx
    0x2806a28: mov    rdi,rbx
    0x2806a2b: call   1f27110 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2806a30: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806a35: mov    rcx,QWORD PTR [rax]
    0x2806a38: mov    rdi,rax
    0x2806a3b: call   QWORD PTR [rcx+0x40]
    0x2806a3e: mov    rdi,r13
    0x2806a41: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806a46: mov    edi,eax
    0x2806a48: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806a4d: mov    rdi,rax
    0x2806a50: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2806a55: mov    rbp,rax
    0x2806a58: mov    rdi,r13
    0x2806a5b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806a60: mov    rdi,rbp
    0x2806a63: mov    esi,eax
    0x2806a65: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806a6a: mov    r12,rax
    0x2806a6d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806a72: mov    rcx,QWORD PTR [rax]
    0x2806a75: mov    rdi,rax
    0x2806a78: mov    esi,r14d
    0x2806a7b: call   QWORD PTR [rcx+0x48]
    0x2806a7e: mov    r14,rax
    0x2806a81: mov    rdi,r13
    0x2806a84: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806a89: mov    rdi,r15
    0x2806a8c: mov    esi,eax
    0x2806a8e: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2806a93: mov    r13,rax
    0x2806a96: xor    ebp,ebp
    0x2806a98: test   r12,r12
    0x2806a9b: je     2806e8b
    0x2806aa1: test   r14,r14
    0x2806aa4: je     2806e8b
    0x2806aaa: mov    rdi,r12
    0x2806aad: call   1ee4ce0 <GameCore::Unit::Instance::CanAttack() const@plt>
    0x2806ab2: mov    ebx,0x4000
    0x2806ab7: test   al,al
    0x2806ab9: je     2806ad3
    0x2806abb: mov    rdi,r12
    0x2806abe: call   1f6f0b0 <GameCore::Unit::Instance::GetAttacksRemaining() const@plt>
    0x2806ac3: xor    ebx,ebx
    0x2806ac5: test   eax,eax
    0x2806ac7: setg   bl
    0x2806aca: shl    ebx,0x4
    0x2806acd: or     ebx,0x4000
    0x2806ad3: lea    rdi,[rsp+0x28]
    0x2806ad8: call   1f13bc0 <GameCore::Pathfinder::ResultNodeArray::ResultNodeArray()@plt>
    0x2806add: mov    rdi,r12
    0x2806ae0: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2806ae5: mov    rbp,rax
    0x2806ae8: lea    rdi,[rsp+0x80]
    0x2806af0: mov    rsi,r14
    0x2806af3: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2806af8: lea    rdi,[rsp+0x28]
    0x2806afd: lea    rdx,[rsp+0x80]
    0x2806b05: mov    rsi,rbp
    0x2806b08: mov    ecx,ebx
    0x2806b0a: call   1f62530 <GameCore::Formation::Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray&, GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x2806b0f: test   eax,eax
    0x2806b11: mov    rbx,QWORD PTR [rsp+0x48]
    0x2806b16: jle    2806e7f
    0x2806b1c: lea    rdi,[rsp+0x28]
    0x2806b21: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b26: mov    bpl,0x1
    0x2806b29: test   eax,eax
    0x2806b2b: je     2806e81
    0x2806b31: call   1f97670 <GameCore::Map::Route::Manager::Get()@plt>
    0x2806b36: mov    r14,rax
    0x2806b39: mov    QWORD PTR [rsp+0x10],r13
    0x2806b3e: mov    rdi,r15
    0x2806b41: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x2806b46: mov    DWORD PTR [rsp+0x24],eax
    0x2806b4a: mov    rdi,r15
    0x2806b4d: call   1e381e0 <GameCore::Map::IInstance::GetGridHeight() const@plt>
    0x2806b52: mov    DWORD PTR [rsp+0x20],eax
    0x2806b56: mov    rdi,r15
    0x2806b59: call   1f37530 <GameCore::Map::IInstance::IsWrapX() const@plt>
    0x2806b5e: mov    BYTE PTR [rsp+0x3],al
    0x2806b62: mov    rdi,r15
    0x2806b65: call   1ea6e30 <GameCore::Map::IInstance::IsWrapY() const@plt>
    0x2806b6a: mov    BYTE PTR [rsp+0x2],al
    0x2806b6e: lea    rdi,[rsp+0x28]
    0x2806b73: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b78: mov    esi,eax
    0x2806b7a: mov    rdi,rbx
    0x2806b7d: call   1f31f70 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2806b82: lea    rdi,[rsp+0x28]
    0x2806b87: call   1ea2ed0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2806b8c: mov    r13d,eax
    0x2806b8f: test   r13d,r13d
    0x2806b92: je     2806e81
    0x2806b98: mov    QWORD PTR [rsp+0x8],r14
    0x2806b9d: mov    r12d,r13d
    0x2806ba0: add    r13d,0xffffffff
    0x2806ba4: mov    ebp,0xffffffff
    0x2806ba9: lea    rdi,[rsp+0x28]
    0x2806bae: mov    rsi,r13
    0x2806bb1: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806bb6: mov    r14,rax
    0x2806bb9: mov    rdi,QWORD PTR [rsp+0x48]
    0x2806bbe: mov    rsi,r13
    0x2806bc1: call   1ee3900 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806bc6: mov    rbx,rax
    0x2806bc9: mov    rdi,rbx
    0x2806bcc: mov    rsi,r14
    0x2806bcf: call   1e00460 <GameCore::Cache::Unit::MovementNode::Copy(GameCore::Pathfinder::ResultNode const&)@plt>
    0x2806bd4: mov    WORD PTR [rbx+0x12],bp
    0x2806bd8: mov    rax,QWORD PTR [r15]
    0x2806bdb: movsx  esi,WORD PTR [r14+0xc]
    0x2806be0: movsx  edx,WORD PTR [r14+0xe]
    0x2806be5: mov    rdi,r15
    0x2806be8: call   QWORD PTR [rax+0x68]
    0x2806beb: mov    rbp,rax
    0x2806bee: mov    rdi,rbp
    0x2806bf1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2806bf6: mov    QWORD PTR [rsp+0x60],rbx
    0x2806bfb: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806c00: mov    esi,eax
    0x2806c02: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806c07: mov    BYTE PTR [rsp+0x4],al
    0x2806c0b: mov    rdi,rbp
    0x2806c0e: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2806c13: cmp    r12d,0x1
    0x2806c17: je     2806ce0
    0x2806c1d: test   al,al
    0x2806c1f: je     2806ce0
    0x2806c25: mov    eax,0xfffffffe
    0x2806c2a: lea    esi,[r12+rax*1]
    0x2806c2e: lea    rdi,[rsp+0x28]
    0x2806c33: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806c38: mov    rbx,rax
    0x2806c3b: movsx  esi,WORD PTR [r14+0xc]
    0x2806c40: movsx  edx,WORD PTR [r14+0xe]
    0x2806c45: movsx  ecx,WORD PTR [rbx+0xc]
    0x2806c49: movsx  r8d,WORD PTR [rbx+0xe]
    0x2806c4e: mov    rdi,r15
    0x2806c51: call   1e347c0 <GameCore::Map::IInstance::GetDirectionToPlot(int, int, int, int) const@plt>
    0x2806c56: mov    rdi,rbp
    0x2806c59: mov    esi,eax
    0x2806c5b: call   1fb9740 <GameCore::Map::Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes) const@plt>
    0x2806c60: test   al,al
    0x2806c62: je     2806ce0
    0x2806c64: mov    rdi,rbp
    0x2806c67: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2806c6c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806c71: mov    esi,eax
    0x2806c73: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806c78: test   al,al
    0x2806c7a: jne    2806cb0
    0x2806c7c: movsx  esi,WORD PTR [rbx+0xc]
    0x2806c80: movsx  edx,WORD PTR [rbx+0xe]
    0x2806c84: mov    rdi,r15
    0x2806c87: call   1f69aa0 <GameCore::Map::IInstance::IsPlot(int, int) const@plt>
    0x2806c8c: test   al,al
    0x2806c8e: je     2806ce0
    0x2806c90: movsx  esi,WORD PTR [rbx+0xc]
    0x2806c94: movsx  edx,WORD PTR [rbx+0xe]
    0x2806c98: mov    rdi,r15
    0x2806c9b: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2806ca0: mov    rdi,QWORD PTR [rsp+0x10]
    0x2806ca5: mov    esi,eax
    0x2806ca7: call   1f2bdf0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2806cac: test   al,al
    0x2806cae: je     2806ce0
    0x2806cb0: movsx  esi,WORD PTR [r14+0xc]
    0x2806cb5: movsx  edx,WORD PTR [r14+0xe]
    0x2806cba: mov    rdi,r15
    0x2806cbd: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2806cc2: lea    rbx,[rsp+0x18]
    0x2806cc7: mov    rdi,rbx
    0x2806cca: mov    esi,eax
    0x2806ccc: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x2806cd1: mov    rdi,QWORD PTR [rsp+0x68]
    0x2806cd6: mov    rsi,rbx
    0x2806cd9: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x2806cde: xchg   ax,ax
    0x2806ce0: cmp    r12d,0x1
    0x2806ce4: setne  al
    0x2806ce7: and    al,BYTE PTR [rsp+0x4]
    0x2806ceb: cmp    al,0x1
    0x2806ced: jne    2806e59
    0x2806cf3: mov    eax,0xfffffffe
    0x2806cf8: lea    esi,[r12+rax*1]
    0x2806cfc: lea    rdi,[rsp+0x28]
    0x2806d01: call   1f98bc0 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2806d06: mov    rbp,rax
    0x2806d09: lea    rdi,[rsp+0x78]
    0x2806d0e: mov    rsi,r14
    0x2806d11: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d16: lea    rbx,[rsp+0x18]
    0x2806d1b: mov    rdi,rbx
    0x2806d1e: mov    rsi,rbp
    0x2806d21: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d26: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2806d2e: lea    rdi,[rsp+0x78]
    0x2806d33: mov    rsi,rbx
    0x2806d36: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2806d3b: test   al,al
    0x2806d3d: je     2806e61
    0x2806d43: mov    rdi,rbx
    0x2806d46: mov    rsi,r14
    0x2806d49: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d4e: mov    rsi,rbp
    0x2806d51: lea    rbp,[rsp+0x70]
    0x2806d56: mov    rdi,rbp
    0x2806d59: mov    QWORD PTR [rsp+0x58],rsi
    0x2806d5e: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d63: movzx  r8d,BYTE PTR [rsp+0x3]
    0x2806d69: movzx  r9d,BYTE PTR [rsp+0x2]
    0x2806d6f: mov    rdi,rbx
    0x2806d72: mov    rsi,rbp
    0x2806d75: mov    edx,DWORD PTR [rsp+0x24]
    0x2806d79: mov    ecx,DWORD PTR [rsp+0x20]
    0x2806d7d: call   1f3e210 <GameCore::Map::IsAdjacentPlotCoord(GameCore::PlotCoord const&, GameCore::PlotCoord const&, int, int, bool, bool)@plt>
    0x2806d82: test   al,al
    0x2806d84: jne    2806e61
    0x2806d8a: mov    rdi,rbx
    0x2806d8d: mov    rsi,r14
    0x2806d90: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806d95: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806d9a: mov    rsi,rbx
    0x2806d9d: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x2806da2: mov    QWORD PTR [rsp+0x40],rax
    0x2806da7: mov    rdi,rbx
    0x2806daa: mov    rbp,QWORD PTR [rsp+0x58]
    0x2806daf: mov    rsi,rbp
    0x2806db2: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806db7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806dbc: mov    rsi,rbx
    0x2806dbf: call   1f7bc40 <GameCore::Map::Route::Manager::GetPortalAtPlot(GameCore::PlotCoord const&) const@plt>
    0x2806dc4: cmp    QWORD PTR [rsp+0x40],0x0
    0x2806dca: je     2806e61
    0x2806dd0: test   rax,rax
    0x2806dd3: lea    rbx,[rsp+0x70]
    0x2806dd8: je     2806e61
    0x2806dde: mov    QWORD PTR [rsp+0x50],rax
    0x2806de3: lea    rdi,[rsp+0x18]
    0x2806de8: mov    rsi,r14
    0x2806deb: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806df0: mov    rdi,rbx
    0x2806df3: mov    rsi,rbp
    0x2806df6: call   1e81f30 <GameCore::Pathfinder::ResultNode::GetLocation() const@plt>
    0x2806dfb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2806e00: lea    rsi,[rsp+0x18]
    0x2806e05: mov    rdx,rbx
    0x2806e08: call   1f84e80 <GameCore::Map::Route::Manager::GetSharedArea(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2806e0d: mov    rbp,rax
    0x2806e10: test   rbp,rbp
    0x2806e13: je     2806e61
    0x2806e15: mov    rdi,QWORD PTR [rsp+0x40]
    0x2806e1a: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x2806e1f: mov    rbx,QWORD PTR [rsp+0x8]
    0x2806e24: mov    rdi,rbx
    0x2806e27: mov    rsi,rbp
    0x2806e2a: mov    rdx,rax
    0x2806e2d: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x2806e32: mov    rcx,QWORD PTR [rsp+0x60]
    0x2806e37: mov    WORD PTR [rcx+0x10],ax
    0x2806e3b: mov    rdi,QWORD PTR [rsp+0x50]
    0x2806e40: call   1fb7480 <GameCore::Map::Route::Portal::Instance::GetSourcePlots() const@plt>
    0x2806e45: mov    rdi,rbx
    0x2806e48: mov    rsi,rbp
    0x2806e4b: mov    rdx,rax
    0x2806e4e: call   1f007a0 <GameCore::Map::Route::Manager::GetSourcePlotInArea(GameCore::Map::Area::Instance const*, eastl::fixed_vector<int, 6ul, true, eastl::allocator> const&) const@plt>
    0x2806e53: mov    DWORD PTR [rsp+0x4],eax
    0x2806e57: jmp    2806e61
    0x2806e59: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2806e61: add    r12,0xffffffffffffffff
    0x2806e65: add    r13,0xffffffffffffffff
    0x2806e69: test   r12d,r12d
    0x2806e6c: mov    ebp,DWORD PTR [rsp+0x4]
    0x2806e70: jne    2806ba9
    0x2806e76: mov    bpl,0x1
    0x2806e79: jmp    2806e81
    0x2806e7b: xor    ebp,ebp
    0x2806e7d: jmp    2806e99
    0x2806e7f: xor    ebp,ebp
    0x2806e81: lea    rdi,[rsp+0x28]
    0x2806e86: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2806e8b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806e90: mov    rcx,QWORD PTR [rax]
    0x2806e93: mov    rdi,rax
    0x2806e96: call   QWORD PTR [rcx+0x38]
    0x2806e99: mov    eax,ebp
    0x2806e9b: add    rsp,0x88
    0x2806ea2: pop    rbx
    0x2806ea3: pop    r12
    0x2806ea5: pop    r13
    0x2806ea7: pop    r14
    0x2806ea9: pop    r15
    0x2806eab: pop    rbp
    0x2806eac: ret
    0x2806ead: jmp    2806ecb
    0x2806eaf: jmp    2806ecb
    0x2806eb1: jmp    2806ecb
    0x2806eb3: jmp    2806ecb
    0x2806eb5: jmp    2806ecb
    0x2806eb7: jmp    2806ecb
    0x2806eb9: jmp    2806ecb
    0x2806ebb: jmp    2806ecb
    0x2806ebd: jmp    2806ecb
    0x2806ebf: jmp    2806ecb
    0x2806ec1: jmp    2806ecb
    0x2806ec3: jmp    2806ecb
    0x2806ec5: jmp    2806ecb
    0x2806ec7: jmp    2806ecb
    0x2806ec9: jmp    2806ecb
    0x2806ecb: mov    rbx,rax
    0x2806ece: lea    rdi,[rsp+0x28]
    0x2806ed3: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2806ed8: mov    rdi,rbx
    0x2806edb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28069e0);
}

// XP2 pending 0x2806ee0
bool Manager::GetReachableZonesOfControl(const GameCore::Player::ComponentID & kUnit, GameCore::Cache::Unit::PlotList & hexList, bool bOnlyVisible) {
    /* XP2 assembly
    0x2806ee0: push   rbp
    0x2806ee1: push   r15
    0x2806ee3: push   r14
    0x2806ee5: push   r13
    0x2806ee7: push   r12
    0x2806ee9: push   rbx
    0x2806eea: sub    rsp,0xa8
    0x2806ef1: mov    r12d,edx
    0x2806ef4: mov    r14,rsi
    0x2806ef7: mov    rbx,rdi
    0x2806efa: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2806eff: mov    rcx,QWORD PTR [rax]
    0x2806f02: mov    rdi,rax
    0x2806f05: call   QWORD PTR [rcx+0x40]
    0x2806f08: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806f0d: mov    r13,rax
    0x2806f10: mov    rdi,rbx
    0x2806f13: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2806f18: mov    edi,eax
    0x2806f1a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2806f1f: mov    r15,rax
    0x2806f22: mov    rdi,r15
    0x2806f25: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2806f2a: mov    rbp,rax
    0x2806f2d: mov    rdi,rbx
    0x2806f30: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2806f35: mov    rdi,rbp
    0x2806f38: mov    esi,eax
    0x2806f3a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2806f3f: mov    rbp,rax
    0x2806f42: test   rbp,rbp
    0x2806f45: je     28071d0
    0x2806f4b: mov    rdi,rbp
    0x2806f4e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2806f53: mov    rdi,rax
    0x2806f56: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2806f5b: test   al,al
    0x2806f5d: je     28071d0
    0x2806f63: mov    QWORD PTR [rsp+0x40],r13
    0x2806f68: mov    QWORD PTR [rsp+0x38],r15
    0x2806f6d: mov    QWORD PTR [rsp+0x48],r14
    0x2806f72: mov    rdi,rbp
    0x2806f75: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2806f7a: mov    r15,rax
    0x2806f7d: mov    rdi,r15
    0x2806f80: call   1e83990 <GameCore::Formation::Instance::GetDomain() const@plt>
    0x2806f85: mov    DWORD PTR [rsp+0x18],eax
    0x2806f89: mov    rdi,rbp
    0x2806f8c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2806f91: lea    r14,[rsp+0xa0]
    0x2806f99: mov    rdi,r14
    0x2806f9c: mov    rsi,rax
    0x2806f9f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2806fa4: mov    rdi,rbp
    0x2806fa7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2806fac: mov    r13d,eax
    0x2806faf: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806fb4: mov    rbx,rax
    0x2806fb7: mov    rdi,rbp
    0x2806fba: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2806fbf: mov    rdi,rbx
    0x2806fc2: mov    esi,eax
    0x2806fc4: call   1e06700 <GameCore::Cache::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x2806fc9: mov    QWORD PTR [rsp+0x50],rax
    0x2806fce: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2806fd3: mov    rcx,QWORD PTR [rax]
    0x2806fd6: mov    rdi,rax
    0x2806fd9: call   QWORD PTR [rcx+0xc0]
    0x2806fdf: mov    rdi,rax
    0x2806fe2: mov    rsi,r14
    0x2806fe5: mov    DWORD PTR [rsp+0x1c],r13d
    0x2806fea: mov    edx,r13d
    0x2806fed: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2806ff2: xor    edx,edx
    0x2806ff4: mov    rdi,r15
    0x2806ff7: mov    rsi,rax
    0x2806ffa: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x2806fff: mov    DWORD PTR [rsp+0x14],eax
    0x2807003: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2807008: mov    rdi,rax
    0x280700b: call   1e6f280 <GameCore::Game::GlobalParameters::PLOT_UNIT_LIMIT() const@plt>
    0x2807010: mov    DWORD PTR [rsp+0x10],eax
    0x2807014: lea    rbx,[rsp+0x68]
    0x2807019: mov    rdi,rbx
    0x280701c: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x2807021: xor    edx,edx
    0x2807023: mov    ecx,0x1
    0x2807028: mov    rdi,rbx
    0x280702b: mov    rsi,rbp
    0x280702e: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2807033: lea    rsi,[rsp+0x68]
    0x2807038: xor    edx,edx
    0x280703a: mov    ecx,0x1
    0x280703f: mov    r8d,0x800
    0x2807045: mov    rdi,r15
    0x2807048: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x280704d: lea    rdi,[rsp+0x68]
    0x2807052: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2807057: mov    r14,rax
    0x280705a: mov    QWORD PTR [rsp+0x30],rbp
    0x280705f: lea    rdi,[rsp+0x68]
    0x2807064: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2807069: mov    r15,QWORD PTR [rsp+0x38]
    0x280706e: cmp    r14,rax
    0x2807071: je     28071c6
    0x2807077: mov    DWORD PTR [rsp+0xc],r12d
    0x280707c: mov    QWORD PTR [rsp+0x58],rax
    0x2807081: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807090: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2807095: mov    rcx,QWORD PTR [rax]
    0x2807098: mov    rdi,rax
    0x280709b: mov    rsi,r14
    0x280709e: call   QWORD PTR [rcx+0x78]
    0x28070a1: mov    rbx,rax
    0x28070a4: test   rbx,rbx
    0x28070a7: je     28071b4
    0x28070ad: test   r12b,r12b
    0x28070b0: je     28070c7
    0x28070b2: mov    rdi,QWORD PTR [rsp+0x50]
    0x28070b7: mov    rsi,r14
    0x28070ba: call   1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x28070bf: test   al,al
    0x28070c1: je     28071b4
    0x28070c7: mov    rbp,r15
    0x28070ca: lea    r12,[rsp+0x60]
    0x28070cf: mov    rdi,r12
    0x28070d2: mov    rsi,rbx
    0x28070d5: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28070da: lea    rdi,[rsp+0x20]
    0x28070df: mov    rsi,r12
    0x28070e2: mov    edx,DWORD PTR [rsp+0x1c]
    0x28070e6: call   1f3d780 <GameCore::LayeredPlotCoord::LayeredPlotCoord(GameCore::PlotCoord const&, unsigned int)@plt>
    0x28070eb: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x28070f0: mov    rbx,rax
    0x28070f3: mov    rdi,rbp
    0x28070f6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x28070fb: mov    r12d,eax
    0x28070fe: mov    rdi,QWORD PTR [rsp+0x30]
    0x2807103: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2807108: mov    rdi,rax
    0x280710b: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x2807110: mov    r13d,eax
    0x2807113: lea    rdi,[rsp+0x88]
    0x280711b: lea    rsi,[rsp+0x20]
    0x2807120: call   1faf710 <GameCore::LayeredPlotCoord::LayeredPlotCoord(GameCore::LayeredPlotCoord const&)@plt>
    0x2807125: xor    r15d,r15d
    0x2807128: mov    eax,DWORD PTR [rsp+0x10]
    0x280712c: cmp    DWORD PTR [rsp+0x14],eax
    0x2807130: setae  r15b
    0x2807134: lea    rbp,[rsp+0x98]
    0x280713c: mov    rdi,rbp
    0x280713f: lea    rsi,[rsp+0x20]
    0x2807144: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2807149: mov    DWORD PTR [rsp],r15d
    0x280714d: mov    r15,QWORD PTR [rsp+0x38]
    0x2807152: mov    rdi,rbx
    0x2807155: mov    esi,r12d
    0x2807158: mov    edx,DWORD PTR [rsp+0x18]
    0x280715c: mov    ecx,r13d
    0x280715f: lea    r8,[rsp+0x88]
    0x2807167: mov    r9,rbp
    0x280716a: call   1f91620 <GameCore::Rules::Movement::Instance::IsInEnemyZOC(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::ReligionTypes, GameCore::LayeredPlotCoord, GameCore::PlotCoord, bool)@plt>
    0x280716f: test   al,al
    0x2807171: je     28071af
    0x2807173: mov    rdi,QWORD PTR [rsp+0x30]
    0x2807178: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x280717d: test   al,al
    0x280717f: jne    28071af
    0x2807181: mov    esi,DWORD PTR [rsp+0x20]
    0x2807185: mov    edx,DWORD PTR [rsp+0x24]
    0x2807189: mov    rdi,QWORD PTR [rsp+0x40]
    0x280718e: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2807193: lea    rbx,[rsp+0x60]
    0x2807198: mov    rdi,rbx
    0x280719b: mov    esi,eax
    0x280719d: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x28071a2: mov    rdi,QWORD PTR [rsp+0x48]
    0x28071a7: mov    rsi,rbx
    0x28071aa: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x28071af: mov    r12d,DWORD PTR [rsp+0xc]
    0x28071b4: add    r14,0x8
    0x28071b8: mov    rax,QWORD PTR [rsp+0x58]
    0x28071bd: cmp    rax,r14
    0x28071c0: jne    2807090
    0x28071c6: lea    rdi,[rsp+0x68]
    0x28071cb: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x28071d0: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28071d5: mov    rcx,QWORD PTR [rax]
    0x28071d8: mov    rdi,rax
    0x28071db: call   QWORD PTR [rcx+0x38]
    0x28071de: xor    eax,eax
    0x28071e0: add    rsp,0xa8
    0x28071e7: pop    rbx
    0x28071e8: pop    r12
    0x28071ea: pop    r13
    0x28071ec: pop    r14
    0x28071ee: pop    r15
    0x28071f0: pop    rbp
    0x28071f1: ret
    0x28071f2: jmp    28071fe
    0x28071f4: jmp    28071fe
    0x28071f6: jmp    28071fe
    0x28071f8: jmp    28071fe
    0x28071fa: jmp    28071fe
    0x28071fc: jmp    28071fe
    0x28071fe: mov    rbx,rax
    0x2807201: lea    rdi,[rsp+0x68]
    0x2807206: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x280720b: mov    rdi,rbx
    0x280720e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2806ee0);
}

// XP2 pending 0x2807220
bool Manager::GetReachableMovement(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList) {
    /* XP2 assembly
    0x2807220: push   rbp
    0x2807221: push   r15
    0x2807223: push   r14
    0x2807225: push   r13
    0x2807227: push   r12
    0x2807229: push   rbx
    0x280722a: sub    rsp,0x38
    0x280722e: mov    r14,rdx
    0x2807231: mov    r12d,esi
    0x2807234: mov    rbx,rdi
    0x2807237: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x280723c: mov    rcx,QWORD PTR [rax]
    0x280723f: mov    rdi,rax
    0x2807242: call   QWORD PTR [rcx+0x40]
    0x2807245: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280724a: mov    r15,rax
    0x280724d: mov    rdi,rbx
    0x2807250: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2807255: mov    edi,eax
    0x2807257: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280725c: mov    rdi,rax
    0x280725f: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807264: mov    rbp,rax
    0x2807267: mov    rdi,rbx
    0x280726a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x280726f: mov    rdi,rbp
    0x2807272: mov    esi,eax
    0x2807274: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807279: mov    rbx,rax
    0x280727c: test   rbx,rbx
    0x280727f: je     280736e
    0x2807285: mov    rdi,rbx
    0x2807288: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x280728d: mov    rdi,rax
    0x2807290: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2807295: test   al,al
    0x2807297: je     280736e
    0x280729d: mov    rdi,rbx
    0x28072a0: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x28072a5: mov    r13,rax
    0x28072a8: lea    rbp,[rsp+0x10]
    0x28072ad: mov    rdi,rbp
    0x28072b0: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x28072b5: xor    edx,edx
    0x28072b7: mov    ecx,0x1
    0x28072bc: mov    rdi,rbp
    0x28072bf: mov    rsi,rbx
    0x28072c2: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x28072c7: lea    rsi,[rsp+0x10]
    0x28072cc: xor    edx,edx
    0x28072ce: mov    r8d,0x11
    0x28072d4: mov    rdi,r13
    0x28072d7: mov    ecx,r12d
    0x28072da: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x28072df: lea    rdi,[rsp+0x10]
    0x28072e4: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x28072e9: mov    rbp,rax
    0x28072ec: lea    rdi,[rsp+0x10]
    0x28072f1: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x28072f6: mov    rbx,rax
    0x28072f9: cmp    rbp,rbx
    0x28072fc: je     2807364
    0x28072fe: lea    r12,[rsp+0x8]
    0x2807303: lea    r13,[rsp+0x30]
    0x2807308: nop    DWORD PTR [rax+rax*1+0x0]
    0x2807310: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2807315: mov    rcx,QWORD PTR [rax]
    0x2807318: mov    rdi,rax
    0x280731b: mov    rsi,rbp
    0x280731e: call   QWORD PTR [rcx+0x78]
    0x2807321: test   rax,rax
    0x2807324: je     280735b
    0x2807326: mov    rdi,r12
    0x2807329: mov    rsi,rax
    0x280732c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2807331: mov    esi,DWORD PTR [rsp+0x8]
    0x2807335: mov    edx,DWORD PTR [rsp+0xc]
    0x2807339: mov    rdi,r15
    0x280733c: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x2807341: mov    edx,0x1
    0x2807346: mov    rdi,r13
    0x2807349: mov    esi,eax
    0x280734b: call   1f8fd60 <GameCore::Unit::Movement::PlotEntryWithTurns::PlotEntryWithTurns(int, int)@plt>
    0x2807350: mov    rdi,r14
    0x2807353: mov    rsi,r13
    0x2807356: call   1e77260 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntryWithTurns&&)@plt>
    0x280735b: add    rbp,0x8
    0x280735f: cmp    rbx,rbp
    0x2807362: jne    2807310
    0x2807364: lea    rdi,[rsp+0x10]
    0x2807369: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x280736e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2807373: mov    rcx,QWORD PTR [rax]
    0x2807376: mov    rdi,rax
    0x2807379: call   QWORD PTR [rcx+0x38]
    0x280737c: xor    eax,eax
    0x280737e: add    rsp,0x38
    0x2807382: pop    rbx
    0x2807383: pop    r12
    0x2807385: pop    r13
    0x2807387: pop    r14
    0x2807389: pop    r15
    0x280738b: pop    rbp
    0x280738c: ret
    0x280738d: jmp    2807397
    0x280738f: jmp    2807397
    0x2807391: jmp    2807397
    0x2807393: jmp    2807397
    0x2807395: jmp    2807397
    0x2807397: mov    rbx,rax
    0x280739a: lea    rdi,[rsp+0x10]
    0x280739f: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x28073a4: mov    rdi,rbx
    0x28073a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2807220);
}

// XP2 pending 0x28073b0
bool Manager::GetReachableTargets(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList, const GameCore::Cache::Unit::CombatTypesArray * pkExcludeCombatTypes, const GameCore::Cache::Unit::CombatTypesArray * pkIncludeCombatTypes) {
    /* XP2 assembly
    0x28073b0: push   rbp
    0x28073b1: push   r15
    0x28073b3: push   r14
    0x28073b5: push   r13
    0x28073b7: push   r12
    0x28073b9: push   rbx
    0x28073ba: sub    rsp,0x68
    0x28073be: mov    QWORD PTR [rsp+0x10],r8
    0x28073c3: mov    QWORD PTR [rsp+0x18],rcx
    0x28073c8: mov    r15,rdx
    0x28073cb: mov    r14d,esi
    0x28073ce: mov    rbx,rdi
    0x28073d1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x28073d6: mov    rcx,QWORD PTR [rax]
    0x28073d9: mov    rdi,rax
    0x28073dc: call   QWORD PTR [rcx+0x40]
    0x28073df: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28073e4: mov    r12,rax
    0x28073e7: mov    rdi,rbx
    0x28073ea: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28073ef: mov    edi,eax
    0x28073f1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28073f6: mov    rdi,rax
    0x28073f9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28073fe: mov    rbp,rax
    0x2807401: mov    rdi,rbx
    0x2807404: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2807409: mov    rdi,rbp
    0x280740c: mov    esi,eax
    0x280740e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807413: mov    rbx,rax
    0x2807416: test   rbx,rbx
    0x2807419: je     2807637
    0x280741f: mov    rdi,rbx
    0x2807422: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2807427: mov    rdi,rax
    0x280742a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x280742f: test   al,al
    0x2807431: je     2807637
    0x2807437: mov    rdi,rbx
    0x280743a: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x280743f: mov    r13,rax
    0x2807442: lea    rbp,[rsp+0x40]
    0x2807447: mov    rdi,rbp
    0x280744a: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x280744f: xor    edx,edx
    0x2807451: mov    ecx,0x1
    0x2807456: mov    rdi,rbp
    0x2807459: mov    rsi,rbx
    0x280745c: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2807461: lea    rsi,[rsp+0x40]
    0x2807466: xor    edx,edx
    0x2807468: mov    r8d,0x10
    0x280746e: mov    rdi,r13
    0x2807471: mov    ecx,r14d
    0x2807474: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x2807479: lea    rdi,[rsp+0x40]
    0x280747e: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2807483: mov    rbp,rax
    0x2807486: mov    QWORD PTR [rsp+0x20],rbx
    0x280748b: mov    QWORD PTR [rsp+0x30],r12
    0x2807490: mov    QWORD PTR [rsp+0x38],r15
    0x2807495: lea    rdi,[rsp+0x40]
    0x280749a: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x280749f: mov    r15,rax
    0x28074a2: cmp    rbp,r15
    0x28074a5: je     280762d
    0x28074ab: mov    QWORD PTR [rsp+0x8],r15
    0x28074b0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28074b5: mov    rcx,QWORD PTR [rax]
    0x28074b8: mov    rdi,rax
    0x28074bb: mov    rsi,rbp
    0x28074be: call   QWORD PTR [rcx+0x78]
    0x28074c1: mov    r12,rax
    0x28074c4: test   r12,r12
    0x28074c7: je     2807620
    0x28074cd: mov    rbx,QWORD PTR [rsp+0x20]
    0x28074d2: mov    rdi,rbx
    0x28074d5: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x28074da: mov    esi,0xffffffff
    0x28074df: mov    r8d,0x8
    0x28074e5: mov    rdi,rbp
    0x28074e8: mov    edx,eax
    0x28074ea: mov    rcx,rbx
    0x28074ed: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x28074f2: mov    r14,rax
    0x28074f5: test   r14,r14
    0x28074f8: je     2807620
    0x28074fe: mov    rdi,QWORD PTR [rsp+0x20]
    0x2807503: mov    rsi,r14
    0x2807506: call   1f561c0 <GameCore::Combat::Manager::GetCombatType(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x280750b: mov    r13d,eax
    0x280750e: cmp    QWORD PTR [rsp+0x18],0x0
    0x2807514: je     2807566
    0x2807516: mov    rdi,QWORD PTR [rsp+0x18]
    0x280751b: call   1e425b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2807520: mov    r15,rax
    0x2807523: mov    rdi,QWORD PTR [rsp+0x18]
    0x2807528: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x280752d: cmp    r15,rax
    0x2807530: je     280754e
    0x2807532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807540: cmp    DWORD PTR [r15],r13d
    0x2807543: je     280754e
    0x2807545: add    r15,0x4
    0x2807549: cmp    rax,r15
    0x280754c: jne    2807540
    0x280754e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2807553: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2807558: cmp    r15,rax
    0x280755b: mov    r15,QWORD PTR [rsp+0x8]
    0x2807560: jne    2807620
    0x2807566: cmp    QWORD PTR [rsp+0x10],0x0
    0x280756c: je     28075b4
    0x280756e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2807573: call   1e425b0 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2807578: mov    rbx,rax
    0x280757b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2807580: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2807585: cmp    rbx,rax
    0x2807588: je     28075a0
    0x280758a: mov    r15,QWORD PTR [rsp+0x8]
    0x280758f: nop
    0x2807590: cmp    DWORD PTR [rbx],r13d
    0x2807593: je     28075a5
    0x2807595: add    rbx,0x4
    0x2807599: cmp    rax,rbx
    0x280759c: jne    2807590
    0x280759e: jmp    28075a5
    0x28075a0: mov    r15,QWORD PTR [rsp+0x8]
    0x28075a5: mov    rdi,QWORD PTR [rsp+0x10]
    0x28075aa: call   1f7a290 <Types::Vector<GameCore::CombatTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28075af: cmp    rbx,rax
    0x28075b2: je     2807620
    0x28075b4: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x28075b9: mov    rdi,rax
    0x28075bc: mov    rsi,QWORD PTR [rsp+0x20]
    0x28075c1: mov    rdx,r14
    0x28075c4: mov    ecx,r13d
    0x28075c7: call   1f68a10 <GameCore::Rules::Combat::Instance::CanAttackTarget(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)@plt>
    0x28075cc: test   al,al
    0x28075ce: mov    r15,QWORD PTR [rsp+0x8]
    0x28075d3: je     2807620
    0x28075d5: lea    rdi,[rsp+0x28]
    0x28075da: mov    rsi,r12
    0x28075dd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28075e2: mov    esi,DWORD PTR [rsp+0x28]
    0x28075e6: mov    edx,DWORD PTR [rsp+0x2c]
    0x28075ea: mov    rdi,QWORD PTR [rsp+0x30]
    0x28075ef: call   1e19620 <GameCore::Map::IInstance::GetPlotIndex(int, int) const@plt>
    0x28075f4: mov    edx,0x1
    0x28075f9: lea    rbx,[rsp+0x60]
    0x28075fe: mov    rdi,rbx
    0x2807601: mov    esi,eax
    0x2807603: call   1f8fd60 <GameCore::Unit::Movement::PlotEntryWithTurns::PlotEntryWithTurns(int, int)@plt>
    0x2807608: mov    rdi,QWORD PTR [rsp+0x38]
    0x280760d: mov    rsi,rbx
    0x2807610: call   1e77260 <Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntryWithTurns&&)@plt>
    0x2807615: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2807620: add    rbp,0x8
    0x2807624: cmp    rbp,r15
    0x2807627: jne    28074b0
    0x280762d: lea    rdi,[rsp+0x40]
    0x2807632: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2807637: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x280763c: mov    rcx,QWORD PTR [rax]
    0x280763f: mov    rdi,rax
    0x2807642: call   QWORD PTR [rcx+0x38]
    0x2807645: xor    eax,eax
    0x2807647: add    rsp,0x68
    0x280764b: pop    rbx
    0x280764c: pop    r12
    0x280764e: pop    r13
    0x2807650: pop    r14
    0x2807652: pop    r15
    0x2807654: pop    rbp
    0x2807655: ret
    0x2807656: jmp    2807664
    0x2807658: jmp    2807664
    0x280765a: jmp    2807664
    0x280765c: jmp    2807664
    0x280765e: jmp    2807664
    0x2807660: jmp    2807664
    0x2807662: jmp    2807664
    0x2807664: mov    rbx,rax
    0x2807667: lea    rdi,[rsp+0x40]
    0x280766c: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2807671: mov    rdi,rbx
    0x2807674: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28073b0);
}

// XP2 pending 0x2807680
GameCore::FixedPoint Manager::GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2807680: push   rbp
    0x2807681: push   r15
    0x2807683: push   r14
    0x2807685: push   r13
    0x2807687: push   r12
    0x2807689: push   rbx
    0x280768a: push   rax
    0x280768b: mov    r12,r8
    0x280768e: mov    rbp,rcx
    0x2807691: mov    r14d,edx
    0x2807694: mov    r15d,esi
    0x2807697: mov    r13,rdi
    0x280769a: mov    rdi,rbp
    0x280769d: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28076a2: mov    edi,eax
    0x28076a4: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28076a9: mov    rdi,rax
    0x28076ac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28076b1: mov    rbx,rax
    0x28076b4: mov    rdi,rbp
    0x28076b7: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28076bc: mov    rdi,rbx
    0x28076bf: mov    esi,eax
    0x28076c1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28076c6: mov    rbx,rax
    0x28076c9: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x28076ce: mov    QWORD PTR [rsp],r12
    0x28076d2: xor    r9d,r9d
    0x28076d5: mov    rdi,r13
    0x28076d8: mov    rsi,rax
    0x28076db: mov    edx,r15d
    0x28076de: mov    ecx,r14d
    0x28076e1: mov    r8,rbx
    0x28076e4: call   1f49db0 <GameCore::Rules::Espionage::Instance::GetResultProbability(GameCore::Rules::EspionageResultTypes, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x28076e9: mov    rax,r13
    0x28076ec: add    rsp,0x8
    0x28076f0: pop    rbx
    0x28076f1: pop    r12
    0x28076f3: pop    r13
    0x28076f5: pop    r14
    0x28076f7: pop    r15
    0x28076f9: pop    rbp
    0x28076fa: ret
    */
    ::xp2::unimplemented(0x2807680);
}

// XP2 pending 0x2807700
int Manager::GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2807700: push   rbp
    0x2807701: push   r14
    0x2807703: push   rbx
    0x2807704: mov    rbx,rsi
    0x2807707: mov    r14d,edi
    0x280770a: mov    rdi,rbx
    0x280770d: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807712: mov    edi,eax
    0x2807714: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807719: mov    rdi,rax
    0x280771c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807721: mov    rbp,rax
    0x2807724: mov    rdi,rbx
    0x2807727: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x280772c: mov    rdi,rbp
    0x280772f: mov    esi,eax
    0x2807731: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807736: mov    rbx,rax
    0x2807739: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x280773e: mov    rcx,QWORD PTR [rax]
    0x2807741: mov    rcx,QWORD PTR [rcx+0x118]
    0x2807748: mov    rdi,rax
    0x280774b: mov    esi,r14d
    0x280774e: mov    rdx,rbx
    0x2807751: pop    rbx
    0x2807752: pop    r14
    0x2807754: pop    rbp
    0x2807755: jmp    rcx
    */
    ::xp2::unimplemented(0x2807700);
}

// XP2 pending 0x2807760
Localization::String Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x2807760: push   rbp
    0x2807761: push   r15
    0x2807763: push   r14
    0x2807765: push   rbx
    0x2807766: push   rax
    0x2807767: mov    rbp,rdx
    0x280776a: mov    r14d,esi
    0x280776d: mov    r15,rdi
    0x2807770: mov    rdi,rbp
    0x2807773: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807778: mov    edi,eax
    0x280777a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280777f: mov    rdi,rax
    0x2807782: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807787: mov    rbx,rax
    0x280778a: mov    rdi,rbp
    0x280778d: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x2807792: mov    rdi,rbx
    0x2807795: mov    esi,eax
    0x2807797: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x280779c: mov    rbx,rax
    0x280779f: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x28077a4: mov    rbp,QWORD PTR [rax]
    0x28077a7: mov    rdi,r15
    0x28077aa: mov    rsi,rax
    0x28077ad: mov    edx,r14d
    0x28077b0: mov    rcx,rbx
    0x28077b3: call   QWORD PTR [rbp+0x120]
    0x28077b9: mov    rax,r15
    0x28077bc: add    rsp,0x8
    0x28077c0: pop    rbx
    0x28077c1: pop    r14
    0x28077c3: pop    r15
    0x28077c5: pop    rbp
    0x28077c6: ret
    */
    ::xp2::unimplemented(0x2807760);
}

// XP2 pending 0x28077d0
Localization::String Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x28077d0: push   rbp
    0x28077d1: push   r15
    0x28077d3: push   r14
    0x28077d5: push   r13
    0x28077d7: push   r12
    0x28077d9: push   rbx
    0x28077da: sub    rsp,0x28
    0x28077de: mov    QWORD PTR [rsp+0x10],rcx
    0x28077e3: mov    rbp,rdx
    0x28077e6: mov    DWORD PTR [rsp+0xc],esi
    0x28077ea: mov    QWORD PTR [rsp+0x18],rdi
    0x28077ef: mov    rdi,rbp
    0x28077f2: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28077f7: mov    edi,eax
    0x28077f9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28077fe: mov    rdi,rax
    0x2807801: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2807806: mov    rbx,rax
    0x2807809: mov    rdi,rbp
    0x280780c: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x2807811: mov    rdi,rbx
    0x2807814: mov    esi,eax
    0x2807816: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x280781b: mov    r13,rax
    0x280781e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2807823: mov    rbp,rax
    0x2807826: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x280782b: mov    rbx,rax
    0x280782e: mov    rax,QWORD PTR [rbx]
    0x2807831: mov    r15,QWORD PTR [rax+0x128]
    0x2807838: mov    rax,QWORD PTR [rbp+0x0]
    0x280783c: mov    r12,QWORD PTR [rax+0x78]
    0x2807840: lea    r14,[rsp+0x20]
    0x2807845: mov    rdi,r14
    0x2807848: mov    rsi,QWORD PTR [rsp+0x10]
    0x280784d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2807852: mov    rdi,rbp
    0x2807855: mov    rsi,r14
    0x2807858: call   r12
    0x280785b: mov    rbp,QWORD PTR [rsp+0x18]
    0x2807860: mov    rdi,rbp
    0x2807863: mov    rsi,rbx
    0x2807866: mov    edx,DWORD PTR [rsp+0xc]
    0x280786a: mov    rcx,r13
    0x280786d: mov    r8,rax
    0x2807870: call   r15
    0x2807873: mov    rax,rbp
    0x2807876: add    rsp,0x28
    0x280787a: pop    rbx
    0x280787b: pop    r12
    0x280787d: pop    r13
    0x280787f: pop    r14
    0x2807881: pop    r15
    0x2807883: pop    rbp
    0x2807884: ret
    */
    ::xp2::unimplemented(0x28077d0);
}

// XP2 pending 0x2807890
int Manager::GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2807890: push   r15
    0x2807892: push   r14
    0x2807894: push   rbx
    0x2807895: mov    r15,rsi
    0x2807898: mov    rbx,rdi
    0x280789b: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x28078a0: mov    edi,eax
    0x28078a2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28078a7: mov    rdi,rax
    0x28078aa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x28078af: mov    r14,rax
    0x28078b2: mov    rdi,rbx
    0x28078b5: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x28078ba: mov    rdi,r14
    0x28078bd: mov    esi,eax
    0x28078bf: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x28078c4: mov    r14,rax
    0x28078c7: mov    rdi,r15
    0x28078ca: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x28078cf: mov    edi,eax
    0x28078d1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28078d6: mov    rdi,rax
    0x28078d9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28078de: mov    rbx,rax
    0x28078e1: mov    rdi,r15
    0x28078e4: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x28078e9: mov    rdi,rbx
    0x28078ec: mov    esi,eax
    0x28078ee: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x28078f3: mov    rbx,rax
    0x28078f6: test   r14,r14
    0x28078f9: je     2807918
    0x28078fb: test   rbx,rbx
    0x28078fe: je     2807918
    0x2807900: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2807905: mov    rdi,rax
    0x2807908: mov    rsi,r14
    0x280790b: mov    rdx,rbx
    0x280790e: pop    rbx
    0x280790f: pop    r14
    0x2807911: pop    r15
    0x2807913: jmp    1ecf720 <GameCore::Rules::Espionage::Instance::GetTravelTime(GameCore::Unit::Instance const*, GameCore::City::Instance const*)@plt>
    0x2807918: xor    eax,eax
    0x280791a: pop    rbx
    0x280791b: pop    r14
    0x280791d: pop    r15
    0x280791f: ret
    */
    ::xp2::unimplemented(0x2807890);
}

// XP2 pending 0x2807920
int Manager::GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    /* XP2 assembly
    0x2807920: push   r15
    0x2807922: push   r14
    0x2807924: push   rbx
    0x2807925: mov    r15,rsi
    0x2807928: mov    rbx,rdi
    0x280792b: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x2807930: mov    edi,eax
    0x2807932: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807937: mov    rdi,rax
    0x280793a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x280793f: mov    r14,rax
    0x2807942: mov    rdi,rbx
    0x2807945: call   1fb8e58 <GameCore::Cache::Unit::Instance::GetID() const@plt>
    0x280794a: mov    rdi,r14
    0x280794d: mov    esi,eax
    0x280794f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2807954: mov    r14,rax
    0x2807957: mov    rdi,r15
    0x280795a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x280795f: mov    edi,eax
    0x2807961: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2807966: mov    rdi,rax
    0x2807969: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x280796e: mov    rbx,rax
    0x2807971: mov    rdi,r15
    0x2807974: call   1fb88a0 <GameCore::Cache::City::Instance::GetID() const@plt>
    0x2807979: mov    rdi,rbx
    0x280797c: mov    esi,eax
    0x280797e: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2807983: mov    rbx,rax
    0x2807986: test   r14,r14
    0x2807989: je     28079a8
    0x280798b: test   rbx,rbx
    0x280798e: je     28079a8
    0x2807990: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2807995: mov    rdi,rax
    0x2807998: mov    rsi,r14
    0x280799b: mov    rdx,rbx
    0x280799e: pop    rbx
    0x280799f: pop    r14
    0x28079a1: pop    r15
    0x28079a3: jmp    1e13550 <GameCore::Rules::Espionage::Instance::GetEstablishInCityTime(GameCore::Unit::Instance const*, GameCore::City::Instance const*)@plt>
    0x28079a8: xor    eax,eax
    0x28079aa: pop    rbx
    0x28079ab: pop    r14
    0x28079ad: pop    r15
    0x28079af: ret
    */
    ::xp2::unimplemented(0x2807920);
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Exports {

// XP2 pending 0x2c93de0
void UnitCommands::Deallocate(void * p) {
    /* XP2 assembly
    0x2c93de0: push   rax
    0x2c93de1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c93de6: pop    rax
    0x2c93de7: ret
    0x2c93de8: mov    rdi,rax
    0x2c93deb: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2c93de0);
}

// XP2 pending 0x2c93df0
void* UnitCommands::Allocate(size_t bytes) {
    /* XP2 assembly
    0x2c93df0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    ::xp2::unimplemented(0x2c93df0);
}

// XP2 pending 0x2c93e00
void UnitCommands::Construct() {
    /* XP2 assembly
    0x2c93e00: push   rbx
    0x2c93e01: mov    rbx,rdi
    0x2c93e04: call   1e3d250 <GameCore::Interfaces::IUnitCommands1::IUnitCommands1()@plt>
    0x2c93e09: mov    rax,QWORD PTR [rip+0xe831f0]        # 3b17000 <vtable for GameCore::Exports::UnitCommands+0x265a0>
    0x2c93e10: add    rax,0x10
    0x2c93e14: mov    QWORD PTR [rbx],rax
    0x2c93e17: mov    DWORD PTR [rbx+0x8],0x1
    0x2c93e1e: pop    rbx
    0x2c93e1f: ret
    */
    ::xp2::unimplemented(0x2c93e00);
}

// XP2 pending 0x2c93e20
void UnitCommands::Destruct() {
    /* XP2 assembly
    0x2c93e20: ret
    */
    ::xp2::unimplemented(0x2c93e20);
}

// XP2 pending 0x2c93e30
void * UnitCommands::QueryInterface(::Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c93e30: push   r15
    0x2c93e32: push   r14
    0x2c93e34: push   rbx
    0x2c93e35: mov    r15,rdx
    0x2c93e38: mov    rbx,rsi
    0x2c93e3b: mov    r14,rdi
    0x2c93e3e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c93e43: mov    rcx,rdx
    0x2c93e46: mov    rdi,rbx
    0x2c93e49: mov    rsi,r15
    0x2c93e4c: mov    rdx,rax
    0x2c93e4f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93e54: test   al,al
    0x2c93e56: jne    2c93e72
    0x2c93e58: call   1f0a1a0 <GameCore::Interfaces::IUnitCommands1::GetInterfaceId()@plt>
    0x2c93e5d: mov    rcx,rdx
    0x2c93e60: mov    rdi,rbx
    0x2c93e63: mov    rsi,r15
    0x2c93e66: mov    rdx,rax
    0x2c93e69: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93e6e: test   al,al
    0x2c93e70: je     2c93e7c
    0x2c93e72: mov    rdi,r14
    0x2c93e75: call   1ee91e0 <GameCore::Exports::UnitCommands::IncrementReference()@plt>
    0x2c93e7a: jmp    2c93e7f
    0x2c93e7c: xor    r14d,r14d
    0x2c93e7f: mov    rax,r14
    0x2c93e82: pop    rbx
    0x2c93e83: pop    r14
    0x2c93e85: pop    r15
    0x2c93e87: ret
    */
    ::xp2::unimplemented(0x2c93e30);
}

// XP2 pending 0x2c93e90
void UnitCommands::Destroy() {
    /* XP2 assembly
    0x2c93e90: jmp    1eb2570 <GameCore::Exports::UnitCommands::DecrementReference()@plt>
    */
    ::xp2::unimplemented(0x2c93e90);
}

// XP2 pending 0x2c93f10
unsigned int UnitCommands::IncrementReference() {
    /* XP2 assembly
    0x2c93f10: mov    eax,DWORD PTR [rdi+0x8]
    0x2c93f13: add    eax,0x1
    0x2c93f16: mov    DWORD PTR [rdi+0x8],eax
    0x2c93f19: ret
    */
    ::xp2::unimplemented(0x2c93f10);
}

// XP2 pending 0x2c93f20
unsigned int UnitCommands::DecrementReference() {
    /* XP2 assembly
    0x2c93f20: mov    eax,DWORD PTR [rdi+0x8]
    0x2c93f23: cmp    eax,0x1
    0x2c93f26: jne    2c93f35
    0x2c93f28: push   rax
    0x2c93f29: call   1eebc00 <GameCore::Exports::UnitCommands::operator delete(void*)@plt>
    0x2c93f2e: xor    eax,eax
    0x2c93f30: add    rsp,0x8
    0x2c93f34: ret
    0x2c93f35: add    eax,0xffffffff
    0x2c93f38: mov    DWORD PTR [rdi+0x8],eax
    0x2c93f3b: ret
    */
    ::xp2::unimplemented(0x2c93f20);
}

} // namespace GameCore::Exports

namespace GameCore::Messages {

// XP2 pending 0x2807a00
// XP2 pending 0x2d287e0
void UnitCommand::Destruct() {
    /* XP2 assembly
    0x2807a00: push   rbx
    0x2807a01: mov    rbx,rdi
    0x2807a04: mov    rax,QWORD PTR [rip+0x130c8cd]        # 3b142d8 <vtable for GameCore::Messages::UnitCommand+0x1fc58>
    0x2807a0b: add    rax,0x10
    0x2807a0f: mov    QWORD PTR [rbx],rax
    0x2807a12: lea    rdi,[rbx+0x20]
    0x2807a16: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2807a1b: mov    rdi,rbx
    0x2807a1e: pop    rbx
    0x2807a1f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d287e0: push   rbx
    0x2d287e1: mov    rbx,rdi
    0x2d287e4: call   1f167a0 <GameCore::Messages::UnitCommand::~UnitCommand()@plt>
    0x2d287e9: mov    rdi,rbx
    0x2d287ec: pop    rbx
    0x2d287ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2807a00);
}

// XP2 pending 0x2d28770
void UnitCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28770: mov    ecx,DWORD PTR [rdi+0x20]
    0x2d28773: lea    r8,[rip+0x25bea9]        # 2f84623 <RecycledIDContainerVersion_Current+0x2f>
    0x2d2877a: xor    eax,eax
    0x2d2877c: mov    rdi,rsi
    0x2d2877f: mov    rsi,rdx
    0x2d28782: mov    rdx,r8
    0x2d28785: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    ::xp2::unimplemented(0x2d28770);
}

} // namespace GameCore::Messages

namespace GameCore::Unit::Commands {

// XP2 pending 0x2d7d0c0
void BaseHandler::Construct() {
    /* XP2 assembly
    0x2d7d0c0: mov    rax,QWORD PTR [rip+0xd8c679]        # 3b09740 <vtable for GameCore::Unit::Commands::BaseHandler+0xdbc8>
    0x2d7d0c7: add    rax,0x10
    0x2d7d0cb: mov    QWORD PTR [rdi],rax
    0x2d7d0ce: ret
    */
    ::xp2::unimplemented(0x2d7d0c0);
}

// Linux XP2 RVA 0x2d7d1c0
// Linux XP2 RVA 0x2d7e940
BaseHandler::~BaseHandler() = default;

// XP2 pending 0x2d7e880
Localization::String BaseHandler::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d7e880: push   r15
    0x2d7e882: push   r14
    0x2d7e884: push   rbx
    0x2d7e885: sub    rsp,0x80
    0x2d7e88c: mov    rbx,rsi
    0x2d7e88f: mov    r15,rdi
    0x2d7e892: call   1eeb740 <Localization::String::String()@plt>
    0x2d7e897: call   1f66ab0 <GameCore::Definitions::GetUnitCommandDefinitions()@plt>
    0x2d7e89c: mov    esi,DWORD PTR [rbx+0xc]
    0x2d7e89f: mov    rdi,rax
    0x2d7e8a2: call   1e16160 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::Find(unsigned int) const@plt>
    0x2d7e8a7: test   rax,rax
    0x2d7e8aa: je     2d7e8d2
    0x2d7e8ac: mov    rdi,rax
    0x2d7e8af: call   1e67e10 <GameCore::Definition::UnitCommand::GetHelp() const@plt>
    0x2d7e8b4: mov    rdi,rsp
    0x2d7e8b7: mov    rsi,rax
    0x2d7e8ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2d7e8bf: mov    rsi,rsp
    0x2d7e8c2: mov    rdi,r15
    0x2d7e8c5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2d7e8ca: mov    rdi,rsp
    0x2d7e8cd: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8d2: mov    rax,r15
    0x2d7e8d5: add    rsp,0x80
    0x2d7e8dc: pop    rbx
    0x2d7e8dd: pop    r14
    0x2d7e8df: pop    r15
    0x2d7e8e1: ret
    0x2d7e8e2: mov    r14,rax
    0x2d7e8e5: mov    rdi,rsp
    0x2d7e8e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8ed: jmp    2d7e8f4
    0x2d7e8ef: jmp    2d7e8f1
    0x2d7e8f1: mov    r14,rax
    0x2d7e8f4: mov    rdi,r15
    0x2d7e8f7: call   1e2f960 <Localization::String::~String()@plt>
    0x2d7e8fc: mov    rdi,r14
    0x2d7e8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d7e880);
}

// XP2 pending 0x2d7ef70
void Cancel::Register() {
    /* XP2 assembly
    0x2d7ef70: push   r14
    0x2d7ef72: push   rbx
    0x2d7ef73: sub    rsp,0x68
    0x2d7ef77: xorps  xmm0,xmm0
    0x2d7ef7a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d7ef7f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d7ef84: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d7ef89: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d7ef8e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d7ef93: movaps XMMWORD PTR [rsp],xmm0
    0x2d7ef97: mov    QWORD PTR [rsp+0x60],0x0
    0x2d7efa0: mov    rdi,rsp
    0x2d7efa3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d7efa8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d7efad: mov    rbx,rax
    0x2d7efb0: mov    rax,QWORD PTR [rbx]
    0x2d7efb3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d7efba: call   1ec9210 <GameCore::Unit::Commands::Cancel::Create()@plt>
    0x2d7efbf: mov    rdi,rbx
    0x2d7efc2: mov    rsi,rax
    0x2d7efc5: call   r14
    0x2d7efc8: mov    rdi,rsp
    0x2d7efcb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7efd0: add    rsp,0x68
    0x2d7efd4: pop    rbx
    0x2d7efd5: pop    r14
    0x2d7efd7: ret
    0x2d7efd8: mov    rbx,rax
    0x2d7efdb: mov    rdi,rsp
    0x2d7efde: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7efe3: mov    rdi,rbx
    0x2d7efe6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d7ef70);
}

// XP2 pending 0x2d7eff0
GameCore::Unit::Commands::Cancel * Cancel::Create() {
    /* XP2 assembly
    0x2d7eff0: push   rbx
    0x2d7eff1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7eff6: lea    rdx,[rip+0x212801]        # 2f917fe <typeinfo name for GameCore::Unit::Commands::BuildingProduction+0x2e>
    0x2d7effd: mov    edi,0x10
    0x2d7f002: mov    ecx,0x10
    0x2d7f007: mov    r8d,0x33
    0x2d7f00d: xor    r9d,r9d
    0x2d7f010: mov    esi,eax
    0x2d7f012: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7f017: mov    rbx,rax
    0x2d7f01a: mov    rdi,rbx
    0x2d7f01d: call   1f314d0 <GameCore::Unit::Commands::Cancel::Cancel()@plt>
    0x2d7f022: mov    rax,rbx
    0x2d7f025: pop    rbx
    0x2d7f026: ret
    */
    ::xp2::unimplemented(0x2d7eff0);
}

// Linux XP2 RVA 0x2d7f110
Cancel::~Cancel() = default;

// XP2 pending 0x20216d0
void Command::Destruct() {
    /* XP2 assembly
    0x20216d0: add    rdi,0x8
    0x20216d4: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    ::xp2::unimplemented(0x20216d0);
}

// XP2 pending 0x2140350
void Command::Construct(GameCore::Unit::Commands::Command &&) {
    /* XP2 assembly
    0x2140350: mov    eax,DWORD PTR [rsi]
    0x2140352: mov    DWORD PTR [rdi],eax
    0x2140354: mov    rax,QWORD PTR [rsi+0x8]
    0x2140358: mov    QWORD PTR [rdi+0x8],rax
    0x214035c: mov    rax,QWORD PTR [rsi+0x10]
    0x2140360: mov    QWORD PTR [rdi+0x10],rax
    0x2140364: xorps  xmm0,xmm0
    0x2140367: movups XMMWORD PTR [rsi+0x8],xmm0
    0x214036b: mov    eax,DWORD PTR [rsi+0x18]
    0x214036e: mov    DWORD PTR [rdi+0x18],eax
    0x2140371: ret
    */
    ::xp2::unimplemented(0x2140350);
}

// XP2 pending 0x21403f0
void Command::Construct(const GameCore::Unit::Commands::Command &) {
    /* XP2 assembly
    0x21403f0: mov    eax,DWORD PTR [rsi]
    0x21403f2: mov    DWORD PTR [rdi],eax
    0x21403f4: mov    rax,QWORD PTR [rsi+0x8]
    0x21403f8: mov    QWORD PTR [rdi+0x8],rax
    0x21403fc: mov    rax,QWORD PTR [rsi+0x10]
    0x2140400: mov    QWORD PTR [rdi+0x10],rax
    0x2140404: test   rax,rax
    0x2140407: je     2140412
    0x2140409: lock add QWORD PTR [rax+0x8],0x1
    0x2140412: mov    eax,DWORD PTR [rsi+0x18]
    0x2140415: mov    DWORD PTR [rdi+0x18],eax
    0x2140418: ret
    */
    ::xp2::unimplemented(0x21403f0);
}

// XP2 pending 0x2d80040
Localization::String DisperseClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d80040: push   r14
    0x2d80042: push   rbx
    0x2d80043: push   rax
    0x2d80044: mov    rbx,rsi
    0x2d80047: mov    r14,rdi
    0x2d8004a: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d8004f: mov    esi,DWORD PTR [rbx+0x10]
    0x2d80052: mov    rdi,r14
    0x2d80055: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d8005a: mov    rax,r14
    0x2d8005d: add    rsp,0x8
    0x2d80061: pop    rbx
    0x2d80062: pop    r14
    0x2d80064: ret
    0x2d80065: mov    rbx,rax
    0x2d80068: mov    rdi,r14
    0x2d8006b: call   1e2f960 <Localization::String::~String()@plt>
    0x2d80070: mov    rdi,rbx
    0x2d80073: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d80040);
}

// Linux XP2 RVA 0x2d80110
DisperseClan::~DisperseClan() = default;

// Linux XP2 RVA 0x2d8f3e0
PriorityTarget::~PriorityTarget() = default;

// XP2 pending 0x2d8f910
void Promote::Register() {
    /* XP2 assembly
    0x2d8f910: push   r14
    0x2d8f912: push   rbx
    0x2d8f913: sub    rsp,0x68
    0x2d8f917: xorps  xmm0,xmm0
    0x2d8f91a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8f91f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d8f924: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d8f929: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8f92e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d8f933: movaps XMMWORD PTR [rsp],xmm0
    0x2d8f937: mov    QWORD PTR [rsp+0x60],0x0
    0x2d8f940: mov    rdi,rsp
    0x2d8f943: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d8f948: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8f94d: mov    rbx,rax
    0x2d8f950: mov    rax,QWORD PTR [rbx]
    0x2d8f953: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8f95a: call   1f45c90 <GameCore::Unit::Commands::Promote::Create()@plt>
    0x2d8f95f: mov    rdi,rbx
    0x2d8f962: mov    rsi,rax
    0x2d8f965: call   r14
    0x2d8f968: mov    rdi,rsp
    0x2d8f96b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8f970: add    rsp,0x68
    0x2d8f974: pop    rbx
    0x2d8f975: pop    r14
    0x2d8f977: ret
    0x2d8f978: mov    rbx,rax
    0x2d8f97b: mov    rdi,rsp
    0x2d8f97e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8f983: mov    rdi,rbx
    0x2d8f986: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d8f910);
}

// XP2 pending 0x2d8f990
GameCore::Unit::Commands::Promote * Promote::Create() {
    /* XP2 assembly
    0x2d8f990: push   rbx
    0x2d8f991: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8f996: lea    rdx,[rip+0x204560]        # 2f93efd <typeinfo name for GameCore::Unit::Commands::ProjectProduction+0x2d>
    0x2d8f99d: mov    edi,0x10
    0x2d8f9a2: mov    ecx,0x18
    0x2d8f9a7: mov    r8d,0x33
    0x2d8f9ad: xor    r9d,r9d
    0x2d8f9b0: mov    esi,eax
    0x2d8f9b2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8f9b7: mov    rbx,rax
    0x2d8f9ba: mov    rdi,rbx
    0x2d8f9bd: call   1f16b70 <GameCore::Unit::Commands::Promote::Promote()@plt>
    0x2d8f9c2: mov    rax,rbx
    0x2d8f9c5: pop    rbx
    0x2d8f9c6: ret
    */
    ::xp2::unimplemented(0x2d8f990);
}

// Linux XP2 RVA 0x2d90230
Promote::~Promote() = default;

// XP2 pending 0x2d90210
void Promote::ClassParameters::Destruct() {
    /* XP2 assembly
    0x2d90210: push   rbx
    0x2d90211: mov    rbx,rdi
    0x2d90214: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d90219: mov    rdi,rbx
    0x2d9021c: pop    rbx
    0x2d9021d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d90210);
}

// XP2 pending 0x2d90b00
Localization::String RaidClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d90b00: push   rbp
    0x2d90b01: push   r15
    0x2d90b03: push   r14
    0x2d90b05: push   r13
    0x2d90b07: push   r12
    0x2d90b09: push   rbx
    0x2d90b0a: sub    rsp,0x18
    0x2d90b0e: mov    rbp,rcx
    0x2d90b11: mov    r15d,edx
    0x2d90b14: mov    rbx,rdi
    0x2d90b17: call   1ec0ff0 <GameCore::Unit::Commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes, GameCore::Unit::Instance const*) const@plt>
    0x2d90b1c: mov    rdi,rbp
    0x2d90b1f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2d90b24: lea    rdi,[rsp+0x8]
    0x2d90b29: mov    rsi,rax
    0x2d90b2c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d90b31: lea    rdi,[rsp+0x8]
    0x2d90b36: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2d90b3b: test   al,al
    0x2d90b3d: je     2d90c0d
    0x2d90b43: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2d90b48: mov    r14,rax
    0x2d90b4b: lea    rdi,[rsp+0x10]
    0x2d90b50: lea    rsi,[rsp+0x8]
    0x2d90b55: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d90b5a: lea    rsi,[rsp+0x10]
    0x2d90b5f: mov    rdi,r14
    0x2d90b62: call   1ea3610 <GameCore::Barbarian::Manager::GetTribeByCampLocation(GameCore::PlotCoord)@plt>
    0x2d90b67: mov    r12,rax
    0x2d90b6a: test   r12,r12
    0x2d90b6d: je     2d90c0d
    0x2d90b73: call   1f29f90 <GameCore::Definitions::GetBarbarianTribeDefinitions()@plt>
    0x2d90b78: mov    rbp,rax
    0x2d90b7b: mov    rdi,r12
    0x2d90b7e: call   1e4ccb0 <GameCore::Barbarian::Instance::GetTribeType() const@plt>
    0x2d90b83: mov    rdi,rbp
    0x2d90b86: mov    esi,eax
    0x2d90b88: call   1e077b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>::At(unsigned int) const@plt>
    0x2d90b8d: mov    rbp,rax
    0x2d90b90: test   rbp,rbp
    0x2d90b93: je     2d90c0d
    0x2d90b95: mov    esi,0xbe5fbb29
    0x2d90b9a: mov    rdi,rbp
    0x2d90b9d: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d90ba2: mov    rdi,rax
    0x2d90ba5: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d90baa: mov    DWORD PTR [rsp+0x4],eax
    0x2d90bae: mov    esi,0xcce287cb
    0x2d90bb3: mov    rdi,rbp
    0x2d90bb6: call   1e99bc0 <GameCore::Definition::IProperties::GetProperty(unsigned int) const@plt>
    0x2d90bbb: mov    rdi,rax
    0x2d90bbe: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2d90bc3: mov    r13d,eax
    0x2d90bc6: mov    rdi,r14
    0x2d90bc9: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2d90bce: mov    rbp,rax
    0x2d90bd1: mov    rdi,r12
    0x2d90bd4: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x2d90bd9: mov    rdi,rbp
    0x2d90bdc: mov    esi,eax
    0x2d90bde: mov    edx,r15d
    0x2d90be1: call   1e6f980 <GameCore::Barbarian::ClansManager::GetRaidClanGoldReward(int, GameCore::PlayerTypes) const@plt>
    0x2d90be6: mov    rdi,rbx
    0x2d90be9: mov    esi,eax
    0x2d90beb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90bf0: mov    esi,r13d
    0x2d90bf3: neg    esi
    0x2d90bf5: cmovl  esi,r13d
    0x2d90bf9: mov    rdi,rbx
    0x2d90bfc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90c01: mov    rdi,rbx
    0x2d90c04: mov    esi,DWORD PTR [rsp+0x4]
    0x2d90c08: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2d90c0d: mov    rax,rbx
    0x2d90c10: add    rsp,0x18
    0x2d90c14: pop    rbx
    0x2d90c15: pop    r12
    0x2d90c17: pop    r13
    0x2d90c19: pop    r14
    0x2d90c1b: pop    r15
    0x2d90c1d: pop    rbp
    0x2d90c1e: ret
    0x2d90c1f: jmp    2d90c29
    0x2d90c21: jmp    2d90c29
    0x2d90c23: jmp    2d90c29
    0x2d90c25: jmp    2d90c29
    0x2d90c27: jmp    2d90c29
    0x2d90c29: mov    rbp,rax
    0x2d90c2c: mov    rdi,rbx
    0x2d90c2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2d90c34: mov    rdi,rbp
    0x2d90c37: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d90b00);
}

// Linux XP2 RVA 0x2d90c90
RaidClan::~RaidClan() = default;

// XP2 pending 0x2140310
void Request::Construct(GameCore::Unit::Commands::Request &&) {
    /* XP2 assembly
    0x2140310: push   r14
    0x2140312: push   rbx
    0x2140313: push   rax
    0x2140314: mov    rbx,rsi
    0x2140317: mov    r14,rdi
    0x214031a: call   1e36400 <GameCore::Unit::Commands::Command::Command(GameCore::Unit::Commands::Command&&)@plt>
    0x214031f: mov    al,BYTE PTR [rbx+0x1c]
    0x2140322: mov    BYTE PTR [r14+0x1c],al
    0x2140326: add    rsp,0x8
    0x214032a: pop    rbx
    0x214032b: pop    r14
    0x214032d: ret
    */
    ::xp2::unimplemented(0x2140310);
}

// XP2 pending 0x21403b0
void Request::Construct(const GameCore::Unit::Commands::Request &) {
    /* XP2 assembly
    0x21403b0: push   r14
    0x21403b2: push   rbx
    0x21403b3: push   rax
    0x21403b4: mov    rbx,rsi
    0x21403b7: mov    r14,rdi
    0x21403ba: call   1f22510 <GameCore::Unit::Commands::Command::Command(GameCore::Unit::Commands::Command const&)@plt>
    0x21403bf: mov    al,BYTE PTR [rbx+0x1c]
    0x21403c2: mov    BYTE PTR [r14+0x1c],al
    0x21403c6: add    rsp,0x8
    0x21403ca: pop    rbx
    0x21403cb: pop    r14
    0x21403cd: ret
    */
    ::xp2::unimplemented(0x21403b0);
}

// Linux XP2 RVA 0x2d92040
Upgrade::~Upgrade() = default;

// XP2 pending 0x2d92060
void Wake::Register() {
    /* XP2 assembly
    0x2d92060: push   r14
    0x2d92062: push   rbx
    0x2d92063: sub    rsp,0x68
    0x2d92067: xorps  xmm0,xmm0
    0x2d9206a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d9206f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d92074: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d92079: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d9207e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d92083: movaps XMMWORD PTR [rsp],xmm0
    0x2d92087: mov    QWORD PTR [rsp+0x60],0x0
    0x2d92090: mov    rdi,rsp
    0x2d92093: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d92098: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d9209d: mov    rbx,rax
    0x2d920a0: mov    rax,QWORD PTR [rbx]
    0x2d920a3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d920aa: call   1e2e3b0 <GameCore::Unit::Commands::Wake::Create()@plt>
    0x2d920af: mov    rdi,rbx
    0x2d920b2: mov    rsi,rax
    0x2d920b5: call   r14
    0x2d920b8: mov    rdi,rsp
    0x2d920bb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d920c0: add    rsp,0x68
    0x2d920c4: pop    rbx
    0x2d920c5: pop    r14
    0x2d920c7: ret
    0x2d920c8: mov    rbx,rax
    0x2d920cb: mov    rdi,rsp
    0x2d920ce: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d920d3: mov    rdi,rbx
    0x2d920d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d92060);
}

// XP2 pending 0x2d920e0
GameCore::Unit::Commands::Wake * Wake::Create() {
    /* XP2 assembly
    0x2d920e0: push   rbx
    0x2d920e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d920e6: lea    rdx,[rip+0x202395]        # 2f94482 <typeinfo name for GameCore::Unit::Commands::Upgrade+0x22>
    0x2d920ed: mov    edi,0x10
    0x2d920f2: mov    ecx,0x11
    0x2d920f7: mov    r8d,0x33
    0x2d920fd: xor    r9d,r9d
    0x2d92100: mov    esi,eax
    0x2d92102: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d92107: mov    rbx,rax
    0x2d9210a: mov    rdi,rbx
    0x2d9210d: call   1e2a250 <GameCore::Unit::Commands::Wake::Wake()@plt>
    0x2d92112: mov    rax,rbx
    0x2d92115: pop    rbx
    0x2d92116: ret
    */
    ::xp2::unimplemented(0x2d920e0);
}

// Linux XP2 RVA 0x2d921f0
Wake::~Wake() = default;

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94a70
Upgrade::~Upgrade() = default;

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::XP2::Unit::Commands {

// XP2 pending 0x2d7be40
GameCore::XP2::Unit::Commands::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2d7be40: push   rbp
    0x2d7be41: push   r14
    0x2d7be43: push   rbx
    0x2d7be44: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7be49: mov    ebp,eax
    0x2d7be4b: lea    rdx,[rip+0x2149de]        # 2f90830 <typeinfo name for GameCore::XP2::Reporting::Notification::Manager+0x30>
    0x2d7be52: mov    edi,0x68
    0x2d7be57: mov    ecx,0x39
    0x2d7be5c: mov    r8d,0x33
    0x2d7be62: xor    r9d,r9d
    0x2d7be65: mov    esi,ebp
    0x2d7be67: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7be6c: mov    rbx,rax
    0x2d7be6f: mov    rdi,rbx
    0x2d7be72: call   1f595a0 <GameCore::XP2::Unit::Commands::Manager::Manager()@plt>
    0x2d7be77: mov    rax,rbx
    0x2d7be7a: pop    rbx
    0x2d7be7b: pop    r14
    0x2d7be7d: pop    rbp
    0x2d7be7e: ret
    0x2d7be7f: mov    r14,rax
    0x2d7be82: lea    rdx,[rip+0x2149a7]        # 2f90830 <typeinfo name for GameCore::XP2::Reporting::Notification::Manager+0x30>
    0x2d7be89: mov    ecx,0x39
    0x2d7be8e: mov    r8d,0x33
    0x2d7be94: xor    r9d,r9d
    0x2d7be97: mov    rdi,rbx
    0x2d7be9a: mov    esi,ebp
    0x2d7be9c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d7bea1: mov    rdi,r14
    0x2d7bea4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d7be40);
}

// XP2 pending 0x2d7beb0
void Manager::Construct() {
    /* XP2 assembly
    0x2d7beb0: push   rbx
    0x2d7beb1: mov    rbx,rdi
    0x2d7beb4: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d7beb9: mov    rax,QWORD PTR [rip+0xd9b188]        # 3b17048 <vtable for GameCore::XP2::Unit::Commands::Manager+0x1b898>
    0x2d7bec0: add    rax,0x10
    0x2d7bec4: mov    QWORD PTR [rbx],rax
    0x2d7bec7: pop    rbx
    0x2d7bec8: ret
    */
    ::xp2::unimplemented(0x2d7beb0);
}

// XP2 pending 0x2d7c030
void Manager::Destruct() {
    /* XP2 assembly
    0x2d7c030: push   rbx
    0x2d7c031: mov    rbx,rdi
    0x2d7c034: call   1f1fbd0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7c039: mov    rdi,rbx
    0x2d7c03c: pop    rbx
    0x2d7c03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d7c030);
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a840
const char* AdjustUnitPromoteNoFinishMoves::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROMOTE_NO_FINISH_MOVES"; }

// Linux XP2 RVA 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c5f50
void AdjustUnitPromoteNoFinishMoves::Construct() {
    /* XP2 assembly
    0x24c5f50: push   rbx
    0x24c5f51: mov    rbx,rdi
    0x24c5f54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5f59: mov    rax,QWORD PTR [rip+0x164c8a8]        # 3b12808 <vtable for GameEffects::Effects::AdjustUnitPromoteNoFinishMoves+0xce3e0>
    0x24c5f60: add    rax,0x10
    0x24c5f64: mov    QWORD PTR [rbx],rax
    0x24c5f67: pop    rbx
    0x24c5f68: ret
    */
    ::xp2::unimplemented(0x24c5f50);
}

} // namespace GameEffects::Effects
