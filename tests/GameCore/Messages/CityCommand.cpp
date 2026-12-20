#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/City/Transfer.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/City/Gold.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace req = CityCommandRequests;
namespace key = req::Key;
namespace stream = MessageStream;
using req::Arguments;
using req::Hash;
using req::Id;
using req::Request;
using req::Target;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

constexpr PlotCoord invalid{-9999, -9999};
const Target actor{PlayerTypes(0), 42, Target::CITY}, district{PlayerTypes(0), 73, ComponentID::DISTRICT};
constexpr Hash scout = 0x6f961899;
const auto& handlers = GameCore::City::Commands::Manager::XP2();

struct Fixture : Test::ConstructionFixture {
    CityTransfer::World transfers{cities};
    req::World live{transfers};
    Hash buildings[3]{100, 101, 100}, districts[2]{300, 301};
    bool cached = true;
    std::vector<GameCore::Messages::CityCommand> sent;
    std::string order;
    req::Cache cache{live, {grants, buildings, districts},
        [&](Id owner) { check(owner == 0 || owner == 63, "cache owner bounds"); return cached; },
        [&](const GameCore::Messages::CityCommand& message) { sent.push_back(message); }};
    GameCore::Exports::CityCommands api{cache};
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
    const Target target{PlayerTypes(-1), 0xabcde123u, Target::DISTRICT};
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
    const req::Hash buildings[]{GameCore::Utilities::MakeHash("BUILDING_A"), GameCore::Utilities::MakeHash("BUILDING_B")};
    const req::Hash districts[]{GameCore::Utilities::MakeHash("DISTRICT_A")};
    const req::Definitions catalog{d.grants, buildings, districts};
    check(catalog.BuildingSize() == 2 && catalog.GetBuildingCount() == 2 &&
        catalog.DistrictSize() == 1 && catalog.GetDistrictCount() == 1 &&
        catalog.BuildingAt(1) == &buildings[1] && !catalog.BuildingAt(2) &&
        catalog.DistrictAt(0) == districts && !catalog.DistrictAt(UINT32_MAX), "definition row bounds");
    check(catalog.FindBuildingByName("BUILDING_B") == 1 && catalog.FindDistrictByName("DISTRICT_A") == 0 &&
        catalog.FindBuildingByName("missing") == -1 && catalog.FindDistrictByName("missing") == -1 &&
        d.FindBuildingIndex(100) == 2 && d.FindBuildingIndex(103) == -1, "named and indexed definitions");
    check(catalog.FindBuildingIndex("BUILDING_B") == 1 && catalog.FindBuildingIndex("missing") == -1 &&
        catalog.FindDistrictIndex("DISTRICT_A") == 0 && catalog.FindDistrictIndex("missing") == -1 &&
        d.FindDistrictIndex(1u) == 1 && d.FindDistrictIndex(300u) == 0 && d.FindDistrictIndex(999u) == -1,
        "index lookup by name, row, hash and absent key");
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

namespace commands = GameCore::City::Commands;

void purchase_handlers() {
    Fixture f;
    GameCore::City::Commands::Manager registry;
    registry.RegisterSetFocus();
    Request request;
    request.flags = 29;
    request.type = 17;
    request.from_user = true;
    request.parameters = req::SetFocus::MakeParameters();
    std::weak_ptr<req::Parameters> old = request.parameters;
    using Base = commands::Purchase;
    using District = commands::XP1::Purchase;
    check(!Base::MakeRequest(registry, 0, request) && !Base::MakeRequest(registry, 1, 2, request) &&
        !District::MakeRequest(registry, 2, request) && !District::MakeRequest(registry, 2, {6, 5}, request) &&
        request.type == 17 && old.lock() == request.parameters, "lookup failure leaves request intact");
    Base::Register(registry);
    const auto* base = dynamic_cast<const Base*>(registry.GetHandler(1));
    check(base && base->GetHash() == CityCommand::purchase && Base::MakeRequest(registry, 8, request) &&
        old.expired() && request.type == 1 && request.flags == 29 && request.from_user,
        "base purchase replaces parameters only after registry lookup");
    auto* p = base->EditParameters(request.parameters.get());
    check(p == base->GetParameters(request.parameters.get()) && p && p->kind == 1 && p->index == 8 &&
        p->location == invalid && p->formation == -1 && p->yield == PurchaseYield::none &&
        !base->GetParameters(nullptr) && !base->EditParameters(nullptr) && !dynamic_cast<req::Purchase*>(p),
        "base parameter identity and building defaults");
    const auto& defs = f.cache.definitions;
    check(!p->Read({{{key::unit, 999}, {key::yield, 2}}, defs}) && p->kind == 0 && p->index == 8 &&
        p->yield == PurchaseYield::none, "unknown unit stops base reader before optional fields");
    Arguments args{{key::building, 101}, {key::unit, scout}, {key::plot, 1}, {key::district, 301},
        {key::x, 6}, {key::y, 5}, {key::yield, 5}, {key::formation, 2}};
    for (auto kind : {1, 0, 4}) {
        check(p->Read({args, defs}) && p->kind == kind && p->location == PlotCoord{6, 5},
            "base purchase priority");
        p->modifiers = 9;
        std::stringstream wire;
        req::PurchaseBase copy;
        check(p->Write(wire) && wire.str().size() == (kind == 1 ? 28 : kind == 0 ? 32 : 24) &&
            copy.Read(wire) && copy.kind == kind && copy.index == (kind == 1 ? 1 : kind == 0 ? 0 : -1) &&
            copy.formation == (kind == 0 ? 2 : -1) && copy.modifiers == 9 &&
            copy.yield == PurchaseYield::faith && copy.location == p->location, "base purchase stream");
        args.erase(kind == 1 ? key::building : kind == 0 ? key::unit : key::plot);
    }
    check(p->Read({args, defs}) && p->kind == 4, "base reader ignores district field");
    old = request.parameters;
    District::Register(registry);
    check(!old.expired() && District::MakeRequest(registry, 3, request) && old.expired() && request.type == 1,
        "replacing the handler retains outstanding parameter owners");
    auto& district = dynamic_cast<req::Purchase&>(*request.parameters);
    check(district.kind == 2 && district.index == 3 && district.location == invalid &&
        district.yield == PurchaseYield::none, "district defaults");
    registry.RegisterPurchase();
    check(dynamic_cast<const commands::XP2::Purchase*>(registry.GetHandler(1)) && !registry.GetHandler(2) &&
        District::MakeRequest(registry, 7, {6, 5}, request), "XP2 inherits district construction");
    auto located = std::get<PurchaseRequest>(request.Decode(&f.map).parameters);
    check(located.parameters->item == ProductionItem{ProductionKind::district, 7} &&
        located.parameters->plot == -1 && dynamic_cast<req::Purchase&>(*request.parameters).location == invalid,
        "district overload ignores its coordinate and invokes the same setter");
    check(Base::MakeRequest(registry, 20, 2, request) && request.type == 1 &&
        request.flags == 29 && request.from_user, "unit construction through replacement");
    auto& unit = dynamic_cast<req::Purchase&>(*request.parameters);
    check(unit.kind == 0 && unit.index == 20 && unit.formation == 2 &&
        unit.yield == PurchaseYield::none && unit.location == invalid, "unit defaults");
    registry.Uninitialize();
    check(unit.index == 20 && request.parameters.use_count() == 1, "request outlives handler");
    f.unchanged_rng();
}

void construction() {
    Fixture f;
    const auto& defs = f.cache.definitions;
    GameCore::City::Commands::Command command, copied;
    Request request, assigned;
    check(command.type == -1 && !command.parameters && !command.flags && request.type == -1 &&
        !request.from_user && !request.parameters && !request.flags, "command and request constructors");
    GameCore::City::Operations::Manager operations;
    operations.Initialize(nullptr);
    const Arguments aliases{{0x353b9141, 1}, {0xa5a7832f, 7}, {0x1e69f64f, 101},
                            {0xea9d0af0, 6}, {0xf3863bb1, 5}};
    check(handlers.MakeRequest(CityCommand::purchase, {aliases, defs}, request) &&
          !request.flags && !request.parameters->modifiers &&
          dynamic_cast<req::Purchase&>(*request.parameters).index == -1 &&
          dynamic_cast<req::Purchase&>(*request.parameters).location == invalid,
          "purchase commands look up exact keys even with production aliases registered");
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
    check(handlers.MakeRequest(CityCommand::wmd_strike, {{}, defs}, request) && request.type == 5, "strike slot");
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
    GameCore::City::Commands::Manager::Handler empty{99};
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
    GameCore::Messages::CityCommand message;
    check(message.target == Target{} && message.request.type == -1, "empty message");
    const Target captured{PlayerTypes(0), 131073, Target::CITY};
    message.Init(captured, request);
    GameCore::Messages::CityCommand direct(captured, request);
    check(message.target == captured && message.request.from_user && direct.target == message.target &&
        direct.request.parameters == request.parameters, "init and construction");
    std::stringstream bytes;
    stream::Write(bytes, GameCore::Messages::CityCommand::type);
    message.PutInBufferBody(bytes);
    // Original linux-city-keep/native-city-keep-1/action/command.bin.
    Hash digest = 2166136261u;
    for (unsigned char byte : bytes.str()) digest = (digest ^ byte) * 16777619u;
    check(bytes.str().size() == 32 && digest == 0xb53dff51, "archived keep message fingerprint");
    Hash type;
    stream::Read(bytes, type);
    GameCore::Messages::CityCommand received;
    received.SetFromBufferBody(bytes, handlers);
    check(type == GameCore::Messages::CityCommand::type && received.target == captured && received.request.type == 4 &&
        !received.request.from_user && received.request.parameters != request.parameters &&
        std::get<Id>(received.request.Decode(nullptr).parameters) == 0x029a5a40, "body reader");
}

void citizen_commands() {
    Fixture f;
    WorkerYield focus[3]{{0}, {1}, {2}};
    using Hex = FoundCity::CityHexspace;
    std::vector<WorkerPlot> plots(Hex::GetNumPlots());
    f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                     {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
    f.defs.terrain_changes = {{100, {PlotYield::food, 2}}, {101, {PlotYield::production, 4}}};
    for (auto& plot : f.yields.plots) plot.terrain = 0;
    for (Id i = 0; i < Id(plots.size()); ++i) {
        plots[i].location = Hex::GetPlotFromCityIndex(f.map, f.city, i)->location;
        plots[i].working_city_matches = i == 0 || i == 1 || i == 3;
        const auto* plot = f.map.GetPlot(plots[i].location);
        f.yields.plots.at(plot->index).terrain = i == 3 ? 1 : 0;
    }
    f.cities.workers = [&](GameCore::City::Instance& city) {
        WorkerInputs jobs{city.key, plots, focus};
        jobs.food_surplus_q8 = [] { return 0; };
        jobs.yield_rules = &f.yields;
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
    f.live.context = [&](GameCore::City::Instance& record) {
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
        f.api.CanStart({PlayerTypes(0), 42, Target::GAME_RELIGION}, manage, args) && !f.api.CanStart(actor, manage, {}) &&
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
    GameCore::Player::Treasury treasury{0};
    Simulation::Religion::FaithInputs faith{f.faith};
    CityPurchase purchase{f.queue, 42, treasury, f.grants.State(0).religion, faith, f};
    f.live.purchase = [&](GameCore::City::Instance& city) {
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
    f.live.context = [&](GameCore::City::Instance& city) {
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
    Request typed;
    check(commands::Purchase::MakeRequest(handlers, 20, 0, typed), "typed Scout request");
    auto& params = dynamic_cast<req::Purchase&>(*typed.parameters);
    params.yield = PurchaseYield::gold;
    CityCommandManager manager{f.processor, &purchase};
    const auto decoded = typed.Decode(&f.map);
    check(manager.CanStart(decoded), "typed Scout resolves XP2 placement and cost");
    treasury.SetGoldBalance(price - 1);
    check(!manager.CanStart(decoded) && manager.CanStart(decoded, true) && f.order.empty(),
        "typed Scout checks the live balance only outside preview");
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
    GameCore::Messages::CityCommand queued;
    queued.SetFromBufferBody(wire, handlers);
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    delivery.BindCityCommands(f.live);
    delivery.QueueMessage(0, Simulation::Messages::Encode(queued));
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

void name_city() {
    Fixture f;
    constexpr auto hash = CityCommand::name_city;
    const auto* handler = dynamic_cast<const commands::NameCity*>(handlers.GetHandlerFromHash(hash));
    check(handler && handler->GetType() == 7 && handler->UpdatesEndTurnBlockingState(), "name registration");
    auto shared = handler->MakeParameters();
    auto* params = handler->EditParameters(shared.get());
    check(params && params == handler->GetParameters(shared.get()) && !handler->EditParameters(nullptr) &&
        !handler->GetParameters(nullptr) && std::get<String::BasicU8>(params->Decode(nullptr)) == "",
        "name defaults and shared identity");
    Arguments args{{key::modifiers, UINT32_MAX}, {key::flags, 11}};
    args.fields.SetVariant(key::name, "Ålesund");
    check(params->Read(args.fields) && params->Read(::Data::TypedVariantMap{}) &&
        std::get<String::BasicU8>(params->Decode(nullptr)) == "Ålesund", "absent name keeps value");
    ::Data::TypedVariantMap scalar;
    scalar.SetVariant(key::name, 123);
    check(params->Read(scalar) && std::get<String::BasicU8>(params->Decode(nullptr)) == "",
        "scalar has no string buffer");

    f.city.name = "Ålesund";
    auto add = [&](Id owner, Hash id, const char* name) {
        f.cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            f.grants.State(owner).religion).first->second.name = name;
    };
    add(0, 3, "Ålesund 1");
    add(0, 1, "Ålesund 2");
    add(1, 3, "Ålesund 3");
    f.cities.dispatch = [&](FoundCity::Step step, auto* city, auto*, Id) {
        check(step == FoundCity::Step::renamed && city == &f.city && city->name == "Ålesund 3", "rename signal");
        f.order += 'S';
    };
    f.cities.city_report = [&](Hash event, Target target) {
        check(event == 0xd4820ab3 && target == actor, "rename report");
        f.order += 'R';
    };
    f.live.context = [&](GameCore::City::Instance& city) {
        CityCommandContext ctx{f.transfers, city};
        ctx.center_district = {0, 73};
        ctx.report_command = [&](WorkerCityID id, WorkerCityID site, Hash command, Id value) {
            check(id == f.city.key && site == WorkerCityID{0, 73} && command == hash && !value, "base report");
            f.order += 'C';
        };
        return ctx;
    };
    check(f.api.CanStart(actor, hash, args) && f.order.empty(), "can name without mutation");
    f.api.Request(actor, hash, args);
    check(f.sent.size() == 1 && f.sent.front().request.parameters->modifiers == UINT32_MAX,
        "name broadcast and unsigned modifiers");
    std::stringstream wire;
    f.sent.front().PutInBufferBody(wire);
    check(wire.str().size() == 36 && wire.str()[16] == 1 && wire.str()[24] == 8 &&
        wire.str().substr(28) == "Ålesund", "version and counted UTF8 bytes");
    GameCore::Messages::CityCommand restored;
    restored.SetFromBufferBody(wire, handlers);
    check(restored.request.type == 7 && restored.request.flags == 11 &&
        restored.request.parameters->modifiers == UINT32_MAX, "name request round trip");
    f.transfers.paused = true;
    check(!f.api.CanStart(actor, hash, args) && f.api.CanStart(actor, hash, args, true), "pause gates execution");
    restored.Execute(f.live);
    check(f.city.name == "Ålesund" && f.order.empty(), "paused delivery rejected");
    f.transfers.paused = false;
    restored.Execute(f.live);
    check(f.city.name == "Ålesund 3" && f.order == "SRCBB", "own-city collisions then reports and blockers");
    f.order.clear();
    restored.request.parameters.reset();
    restored.Execute(f.live);
    check(f.city.name == "Ålesund 3" && f.order == "BB", "null payload skips base start");
    f.unchanged_rng();
}

void routing() {
    Fixture f;
    GameCore::City::Commands::Manager custom;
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
    const GameCore::Exports::CityCommands api{cache};
    for (std::int16_t owner : {-1, 64}) {
        const Target bad{PlayerTypes(owner), 42, Target::CITY};
        cache.RequestCommand(bad, 91, {});
        api.Request(bad, 91, {});
        check(!api.CanStart(bad, 91, {}) && !cache.CanStartCommand(bad, 91, {}), "bad owner");
        GameCore::Messages::CityCommand(bad, {}).Execute(live);
    }
    cache.RequestCommand(actor, 10, {});
    api.Request(actor, 10, {});
    check(f.sent.empty(), "owner and registration gates");
    api.Request({PlayerTypes(63), 42, ComponentID::CITY}, 91, {});
    cache.RequestCommand({PlayerTypes(0), 99, ComponentID::CITY}, 91, {});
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
        purchase_handlers();
        construction();
        archived_keep();
        citizen_commands();
        queued_purchase();
        name_city();
        routing();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c7b250 CityCommands::operator delete
// XP2 test 0x2c7b260 CityCommands::operator new
// XP2 test 0x2c7b270 CityCommands::CityCommands
// XP2 test 0x2c7b290 CityCommands::~CityCommands
// XP2 test 0x2c7b2a0 CityCommands::QueryInterface
// XP2 test 0x2c7b300 CityCommands::Destroy
// XP2 test 0x2c7b590 CityCommands::IncrementReference
// XP2 test 0x2c7b5a0 CityCommands::DecrementReference

// XP2 test 0x2d21290 CityCommand::DebugPrintBody

// XP2 test 0x281cbd0 ClassParameters::toString

// XP2 test 0x28209d0 ClassParameters::toString
// XP2 test 0x281a930 ClassParameters::toString
// XP2 test 0x2819660 ClassParameters::toString
// XP2 test 0x281ec20 ClassParameters::toString
// XP2 test 0x281ded0 ClassParameters::toString
// XP2 test 0x2819c60 ClassParameters::toString
