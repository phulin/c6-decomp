#include "c6/unit_commands.hpp"
#include "c6/player_events.hpp"

#include "c6/dismissal_commands.hpp"
#include "c6/great_activation.hpp"
#include "c6/production_commands.hpp"
#include "c6/relocation_commands.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/visibility.hpp"
#include "c6/religious_actions.hpp"
#include "c6/trade_operations.hpp"
#include "c6/fortify.hpp"
#include "c6/formation_commands.hpp"
#include "c6/message_stream.hpp"
#include <algorithm>
#include "c6/builder.hpp"
#include "c6/clan_entry.hpp"
#include "c6/unit_upgrade.hpp"
#include "c6/unit_operations.hpp"
#include "c6/training.hpp"
#include "c6/unit_lifetime.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace c6::unit_commands {

// Linux XP2 RVA 0x2021b80
Command::Command() : runtime_id(-1), parameters(), flags(0) {}

// Linux XP2 RVA 0x20214d0
Request::Request() : from_user(false) {}

// Linux XP2 RVA 0x2d51cb0
Parameters::Parameters() : modifiers(0) {}

// Linux XP2 RVA 0x2d7d1f0
Hash BaseHandler::GetHash() const { return hash; }

// Linux XP2 RVA 0x2d7e720
void BaseHandler::Register(Int id) { runtime_id = id; }

// Linux XP2 RVA 0x2d8bc30
void Manager::Register(std::unique_ptr<BaseHandler> handler) {
    if (!handler) throw std::invalid_argument("missing unit command handler");
    for (std::size_t i = 0; i < handlers.size(); ++i) {
        if (handlers[i]->GetHash() != handler->GetHash()) continue;
        handlers[i].reset();
        handlers[i] = std::move(handler);
        handlers[i]->Register(static_cast<Int>(i));
        return;
    }
    const auto id = static_cast<Int>(handlers.size());
    handler->Register(id);
    handlers.push_back(std::move(handler));
    ids[handlers.back()->GetHash()] = id;
}

// Linux XP2 RVA 0x2d8b650
BaseHandler* Manager::GetHandler(Int id) {
    return static_cast<Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b680
const BaseHandler* Manager::GetHandler(Int id) const {
    return static_cast<Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b710
Int Manager::GetHandlerIDFromHash(Hash hash) const {
    const auto found = ids.find(hash);
    return found == ids.end() ? -1 : found->second;
}

// Linux XP2 RVA 0x2d8b6b0
BaseHandler* Manager::GetHandlerFromHash(Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2d8b6e0
const BaseHandler* Manager::GetHandlerFromHash(Hash hash) const {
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

namespace {
struct Unbound final : BaseHandler {
    using BaseHandler::BaseHandler;
    [[noreturn]] void Missing() const {
        throw std::logic_error("unbound unit command at runtime ID " + std::to_string(runtime_id));
    }
    bool CanStart(const Actor&, const Command&, bool, Values*) override { Missing(); }
    bool GetResults(const Actor&, const Command&, bool, Values*) override { Missing(); }
    void Start(Actor&, const Command&) override { Missing(); }
    std::shared_ptr<Parameters> MakeParameters() const override { Missing(); }
};
}

bool Manager::RegisterBound(Hash hash, bool expansion) {
    if (auto* state = worlds.dismissal) {
        switch (hash) {
        case dismissal_commands::delete_unit: dismissal_commands::Delete::Register(*this, *state); return true;
        case dismissal_commands::unlevy: dismissal_commands::Unlevy::Register(*this, *state); return true;
        }
    }
    if (auto* state = worlds.formation) {
        using namespace formation_commands;
        switch (hash) {
        case enter: EnterFormation::Register(*this, *state); return true;
        case exit_formation: ExitFormation::Register(*this, *state); return true;
        case form_corps: FormCorps::Register(*this, *state); return true;
        case form_army: FormArmy::Register(*this, *state); return true;
        }
    }
    if (worlds.great_people && hash == great_people::activate_great_person) {
        great_people::ActivateGreatPerson::Register(*this, *worlds.great_people);
        return true;
    }
    if (auto* state = worlds.production) {
        using namespace production_commands;
        switch (hash) {
        case district:
            if (expansion) XP2DistrictProduction::Register(*this, *state);
            else production_commands::DistrictProduction::Register(*this, *state);
            return true;
        case building: production_commands::BuildingProduction::Register(*this, *state); return true;
        case wonder: WonderProduction::Register(*this, *state); return true;
        case harvest_wonder: HarvestWonder::Register(*this, *state); return true;
        case project: production_commands::ProjectProduction::Register(*this, *state); return true;
        }
    }
    if (hash == priority_target) {
        PriorityTarget::Register(*this);
        return true;
    }
    if (auto* state = worlds.relocation) {
        using namespace relocation_commands;
        if (&state->registry != this) throw std::invalid_argument("relocation registry mismatch");
        switch (hash) {
        case airlift: Airlift::Register(*this, *state); return true;
        case jump: Jump::Register(*this, *state); return true;
        case paradrop: Paradrop::Register(*this, *state); return true;
        }
    }
    if (auto* rules = worlds.religious) {
        using namespace religious_actions;
        if (&rules->commands != this) throw std::invalid_argument("religious command registry mismatch");
        if (hash == condemn) {
            if (expansion) XP2CondemnHeretic::Register(*rules);
            else CondemnHeretic::Register(*rules);
            return true;
        }
        if (hash == dissent) {
            SpreadDissent::Register(*rules);
            return true;
        }
    }
    if (worlds.trade && expansion && hash == trade_operations::plunder_route) {
        trade_operations::XP2PlunderTradeRoute::Register(*this, *worlds.trade);
        return true;
    }
    return false;
}

void Manager::RegisterExternal(Hash hash, bool expansion) {
    auto handler = factory ? factory(hash, expansion) : nullptr;
    if (!handler && RegisterBound(hash, expansion)) return;
    if (!handler && hash == upgrade) {
        if (expansion) handler = XP2Upgrade::Create();
        else handler = Upgrade::Create();
    }
    if (!handler && clans && hash == raid_clan) handler = RaidClan::Create(*clans);
    if (!handler && clans && hash == disperse_clan) handler = DisperseClan::Create(*clans);
    if (!handler) handler = std::make_unique<Unbound>(hash);
    if (handler->GetHash() != hash) throw std::invalid_argument("unit command factory hash mismatch");
    Register(std::move(handler));
}

// Linux XP2 RVA 0x2d7bed0
void Manager::RegisterCommands() {
    Register(std::make_unique<Wake>());
    Register(std::make_unique<Cancel>());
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
    Register(std::make_unique<Promote>());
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
    RegisterExternal(priority_target);
    RegisterExternal(0xb45e3413); // SpreadDissent
    RegisterExternal(0xdc60e164, true); // XP2 CondemnHeretic
    RegisterExternal(0xb8e60f7f, true); // XP2 DistrictProduction
    RegisterExternal(0xad2ecad4, true); // XP2 NameUnit
    RegisterExternal(0x5ea751e8, true); // XP2 PlunderTradeRoute
}

// Linux XP2 RVA 0x2d917b0
void Manager::RegisterUpgrade() { RegisterExternal(upgrade); }

// Linux XP2 RVA 0x2d90480
void Manager::RegisterRaidClan() { RegisterExternal(raid_clan); }

// Linux XP2 RVA 0x2d7fca0
void Manager::RegisterDisperseClan() { RegisterExternal(disperse_clan); }

// Called at the end of XP2 InitializeComponents, after the component pass.
// Linux XP2 RVA 0x2d94120
void Manager::RegisterXP2Upgrade() { RegisterExternal(upgrade, true); }

// Linux XP2 RVA 0x2d8b590
void Manager::Initialize() {
    Uninitialize();
    handlers.reserve(16);
    RegisterCommands();
}

// Linux XP2 RVA 0x2d7e870
std::shared_ptr<Parameters> BaseHandler::MakeParameters() const { return {}; }

// Linux XP2 RVA 0x2d7e7a0
bool BaseHandler::MakeRequest(const Values& values, Request& out) const {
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

// Linux XP2 RVA 0x2d8ba30
bool Manager::MakeRequest(Hash hash, const Values& values, Request& out) const {
    out.runtime_id = GetHandlerIDFromHash(hash);
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    return handler && handler->MakeRequest(values, out);
}

// Linux XP2 RVA 0x2d8ba80
bool Manager::MakeParameters(Request& out) const {
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    if (!handler) return false;
    out.parameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x2d7d200
bool BaseHandler::GetResults(const Actor&, const Command&, bool, Values*) { return false; }

// Linux XP2 RVA 0x2d7e730
void BaseHandler::Start(Actor& actor, const Command&) {
    const auto local = actor.turns ? actor.turns->local_player : actor.operations.context.local_player;
    if (actor.unit.owner == local) actor.operations.Send({command_started, GetHash()});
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

// Linux XP2 RVA 0x2d8b7b0
bool Manager::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!eligible(actor, preview)) return false;
    auto* handler = GetHandler(command.runtime_id);
    if (!handler) throw std::invalid_argument("CanStart requires a registered unit command");
    return handler->CanStart(actor, command, preview, results);
}

// Linux XP2 RVA 0x2d8b8d0
bool Manager::GetResults(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!eligible(actor, preview)) return false;
    auto* handler = GetHandler(command.runtime_id);
    if (!handler) throw std::invalid_argument("GetResults requires a registered unit command");
    return handler->GetResults(actor, command, preview, results);
}

// Linux XP2 RVA 0x2d8b770
void Manager::Start(Actor& actor, const Request& request) {
    if (auto* handler = GetHandler(request.runtime_id)) handler->Start(actor, request);
}

// Linux XP2 RVA 0x2d8b9f0
void Manager::Execute(Actor& actor, const Request& request) {
    if (CanStart(actor, request, false, nullptr)) Start(actor, request);
}

// Linux XP2 RVA 0x2d8bb00
bool Manager::HoldCycling(const Actor& actor) {
    for (const auto& handler : handlers) {
        const auto def = hold_cycling.find(handler->GetHash());
        if (def == hold_cycling.end() || !def->second) continue;
        Command command;
        Values results;
        command.runtime_id = GetHandlerIDFromHash(handler->GetHash());
        if (CanStart(actor, command, false, &results)) return true;
    }
    return false;
}

// ClansManager calls vtable slots 0x50 and 0x60. Its own final check
// precedes Start, so Execute would validate the selected order twice.
void Manager::Bind(ClanEntry& entry, std::function<Actor(TurnUnit&)> resolve) {
    entry.command_index = [this](Hash hash) { return GetHandlerIDFromHash(hash); };
    entry.can_start = [this, resolve](TurnUnit& unit, Int id) {
        Request request;
        request.runtime_id = id;
        return CanStart(resolve(unit), request);
    };
    entry.execute = [this, resolve](TurnUnit& unit, Int id) {
        Request request;
        request.runtime_id = id;
        auto actor = resolve(unit);
        Start(actor, request);
    };
}

// Linux XP2 RVA 0x2d8ead0
PriorityTarget::PriorityTarget(ranged_operations::World* state) : BaseHandler(priority_target), world(state) {}

// Linux XP2 RVA 0x2d8ea90
std::unique_ptr<PriorityTarget> PriorityTarget::Create(ranged_operations::World* state) {
    return std::make_unique<PriorityTarget>(state);
}

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register(Manager& manager) {
    manager.Register(Create(manager.worlds.ranged));
}

// Linux XP2 RVA 0x2d8f0d0
Request PriorityTarget::MakeRequest(const Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(priority_target);
    return request;
}

// Linux XP2 RVA 0x2d8f120
std::shared_ptr<Parameters> PriorityTarget::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d8f3d0
const PriorityTarget::Location* PriorityTarget::GetParameters(const std::shared_ptr<Parameters>& params) {
    return static_cast<const Location*>(params.get());
}

namespace {
bool in_range(const Map& map, PlotCoord from, PlotCoord target, Int range) {
    return Map::GetPlotDistance(from, target, map.GetGridWidth(), map.GetGridHeight(),
                                map.IsWrapX(), map.IsWrapY()) <= range;
}
}

// Linux XP2 RVA 0x2d8f2a0
void PriorityTarget::VisitNeighbor(const ranged_operations::Actor& a, PlotCoord origin, Int range,
                                   const Map::Plot& plot, Targets& out) const {
    if (!world) throw std::logic_error("Priority Target requires ranged combat bindings");
    const auto owner = a.orders.unit.owner;
    const auto target = plot.location;
    if (!world->sight.visibility.GetVisibility(owner).IsVisible(target) ||
        (range <= 2 && !world->sight.CanSeePlot(&a.xp.state.unit, owner, range, origin, target)) ||
        !in_range(world->placement(a).map, origin, target, range)) return;
    out.plots.push_back(plot.index);
    const bool legal = world->TestPriorityTargetAttackInto(a, target);
    out.types.push_back(legal ? 0x34fec04d : 0);
    out.any |= legal;
}

// Linux XP2 RVA 0x2d8eaf0
bool PriorityTarget::CanStart(const Actor& actor, const Command& command, bool preview, Values* out) {
    if (!world) throw std::logic_error("Priority Target requires ranged combat bindings");
    const auto& manager = actor.operations;
    const auto& unit = manager.unit;
    if (!unit.formation || !manager.formation || unit.GetMovesRemaining() <= 0) return false;
    const auto& a = world->actor(unit);
    if ((!a.GetCanAttackAfterMoving() && unit.HasMoved()) ||
        (unit.domain == 2 && unit.embarked && !ranged_operations::CanFightWhileEmbarked(unit)) ||
        !ranged_operations::CanBypassCombatUnits(unit) ||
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
        return in_range(rules.map, origin, target, range) &&
               world->sight.visibility.GetVisibility(unit.owner).GetRevealedState(target) ==
                   visibility::State::visible &&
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
void PriorityTarget::Start(Actor& actor, const Command& command) {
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
Upgrade::Upgrade() : BaseHandler(upgrade) {}

// Linux XP2 RVA 0x2d91830
std::unique_ptr<Upgrade> Upgrade::Create() {
    return std::make_unique<Upgrade>();
}

// Linux XP2 RVA 0x2d94210
XP2Upgrade::XP2Upgrade() : Upgrade() {}

// Linux XP2 RVA 0x2d941a0
std::unique_ptr<XP2Upgrade> XP2Upgrade::Create() {
    return std::make_unique<XP2Upgrade>();
}

// Linux XP2 RVA 0x2d91870
Int Upgrade::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(upgrade);
}

// Linux XP2 RVA 0x2d92030
Upgrade::Location& Upgrade::EditParameters(const std::shared_ptr<Parameters>& parameters) {
    return static_cast<Location&>(*parameters);
}

// Linux XP2 RVA 0x281acb0
void Upgrade::Location::SetAsLocation(PlotCoord location) {
    target = location;
}

bool Upgrade::Location::Read(const Values& values) {
    const unit_operations::Arguments args(values.scalars.begin(), values.scalars.end());
    return unit_operations::SingleLocation::Read(args, unit_operations::key::x, unit_operations::key::y, target);
}

// Linux XP2 RVA 0x2d91fa0
std::shared_ptr<Parameters> Upgrade::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d91f10
bool Upgrade::MakeRequests(const Manager& manager, PlotCoord location, Request& request) {
    request.runtime_id = GetCommandType(manager);
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    EditParameters(request.parameters).SetAsLocation(location);
    return true;
}

namespace {
unit_upgrade::Manager& upgrades(const Actor& actor) {
    if (!actor.upgrades) throw std::logic_error("missing upgrade rules");
    return *actor.upgrades;
}

TurnUnit turn_unit(const Actor& actor) {
    auto& unit = actor.unit;
    return {actor.operations.unit, unit.health, unit.operations, {}, nullptr,
            unit.operations.location, unit.type, -1, human_owner(actor)};
}
}

bool Upgrade::CanStart(const Actor& actor, const Command&, bool preview, Values*) {
    return upgrades(actor).CanStart(&actor.unit, preview);
}

void Upgrade::Start(Actor& actor, const Command& cmd) {
    auto& rules = upgrades(actor);
    if (rules.Start(actor.unit) && !rules.base_start) BaseHandler::Start(actor, cmd);
}

void XP2Upgrade::Start(Actor& actor, const Command& cmd) {
    auto& rules = upgrades(actor);
    if (rules.StartXP2(actor.unit) && !rules.base_start) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d90570
RaidClan::RaidClan(ClanDispersal& rules)
    : BaseHandler(raid_clan), clans(rules), camp(rules.rules.world.GetBarbarianCampImprovement()) {}

// Linux XP2 RVA 0x2d90500
std::unique_ptr<RaidClan> RaidClan::Create(ClanDispersal& rules) {
    return std::make_unique<RaidClan>(rules);
}

bool RaidClan::CanStart(const Actor& actor, const Command&, bool preview, Values*) {
    return clans.rules.CanStartRaid(turn_unit(actor), preview, camp);
}

void RaidClan::Start(Actor& actor, const Command& cmd) {
    auto unit = turn_unit(actor);
    if (clans.rules.StartRaid(&unit) && !clans.rules.base_start) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7fd90
DisperseClan::DisperseClan(ClanDispersal& rules)
    : BaseHandler(disperse_clan), clans(rules), camp(rules.rules.world.GetBarbarianCampImprovement()),
      xp(rules.GetDispersalXPReward()) {}

// Linux XP2 RVA 0x2d7fd20
std::unique_ptr<DisperseClan> DisperseClan::Create(ClanDispersal& rules) {
    return std::make_unique<DisperseClan>(rules);
}

bool DisperseClan::CanStart(const Actor& actor, const Command&, bool, Values*) {
    return clans.CanStart(actor.unit, camp);
}

void DisperseClan::Start(Actor& actor, const Command& cmd) {
    if (clans.Start(&actor.unit) && !clans.base_start) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d92120
Wake::Wake() : BaseHandler(wake) {}

// Linux XP2 RVA 0x2d92140
bool Wake::CanStart(const Actor& actor, const Command&, bool, Values*) {
    const auto& manager = actor.operations;
    return manager.unit.activity != skip_turn::intercept && !actor.escaping_spy &&
        !manager.operations.IsAutomated() && fortify::IsWaiting(manager.unit);
}

// Linux XP2 RVA 0x2d92190
void Wake::Start(Actor& actor, const Command& cmd) {
    auto& manager = actor.operations;
    if (manager.operations.HasPendingOperations()) manager.Clear();
    manager.SetActivityType(skip_turn::awake);
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7f030
Cancel::Cancel() : BaseHandler(cancel) {}

// Linux XP2 RVA 0x2d7f050
bool Cancel::CanStart(const Actor& actor, const Command&, bool, Values*) {
    const auto& ops = actor.operations.operations;
    return !ops.IsAutomated() && ops.HasPendingOperations();
}

// Linux XP2 RVA 0x2d7f080
void Cancel::Start(Actor& actor, const Command& cmd) {
    actor.operations.Clear();
    BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d7f0c0
Request Cancel::MakeRequest(const Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(cancel);
    return request;
}

// Linux XP2 RVA 0x2d8faa0
Promote::Promote() : BaseHandler(promote) {}

// Storage is zero-filled by MakeParameters before construction.
// Linux XP2 RVA 0x2d90180
Promote::ClassParameters::ClassParameters() : promotion(0) {}

// Linux XP2 RVA 0x2d8fa50
bool Promote::ClassParameters::Read(const Values& values) {
    if (const auto i = values.scalars.find(0xc8b78a39); i != values.scalars.end())
        promotion = i->second;
    return true;
}

// Linux XP2 RVA 0x2d8ff70
std::shared_ptr<Parameters> Promote::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// Linux XP2 RVA 0x2d8fa80
Int Promote::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(promote);
}

// Linux XP2 RVA 0x2d8fef0
bool Promote::MakeRequests(const Manager& manager, Int promotion, Request& request) {
    request.runtime_id = manager.GetHandlerIDFromHash(promote);
    if (!manager.MakeParameters(request) || !request.parameters)
        throw std::logic_error("missing Promote registration");
    EditParameters(request.parameters)->promotion = promotion;
    return true;
}

namespace {
Promotions& promotions(const Actor& actor) {
    if (!actor.promotions) throw std::logic_error("missing promotion bindings");
    return *actor.promotions;
}

bool choices(const UnitExperience& xp, const Command& cmd, Values* results) {
    if (!results) {
        if (!cmd.parameters) return false;
        const auto id = Promote::GetParameters(cmd.parameters)->promotion;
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

// Linux XP2 RVA 0x2d8fac0
bool Promote::CanStart(const Actor& actor, const Command& cmd, bool, Values* results) {
    const auto& xp = promotions(actor).xp;
    return actor.operations.unit.CanMove() && xp.can_promote &&
        !actor.operations.operations.HasPendingOperations() && choices(xp, cmd, results);
}

// Linux XP2 RVA 0x2d8fc70
bool Promote::GetResults(const Actor& actor, const Command& cmd, bool, Values* results) {
    const auto xp = promotions(actor).xp;
    return choices(xp, cmd, results);
}

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(std::optional<bool> no_finish_moves) {
    enabled = no_finish_moves.value_or(false);
    return true;
}

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(UnitExperience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(UnitExperience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x235a920
bool AdjustUnitPromoteNoFinishMoves::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2d90160
bool Promotions::GetPromoteNoFinishMoves() const { return xp.no_finish_moves > 0; }

// Linux XP2 RVA 0x2c184c0
void Promotions::Promote(const Actor& actor, Int promotion) {
    if (!xp.can_promote) return;
    auto& unit = xp.unit;
    if (promotion != -1 && xp.CanEarnPromotion(promotion, false)) {
        xp.SetPromotion(promotion);
        if (fortify::IsCombat(actor.operations.unit))
            unit.health.ChangeDamage(static_cast<Int>(0u - static_cast<Hash>(heal_amount)), health_effects);
        xp.level = static_cast<Int>(static_cast<Hash>(xp.level) + 1);
        xp.can_promote = false;
        if (xp.player.types[unit.type].random_choices > 0)
            xp.player.SetPromotionSelected(unit.id, promotion, true);
        xp.notify_needed = false;
        if (human_owner(actor) && find_notification) {
            if (auto* notice = find_notification(unit.owner))
                unit_lifetime::RemovePromotableUnit(*notice, unit_lifetime::GetComponentID(unit));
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

// Linux XP2 RVA 0x2d8fe30
void Promote::Start(Actor& actor, const Command& cmd) {
    if (!cmd.parameters) throw std::invalid_argument("Promote requires a promotion");
    const auto id = GetParameters(cmd.parameters)->promotion;
    auto& manager = actor.operations;
    manager.Send({command_started, GetHash(), id});
    auto& state = promotions(actor);
    state.Promote(actor, id);
    if (!state.GetPromoteNoFinishMoves()) {
        if (!manager.moves) throw std::logic_error("Promote requires movement services");
        manager.moves->player.FinishUnitMoves(actor.unit.id, manager.moves->reports);
    }
}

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
void UnitCommand::Init(Int player, movement::Id id, const Request& order) {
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
void UnitCommand::Execute(const Cache& cache) const {
    if (Hash(owner) >= 64) return;
    auto* actor = cache.find(owner, unit);
    if (!actor || !cache.registry.CanStart(*actor, request)) return;
    auto& effects = actor->operations.effects;
    cache.registry.Start(*actor, request);
    effects.UpdateEndTurnBlockingState(owner);
}

// Linux XP2 RVA 0x2806280
bool Cache::CanStartCommand(Int owner, movement::Id unit, Hash hash, const Values& values,
                            bool preview, Values* results) const {
    if (Hash(owner) >= 64) return false;
    if (lock) lock(true);
    struct Unlock {
        const std::function<void(bool)>& lock;
        ~Unlock() { if (lock) lock(false); }
    } guard{lock};
    const auto* actor = find(owner, unit);
    Request request;
    return actor && registry.MakeRequest(hash, values, request) &&
           registry.CanStart(*actor, request, preview, results);
}

// Linux XP2 RVA 0x2806380
bool Cache::GetCommandResults(Int owner, movement::Id unit, Hash hash, const Values& values,
                              bool preview, Values* results) const {
    if (Hash(owner) >= 64) return false;
    const auto* actor = find(owner, unit);
    Request request;
    return actor && registry.MakeRequest(hash, values, request) &&
           registry.GetResults(*actor, request, preview, results);
}

// Linux XP2 RVA 0x2806550
void Cache::RequestCommand(Int owner, movement::Id unit, Hash hash, const Values& values) const {
    if (Hash(owner) >= 64 || !cached_turn_active(owner)) return;
    Request request;
    if (!registry.MakeRequest(hash, values, request)) return;
    UnitCommand message;
    message.Init(owner, unit, request);
    broadcast(message);
}

// Linux XP2 RVA 0x2806630
void Cache::RequestCommandImmediate(Int owner, movement::Id unit, Hash hash, const Values& values) const {
    if (Hash(owner) >= 64 || !live_turn_active(owner)) return;
    auto* actor = find(owner, unit);
    Request request;
    if (actor && registry.MakeRequest(hash, values, request) && registry.CanStart(*actor, request))
        registry.Start(*actor, request);
}

// Linux XP2 RVA 0x2c93ea0
bool UnitCommands::CanStart(Int owner, movement::Id unit, Hash hash, const Values& values,
                            bool preview, Values* results) const {
    return cache.CanStartCommand(owner, unit, hash, values, preview, results);
}

// Linux XP2 RVA 0x2c93ec0
void UnitCommands::Request(Int owner, movement::Id unit, Hash hash, const Values& values) const {
    cache.RequestCommand(owner, unit, hash, values);
}

namespace wire = message_stream;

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
void Codec::WritePromote(std::ostream& out, const Promote::ClassParameters& params) const {
    wire::Write(out, Int{1});
    wire::Write(out, params.modifiers);
    WritePromotion(out, params.promotion);
}

// Linux XP2 RVA 0x2d8fa10
void Codec::ReadPromote(std::istream& in, Promote::ClassParameters& params) const {
    Int version;
    wire::Read(in, version);
    wire::Read(in, params.modifiers);
    params.promotion = ReadPromotion(in);
}

// Linux XP2 RVA 0x2c9adc0
void Codec::WriteUnitID(std::ostream& out, const NotificationTarget& target) {
    wire::Write(out, target.owner);
    wire::Write(out, target.type);
    wire::Write(out, target.id);
}

// Linux XP2 RVA 0x2c9ae20
void Codec::ReadUnitID(std::istream& in, NotificationTarget& target) {
    NotificationTarget next;
    wire::Read(in, next.owner);
    wire::Read(in, next.type);
    wire::Read(in, next.id);
    target = next;
}

// Linux XP2 RVA 0x2d51e50
void Codec::WriteUnit(std::ostream& out, const NotificationTarget& target, Int modifiers) {
    wire::Write(out, Int{1});
    WriteUnitID(out, target);
    wire::Write(out, modifiers);
}

// Linux XP2 RVA 0x2d51e90
void Codec::ReadUnit(std::istream& in, NotificationTarget& target, Int& modifiers) {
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

// Adapters preserve the handler's payload type and the caller's table of promotions.
void Promote::ClassParameters::WritePayload(std::ostream& out, const Codec& codec) const {
    codec.WritePromote(out, *this);
}

void Promote::ClassParameters::ReadPayload(std::istream& in, const Codec& codec) {
    codec.ReadPromote(in, *this);
}

void Upgrade::Location::WritePayload(std::ostream& out, const Codec& codec) const {
    codec.WriteLocation(out, target, modifiers);
}

void Upgrade::Location::ReadPayload(std::istream& in, const Codec& codec) {
    codec.ReadLocation(in, target, modifiers);
}

// Linux XP2 RVA 0x2d28530
std::ostream& Codec::WriteRequest(std::ostream& out, const Request& order) const {
    WriteType(out, order.runtime_id);
    wire::Write(out, order.flags);
    if (order.parameters) order.parameters->WritePayload(out, *this);
    return out;
}

// Linux XP2 RVA 0x2d28570
std::istream& Codec::ReadRequest(std::istream& in, Request& order) const {
    order.runtime_id = ReadType(in);
    wire::Read(in, order.flags);
    registry.MakeParameters(order);
    // A missing slot leaves an existing payload in place. XP2 still reads it.
    if (order.parameters) order.parameters->ReadPayload(in, *this);
    return in;
}

// Linux XP2 RVA 0x2d28710
void Codec::PutInBufferBody(std::ostream& out, const UnitCommand& message) const {
    wire::Write(out, NotificationTarget{static_cast<std::int16_t>(message.owner),
                                        message.component_type, message.unit});
    WriteRequest(out, message.request);
}

// Linux XP2 RVA 0x2d28740
void Codec::SetFromBufferBody(std::istream& in, UnitCommand& message) const {
    NotificationTarget target;
    wire::Read(in, target);
    message.owner = target.owner;
    message.component_type = target.type;
    message.unit = target.id;
    ReadRequest(in, message.request);
}

} // namespace c6::unit_commands

namespace c6 {

// Linux XP2 RVA 0x2d900c0
const unit_commands::Promote::ClassParameters* unit_commands::Promote::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const unit_commands::Promote::ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d90170
unit_commands::Promote::ClassParameters* unit_commands::Promote::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<unit_commands::Promote::ClassParameters*>(parameters.get());
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Manager
// XP2 pending 0x2805fd0
const GameCore::Cache::Unit::Instance * c6::unit_commands::Cache::GetUnit(const GameCore::Player::ComponentID & kUnitID) {
    throw "TODO: reconstruct 0x2805fd0";
}
// XP2 pending 0x2806470
Localization::String c6::unit_commands::Cache::GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x2806470";
}
// XP2 pending 0x2806730
void c6::unit_commands::Cache::GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & OutAbilitySummaries) {
    throw "TODO: reconstruct 0x2806730";
}
// XP2 pending 0x28068c0
const char * c6::unit_commands::Cache::GetTypeName(GameCore::UnitTypes eType) {
    throw "TODO: reconstruct 0x28068c0";
}
// XP2 pending 0x28068d0
int c6::unit_commands::Cache::GetQueuedDestination(const GameCore::Player::ComponentID & kUnit) {
    throw "TODO: reconstruct 0x28068d0";
}
// XP2 pending 0x28069e0
bool c6::unit_commands::Cache::GetMoveToPath(const GameCore::Player::ComponentID & kUnit, uint nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles) {
    throw "TODO: reconstruct 0x28069e0";
}
// XP2 pending 0x2806ee0
bool c6::unit_commands::Cache::GetReachableZonesOfControl(const GameCore::Player::ComponentID & kUnit, GameCore::Cache::Unit::PlotList & hexList, bool bOnlyVisible) {
    throw "TODO: reconstruct 0x2806ee0";
}
// XP2 pending 0x2807220
bool c6::unit_commands::Cache::GetReachableMovement(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList) {
    throw "TODO: reconstruct 0x2807220";
}
// XP2 pending 0x28073b0
bool c6::unit_commands::Cache::GetReachableTargets(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList, const GameCore::Cache::Unit::CombatTypesArray * pkExcludeCombatTypes, const GameCore::Cache::Unit::CombatTypesArray * pkIncludeCombatTypes) {
    throw "TODO: reconstruct 0x28073b0";
}
// XP2 pending 0x2807680
GameCore::FixedPoint c6::unit_commands::Cache::GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x2807680";
}
// XP2 pending 0x2807700
int c6::unit_commands::Cache::GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x2807700";
}
// XP2 pending 0x2807760
Localization::String c6::unit_commands::Cache::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x2807760";
}
// XP2 pending 0x28077d0
Localization::String c6::unit_commands::Cache::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x28077d0";
}
// XP2 pending 0x2807890
int c6::unit_commands::Cache::GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2807890";
}
// XP2 pending 0x2807920
int c6::unit_commands::Cache::GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2807920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::UnitCommands
// XP2 pending 0x2c93e00
c6::unit_commands::UnitCommands::UnitCommands() {
    throw "TODO: reconstruct 0x2c93e00";
}
// XP2 pending 0x2c93e20
c6::unit_commands::UnitCommands::~UnitCommands() {
    throw "TODO: reconstruct 0x2c93e20";
}
// XP2 pending 0x2c93e30
void * c6::unit_commands::UnitCommands::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c93e30";
}
// XP2 pending 0x2c93e90
void c6::unit_commands::UnitCommands::Destroy() {
    throw "TODO: reconstruct 0x2c93e90";
}
// XP2 pending 0x2c93f10
unsigned int c6::unit_commands::UnitCommands::IncrementReference() {
    throw "TODO: reconstruct 0x2c93f10";
}
// XP2 pending 0x2c93f20
unsigned int c6::unit_commands::UnitCommands::DecrementReference() {
    throw "TODO: reconstruct 0x2c93f20";
}
// XP2 pending 0x2c93de0
void c6::unit_commands::UnitCommands::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c93de0";
}
// XP2 pending 0x2c93df0
void * c6::unit_commands::UnitCommands::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c93df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::UnitCommand
// XP2 pending 0x2807a00
c6::unit_commands::UnitCommand::~UnitCommand() {
    throw "TODO: reconstruct 0x2807a00";
}
// XP2 pending 0x2d287e0
c6::unit_commands::UnitCommand::~UnitCommand() {
    throw "TODO: reconstruct 0x2d287e0";
}
// XP2 pending 0x2d28770
void c6::unit_commands::UnitCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d28770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::BaseHandler
// XP2 pending 0x2d7d0c0
c6::unit_commands::BaseHandler::BaseHandler() {
    throw "TODO: reconstruct 0x2d7d0c0";
}
// XP2 pending 0x2d7d1c0
c6::unit_commands::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x2d7d1c0";
}
// XP2 pending 0x2d7e940
c6::unit_commands::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x2d7e940";
}
// XP2 pending 0x2d7e880
Localization::String c6::unit_commands::BaseHandler::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2d7e880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Cancel
// XP2 pending 0x2d7f110
c6::unit_commands::Cancel::~Cancel() {
    throw "TODO: reconstruct 0x2d7f110";
}
// XP2 pending 0x2d7ef70
void c6::unit_commands::Cancel::Register() {
    throw "TODO: reconstruct 0x2d7ef70";
}
// XP2 pending 0x2d7eff0
GameCore::Unit::Commands::Cancel * c6::unit_commands::Cancel::Create() {
    throw "TODO: reconstruct 0x2d7eff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Command
// XP2 pending 0x20216d0
c6::unit_commands::Command::~Command() {
    throw "TODO: reconstruct 0x20216d0";
}
// XP2 pending 0x2140350
c6::unit_commands::Command::Command(GameCore::Unit::Commands::Command &&) {
    throw "TODO: reconstruct 0x2140350";
}
// XP2 pending 0x21403f0
c6::unit_commands::Command::Command(const GameCore::Unit::Commands::Command &) {
    throw "TODO: reconstruct 0x21403f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Manager
// XP2 pending 0x2d7bfb0
c6::unit_commands::Manager::Manager() {
    throw "TODO: reconstruct 0x2d7bfb0";
}
// XP2 pending 0x2d8b3c0
const GameCore::Unit::Commands::Manager & c6::unit_commands::Manager::Get() {
    throw "TODO: reconstruct 0x2d8b3c0";
}
// XP2 pending 0x2d8b3e0
GameCore::Unit::Commands::Manager & c6::unit_commands::Manager::Edit() {
    throw "TODO: reconstruct 0x2d8b3e0";
}
// XP2 pending 0x2d8b400
void c6::unit_commands::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2d8b400";
}
// XP2 pending 0x2d8b480
GameCore::Unit::Commands::Manager * c6::unit_commands::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2d8b480";
}
// XP2 pending 0x2d8b510
c6::unit_commands::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d8b510";
}
// XP2 pending 0x2d8b570
c6::unit_commands::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d8b570";
}
// XP2 pending 0x2d8b5d0
void c6::unit_commands::Manager::Reset() {
    throw "TODO: reconstruct 0x2d8b5d0";
}
// XP2 pending 0x2d8b5e0
void c6::unit_commands::Manager::RegisterCommands() {
    throw "TODO: reconstruct 0x2d8b5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PriorityTarget
// XP2 pending 0x2d8f3e0
c6::unit_commands::PriorityTarget::~PriorityTarget() {
    throw "TODO: reconstruct 0x2d8f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote
// XP2 pending 0x2d90230
c6::unit_commands::Promote::~Promote() {
    throw "TODO: reconstruct 0x2d90230";
}
// XP2 pending 0x2d8f910
void c6::unit_commands::Promote::Register() {
    throw "TODO: reconstruct 0x2d8f910";
}
// XP2 pending 0x2d8f990
GameCore::Unit::Commands::Promote * c6::unit_commands::Promote::Create() {
    throw "TODO: reconstruct 0x2d8f990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Promote::ClassParameters
// XP2 pending 0x2d90210
c6::unit_commands::Promote::ClassParameters::~ClassParameters() {
    throw "TODO: reconstruct 0x2d90210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Request
// XP2 pending 0x2140310
c6::unit_commands::Request::Request(GameCore::Unit::Commands::Request &&) {
    throw "TODO: reconstruct 0x2140310";
}
// XP2 pending 0x21403b0
c6::unit_commands::Request::Request(const GameCore::Unit::Commands::Request &) {
    throw "TODO: reconstruct 0x21403b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Upgrade
// XP2 pending 0x2d92040
c6::unit_commands::Upgrade::~Upgrade() {
    throw "TODO: reconstruct 0x2d92040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Wake
// XP2 pending 0x2d921f0
c6::unit_commands::Wake::~Wake() {
    throw "TODO: reconstruct 0x2d921f0";
}
// XP2 pending 0x2d92060
void c6::unit_commands::Wake::Register() {
    throw "TODO: reconstruct 0x2d92060";
}
// XP2 pending 0x2d920e0
GameCore::Unit::Commands::Wake * c6::unit_commands::Wake::Create() {
    throw "TODO: reconstruct 0x2d920e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::Upgrade
// XP2 pending 0x2d94a70
c6::unit_commands::XP2Upgrade::~XP2Upgrade() {
    throw "TODO: reconstruct 0x2d94a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Unit::Commands::Manager
// XP2 pending 0x2d7c030
c6::unit_commands::Manager::~Manager() {
    throw "TODO: reconstruct 0x2d7c030";
}
// XP2 pending 0x2d7be40
GameCore::XP2::Unit::Commands::Manager * c6::unit_commands::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2d7be40";
}
// XP2 pending 0x2d7beb0
c6::unit_commands::Manager::Manager() {
    throw "TODO: reconstruct 0x2d7beb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPromoteNoFinishMoves
// XP2 pending 0x2433570
c6::unit_commands::AdjustUnitPromoteNoFinishMoves::~AdjustUnitPromoteNoFinishMoves() {
    throw "TODO: reconstruct 0x2433570";
}
// XP2 pending 0x24c5f50
c6::unit_commands::AdjustUnitPromoteNoFinishMoves::AdjustUnitPromoteNoFinishMoves() {
    throw "TODO: reconstruct 0x24c5f50";
}
// XP2 pending 0x235a840
const char * c6::unit_commands::AdjustUnitPromoteNoFinishMoves::GetTypeName() {
    throw "TODO: reconstruct 0x235a840";
}
// XP2 pending 0x235a850
void c6::unit_commands::AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235a850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::DisperseClan
// XP2 pending 0x2d80110
c6::unit_commands::DisperseClan::~DisperseClan() {
    throw "TODO: reconstruct 0x2d80110";
}
// XP2 pending 0x2d80040
Localization::String c6::unit_commands::DisperseClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2d80040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::RaidClan
// XP2 pending 0x2d90c90
c6::unit_commands::RaidClan::~RaidClan() {
    throw "TODO: reconstruct 0x2d90c90";
}
// XP2 pending 0x2d90b00
Localization::String c6::unit_commands::RaidClan::GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2d90b00";
}
#endif // XP2 scaffold
