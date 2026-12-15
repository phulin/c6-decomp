#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::TradeOperations {
namespace {

using commands::Actor;
using commands::Values;
using Parameters = GameCore::Unit::Operations::MakeTradeRoute::ClassParameters;

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) + b);
}

Int index(const GameCore::Map::IInstance& map, PlotCoord location) {
    const auto* plot = map.GetPlot(location);
    return plot ? plot->index : -1;
}

Trade::CityID city_at(const GameCore::Trade::Manager& game, PlotCoord location) {
    const auto plot = index(game.map, location);
    if (plot == -1) return Trade::no_city;
    const auto* city = game.CityTradeAt(plot);
    return city ? city->key : Trade::no_city;
}

GameCore::Unit::Trade& component(World& world, Trade::UnitID key) {
    auto* found = world.trade.players.at(key.owner).FindUnit(key);
    if (!found) throw std::logic_error("missing live unit trade component");
    return *found;
}

GameCore::Unit::Trade& current(World& world, const GameCore::Unit::Operations::Manager& actor) {
    auto& unit = component(world, {actor.context.owner, actor.context.unit_id});
    unit.plot = index(world.trade.map, actor.operations.location);
    unit.formation = actor.formation != nullptr;
    unit.can_move = actor.formation && actor.formation->formation.CanMove();
    return unit;
}

Trade::MakeTradeRoute route(const GameCore::Map::IInstance& map, const Parameters& params, Int turn) {
    return {index(map, params.AsLocation1()), index(map, params.AsLocation0()), turn};
}

void finish_unit(World& world, const GameCore::Unit::Operations::Manager& actor) {
    auto& grants = world.units.grants;
    grants.players.at(actor.context.owner).movement.FinishUnitMoves(actor.context.unit_id, grants.reports);
}

void start_route(World& world, const GameCore::Unit::Operations::MakeTradeRoute& handler, GameCore::Unit::Operations::Manager& actor,
                 const GameCore::Unit::Operations::Node& node, ops::StartData& data, bool xp2) {
    auto& game = world.trade;
    const auto* params = handler.GetParameters(node.parameters.get());
    if (!params) return;
    const auto from = city_at(game, actor.operations.location);
    const auto to = city_at(game, params->AsLocation0());
    if (from == Trade::no_city || to == Trade::no_city) return;

    game.StartRoute(current(world, actor), from, to, params->GetResource());
    // StartRoute's native interface returns void. Both reports and favor
    // follow even if the second admission check failed inside StartRoute.
    if (xp2) {
        const auto& target = game.players.at(to.owner);
        Int favor = target.GetAnyoneTradeToFavor();
        auto* components = world.units.grants.game.components;
        auto* manager = components ? components->ActiveManager() : nullptr;
        if (target.city_state && target.minor_bonus && *target.minor_bonus != -1) {
            const auto* sender = manager ? GameCore::Player::Congress::Get(*manager, from.owner) : nullptr;
            if (!sender) sender = &world.congress.players.at(from.owner);
            favor = add(favor, sender->GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(*target.minor_bonus)));
        }
        if (favor > 0) {
            auto* owner = manager ? GameCore::Player::Congress::Edit(*manager, actor.context.owner) : nullptr;
            if (!owner) owner = &world.congress.players.at(actor.context.owner);
            owner->ChangeDiplomaticFavor(favor, -1);
        }
    }
    actor.Send({ops::EventType::started, handler.GetHash(), 0});
    data.action = true;
}

const GameCore::Map::IInstance::Plot* actor_plot(const World& world, const Actor& actor) {
    const auto* map = world.units.grants.game.map;
    if (!map || !actor.operations.context.has_plot) return nullptr;
    return map->GetPlot(actor.operations.operations.location);
}

bool can_plunder(World& world, const Actor& actor, bool preview, Values* out, bool xp2) {
    const auto& op = actor.operations;
    const auto& unit = op.unit;
    if (op.operations.IsDelayedDeath() || (op.context.unit_human && unit.activity != ops::awake) ||
        !unit.CanMove() || !Fortify::IsCombat(unit) || unit.domain == 1 ||
        (unit.embarked && !(xp2 && unit.fight_while_embarked))) return false;
    const auto* plot = actor_plot(world, actor);
    if (!plot) return false;
    auto& grants = world.units.grants;
    const auto& list = grants.occupants.GetUnits(plot->location, 1);
    const Int owner = actor.unit.owner;
    if (std::ranges::none_of(list, [owner](GameCore::Player::ComponentID key) { return int(key.GetOwner()) != owner; })) return false;
    if (preview) return true;

    const Int domain = world.units.plots.at(plot->index).water ? 0 : 2;
    bool accepted = false, requires_war = false, immune = false;
    for (const auto& key : list) {
        auto* target = grants.players.at(int(key.GetOwner())).FindByID(key.GetID());
        if (!target || target->owner == owner) continue;
        if (xp2 && world.trade.players.at(int(key.GetOwner())).IsAnyonePlunder()) {
            accepted = true;
            continue;
        }
        const bool war = world.trade.players.at(owner).war.contains(int(key.GetOwner()));
        const auto& trader = component(world, {target->owner, target->id});
        const bool protected_here = trader.IsImmuneToPlunder(domain);
        if (war && !protected_here) accepted = true;
        else {
            requires_war |= !war;
            immune |= protected_here;
        }
    }
    if (!accepted && out) {
        if (requires_war) out->strings[failures].push_back("LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_REQUIRES_WAR_DECLARATION");
        if (immune) out->strings[failures].push_back("LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_BLOCKED_BY_IMMUNITY");
    }
    return accepted;
}

bool plunder(World& world, Actor& actor, bool xp2) {
    const auto* plot = actor_plot(world, actor);
    if (!plot) return false;
    const Int domain = world.units.plots.at(plot->index).water ? 0 : 2;
    auto& grants = world.units.grants;
    const auto& occupants = grants.occupants.GetUnits(plot->location, 1);
    // DelayedDestroy removes the target from the live layer immediately.
    const std::vector<GameCore::Player::ComponentID> list(occupants.begin(), occupants.end());
    const Int owner = actor.unit.owner;
    for (const auto& key : list) {
        auto* target = grants.players.at(int(key.GetOwner())).FindByID(key.GetID());
        if (!target || target->owner == owner) continue;
        const auto& player = world.trade.players.at(int(key.GetOwner()));
        const bool anyone = xp2 && player.IsAnyonePlunder();
        if (!anyone && !world.trade.players.at(owner).war.contains(int(key.GetOwner()))) continue;
        auto& trader = component(world, {target->owner, target->id});
        if (!anyone && trader.IsImmuneToPlunder(domain)) continue;
        trader.plot = index(world.trade.map, target->operations.location);
        world.trade.PlunderTrader({owner, actor.unit.id}, trader, owner);
        world.units.DelayedDestroy(target);
        trader.delayed_death = target->operations.IsDelayedDeath();
        trader.plot = index(world.trade.map, target->operations.location);
        if (anyone)
            world.congress.players.at(owner).ChangeDiplomaticFavor(player.GetAnyonePlunderFavor(), 7);
    }
    finish_unit(world, actor.operations);
    return true;
}

} // namespace

bool World::Register(Registry& registry, GameCore::XP2::Unit::Commands::Manager& commands) {
    trade.Bind(units);
    if (!trade.effects.placement) {
        trade.effects.placement = [this](GameCore::Unit::Trade& trader, Int destination, Int) {
            auto& grants = units.grants;
            auto& unit = grants.players.at(trader.key.owner).units.at(trader.key.id);
            grants.Set(unit, trade.map.GetPlotXY(destination), false);
            trader.plot = index(trade.map, unit.operations.location);
        };
    }
    if (!trade.effects.grant_yield) {
        trade.effects.grant_yield = [this](Int owner, Int yield, Int amount) {
            units.grants.GrantYield(owner, yield, amount, definitions.types);
        };
    }
    GameCore::Unit::Commands::XP2::PlunderTradeRoute::Register(commands, *this);
    return GameCore::Unit::Operations::XP2::MakeTradeRoute::Register(registry, *this);
}

// Linux XP2 RVA 0x29548f0
Int Resources::GetTypeIndex(Hash value) const {
    const auto& rows = definitions.resources;
    if (value < rows.size()) return static_cast<Int>(value);
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(rows, value, &GameCore::Definition::Resource::hash);
    return it == rows.end() ? -1 : static_cast<Int>(it - rows.begin());
}

Int Resources::GetIndex(Hash value) const { return GetTypeIndex(value); }

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da10d0
MakeTradeRoute::ClassParameters::ClassParameters(Simulation::TradeOperations::Resources rows) : resources(rows), attached(-1) {}

// Linux XP2 RVA 0x2da0580
bool MakeTradeRoute::ClassParameters::Read(const Simulation::UnitOperations::Arguments& args) {
    using namespace Simulation::UnitOperations;
    GameCore::SharedParameters::SingleLocation::Read(args, Simulation::UnitOperations::Key::x, Simulation::UnitOperations::Key::y, target);
    GameCore::SharedParameters::SingleLocation::Read(args, Simulation::TradeOperations::origin_x, Simulation::TradeOperations::origin_y, origin);
    const auto it = args.find(Simulation::TradeOperations::resource);
    attached = it == args.end() ? -1 : resources.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2da10a0
void MakeTradeRoute::ClassParameters::SetAsLocation0(Simulation::PlotCoord value) { target = value; }

// Linux XP2 RVA 0x2da10b0
void MakeTradeRoute::ClassParameters::SetAsLocation1(Simulation::PlotCoord value) { origin = value; }

// Linux XP2 RVA 0x281fc00
Simulation::PlotCoord MakeTradeRoute::ClassParameters::AsLocation0() const { return target; }

// Linux XP2 RVA 0x281fc10
Simulation::PlotCoord MakeTradeRoute::ClassParameters::AsLocation1() const { return origin; }

// Linux XP2 RVA 0x2da1090
Simulation::TradeOperations::Int MakeTradeRoute::ClassParameters::GetResource() const { return attached; }

// Linux XP2 RVA 0x2da10c0
void MakeTradeRoute::ClassParameters::SetResource(Simulation::TradeOperations::Int value) { attached = value; }

// Linux XP2 RVA 0x2da1040
Simulation::TradeOperations::Hash MakeTradeRoute::GetOperationHash() { return Simulation::TradeOperations::make_route; }

// Linux XP2 RVA 0x2da0490
Simulation::TradeOperations::Int MakeTradeRoute::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0670
MakeTradeRoute::MakeTradeRoute(Simulation::TradeOperations::World& state) : Simulation::UnitOperations::PreviewHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2da0450
std::unique_ptr<MakeTradeRoute> MakeTradeRoute::Create(Simulation::TradeOperations::World& state) {
    return std::make_unique<MakeTradeRoute>(state);
}

// Linux XP2 RVA 0x2da0420
bool MakeTradeRoute::Register(Simulation::UnitOperations::Registry& registry, Simulation::TradeOperations::World& state) {
    return registry.Register(Create(state));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6c70
Simulation::TradeOperations::Hash MakeTradeRoute::GetOperationHash() { return Simulation::TradeOperations::make_route; }

// Linux XP2 RVA 0x2dc69a0
Simulation::TradeOperations::Int MakeTradeRoute::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc69d0
MakeTradeRoute::MakeTradeRoute(Simulation::TradeOperations::World& state) : GameCore::Unit::Operations::MakeTradeRoute(state) {}

// Linux XP2 RVA 0x2dc6930
std::unique_ptr<MakeTradeRoute> MakeTradeRoute::Create(Simulation::TradeOperations::World& state) {
    return std::make_unique<MakeTradeRoute>(state);
}

// Linux XP2 RVA 0x2dc6900
bool MakeTradeRoute::Register(Simulation::UnitOperations::Registry& registry, Simulation::TradeOperations::World& state) {
    return registry.Register(Create(state));
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da0fc0
std::shared_ptr<Simulation::SkipTurn::Parameters> MakeTradeRoute::MakeParameters() const {
    return std::make_shared<ClassParameters>(Simulation::TradeOperations::Resources{world.definitions});
}

// Linux XP2 RVA 0x2da11c0
MakeTradeRoute::ClassParameters* MakeTradeRoute::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<ClassParameters*>(params);
}

// Linux XP2 RVA 0x2da11d0
const MakeTradeRoute::ClassParameters* MakeTradeRoute::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const ClassParameters*>(params);
}

// Linux XP2 RVA 0x2da0ec0
bool MakeTradeRoute::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord from, Simulation::PlotCoord to,
                                 Simulation::TradeOperations::Int resource, Simulation::SkipTurn::Request& out) {
    const auto* handler = dynamic_cast<const MakeTradeRoute*>(registry.GetHandlerFromHash(Simulation::TradeOperations::make_route));
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    auto& params = *handler->EditParameters(out.parameters.get());
    params.SetAsLocation0(to);
    params.SetAsLocation1(from);
    params.SetResource(resource);
    return true;
}

// Linux XP2 RVA 0x2da06a0
bool MakeTradeRoute::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& request,
                              std::optional<Simulation::PlotCoord>, bool visible_only, Simulation::UnitOperations::Results* out) const {
    const auto& grants = world.units.grants;
    const auto& ctx = actor.context;
    const auto type = grants.players.at(ctx.owner).units.at(ctx.unit_id).type;
    if (Simulation::TradeOperations::Hash(type) >= grants.types.size() || !grants.types[type].IsMakeTradeRoute()) return false;
    const auto* head = actor.operations.GetAt(0);
    if (head && head != &request && head->runtime_id == GetOperationType(ctx)) return false;
    if (!actor.unit.CanMove()) return false;
    if (visible_only) return true;
    auto& game = world.trade;
    const auto* params = GetParameters(request.parameters.get());
    if (params && params->target.IsValid()) {
        const auto from = Simulation::TradeOperations::city_at(game, actor.operations.location);
        const auto to = Simulation::TradeOperations::city_at(game, params->target);
        return from != Simulation::Trade::no_city && to != Simulation::Trade::no_city &&
               game.CanStartRouteWithResource(from, to, params->GetResource());
    }
    const GameCore::Unit::Trade query{{ctx.owner, ctx.unit_id}, Simulation::TradeOperations::index(game.map, actor.operations.location)};
    if (!out || (out->scalars.contains(Simulation::TradeOperations::result_mode) && out->scalars.at(Simulation::TradeOperations::result_mode) == 2))
        return game.FindPotentialRouteDestinations(query, nullptr);
    std::vector<Simulation::TradeOperations::Hash> plots;
    if (!game.FindPotentialRouteDestinations(query, &plots)) return false;
    if (!plots.empty()) out->arrays[Simulation::TradeOperations::targets].assign(plots.begin(), plots.end());
    return true;
}

// Linux XP2 RVA 0x2da0920
bool MakeTradeRoute::CanBeInterrupted() const { return false; }

// Linux XP2 RVA 0x2da0930
void MakeTradeRoute::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    Simulation::TradeOperations::start_route(world, *this, actor, node, data, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6a00
void MakeTradeRoute::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node, Simulation::SkipTurn::StartData& data) const {
    Simulation::TradeOperations::start_route(world, *this, actor, node, data, true);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Dispatch adapter for the existing trade implementation.
// Linux XP2 RVA 0x2da0ae0
bool MakeTradeRoute::Update(Manager& actor, const Node& node, Simulation::SkipTurn::ProcessingData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return false;
    auto& unit = Simulation::TradeOperations::current(world, actor);
    const auto order = Simulation::TradeOperations::route(world.trade.map, *params, node.push_turn);
    return order.Update(world.trade, unit, [&] {
        auto& grants = world.units.grants;
        auto& player = grants.players.at(unit.key.owner);
        actor.formation->location = actor.operations.location;
        player.movement.FinishFormationMoves(actor.unit.formation.value(), grants.reports);
    });
}

// Dispatch adapter for the existing trade implementation.
// Linux XP2 RVA 0x2da0c30
bool MakeTradeRoute::CheckComplete(Manager& actor, const Node& node,
                                   Simulation::SkipTurn::ProcessingData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) {
        data.done = true;
        return false;
    }
    return Simulation::TradeOperations::route(world.trade.map, *params, node.push_turn).CheckComplete(
        world.trade, Simulation::TradeOperations::current(world, actor), data.done);
}

// Linux XP2 RVA 0x2da0da0
bool MakeTradeRoute::Deactivate(Manager& actor, const Node& node) const {
    auto& game = world.trade;
    const auto* params = GetParameters(node.parameters.get());
    const Simulation::Trade::UnitID key{actor.context.owner, actor.context.unit_id};
    if (params) {
        const auto from = Simulation::TradeOperations::city_at(game, params->AsLocation1());
        const auto to = Simulation::TradeOperations::city_at(game, params->AsLocation0());
        if (from != Simulation::Trade::no_city && to != Simulation::Trade::no_city && game.HasOutgoingRoute(from, to, key)) {
            game.CancelRoute(from, to);
            if (actor.formation) actor.formation->location = actor.operations.location;
        }
    }
    Simulation::TradeOperations::finish_unit(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8e420
PlunderTradeRoute::PlunderTradeRoute(Simulation::TradeOperations::World& state) : BaseHandler(Simulation::TradeOperations::plunder_route), world(state) {}

// Linux XP2 RVA 0x2d8e3e0
std::unique_ptr<PlunderTradeRoute> PlunderTradeRoute::Create(Simulation::TradeOperations::World& state) {
    return std::make_unique<PlunderTradeRoute>(state);
}

// Linux XP2 RVA 0x2d8e360
void PlunderTradeRoute::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::TradeOperations::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8e9a0
Request PlunderTradeRoute::MakeRequest(const GameCore::XP2::Unit::Commands::Manager& manager) {
    Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(Simulation::TradeOperations::plunder_route);
    return request;
}

// Linux XP2 RVA 0x2d8e440
bool PlunderTradeRoute::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool preview, Simulation::UnitCommands::Values* out) {
    return Simulation::TradeOperations::can_plunder(world, actor, preview, out, false);
}

// Linux XP2 RVA 0x2d8e780
void PlunderTradeRoute::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) {
    if (Simulation::TradeOperations::plunder(world, actor, false)) BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93aa0
PlunderTradeRoute::PlunderTradeRoute(Simulation::TradeOperations::World& state) : GameCore::Unit::Commands::PlunderTradeRoute(state) {}

// Linux XP2 RVA 0x2d93a30
std::unique_ptr<PlunderTradeRoute> PlunderTradeRoute::Create(Simulation::TradeOperations::World& state) {
    return std::make_unique<PlunderTradeRoute>(state);
}

// Linux XP2 RVA 0x2d939b0
void PlunderTradeRoute::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::TradeOperations::World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d93ac0
bool PlunderTradeRoute::CanStart(const Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command&, bool preview, Simulation::UnitCommands::Values* out) {
    return Simulation::TradeOperations::can_plunder(world, actor, preview, out, true);
}

// Linux XP2 RVA 0x2d93e40
void PlunderTradeRoute::Start(Simulation::UnitCommands::Actor& actor, const GameCore::Unit::Commands::Command& cmd) {
    if (Simulation::TradeOperations::plunder(world, actor, true)) GameCore::Unit::Commands::BaseHandler::Start(actor, cmd);
}

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8e9f0
PlunderTradeRoute::~PlunderTradeRoute() = default;

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d94100
PlunderTradeRoute::~PlunderTradeRoute() = default;

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da11a0
MakeTradeRoute::~MakeTradeRoute() = default;

// XP2 pending 0x2da05f0
std::string MakeTradeRoute::ClassParameters::toString() const {
    /* XP2 assembly
    0x2da05f0: push   rbp
    0x2da05f1: push   r14
    0x2da05f3: push   rbx
    0x2da05f4: mov    rbx,rsi
    0x2da05f7: mov    r14,rdi
    0x2da05fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da05ff: mov    esi,0x80
    0x2da0604: mov    rdi,r14
    0x2da0607: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da060c: mov    ebp,DWORD PTR [rbx+0x1c]
    0x2da060f: mov    edi,ebp
    0x2da0611: call   1e3bf90 <GameCore::Types::GetName(GameCore::ResourceTypes)@plt>
    0x2da0616: mov    rcx,rax
    0x2da0619: mov    r10d,DWORD PTR [rbx+0x8]
    0x2da061d: mov    r8d,DWORD PTR [rbx+0xc]
    0x2da0621: mov    r9d,DWORD PTR [rbx+0x10]
    0x2da0625: mov    r11d,DWORD PTR [rbx+0x14]
    0x2da0629: mov    ebx,DWORD PTR [rbx+0x18]
    0x2da062c: sub    rsp,0x8
    0x2da0630: lea    rsi,[rip+0x1f5e13]        # 2f9644a <typeinfo name for GameCore::Unit::Operations::LaunchInquisition+0x9a>
    0x2da0637: mov    eax,0x0
    0x2da063c: mov    rdi,r14
    0x2da063f: mov    edx,ebp
    0x2da0641: push   r10
    0x2da0643: push   rbx
    0x2da0644: push   r11
    0x2da0646: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da064b: add    rsp,0x20
    0x2da064f: mov    rax,r14
    0x2da0652: pop    rbx
    0x2da0653: pop    r14
    0x2da0655: pop    rbp
    0x2da0656: ret
    0x2da0657: mov    rbx,rax
    0x2da065a: mov    rdi,r14
    0x2da065d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da0662: mov    rdi,rbx
    0x2da0665: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2da05f0);
}

// XP2 pending 0x2da1180
void MakeTradeRoute::ClassParameters::Destruct() {
    /* XP2 assembly
    0x2da1180: push   rbx
    0x2da1181: mov    rbx,rdi
    0x2da1184: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da1189: mov    rdi,rbx
    0x2da118c: pop    rbx
    0x2da118d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2da1180);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6cb0
MakeTradeRoute::~MakeTradeRoute() = default;

} // namespace GameCore::Unit::Operations::XP2
