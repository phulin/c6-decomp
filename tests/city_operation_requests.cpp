#include "c6/messages.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/turn.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::city_operations;
void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void messages() {
    auto message = Message::CreateMessage();
    check(message->name == "CityOperation" && message->name == Message::GetInstanceName() &&
          message->type == 0x7ce9adc2 && message->GetUnreadiesTurn() && message->owner == -1 &&
          message->city == UINT32_MAX && !message->request.from_user, "city message defaults");
    BuildOperation empty;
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
    Message copied{1, 65537, request};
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
    Processor turns;
    CityOperationManager manager{turns, 0};
    Map map{44, 26, true, false};
    constexpr Hash b = 0xd26a83b4, u = 0xe9b57b30, d = 0x82000052, p = 0x10008425;
    const Hash buildings[]{b, b + 1}, units[]{u, u + 1}, districts[]{d, d + 1}, projects[]{p, p + 1};
    const Hash rb[]{b + 1, b}, ru[]{u + 1, u}, rd[]{d + 1, d}, rp[]{p + 1, p};
    Codec codec{manager, map, {buildings}, {units}, {districts}, {projects}};
    Codec reverse{manager, map, {rb}, {ru}, {rd}, {rp}};
    const auto indices = [](const auto& table, Hash hash) {
        check(table.IndexToHash(0) == hash && table.IndexToHash(static_cast<Id>(hash)) == hash &&
              table.IndexToHash(4) == UINT32_MAX && table.IndexToHash(-1) == UINT32_MAX &&
              table.HashToIndex(hash + 1) == 1 && table.HashToIndex(1) == 1 &&
              table.HashToIndex(123456) == -1, "definition lookup and sentinel");
        std::stringstream stream;
        table.WriteIndexToHash(stream, 0);
        table.Write(stream, 1);
        check(stream.str() == words({hash, hash + 1}) && table.Read(stream) == 0 &&
              table.Read(stream) == 1, "typed hash stream");
    };
    indices(codec.buildings, b);
    indices(codec.units, u);
    indices(codec.districts, d);
    indices(codec.projects, p);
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
    Message sent{3, 65537, request};
    sent.component_type = 5;
    std::stringstream stream;
    codec.PutInBufferBody(stream, sent);
    const auto body = words({0x50003, 65537, 0, 0}) + fields + words({4, 6, UINT32_MAX});
    check(stream.str() == body, "request omits transport flag and operation flags");
    Message received;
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
        codec.WriteBuild(encoded, request);
        std::string expected = words({2, 0, Hash(k), 0x80000002});
        if (k == Kind::unit) expected += words({u, 2});
        if (k == Kind::building) expected += words({b});
        if (k == Kind::district) expected += words({d});
        if (k == Kind::project) expected += words({p});
        expected += words({19, 19, 11});
        check(encoded.str() == expected, "version two encodes selected type and flags");
        BuildOperation stored;
        reverse.ReadBuild(encoded, stored);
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
    Processor turns;
    turns.phase = 0;
    turns.phases[0].mode = TurnPhase::simultaneous;
    auto& player = turns.players[0];
    player.human = true;
    CityOperationManager manager{turns, 0};
    Map map{44, 26, true, false};
    CityBuildQueue queue;
    queue.entries.push_back({{ProductionKind::building, 0}});
    queue.buildings_q8.resize(1);
    queue.construction_plots.resize(1, -1);
    Cache cache{manager, map, queue};
    CityOperations api{cache};
    constexpr Hash city = 65536, build = CityBuildOperation::hash;
    const BuildFields edit{{0xac2fdc09, 0xa7792282}};
    std::string calls;
    std::vector<Message> messages;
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
          !CachedTurn{turns, -1}.CanUnreadyTurn(), "invalid player slots");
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
    cache.player.active = true;
    api.Request(0, city + 1, build, edit);
    api.Request(0, city, build, {});
    api.Request(0, city, build, edit);
    check(calls == "sss", "decode without looking up destination");
    calls.clear();
    Message{}.Execute(cache);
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
    c6::messages::Manager delivery;
    delivery.Initialize();
    Codec codec{manager, map};
    delivery.BindCityOperations(codec, cache);
    delivery.QueueMessage(0, c6::messages::Encode(messages[0], codec));
    delivery.ProcessMessages();
    check(calls == "fb" && queue.GetSize() == 1, "resolved city refreshes blocking after rejected Add");
    manager.paused = false;
    delivery.QueueMessage(0, c6::messages::Encode(messages[2], codec));
    delivery.ProcessMessages();
    check(calls == "fbfb" && !queue.Front(), "remove front at delivery");
}
} // namespace

int main() {
    try {
        ::messages();
        streams();
        dispatch();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Instance
// XP2 test 0x27e2300
void test_0x27e2300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2300";
}
// XP2 test 0x27e23f0
void test_0x27e23f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e23f0";
}
// XP2 test 0x27e2430
void test_0x27e2430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2430";
}
// XP2 test 0x27e2a00
void test_0x27e2a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2a00";
}
// XP2 test 0x27e2b50
void test_0x27e2b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2b50";
}
// XP2 test 0x27e2f00
void test_0x27e2f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2f00";
}
// XP2 test 0x27e2b40
void test_0x27e2b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2b40";
}
// XP2 test 0x27063a0
void test_0x27063a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27063a0";
}
// XP2 test 0x279b930
void test_0x279b930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b930";
}
// XP2 test 0x279b5a0
void test_0x279b5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b5a0";
}
// XP2 test 0x27796d0
void test_0x27796d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27796d0";
}
// XP2 test 0x2706370
void test_0x2706370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2706370";
}
// XP2 test 0x278a410
void test_0x278a410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x278a410";
}
// XP2 test 0x279b980
void test_0x279b980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b980";
}
// XP2 test 0x27e2f40
void test_0x27e2f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2f40";
}
// XP2 test 0x280edf0
void test_0x280edf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x280edf0";
}
// XP2 test 0x278a400
void test_0x278a400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x278a400";
}
// XP2 test 0x279b970
void test_0x279b970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b970";
}
// XP2 test 0x27e3220
void test_0x27e3220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3220";
}
// XP2 test 0x2c8d250
void test_0x2c8d250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c8d250";
}
// XP2 test 0x2c8d240
void test_0x2c8d240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c8d240";
}
// XP2 test 0x279b950
void test_0x279b950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b950";
}
// XP2 test 0x27e2fe0
void test_0x27e2fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2fe0";
}
// XP2 test 0x27e3040
void test_0x27e3040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3040";
}
// XP2 test 0x27e30a0
void test_0x27e30a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e30a0";
}
// XP2 test 0x27e30d0
void test_0x27e30d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e30d0";
}
// XP2 test 0x27e3150
void test_0x27e3150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3150";
}
// XP2 test 0x27e31f0
void test_0x27e31f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e31f0";
}
// XP2 test 0x279b960
void test_0x279b960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279b960";
}
// XP2 test 0x2c8d230
void test_0x2c8d230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c8d230";
}
// XP2 test 0x27e2f80
void test_0x27e2f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2f80";
}
// XP2 test 0x27e32a0
void test_0x27e32a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32a0";
}
// XP2 test 0x27e32b0
void test_0x27e32b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32b0";
}
// XP2 test 0x27e32c0
void test_0x27e32c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32c0";
}
// XP2 test 0x27e32d0
void test_0x27e32d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32d0";
}
// XP2 test 0x27e32e0
void test_0x27e32e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32e0";
}
// XP2 test 0x27e32f0
void test_0x27e32f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e32f0";
}
// XP2 test 0x27e3300
void test_0x27e3300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3300";
}
// XP2 test 0x27e3310
void test_0x27e3310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3310";
}
// XP2 test 0x27e3320
void test_0x27e3320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3320";
}
// XP2 test 0x27e3330
void test_0x27e3330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3330";
}
// XP2 test 0x27e3340
void test_0x27e3340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3340";
}
// XP2 test 0x27e3350
void test_0x27e3350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3350";
}
// XP2 test 0x27e3360
void test_0x27e3360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3360";
}
// XP2 test 0x27e3370
void test_0x27e3370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3370";
}
// XP2 test 0x27e3380
void test_0x27e3380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3380";
}
// XP2 test 0x27e3390
void test_0x27e3390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e3390";
}
// XP2 test 0x27e33a0
void test_0x27e33a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e33a0";
}
// XP2 test 0x27e33b0
void test_0x27e33b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e33b0";
}
// XP2 test 0x27e33c0
void test_0x27e33c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e33c0";
}
// XP2 test 0x27e28d0
void test_0x27e28d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e28d0";
}
// XP2 test 0x27e28e0
void test_0x27e28e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e28e0";
}
// XP2 test 0x27e2900
void test_0x27e2900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2900";
}
// XP2 test 0x27e2960
void test_0x27e2960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2960";
}
// XP2 test 0x27e2910
void test_0x27e2910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2910";
}
// XP2 test 0x27e2920
void test_0x27e2920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2920";
}
// XP2 test 0x27e2930
void test_0x27e2930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2930";
}
// XP2 test 0x27e2940
void test_0x27e2940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2940";
}
// XP2 test 0x27e2950
void test_0x27e2950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2950";
}
// XP2 test 0x27e2970
void test_0x27e2970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2970";
}
// XP2 test 0x27e2980
void test_0x27e2980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2980";
}
// XP2 test 0x27e28f0
void test_0x27e28f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e28f0";
}
// XP2 test 0x27e2990
void test_0x27e2990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2990";
}
// XP2 test 0x27e29a0
void test_0x27e29a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29a0";
}
// XP2 test 0x27e29b0
void test_0x27e29b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29b0";
}
// XP2 test 0x27e29c0
void test_0x27e29c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29c0";
}
// XP2 test 0x27e29d0
void test_0x27e29d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29d0";
}
// XP2 test 0x27e29e0
void test_0x27e29e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29e0";
}
// XP2 test 0x27e29f0
void test_0x27e29f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e29f0";
}
// XP2 test 0x279e630
void test_0x279e630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279e630";
}
// XP2 test 0x279e580
void test_0x279e580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x279e580";
}
// XP2 test 0x28134a0
void test_0x28134a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28134a0";
}
// XP2 test 0x27e2750
void test_0x27e2750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2750";
}
// XP2 test 0x27e2790
void test_0x27e2790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27e2790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityOperations
// XP2 test 0x2c7be80
void test_0x2c7be80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7be80";
}
// XP2 test 0x2c7bea0
void test_0x2c7bea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7bea0";
}
// XP2 test 0x2c7beb0
void test_0x2c7beb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7beb0";
}
// XP2 test 0x2c7bf10
void test_0x2c7bf10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7bf10";
}
// XP2 test 0x2c7c140
void test_0x2c7c140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c140";
}
// XP2 test 0x2c7c150
void test_0x2c7c150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7c150";
}
// XP2 test 0x2c7be60
void test_0x2c7be60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7be60";
}
// XP2 test 0x2c7be70
void test_0x2c7be70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c7be70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityOperation
// XP2 test 0x271c970
void test_0x271c970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x271c970";
}
// XP2 test 0x2d21880
void test_0x2d21880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d21880";
}
// XP2 test 0x2d217b0
void test_0x2d217b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d217b0";
}
#endif // XP2 scaffold
