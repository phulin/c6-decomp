#include "c6/trade_operations.hpp"

#include "c6/fortify.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::trade_operations {
namespace {

using commands::Actor;
using commands::Command;
using commands::Values;
using initialization::Occupant;
using Parameters = MakeTradeRoute::ClassParameters;

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) + b);
}

Int index(const Map& map, PlotCoord location) {
    const auto* plot = map.GetPlot(location);
    return plot ? plot->index : -1;
}

trade::CityID city_at(const trade::Manager& game, PlotCoord location) {
    const auto plot = index(game.map, location);
    if (plot == -1) return trade::no_city;
    const auto city = std::ranges::find(game.cities, plot, &trade::CityTrade::plot);
    return city == game.cities.end() ? trade::no_city : city->key;
}

trade::Unit& component(World& world, trade::UnitID key) {
    auto* found = world.trade.players.at(key.owner).FindUnit(key);
    if (!found) throw std::logic_error("missing live unit trade component");
    return *found;
}

trade::Unit& current(World& world, const ops::Manager& actor) {
    auto& unit = component(world, {actor.context.owner, actor.context.unit_id});
    unit.plot = index(world.trade.map, actor.operations.location);
    unit.formation = actor.formation != nullptr;
    unit.can_move = actor.formation && actor.formation->formation.CanMove();
    return unit;
}

trade::MakeTradeRoute route(const Map& map, const Parameters& params, Int turn) {
    return {index(map, params.AsLocation1()), index(map, params.AsLocation0()), turn};
}

void finish_unit(World& world, const ops::Manager& actor) {
    auto& grants = world.units.grants;
    grants.players.at(actor.context.owner).movement.FinishUnitMoves(actor.context.unit_id, grants.reports);
}

void start_route(World& world, const MakeTradeRoute& handler, ops::Manager& actor,
                 const ops::Node& node, ops::StartData& data, bool xp2) {
    auto& game = world.trade;
    const auto* params = handler.GetParameters(node.parameters.get());
    if (!params) return;
    const auto from = city_at(game, actor.operations.location);
    const auto to = city_at(game, params->AsLocation0());
    if (from == trade::no_city || to == trade::no_city) return;

    game.StartRoute(current(world, actor), from, to, params->GetResource());
    // StartRoute's native interface returns void. Both reports and favor
    // follow even if the second admission check failed inside StartRoute.
    if (xp2) {
        const auto& target = game.players.at(to.owner);
        Int favor = target.GetAnyoneTradeToFavor();
        if (target.city_state && target.minor_bonus && *target.minor_bonus != -1) {
            const auto it = world.bonuses.find(from.owner);
            if (it != world.bonuses.end())
                favor = add(favor, it->second.GetSendTradeRouteFavorByBonusType(*target.minor_bonus));
        }
        if (favor > 0) world.congress.players.at(actor.context.owner).ChangeDiplomaticFavor(favor, -1);
    }
    actor.Send({ops::EventType::started, handler.GetHash(), 0});
    data.action = true;
}

const Map::Plot* actor_plot(const World& world, const Actor& actor) {
    const auto* map = world.units.grants.game.map;
    if (!map || !actor.operations.context.has_plot) return nullptr;
    return map->GetPlot(actor.operations.operations.location);
}

bool can_plunder(World& world, const Actor& actor, bool preview, Values* out, bool xp2) {
    const auto& op = actor.operations;
    const auto& unit = op.unit;
    if (op.operations.IsDelayedDeath() || (op.context.unit_human && unit.activity != ops::awake) ||
        !unit.CanMove() || !fortify::IsCombat(unit) || unit.domain == 1 ||
        (unit.embarked && !(xp2 && unit.fight_while_embarked))) return false;
    const auto* plot = actor_plot(world, actor);
    if (!plot) return false;
    auto& grants = world.units.grants;
    const auto list = grants.occupants.GetUnits(plot->location, 1);
    const Int owner = actor.unit.owner;
    if (std::ranges::none_of(list, [owner](Occupant key) { return key.owner != owner; })) return false;
    if (preview) return true;

    const Int domain = world.units.plots.at(plot->index).water ? 0 : 2;
    bool accepted = false, requires_war = false, immune = false;
    for (const auto key : list) {
        auto* target = grants.players.at(key.owner).FindByID(key.id);
        if (!target || target->owner == owner) continue;
        if (xp2 && world.trade.players.at(key.owner).IsAnyonePlunder()) {
            accepted = true;
            continue;
        }
        const bool war = world.trade.players.at(owner).war.contains(key.owner);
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
    const auto occupants = grants.occupants.GetUnits(plot->location, 1);
    // DelayedDestroy removes the target from the live layer immediately.
    const std::vector<Occupant> list(occupants.begin(), occupants.end());
    const Int owner = actor.unit.owner;
    for (const auto key : list) {
        auto* target = grants.players.at(key.owner).FindByID(key.id);
        if (!target || target->owner == owner) continue;
        const auto& player = world.trade.players.at(key.owner);
        const bool anyone = xp2 && player.IsAnyonePlunder();
        if (!anyone && !world.trade.players.at(owner).war.contains(key.owner)) continue;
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

bool World::Register(Registry& registry, commands::Manager& commands) {
    if (!trade.effects.placement) {
        trade.effects.placement = [this](trade::Unit& trader, Int destination, Int) {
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
    XP2PlunderTradeRoute::Register(commands, *this);
    return XP2MakeTradeRoute::Register(registry, *this);
}

// Linux XP2 RVA 0x2dc6c90
Int BonusFavor::GetSendTradeRouteFavorByBonusType(Int bonus) const {
    const auto it = by_bonus.find(bonus);
    return it == by_bonus.end() ? 0 : it->second;
}

// Linux XP2 RVA 0x242c870
void BonusFavor::ChangeSendTradeRouteFavorByBonusType(Int bonus, Int delta) {
    by_bonus[bonus] = add(by_bonus[bonus], delta);
}

// Linux XP2 RVA 0x29548f0
Int Resources::GetTypeIndex(Hash value) const {
    const auto& rows = definitions.resources;
    if (value < rows.size()) return static_cast<Int>(value);
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(rows, value, &plot_yield::Resource::hash);
    return it == rows.end() ? -1 : static_cast<Int>(it - rows.begin());
}

// Linux XP2 RVA 0x29518b0
Int Resources::GetIndex(Hash value) const { return GetTypeIndex(value); }

// Linux XP2 RVA 0x2da10d0
MakeTradeRoute::ClassParameters::ClassParameters(Resources rows) : resources(rows), attached(-1) {}

// Linux XP2 RVA 0x2da0580
bool MakeTradeRoute::ClassParameters::Read(const unit_operations::Arguments& args) {
    using namespace unit_operations;
    SingleLocation::Read(args, key::x, key::y, target);
    SingleLocation::Read(args, origin_x, origin_y, origin);
    const auto it = args.find(resource);
    attached = it == args.end() ? -1 : resources.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2da10a0
void MakeTradeRoute::ClassParameters::SetAsLocation0(PlotCoord value) { target = value; }

// Linux XP2 RVA 0x2da10b0
void MakeTradeRoute::ClassParameters::SetAsLocation1(PlotCoord value) { origin = value; }

// Linux XP2 RVA 0x281fc00
PlotCoord MakeTradeRoute::ClassParameters::AsLocation0() const { return target; }

// Linux XP2 RVA 0x281fc10
PlotCoord MakeTradeRoute::ClassParameters::AsLocation1() const { return origin; }

// Linux XP2 RVA 0x2da1090
Int MakeTradeRoute::ClassParameters::GetResource() const { return attached; }

// Linux XP2 RVA 0x2da10c0
void MakeTradeRoute::ClassParameters::SetResource(Int value) { attached = value; }

// Linux XP2 RVA 0x2da1040
Hash MakeTradeRoute::GetOperationHash() { return make_route; }

// Linux XP2 RVA 0x2da0490
Int MakeTradeRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0670
MakeTradeRoute::MakeTradeRoute(World& state) : PreviewHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2da0450
std::unique_ptr<MakeTradeRoute> MakeTradeRoute::Create(World& state) {
    return std::make_unique<MakeTradeRoute>(state);
}

// Linux XP2 RVA 0x2da0420
bool MakeTradeRoute::Register(Registry& registry, World& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2dc6c70
Hash XP2MakeTradeRoute::GetOperationHash() { return make_route; }

// Linux XP2 RVA 0x2dc69a0
Int XP2MakeTradeRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc69d0
XP2MakeTradeRoute::XP2MakeTradeRoute(World& state) : MakeTradeRoute(state) {}

// Linux XP2 RVA 0x2dc6930
std::unique_ptr<XP2MakeTradeRoute> XP2MakeTradeRoute::Create(World& state) {
    return std::make_unique<XP2MakeTradeRoute>(state);
}

// Linux XP2 RVA 0x2dc6900
bool XP2MakeTradeRoute::Register(Registry& registry, World& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2da0fc0
std::shared_ptr<ops::Parameters> MakeTradeRoute::MakeParameters() const {
    return std::make_shared<ClassParameters>(Resources{world.definitions});
}

// Linux XP2 RVA 0x2da11c0
MakeTradeRoute::ClassParameters* MakeTradeRoute::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<ClassParameters*>(params);
}

// Linux XP2 RVA 0x2da11d0
const MakeTradeRoute::ClassParameters* MakeTradeRoute::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const ClassParameters*>(params);
}

// Linux XP2 RVA 0x2da0ec0
bool MakeTradeRoute::MakeRequest(const Registry& registry, PlotCoord from, PlotCoord to,
                                 Int resource, ops::Request& out) {
    const auto* handler = dynamic_cast<const MakeTradeRoute*>(registry.GetHandlerFromHash(make_route));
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
bool MakeTradeRoute::CanStart(const ops::Manager& actor, const ops::Operation& request,
                              std::optional<PlotCoord>, bool visible_only, unit_operations::Results* out) const {
    const auto& grants = world.units.grants;
    const auto& ctx = actor.context;
    const auto type = grants.players.at(ctx.owner).units.at(ctx.unit_id).type;
    if (Hash(type) >= grants.types.size() || !grants.types[type].IsMakeTradeRoute()) return false;
    const auto* head = actor.operations.GetAt(0);
    if (head && head != &request && head->runtime_id == GetOperationType(ctx)) return false;
    if (!actor.unit.CanMove()) return false;
    if (visible_only) return true;
    auto& game = world.trade;
    const auto* params = GetParameters(request.parameters.get());
    if (params && params->target.IsValid()) {
        const auto from = city_at(game, actor.operations.location);
        const auto to = city_at(game, params->target);
        return from != trade::no_city && to != trade::no_city &&
               game.CanStartRouteWithResource(from, to, params->GetResource());
    }
    const trade::Unit query{{ctx.owner, ctx.unit_id}, index(game.map, actor.operations.location)};
    if (!out || (out->scalars.contains(result_mode) && out->scalars.at(result_mode) == 2))
        return game.FindPotentialRouteDestinations(query, nullptr);
    std::vector<Hash> plots;
    if (!game.FindPotentialRouteDestinations(query, &plots)) return false;
    if (!plots.empty()) out->arrays[targets].assign(plots.begin(), plots.end());
    return true;
}

// Linux XP2 RVA 0x2da0920
bool MakeTradeRoute::CanBeInterrupted() const { return false; }

// Linux XP2 RVA 0x2da0930
void MakeTradeRoute::Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const {
    start_route(world, *this, actor, node, data, false);
}

// Linux XP2 RVA 0x2dc6a00
void XP2MakeTradeRoute::Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const {
    start_route(world, *this, actor, node, data, true);
}

// Dispatch adapter for the existing trade implementation.
// Linux XP2 RVA 0x2da0ae0
bool MakeTradeRoute::Update(ops::Manager& actor, const ops::Node& node, ops::ProcessingData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return false;
    auto& unit = current(world, actor);
    const auto order = route(world.trade.map, *params, node.push_turn);
    return order.Update(world.trade, unit, [&] {
        auto& grants = world.units.grants;
        auto& player = grants.players.at(unit.key.owner);
        actor.formation->location = actor.operations.location;
        player.movement.FinishFormationMoves(actor.unit.formation.value(), grants.reports);
    });
}

// Dispatch adapter for the existing trade implementation.
// Linux XP2 RVA 0x2da0c30
bool MakeTradeRoute::CheckComplete(ops::Manager& actor, const ops::Node& node,
                                   ops::ProcessingData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) {
        data.done = true;
        return false;
    }
    return route(world.trade.map, *params, node.push_turn).CheckComplete(
        world.trade, current(world, actor), data.done);
}

// Linux XP2 RVA 0x2da0da0
bool MakeTradeRoute::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    auto& game = world.trade;
    const auto* params = GetParameters(node.parameters.get());
    const trade::UnitID key{actor.context.owner, actor.context.unit_id};
    if (params) {
        const auto from = city_at(game, params->AsLocation1());
        const auto to = city_at(game, params->AsLocation0());
        if (from != trade::no_city && to != trade::no_city && game.HasOutgoingRoute(from, to, key)) {
            game.CancelRoute(from, to);
            if (actor.formation) actor.formation->location = actor.operations.location;
        }
    }
    finish_unit(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2d8e420
PlunderTradeRoute::PlunderTradeRoute(World& state) : BaseHandler(plunder_route), world(state) {}

// Linux XP2 RVA 0x2d8e3e0
std::unique_ptr<PlunderTradeRoute> PlunderTradeRoute::Create(World& state) {
    return std::make_unique<PlunderTradeRoute>(state);
}

// Linux XP2 RVA 0x2d8e360
void PlunderTradeRoute::Register(commands::Manager& manager, World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8e9a0
commands::Request PlunderTradeRoute::MakeRequest(const commands::Manager& manager) {
    commands::Request request;
    request.runtime_id = manager.GetHandlerIDFromHash(plunder_route);
    return request;
}

// Linux XP2 RVA 0x2d8e440
bool PlunderTradeRoute::CanStart(const Actor& actor, const Command&, bool preview, Values* out) {
    return can_plunder(world, actor, preview, out, false);
}

// Linux XP2 RVA 0x2d8e780
void PlunderTradeRoute::Start(Actor& actor, const Command& cmd) {
    if (plunder(world, actor, false)) BaseHandler::Start(actor, cmd);
}

// Linux XP2 RVA 0x2d93aa0
XP2PlunderTradeRoute::XP2PlunderTradeRoute(World& state) : PlunderTradeRoute(state) {}

// Linux XP2 RVA 0x2d93a30
std::unique_ptr<XP2PlunderTradeRoute> XP2PlunderTradeRoute::Create(World& state) {
    return std::make_unique<XP2PlunderTradeRoute>(state);
}

// Linux XP2 RVA 0x2d939b0
void XP2PlunderTradeRoute::Register(commands::Manager& manager, World& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d93ac0
bool XP2PlunderTradeRoute::CanStart(const Actor& actor, const Command&, bool preview, Values* out) {
    return can_plunder(world, actor, preview, out, true);
}

// Linux XP2 RVA 0x2d93e40
void XP2PlunderTradeRoute::Start(Actor& actor, const Command& cmd) {
    if (plunder(world, actor, true)) BaseHandler::Start(actor, cmd);
}

} // namespace c6::trade_operations

#if 0 // XP2 scaffold
// GameCore::SharedParameters::Location1
// XP2 pending 0x281fe00
c6::trade_operations::MakeTradeRoute::ClassParameters::ClassParameters() {
    /* XP2 assembly
    0x281fe00: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x281fe00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::PlunderTradeRoute
// XP2 pending 0x2d8e9f0
c6::trade_operations::PlunderTradeRoute::~PlunderTradeRoute() {
    /* XP2 assembly
    0x2d8e9f0: push   rbx
    0x2d8e9f1: mov    rbx,rdi
    0x2d8e9f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8e9f9: mov    rdi,rbx
    0x2d8e9fc: pop    rbx
    0x2d8e9fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8e9f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::PlunderTradeRoute
// XP2 pending 0x2d94100
c6::trade_operations::XP2PlunderTradeRoute::~XP2PlunderTradeRoute() {
    /* XP2 assembly
    0x2d94100: push   rbx
    0x2d94101: mov    rbx,rdi
    0x2d94104: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d94109: mov    rdi,rbx
    0x2d9410c: pop    rbx
    0x2d9410d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d94100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MakeTradeRoute
// XP2 pending 0x2da11a0
c6::trade_operations::MakeTradeRoute::~MakeTradeRoute() {
    /* XP2 assembly
    0x2da11a0: push   rbx
    0x2da11a1: mov    rbx,rdi
    0x2da11a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da11a9: mov    rdi,rbx
    0x2da11ac: pop    rbx
    0x2da11ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da11a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MakeTradeRoute::ClassParameters
// XP2 pending 0x2da1180
c6::trade_operations::MakeTradeRoute::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2da1180: push   rbx
    0x2da1181: mov    rbx,rdi
    0x2da1184: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da1189: mov    rdi,rbx
    0x2da118c: pop    rbx
    0x2da118d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da1180";
}
// XP2 pending 0x2da05f0
AutoVariableString c6::trade_operations::MakeTradeRoute::ClassParameters::toString() const {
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
    throw "TODO: reconstruct 0x2da05f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::MakeTradeRoute
// XP2 pending 0x2dc6cb0
c6::trade_operations::XP2MakeTradeRoute::~XP2MakeTradeRoute() {
    /* XP2 assembly
    0x2dc6cb0: push   rbx
    0x2dc6cb1: mov    rbx,rdi
    0x2dc6cb4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc6cb9: mov    rdi,rbx
    0x2dc6cbc: pop    rbx
    0x2dc6cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc6cb0";
}
#endif // XP2 scaffold
