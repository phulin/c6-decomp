#include "c6/messages.hpp"
#include "c6/city_command_requests.hpp"

#include "c6/city_transfer.hpp"
#include "c6/message_stream.hpp"
#include "c6/purchase.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
namespace req = city_command_requests;
namespace key = req::key;
namespace stream = message_stream;
using req::Arguments;
using req::Hash;
using req::Id;
using req::Message;
using req::Request;
using req::Target;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

constexpr PlotCoord invalid{-9999, -9999};
constexpr Target actor{0, 2, 42}, district{0, 3, 73};
constexpr Hash scout = 0x6f961899;
const auto& handlers = CityCommandRegistry::XP2();

struct Fixture : test::ConstructionFixture {
    city_transfer::World transfers{cities};
    req::World live{transfers};
    Hash buildings[3]{100, 101, 100}, districts[2]{300, 301};
    bool cached = true;
    std::vector<Message> sent;
    std::string order;
    req::Cache cache{live, {grants, buildings, districts},
        [&](Id owner) { check(owner == 0 || owner == 63, "cache owner bounds"); return cached; },
        [&](const Message& message) { sent.push_back(message); }};
    req::CityCommands api{cache};
    Fixture() {
        grants.types.push_back({scout});
        processor.phase = 0;
        processor.phases[0].segment->strategic = true;
        processor.local_player = 0;
        processor.players[0].active = processor.players[0].human = true;
        transfers.effects.update_blocking = [&](Id owner) {
            check(owner == 0, "message blocker owner");
            order += 'B';
        };
        gameplay.seed = 3017048674u;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.sync = 1;
    }
    void unchanged_rng() const {
        check(gameplay.seed == 3017048674u && gameplay.calls == 601 && gameplay.resets == 0 &&
            gameplay.locks == 0 && gameplay.sync == 1, "no gameplay draws or resets");
    }
};

void component_streams() {
    std::stringstream io;
    const Target target{-1, 3, 0xabcde123u};
    const PlotCoord plot{-9999, 32};
    stream::Write(io, target);
    stream::Write(io, plot);
    check(io.str().size() == 16 && io.str()[2] == 3 && io.str()[4] == 0x23 &&
        std::uint8_t(io.str()[7]) == 0xab && io.str()[12] == 32, "component and plot widths");
    Target got;
    PlotCoord seen;
    stream::Read(io, got);
    stream::Read(io, seen);
    check(got == target && seen == plot, "signed owner and coordinates");
    std::istringstream truncated(io.str().substr(0, 7));
    try {
        stream::Read(truncated, got);
    } catch (const std::runtime_error&) {
        check(got == target, "short component never installed");
        return;
    }
    throw std::runtime_error("short component accepted");
}

void parameters() {
    Fixture f;
    const auto& defs = f.cache.definitions;
    req::SetFocus focus;
    check(!focus.focus.mode && focus.focus.yield == -1 && !focus.focus.enabled &&
        dynamic_cast<req::SetFocus*>(req::SetFocus::MakeParameters().get()), "focus defaults and factory");
    check(focus.Read({{{key::flags, 7}, {key::yield, 2}, {key::enabled, 1}}, defs}) &&
        focus.focus.mode == 7 && focus.focus.yield == 2 && focus.focus.enabled, "focus fields");
    focus.modifiers = 0xf1234567;
    std::stringstream focus_io;
    req::SetFocus next;
    check(focus.Write(focus_io) && focus_io.str().size() == 17 && next.Read(focus_io) &&
        next.modifiers == focus.modifiers && next.focus.mode == 7 && next.focus.yield == 2 &&
        next.focus.enabled, "one-byte bool and full focus fields");
    check(focus.Read({{}, defs}) && focus.focus.mode == 0 && focus.focus.yield == 2 && focus.focus.enabled &&
        focus.Read({{{key::enabled, 256}}, defs}) && !focus.focus.enabled, "mode resets, low bool byte");

    req::ManageCitizen citizen;
    check(!citizen.location.kind && citizen.location.plot == invalid &&
        dynamic_cast<req::ManageCitizen*>(req::ManageCitizen::MakeParameters().get()), "citizen defaults");
    check(citizen.Read({{{key::plot, 0}, {key::x, 8}}, defs}) &&
        citizen.location.kind == 4 && citizen.location.plot == invalid, "partial location clears both");
    check(citizen.Read({{{key::plot, 1}, {key::citizen, 0}, {key::x, 8}, {key::y, 9}}, defs}) &&
        citizen.location.kind == 5 && citizen.location.plot == PlotCoord{8, 9}, "citizen key wins by presence");
    std::stringstream citizens;
    citizen.modifiers = 55;
    check(citizen.Write(citizens) && citizens.str().size() == 20 && citizen.Read({{}, defs}) &&
        !citizen.location.kind && citizen.Read(citizens) && citizen.location.kind == 5 &&
        citizen.location.plot == PlotCoord{8, 9} && citizen.modifiers == 55, "citizen stream and reset");

    req::SwapTileOwner swap, other;
    check(!swap.location.kind && swap.location.plot == invalid &&
        dynamic_cast<req::SwapTileOwner*>(req::SwapTileOwner::MakeParameters().get()), "swap defaults");
    std::stringstream swaps;
    check(swap.Read({{{key::swap, 0}, {key::x, UINT32_MAX}, {key::y, 2}}, defs}) &&
        swap.Write(swaps) && swaps.str().size() == 20 && other.Read(swaps) &&
        other.location.kind == 6 && other.location.plot == PlotCoord{-1, 2} &&
        other.Read({{}, defs}) && other.location.kind == 6 && other.location.plot == invalid,
        "absent swap key leaves kind alone");

    req::Destroy destroy, copy;
    check(destroy.directive == 0 && dynamic_cast<req::Destroy*>(req::Destroy::MakeParameters().get()),
        "destroy defaults");
    std::stringstream decisions;
    check(destroy.Read({{{key::directive, 0x880500fc}}, defs}) && destroy.Write(decisions) &&
        decisions.str().size() == 12 && copy.Read(decisions) && Hash(copy.directive) == 0x880500fc &&
        destroy.Read({{{key::flags, 2}, {key::directive, 4}}, defs}) && destroy.directive == 2 &&
        destroy.Read({{}, defs}) && !destroy.directive, "flags take priority over the directive");
}

void purchases() {
    Fixture f;
    const auto& d = f.cache.definitions;
    check(d.FindBuilding(0) == 0 && d.FindBuilding(100) == 2 && d.FindBuilding(103) == -1 &&
        d.FindDistrict(1) == 1 && d.FindDistrict(300) == 0 && d.FindDistrict(999) == -1,
        "index then hash, last equal hash wins");
    req::Purchase p;
    check(p.location == invalid && !p.kind && p.index == -1 && p.formation == -1 &&
        p.yield == PurchaseYield::none && dynamic_cast<req::Purchase*>(req::Purchase::MakeParameters().get()),
        "purchase defaults");
    Arguments a{{key::building, 101}, {key::unit, scout}, {key::district, 300}, {key::plot, 0},
        {key::formation, 2}, {key::yield, 5}, {key::x, 6}, {key::y, 5}};
    for (Id kind : {1, 0, 4, 2}) {
        const Id expected = kind == 1 ? 1 : 0;
        check(p.Read({a, d}) && p.kind == kind && p.index == expected && p.formation == 2 &&
            p.yield == PurchaseYield::faith && p.location == PlotCoord{6, 5}, "purchase key priority");
        std::stringstream io;
        p.modifiers = 19;
        req::Purchase copy;
        check(p.Write(io) && io.str().size() == (kind == 4 ? 24u : kind == 0 ? 32u : 28u) &&
            copy.Read(io) && copy.kind == kind && copy.index == (kind == 4 ? -1 : expected) &&
            copy.formation == (kind == 0 ? 2 : -1) && copy.location == p.location &&
            copy.modifiers == 19 && copy.yield == p.yield, "kind-dependent purchase fields");
        const auto decoded = std::get<PurchaseRequest>(copy.Decode(&f.map));
        if (kind == 4) check(decoded.plot == p.location && !decoded.parameters, "plot form");
        else check(!decoded.plot && decoded.parameters &&
            decoded.parameters->item == ProductionItem{ProductionKind(kind), expected} &&
            decoded.parameters->plot == f.map.GetPlotIndex(p.location), "production item and resolved plot");
        a.erase(kind == 1 ? key::building : kind == 0 ? key::unit : kind == 4 ? key::plot : key::district);
    }
    for (Hash field : {key::building, key::unit, key::district}) {
        p.index = 23;
        check(!p.Read({{{field, 999}, {key::yield, 2}}, d}) && p.index == 23 &&
            p.yield == PurchaseYield::faith && p.location == PlotCoord{6, 5}, "failed lookup stops early");
    }
    check(p.Read({{}, d}) && p.kind == 2 && p.index == 23 && p.location == invalid, "missing item key");
}

void construction() {
    Fixture f;
    const auto& defs = f.cache.definitions;
    req::Command command, copied;
    Request request, assigned;
    check(command.type == -1 && !command.parameters && !command.flags && request.type == -1 &&
        !request.from_user && !request.parameters && !request.flags, "command and request constructors");
    const Arguments a{{key::flags, 0xfffffffe}, {key::modifiers, 7}, {key::yield, 1}};
    request.from_user = true;
    check(handlers.GetHandler(2)->MakeRequest({a, defs}, request) && request.type == 2 &&
        request.flags == -2 && request.parameters->modifiers == 7 && request.from_user, "handler construction");
    copied = request;
    assigned = request;
    check(copied.type == 2 && copied.parameters == request.parameters && copied.flags == -2 &&
        assigned.from_user && assigned.parameters == request.parameters, "assignment shares parameters");
    check(!handlers.MakeRequest(1234, {{}, defs}, request) && request.type == -1 &&
        request.parameters == copied.parameters && request.flags == -2, "unknown hash writes type only");
    check(!handlers.MakeRequest(0x28a1a8d9, {{}, defs}, request), "unsupported placeholder");
    check(handlers.MakeRequest(CityCommand::purchase, {{{key::building, 444}, {key::yield, 2}}, defs}, request) &&
        request.flags == -2 && request.parameters != copied.parameters && request.parameters->modifiers == 0,
        "reader failure ignored, omitted flags retain previous bits");
    const auto purchase = std::get<PurchaseRequest>(request.Decode(&f.map).parameters);
    check(purchase.yield == PurchaseYield::none && purchase.parameters->item ==
        ProductionItem{ProductionKind::building, -1}, "partial read has default index and currency");
    check(!handlers.MakeParameters(-1, request) && request.type == 0 && handlers.MakeParameters(3, request) &&
        request.type == 3 && dynamic_cast<req::Purchase*>(request.parameters.get()),
        "stream factory reads old ID before writing new ID");
    check(handlers.MakeParameters(3, request) && dynamic_cast<req::ManageCitizen*>(request.parameters.get()),
        "matching factory");
    request.type = -1;
    check(!handlers.MakeParameters(3, request) && request.type == -1, "unknown original type");
    CityCommandRegistry::Handler empty{99};
    check(!empty.MakeParameters(), "default handler has no parameter block");
    empty.Register(12);
    check(empty.MakeRequest({a, defs}, request) && request.type == 12 && !request.parameters && request.flags == -2,
        "parameterless base handler");
}

void archived_keep() {
    Fixture f;
    Request request;
    check(handlers.MakeRequest(CityCommand::destroy, {{{key::directive, 0x029a5a40}}, f.cache.definitions},
        request), "archived keep construction");
    request.from_user = true;
    std::stringstream fields;
    request.Write(fields);
    Request parsed;
    parsed.Read(fields, handlers);
    check(fields.str().size() == 20 && parsed.type == 4 && !parsed.from_user &&
        std::get<Id>(parsed.Decode(nullptr).parameters) == 0x029a5a40, "request omits local byte");
    Message message;
    check(message.target == Target{-1, 0, UINT32_MAX} && message.request.type == -1, "empty message");
    const Target captured{0, 2, 131073};
    message.Init(captured, request);
    Message direct(captured, request);
    check(message.target == captured && message.request.from_user && direct.target == message.target &&
        direct.request.parameters == request.parameters, "init and construction");
    std::stringstream bytes;
    stream::Write(bytes, Message::type);
    message.PutInBufferBody(bytes);
    // Original linux-city-keep/native-city-keep-1/action/command.bin.
    Hash digest = 2166136261u;
    for (unsigned char byte : bytes.str()) digest = (digest ^ byte) * 16777619u;
    check(bytes.str().size() == 32 && digest == 0xb53dff51, "archived keep message fingerprint");
    Hash type;
    stream::Read(bytes, type);
    Message received;
    received.SetFromBufferBody(bytes, handlers);
    check(type == Message::type && received.target == captured && received.request.type == 4 &&
        !received.request.from_user && received.request.parameters != request.parameters &&
        std::get<Id>(received.request.Decode(nullptr).parameters) == 0x029a5a40, "body reader");
}

void citizen_commands() {
    Fixture f;
    WorkerYield focus[3]{{0}, {1}, {2}};
    using Hex = found_city::CityHexspace;
    std::vector<WorkerPlot> plots(Hex::GetNumPlots());
    for (Id i = 0; i < Id(plots.size()); ++i) {
        plots[i].location = Hex::GetPlotFromCityIndex(f.map, f.city, i)->location;
        plots[i].working_city_matches = i == 0 || i == 1 || i == 3;
    }
    f.cities.workers = [&](found_city::Record& city) {
        WorkerInputs jobs{city.key, plots, focus};
        jobs.food_surplus_q8 = [] { return 0; };
        jobs.get_yield = [](Id i, Id y, Id) { return y == 0 ? 2 : i == 3 ? 4 : 0; };
        return jobs;
    };
    auto& workers = f.city.citizens;
    f.city.city.population = 1;
    workers.plots.resize(plots.size());
    workers.plots[0].ordinary = workers.plots[3].ordinary = workers.assigned = 1;
    std::optional<Hash> parent = 42;
    Id district_lookups = 0;
    f.live.district_city = [&](WorkerCityID id) {
        check(id == WorkerCityID{0, 73}, "district identity");
        ++district_lookups;
        return parent;
    };
    WorkerCityID observed{};
    f.live.context = [&](found_city::Record& record) {
        CityCommandContext ctx{f.transfers, record, focus};
        ctx.center_district = {0, 90};
        ctx.report_managed = [&](WorkerCityID, PlotCoord) { f.order += 'M'; };
        ctx.report_command = [&](WorkerCityID id, WorkerCityID site, Hash, Id) {
            check(id == f.city.key, "resolved city");
            observed = site;
            f.order += 'C';
        };
        return ctx;
    };
    const Arguments args{{key::citizen, 0}, {key::x, Hash(plots[1].location.x)}, {key::y, Hash(plots[1].location.y)}};
    const Hash manage = CityCommand::manage_citizen;
    CityCommandResults results;
    f.processor.players[0].active = false;
    check(!f.cache.CanStartCommand(actor, manage, args) && f.api.CanStart(district, manage, args, true, &results) &&
        results.workers == std::vector<Id>{1, 0, 1} && results.forced == std::vector<Id>{0, 0, 0} &&
        district_lookups == 1, "preview skips active turn, resolves district, forwards results");
    f.cache.RequestCommand(district, manage, args);
    check(f.sent.size() == 1 && district_lookups == 1, "cached turn allows request without live lookup");
    f.sent.front().Execute(f.live);
    check(f.order.empty() && !workers.GetPlotForcedWorkers(1), "delivery checks live turn");
    f.processor.players[0].active = true;
    f.cached = false;
    check(f.cache.CanStartCommand(actor, manage, args, false, &results) &&
        f.api.CanStart({0, 9, 42}, manage, args) && !f.api.CanStart(actor, manage, {}) &&
        !f.cache.CanStartCommand(actor, 999, args), "non-district lookup, missing kind or handler");
    f.api.Request(actor, manage, args);
    f.cache.RequestCommand(actor, manage, args);
    check(f.sent.size() == 1, "inactive cache suppresses both request callers");
    f.cached = true;
    f.api.Request(district, manage, args);
    parent.reset();
    check(!f.cache.CanStartCommand(district, manage, args), "missing district");
    f.sent.back().Execute(f.live);
    parent = 999;
    check(!f.api.CanStart(district, manage, args), "missing parent city");
    f.sent.back().Execute(f.live);
    check(f.order.empty(), "vanished target has no effects");
    parent = 42;
    f.sent.back().Execute(f.live);
    check(f.order == "MCB" && observed == WorkerCityID{0, 73} && workers.GetPlotForcedWorkers(1) == 1 &&
        workers.GetPlotIndexWorkers(3) == 0, "worker lock and district report before blocker");
    f.cache.RequestCommand(actor, CityCommand::set_focus, {{key::flags, 1}, {key::yield, 2}, {key::enabled, 1}});
    f.sent.back().Execute(f.live);
    check(f.order == "MCBCB" && observed == WorkerCityID{0, 90} && focus[2].disfavored && !focus[2].favored,
        "city fallback to center district, nonzero mode");
    f.unchanged_rng();
}

void queued_purchase() {
    Fixture f;
    // Recorded Scout index, quote, placement gate and balances from case 50818.
    f.grants.types.resize(21);
    f.grants.types.front().hash = UINT32_MAX;
    f.grants.types[20].hash = scout;
    TrainingDefinition definitions[21]{};
    definitions[20].domain = 2;
    definitions[20].combat = 10;
    PlayerUnitProduction units;
    units.entries.resize(21);
    units.entries[20].cost = 30;
    UnitTraining training{definitions, units, &f.city.city};
    f.city.city.population = 2;
    f.city.EditGold().Initialize(f.city, {21, 0, 0, 0});
    f.queue.effects.units = &training;
    f.queue.units_q8.resize(21);
    f.queue.unit_modifiers.resize(21);
    Treasury treasury{0};
    religion::FaithInputs faith{f.faith};
    CityPurchase purchase{f.queue, 42, treasury, f.grants.State(0).religion, faith, f};
    f.live.purchase = [&](found_city::Record& city) {
        check(&city == &f.city, "live purchase binding");
        return &purchase;
    };
    std::vector<Id> occupants;
    purchase.center = f.map.GetPlotIndex(f.city.identity.location);
    purchase.units_at = [&](Id plot, Id unit) {
        check(unit == 20 && plot == purchase.center, "Scout placement probe");
        return std::span<const Id>{occupants};
    };
    purchase.blocks_placement = [](Id unit, Id resident) { return unit == resident; };
    training.create_unit = [&](Id type, Id formation) {
        check(type == 20 && formation == 0 && treasury.GetGoldBalance() == 225280, "payment before creation");
        f.order += 'U';
        occupants.push_back(type);
        return 196610u;
    };
    purchase.finish_moves = [&](Hash id) { check(id == 196610, "new unit"); f.order += 'F'; };
    f.live.context = [&](found_city::Record& city) {
        CityCommandContext context{f.transfers, city};
        context.report_command = [&](WorkerCityID id, WorkerCityID, Hash hash, Id value) {
            check(id == f.city.key && hash == CityCommand::purchase && value == 0, "purchase completion payload");
            f.order += 'C';
        };
        return context;
    };
    const Hash buy = CityCommand::purchase;
    const Arguments args{{key::unit, scout}, {key::yield, 2}, {key::formation, 0}, {key::x, 18}, {key::y, 11}};
    constexpr Id price = 120 * 256;
    treasury.SetGoldBalance(2560);
    treasury.SetGoldBalance(0);
    check(purchase.GetUnitPurchaseCost(PurchaseYield::gold, 20, 0) == 120 &&
        !f.api.CanStart(actor, buy, args) && f.order.empty(), "Scout zero-gold rejection");
    treasury.SetGoldBalance(256000);
    check(f.cache.CanStartCommand(actor, buy, args) && f.api.CanStart(actor, buy, args), "affordable at request");
    f.api.Request(actor, buy, args);
    check(f.sent.size() == 1 && f.order.empty() && treasury.GetGoldBalance() == 256000,
        "broadcast does not spend");
    const auto& fields = dynamic_cast<const req::Purchase&>(*f.sent.front().request.parameters);
    check(!f.sent.front().request.type && fields.kind == 0 && fields.index == 20 && fields.formation == 0 &&
        fields.yield == PurchaseYield::gold && fields.location == PlotCoord{18, 11}, "Scout request fields");
    treasury.SetGoldBalance(price - 1);
    f.sent.front().Execute(f.live);
    check(f.order.empty() && treasury.GetGoldBalance() == price - 1 && f.api.CanStart(actor, buy, args, true) &&
        !f.api.CanStart(actor, buy, args), "recheck exact balance at execution");
    f.city.EditGold().ChangeUnitCostModifier(20, 25);
    treasury.SetGoldBalance(90 * 256);
    check(purchase.gold == &f.city.GetGold() && purchase.GetUnitPurchaseCost(PurchaseYield::gold, 20, 0) == 90 &&
          f.api.CanStart(actor, buy, args), "live city modifier makes the queued Scout affordable");
    f.city.EditGold().ChangeUnitCostModifier(20, -25);
    f.sent.front().Execute(f.live);
    check(f.order.empty() && treasury.GetGoldBalance() == 90 * 256 && occupants.empty(),
          "delivery rejects an expired discount without spending or creating a unit");
    f.unchanged_rng();
    treasury.SetGoldBalance(256000);
    f.cache.RequestCommand(actor, buy, {{key::unit, 999}, {key::yield, 2}});
    check(f.sent.size() == 2, "failed parameter lookup still broadcasts");
    f.sent.back().Execute(f.live);
    check(f.order.empty() && treasury.GetGoldBalance() == 256000, "missing type rejected downstream");
    f.transfers.paused = true;
    f.sent.front().Execute(f.live);
    check(f.order.empty(), "paused human rejected");
    f.transfers.paused = false;
    std::stringstream wire;
    f.sent.front().PutInBufferBody(wire);
    Message queued;
    queued.SetFromBufferBody(wire, handlers);
    c6::messages::Manager delivery;
    delivery.Initialize();
    delivery.BindCityCommands(f.live);
    delivery.QueueMessage(0, c6::messages::Encode(queued));
    delivery.ProcessMessages();
    check(f.order == "UFCB" && treasury.GetGoldBalance() == 225280 && !f.api.CanStart(actor, buy, args),
        "purchased once through live manager, duplicate blocked");
    CityCommandResults out;
    check(!f.api.CanStart(actor, buy, args, false, &out) &&
        std::get<ProductionDiagnostics::Messages>(out.production.values.at(ProductionDiagnostics::failure)) ==
            ProductionDiagnostics::Messages{{"LOC_CITY_UNIT_STACK_ILLEGAL"}},
        "duplicate reports stacking through the request layer");
    f.unchanged_rng();
}

void routing() {
    Fixture f;
    CityCommandRegistry custom;
    custom.Register({91,
        [&](const auto&, const CityCommand& command, bool preview, CityCommandResults* results) {
            check(command.type == 0 && !preview && !results && command.flags == -1 && command.modifiers == 7,
                "message validates with no preview or output");
            f.order += 'V';
            return true;
        },
        [&](const auto&, const auto&) { f.order += 'S'; return false; },
        [&](const auto&) { f.order += 'Q'; return true; }, req::SetFocus::MakeParameters});
    req::World live{f.transfers, custom};
    auto cache = req::Cache{live, f.cache.definitions, f.cache.turn_active, f.cache.broadcast};
    const req::CityCommands api{cache};
    for (std::int16_t owner : {-1, 64}) {
        const Target bad{owner, 2, 42};
        cache.RequestCommand(bad, 91, {});
        api.Request(bad, 91, {});
        check(!api.CanStart(bad, 91, {}) && !cache.CanStartCommand(bad, 91, {}), "bad owner");
        Message(bad, {}).Execute(live);
    }
    cache.RequestCommand(actor, 10, {});
    api.Request(actor, 10, {});
    check(f.sent.empty(), "owner and registration gates");
    api.Request({63, 2, 42}, 91, {});
    cache.RequestCommand({0, 2, 99}, 91, {});
    check(f.sent.size() == 2, "requests allow owner 63 and absent city");
    for (const auto& message : f.sent) message.Execute(live);
    check(f.order.empty(), "no city for delivery");
    cache.RequestCommand(actor, 91, {{key::flags, UINT32_MAX}, {key::modifiers, 7}});
    f.sent.back().Execute(live);
    check(f.order == "VSQBB", "handler and message both update blockers despite local Start failure");
}

} // namespace

int main() {
    try {
        component_streams();
        parameters();
        purchases();
        construction();
        archived_keep();
        citizen_commands();
        queued_purchase();
        routing();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Cache::City::Manager
// XP2 test 0x271c100
void test_0x271c100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c100";
}
// XP2 test 0x271c170
void test_0x271c170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c170";
}
// XP2 test 0x271c1f0
void test_0x271c1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c1f0";
}
// XP2 test 0x271c260
void test_0x271c260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c260";
}
// XP2 test 0x271c2e0
void test_0x271c2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c2e0";
}
// XP2 test 0x271c370
void test_0x271c370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c370";
}
// XP2 test 0x271c390
void test_0x271c390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c390";
}
// XP2 test 0x271c3c0
void test_0x271c3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c3c0";
}
// XP2 test 0x271c3f0
void test_0x271c3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c3f0";
}
// XP2 test 0x271c410
void test_0x271c410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Command
// XP2 test 0x1fe4bf0
void test_0x1fe4bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy::ClassParameters
// XP2 test 0x281a530
void test_0x281a530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281a530";
}
// XP2 test 0x2819c60
void test_0x2819c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2819c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::ManageCitizen::ClassParameters
// XP2 test 0x281acc0
void test_0x281acc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281acc0";
}
// XP2 test 0x281a930
void test_0x281a930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281a930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase::ClassParameters
// XP2 test 0x281dc60
void test_0x281dc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281dc60";
}
// XP2 test 0x281ca20
void test_0x281ca20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281ca20";
}
// XP2 test 0x281c990
void test_0x281c990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281c990";
}
// XP2 test 0x281cab0
void test_0x281cab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281cab0";
}
// XP2 test 0x281cbd0
void test_0x281cbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281cbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::RangeAttack::ClassParameters
// XP2 test 0x281e7c0
void test_0x281e7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281e7c0";
}
// XP2 test 0x281ded0
void test_0x281ded0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281ded0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SetFocus::ClassParameters
// XP2 test 0x28199c0
void test_0x28199c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28199c0";
}
// XP2 test 0x2819660
void test_0x2819660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2819660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SwapTileOwner::ClassParameters
// XP2 test 0x281f0b0
void test_0x281f0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281f0b0";
}
// XP2 test 0x281ec20
void test_0x281ec20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281ec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase::ClassParameters
// XP2 test 0x28214b0
void test_0x28214b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28214b0";
}
// XP2 test 0x2821560
void test_0x2821560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2821560";
}
// XP2 test 0x28209d0
void test_0x28209d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28209d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>
// XP2 test 0x22465b0
void test_0x22465b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22465b0";
}
// XP2 test 0x2249cb0
void test_0x2249cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249cb0";
}
// XP2 test 0x229e760
void test_0x229e760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229e760";
}
// XP2 test 0x22b09b0
void test_0x22b09b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b09b0";
}
// XP2 test 0x22b09f0
void test_0x22b09f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b09f0";
}
// XP2 test 0x22845c0
void test_0x22845c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22845c0";
}
// XP2 test 0x1fe2970
void test_0x1fe2970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2970";
}
// XP2 test 0x22845d0
void test_0x22845d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22845d0";
}
// XP2 test 0x1fe2980
void test_0x1fe2980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2980";
}
// XP2 test 0x1fe4ad0
void test_0x1fe4ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4ad0";
}
// XP2 test 0x2112720
void test_0x2112720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2112720";
}
// XP2 test 0x2907100
void test_0x2907100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2907100";
}
// XP2 test 0x28e1390
void test_0x28e1390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e1390";
}
// XP2 test 0x2907730
void test_0x2907730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2907730";
}
// XP2 test 0x1fe8280
void test_0x1fe8280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe8280";
}
// XP2 test 0x1fe2260
void test_0x1fe2260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>
// XP2 test 0x22468f0
void test_0x22468f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22468f0";
}
// XP2 test 0x2249630
void test_0x2249630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249630";
}
// XP2 test 0x229fe20
void test_0x229fe20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229fe20";
}
// XP2 test 0x22c2b30
void test_0x22c2b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22c2b30";
}
// XP2 test 0x22c2b70
void test_0x22c2b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22c2b70";
}
// XP2 test 0x228d1f0
void test_0x228d1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x228d1f0";
}
// XP2 test 0x1fe24d0
void test_0x1fe24d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe24d0";
}
// XP2 test 0x228d200
void test_0x228d200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x228d200";
}
// XP2 test 0x1fe24e0
void test_0x1fe24e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe24e0";
}
// XP2 test 0x1fe2b00
void test_0x1fe2b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2b00";
}
// XP2 test 0x2112780
void test_0x2112780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2112780";
}
// XP2 test 0x29070e0
void test_0x29070e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29070e0";
}
// XP2 test 0x29ef780
void test_0x29ef780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ef780";
}
// XP2 test 0x29ebbb0
void test_0x29ebbb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ebbb0";
}
// XP2 test 0x1fe8270
void test_0x1fe8270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe8270";
}
// XP2 test 0x1fe2250
void test_0x1fe2250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityCommands
// XP2 test 0x2c7b270
void test_0x2c7b270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b270";
}
// XP2 test 0x2c7b290
void test_0x2c7b290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b290";
}
// XP2 test 0x2c7b2a0
void test_0x2c7b2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b2a0";
}
// XP2 test 0x2c7b300
void test_0x2c7b300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b300";
}
// XP2 test 0x2c7b590
void test_0x2c7b590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b590";
}
// XP2 test 0x2c7b5a0
void test_0x2c7b5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b5a0";
}
// XP2 test 0x2c7b250
void test_0x2c7b250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b250";
}
// XP2 test 0x2c7b260
void test_0x2c7b260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7b260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityCommand
// XP2 test 0x271c9a0
void test_0x271c9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c9a0";
}
// XP2 test 0x2d213b0
void test_0x2d213b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d213b0";
}
// XP2 test 0x2d21350
void test_0x2d21350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d21350";
}
// XP2 test 0x2d21290
void test_0x2d21290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d21290";
}
#endif // XP2 scaffold
