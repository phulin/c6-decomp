#include "GameCore/Messages/Factory.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Processor.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::CityOperations;
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void messages() {
    auto message = Simulation::Test::CreateMessage(GameCore::Messages::CityOperation{});
    check(std::string_view(message->name) == "CityOperation" && std::string_view(message->name) == GameCore::Messages::CityOperation::GetInstanceName() &&
          message->type == 0x7ce9adc2 && message->GetUnreadiesTurn() && message->owner == -1 &&
          message->city == UINT32_MAX && !message->request.from_user, "city message defaults");
    GameCore::City::Operations::Operation empty;
    check(empty.operation == -1 && !empty.parameters && !empty.flags, "base operation defaults");
    BuildRequest request;
    request.operation = 3;
    request.flags = 27;
    request.parameters = std::make_shared<BuildParameters>();
    request.mode = BuildInsertMode::move;
    request.index = 6;
    request.source = 2;
    request.from_user = true;
    empty = request;
    GameCore::Messages::CityOperation copied{1, 65537, request};
    message->Init(1, 65537, request);
    request.parameters->modifiers = 4;
    request.flags = 5;
    for (const auto* m : {message.get(), &copied})
        check(m->owner == 1 && m->city == 65537 && m->request.parameters == empty.parameters &&
              m->request.parameters->modifiers == 4 && m->request.flags == 27 && empty.flags == 27 &&
              m->request.operation == 3 && m->request.mode == BuildInsertMode::move &&
              m->request.index == 6 && m->request.source == 2 && m->request.from_user,
              "request assignment shares parameters and copies queue fields");
}

std::string words(std::initializer_list<Hash> values) {
    std::string out;
    for (const auto value : values)
        for (unsigned shift = 0; shift < 32; shift += 8)
            out += static_cast<char>(value >> shift);
    return out;
}

void streams() {
    using Kind = ProductionKind;
    GameCore::Phase::Processor turns;
    GameCore::City::Operations::Manager manager{turns, 0};
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    constexpr Hash b = 0xd26a83b4, u = 0xe9b57b30, d = 0x82000052, p = 0x10008425;
    const Hash buildings[]{b, b + 1}, units[]{u, u + 1}, districts[]{d, d + 1}, projects[]{p, p + 1};
    const Hash rb[]{b + 1, b}, ru[]{u + 1, u}, rd[]{d + 1, d}, rp[]{p + 1, p};
    Codec codec{manager, map, {buildings}, {units}, {districts}, {projects}};
    Codec reverse{manager, map, {rb}, {ru}, {rd}, {rp}};
    const auto indices = [](const auto& table, Hash hash) {
        check(Serialization::IndexToHash(0, table) == hash && Serialization::IndexToHash(hash, table) == hash &&
              Serialization::IndexToHash(4, table) == UINT32_MAX && Serialization::IndexToHash(-1, table) == UINT32_MAX &&
              Serialization::HashToIndex(hash + 1, table) == 1 && Serialization::HashToIndex(1, table) == 1 &&
              Serialization::HashToIndex(123456, table) == -1, "definition lookup and sentinel");
        std::stringstream stream;
        Serialization::WriteIndexToHash(stream, 0, table);
        Serialization::WriteIndexToHash(stream, 1, table);
        check(stream.str() == words({hash, hash + 1}) && Serialization::ReadHashToIndex(stream, table) == 0 &&
              Serialization::ReadHashToIndex(stream, table) == 1, "typed hash stream");
    };
    indices(codec.buildings, b);
    indices(codec.units, u);
    indices(codec.districts, d);
    indices(codec.projects, p);
    const Hash sparse[]{UINT32_MAX, d, d};
    const ProductionHashes borrowed{sparse};
    check(Serialization::HashToIndex(d, borrowed) == 1 &&
          Serialization::HashToIndex(UINT32_MAX, borrowed) == -1 &&
          Serialization::IndexToHash(0, borrowed) == UINT32_MAX, "borrowed missing and duplicate rows");
    BuildRequest request;
    manager.build.MakeUnit(0, 2, request);
    request.mode = BuildInsertMode::insert_at;
    request.index = 6;
    request.source = -1;
    request.flags = 0x80000002;
    request.from_user = true;
    auto& params = *request.parameters;
    params.SetBuildingType(0);
    params.SetUnitType(0);
    params.SetMilitaryFormationType(2);
    params.SetDistrictType(0);
    params.SetProjectType(0);
    params.SetModifiers(19);
    params.SetLocation({19, 11}, map);
    check(params.plot == 503 && params.formation == 2, "current map location");
    std::stringstream payload;
    codec.WriteParameters(payload, params);
    const auto fields = words({1, b, u, 2, d, p, 19, 19, 11});
    check(payload.str() == fields, "version one carries all four slots in field order");
    BuildParameters decoded;
    reverse.ReadParameters(payload, decoded);
    for (auto k : {Kind::unit, Kind::building, Kind::district, Kind::project})
        check(decoded.Type(k) == 1, "read by hash after row reordering");
    GameCore::Messages::CityOperation sent{3, 65537, request};
    sent.component_type = 5;
    std::stringstream stream;
    codec.PutInBufferBody(stream, sent);
    const auto body = words({0x50003, 65537, 0, 0}) + fields + words({4, 6, UINT32_MAX});
    check(stream.str() == body, "request omits transport flag and operation flags");
    GameCore::Messages::CityOperation received;
    reverse.SetFromBufferBody(stream, received);
    check(received.city == 65537 && received.owner == 3 && received.component_type == 5 &&
          received.request.parameters->item == ProductionItem{Kind::unit, 1} &&
          received.request.index == 6 && received.request.mode == BuildInsertMode::insert_at &&
          received.request.source == -1 && !received.request.flags && !received.request.from_user,
          "live handler allocates request parameters");
    std::stringstream again;
    reverse.PutInBufferBody(again, received);
    check(again.str() == body, "inactive fields survive a round trip");
    for (auto k : {Kind::unit, Kind::building, Kind::district, Kind::project, static_cast<Kind>(7)}) {
        params.item = {k, 0};
        std::stringstream encoded;
        GameCore::AI::ValueManager definitions{};
        Serialization::OStream output{encoded, definitions, {}};
        output.city_operations = &codec;
        auto* handler = manager.GetHandler(request.operation);
        check(handler && handler->Write(output, request), "virtual operation writer");
        std::string expected = words({2, 0, Hash(k), 0x80000002});
        if (k == Kind::unit) expected += words({u, 2});
        if (k == Kind::building) expected += words({b});
        if (k == Kind::district) expected += words({d});
        if (k == Kind::project) expected += words({p});
        expected += words({19, 19, 11});
        check(encoded.str() == expected, "version two encodes selected type and flags");
        GameCore::City::Operations::Operation stored;
        Serialization::IStream input{encoded, definitions, {}};
        input.city_operations = &reverse;
        check(handler->Read(input, stored), "virtual operation reader");
        check(stored.operation == 0 && stored.flags == request.flags &&
              stored.parameters->item == ProductionItem{k, k == static_cast<Kind>(7) ? -1 : 1} &&
              stored.parameters->formation == (k == Kind::unit ? 2 : -1) &&
              stored.parameters->plot == 503 && stored.parameters->modifiers == 19, "typed saved operation");
    }
    std::stringstream empty;
    codec.WriteRequest(empty, BuildRequest{});
    BuildRequest missing;
    codec.ReadRequest(empty, missing);
    check(!missing.parameters && missing.operation == -1 && empty.str().size() == 20, "unregistered operation");
    std::istringstream short_body(body.substr(0, body.size() - 1));
    try {
        codec.SetFromBufferBody(short_body, received);
        throw std::logic_error("accepted truncated operation");
    } catch (const std::runtime_error&) {}
}

void dispatch() {
    GameCore::Phase::Processor turns;
    turns.phase = 0;
    turns.phases[0].mode = GameCore::Definition::TurnPhase::simultaneous;
    auto& player = turns.players[0];
    player.human = true;
    GameCore::City::Operations::Manager manager{turns, 0};
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::City::BuildQueue queue;
    queue.entries.push_back({{ProductionKind::building, 0}});
    queue.buildings_q8.resize(1);
    queue.construction_plots.resize(1, -1);
    Cache cache{manager, map, queue};
    GameCore::Exports::CityOperations api{cache};
    constexpr Hash city = 65536, build = CityBuildOperation::hash;
    const Data::TypedVariantMap edit{{0xac2fdc09, {3, 0xa7792282}}};
    std::string calls;
    std::vector<GameCore::Messages::CityOperation> messages;
    cache.find = [&](Hash id) {
        calls += 'f';
        return id == city ? &queue : nullptr;
    };
    cache.broadcast = [&](const auto& message) {
        calls += 's';
        messages.push_back(message);
    };
    cache.lock = [&](bool acquire) { calls += acquire ? '+' : '-'; };
    cache.update_blocking = [&](Id owner) {
        check(!owner, "update queue owner");
        calls += 'b';
    };
    check(!cache.player.IsTurnActive() && !cache.player.CanUnreadyTurn() &&
          !GameCore::Cache::Player::Instance{turns, -1}.CanUnreadyTurn(), "invalid player slots");
    player.valid = player.alive = true;
    check(cache.player.CanUnreadyTurn(), "simultaneous human allowed");
    player.needs_activation = true;
    check(!cache.player.CanUnreadyTurn(), "pending activation");
    player.needs_activation = false;
    turns.turn_complete = true;
    cache.RequestOperation(0, city, build, edit);
    turns.turn_complete = false;
    api.Request(0, city, build, edit);
    RequestCityOperation(cache, 0, city, 0, edit);
    cache.RequestOperation(-1, city, build, edit);
    api.Request(64, city, build, edit);
    check(calls.empty(), "inactive exports, processing and invalid context operation");
    RequestCityOperation(cache, 0, city, build, edit);
    check(calls == "s" && messages.front().request.mode == BuildInsertMode::remove_front,
          "context accepts build for player who can unready");
    cache.player.SetTurnActive(true);
    api.Request(0, city + 1, build, edit);
    api.Request(0, city, build, {});
    api.Request(0, city, build, edit);
    check(calls == "sss", "decode without looking up destination");
    calls.clear();
    GameCore::Messages::CityOperation{}.Execute(cache);
    messages[1].Execute(cache);
    check(calls == "f" && queue.GetSize() == 1, "invalid owner and missing city skip blockers");
    calls.clear();
    check(!cache.CanStartOperation(64, city, build, edit, false) &&
          !cache.CanStartOperation(0, city, 0, edit, false) &&
          !cache.CanStartOperation(0, 99, build, edit, false) && calls == "ff", "decode precedes lock");
    calls.clear();
    manager.paused = true;
    check(!cache.CanStartOperation(0, city, build, edit, false) &&
          cache.CanStartOperation(0, city, build, edit, true) &&
          !api.CanStart(0, city, build, edit, false) && api.CanStart(0, city, build, edit, true) &&
          calls == "f+-f+-ff", "only cache validation locks, previews ignore pause");
    calls.clear();
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    Codec codec{manager, map};
    delivery.BindCityOperations(codec, cache);
    delivery.QueueMessage(0, Simulation::Messages::Encode(messages[0], codec));
    delivery.ProcessMessages();
    check(calls == "fb" && queue.GetSize() == 1, "resolved city refreshes blocking after rejected Add");
    manager.paused = false;
    delivery.QueueMessage(0, Simulation::Messages::Encode(messages[2], codec));
    delivery.ProcessMessages();
    check(calls == "fbfb" && !queue.Front(), "remove front at delivery");
}
} // namespace

void city_operation_base_handler_tests();

int main() {
    try {
        ::messages();
        streams();
        dispatch();
        city_operation_base_handler_tests();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x27e2430 Instance::Initialize
// XP2 test 0x27e2750 Instance::Fill
// XP2 test 0x27e2790 Instance::Fill
// XP2 test 0x27e2b50 Instance::Update
// XP2 test 0x27e2f40 Instance::IsBarbarian
// XP2 test 0x27e2f80 Instance::GetYieldRate
// XP2 test 0x27e2fe0 Instance::GetCategoryScore
// XP2 test 0x27e3040 Instance::GetCivilianLoyalty
// XP2 test 0x27e30a0 Instance::GetFavor
// XP2 test 0x27e30d0 Instance::GetFavorPerTurn
// XP2 test 0x27e3150 Instance::GetFavorPerTurnToolTip
// XP2 test 0x27e31f0 Instance::GetFavorEnteringCongress
// XP2 test 0x27e3220 Instance::IsTurnActiveComplete

// XP2 test 0x2c7be60 CityOperations::operator delete
// XP2 test 0x2c7be70 CityOperations::operator new
// XP2 test 0x2c7be80 CityOperations::CityOperations
// XP2 test 0x2c7bea0 CityOperations::~CityOperations
// XP2 test 0x2c7beb0 CityOperations::QueryInterface
// XP2 test 0x2c7bf10 CityOperations::Destroy
// XP2 test 0x2c7c140 CityOperations::IncrementReference
// XP2 test 0x2c7c150 CityOperations::DecrementReference

// XP2 test 0x2d217b0 CityOperation::DebugPrintBody
