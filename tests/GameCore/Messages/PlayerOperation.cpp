#include "GameCore/Messages/Factory.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Messages/Manager.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation::PlayerOperations;
using enum Operation;

void check(bool success, const char* label) {
    if (!success) throw std::runtime_error(label);
}

std::string words(std::initializer_list<Hash> fields) {
    std::string out;
    for (auto word : fields)
        for (unsigned shift = 0; shift < 32; shift += 8)
            out += static_cast<char>(word >> shift);
    return out;
}

std::string half(std::uint16_t value) {
    return {static_cast<char>(value), static_cast<char>(value >> 8)};
}

void ownership() {
    GameCore::Player::Operations::Request first;
    first.type = progress_civic;
    first.mode = 1;
    first.EditParameters() = {{9, 2u}, {4, Array{9, 7}}, {9, 3u, "nine", true}};
    check(first.GetParameters().size() == 2 && first.GetParameters().begin()->first == 9 &&
          first.GetParameters().begin()->signed_integer && std::get<Hash>(first.parameters.at(9)) == 3,
          "replacement preserves original position");
    GameCore::Player::Operations::Request copy(first), assigned;
    check(&(assigned = first) == &assigned, "assignment returns destination");
    GameCore::Player::Operations::Request moved(std::move(copy));
    auto factory = Simulation::Test::CreateMessage(GameCore::Messages::PlayerOperation{});
    GameCore::Messages::PlayerOperation blank;
    check(std::string_view(factory->name) == "PlayerOperation" && std::string_view(GameCore::Messages::PlayerOperation::GetInstanceName()) == blank.name &&
          blank.type == 0xc45de12f && blank.GetUnreadiesTurn() && Hash(factory->request.type) == UINT32_MAX &&
          factory->request.mode == 2 && factory->request.parameters.empty(), "message defaults");
    factory->Init(7, first);
    GameCore::Messages::PlayerOperation sent(7, first);
    first.type = research;
    first.mode = 2;
    std::get<Array>(first.EditParameters()[4])[0] = 99;
    first.EditParameters().erase(9);
    for (const auto* q : {&assigned, &moved, &sent.request, &factory->request})
        check(q->type == progress_civic && q->mode == 1 && q->parameters == assigned.parameters &&
              std::get<Array>(q->parameters.at(4)) == Array{9, 7} && q->parameters.begin()->name == "nine",
              "request copies own arrays and names");
    check(sent.owner == 7 && factory->owner == 7, "explicit owner");
    factory->Init(-2, first);
    check(factory->owner == -2 && factory->request.parameters.size() == 1, "reinitialize replaces payload");
}

void streams() {
    std::stringstream fields;
    WriteOperation(fields, progress_civic);
    WriteMode(fields, -3);
    check(fields.str() == words({0x9fa5c528, 0xfffffffdu}) && ReadOperation(fields) == progress_civic &&
          ReadMode(fields) == -3, "fixed enum widths");

    std::stringstream empty;
    GameCore::Player::Operations::Request decoded;
    WriteRequest(empty, decoded);
    decoded.parameters[1] = 1u;
    ReadRequest(empty, decoded);
    check(empty.str() == words({UINT32_MAX, 2, 0}) && decoded.parameters.empty(), "empty clears map");

    GameCore::Player::Operations::Request order;
    order.type = research;
    order.mode = 1;
    order.parameters = {{Key::insert_mode, 0x39d9fbb1u}, {Key::tech, Array{5, 0xfffffffdu}, "TECH", true},
                        {7, std::string{"Ab"}}, {1, 0xffffffffu, "n", true}, {9, std::vector<std::uint8_t>{8, 9}}};
    const auto expected = words({0x6e273371, 1, 0x80000001, 5,
                                0xac2fdc09}) + half(0) + words({3, 0, 0, 0x39d9fbb1,
                                0x14b7f8a8}) + half(4) + "TECH" + words({2, 0x21000002, 4, 5, 0xfffffffdu,
                                7}) + half(0) + words({5, 0x21000003, 1}) + std::string{"Ab\0", 3} +
                                words({1}) + half(1) + "n" + words({2, 0, 0, 0xffffffff,
                                9}) + half(0) + words({5, 0x21000002, 1}) + half(0x0908);
    std::stringstream stream;
    WriteRequest(stream, order);
    check(stream.str() == expected, "key order, names, type tags, storage flags, widths and payloads");
    ReadRequest(stream, decoded);
    check(decoded.parameters == order.parameters && decoded.mode == 1 && decoded.type == research,
          "decode owned request");
    GameCore::Messages::PlayerOperation message(-13, order);
    std::stringstream buffer;
    message.PutInBufferBody(buffer);
    check(buffer.str() == words({0xfffffff3}) + expected, "signed player before request");
    buffer.put('x');
    GameCore::Messages::PlayerOperation received;
    received.SetFromBufferBody(buffer);
    check(buffer.get() == 'x' && received.owner == -13 && received.request.parameters == order.parameters,
          "body consumes exactly the payload");
    std::stringstream again;
    received.PutInBufferBody(again);
    check(again.str() == words({0xfffffff3}) + expected, "read and write preserve tags and ordering");

    for (auto header : {words({1}), words({0x80000002, 1})}) {
        std::istringstream in(words({17, 22}) + header + words({9, 3, 0, 0, 112}));
        ReadRequest(in, decoded);
        check(Hash(decoded.type) == 17 && decoded.mode == 22 && decoded.parameters == Parameters{{9, 112u}},
              "both unnamed header forms, no operation or mode validation");
    }

    order.parameters = {{Key::tech, Array{}}, {9, std::string{}}};
    std::stringstream zero;
    WriteRequest(zero, order);
    check(zero.str() == words({Hash(research), 1, 0x80000001, 2, Key::tech}) + half(0) +
          words({3, 0x20000000, 4, 0, 9}) + half(0) + words({5, 0x20000000, 1, 0}),
          "zero-length arrays have an inline payload");
    ReadRequest(zero, decoded);
    check(decoded.parameters == Parameters{{Key::tech, 0u}, {9, std::string{}}},
          "host drops empty array flag before dispatch");

    for (const auto& malformed : {expected.substr(0, expected.size() - 1), words({1, 2, 4097}),
             words({1, 2, 1, 3, 2, 0x21000001, 8}), words({1, 2, 1, 3, 10, 0x04000000, 0}),
             words({1, 2, 1, 3, 3, 0x82000000, 0}), words({1, 2, 0x80000001, 1, 3}) + half(9)}) {
        std::istringstream in(malformed);
        bool rejected = false;
        try { ReadRequest(in, decoded); } catch (const std::exception&) { rejected = true; }
        check(rejected, "reject short or unsupported variant records");
    }
}

struct Reports : Effects {
    std::vector<Hash> events;
    void ReportOperation(Id player, Hash type) override {
        check(player == 1, "acting player");
        events.push_back(type);
    }
    void UpdateEndTurnBlockingState(Id player) override {
        check(player == 1, "blocking owner");
        events.push_back(0);
    }
};

struct Observer : GameCore::Player::Operations::BaseHandler {
    Reports& reports;
    explicit Observer(Reports& sink) : GameCore::Player::Operations::BaseHandler(start_observer_mode), reports(sink) {}
    bool CanStart(bool visible, Parameters* result) const override {
        if (result) (*result)[7] = Hash(player);
        return !visible;
    }
    void Start() override { reports.events.push_back(1234); }
};

void dispatch() {
    GameCore::Phase::Processor turns;
    GameCore::Cache::Player::Instance player{turns, 1, false};
    const GameCore::Cache::Player::Instance* players[]{nullptr, &player};
    std::vector<GameCore::Messages::PlayerOperation> sent;
    GameCore::Cache::Player::Manager cache{players, [&](const GameCore::Messages::PlayerOperation& message) { sent.push_back(message); }};
    check(!cache.GetPlayer(0) && cache.GetPlayer(1) == &player && !cache.GetPlayer(2) &&
          !cache.GetPlayer(-1), "cache lookup");
    using GameCore::PlayerTypes;
    check(&cache.GetInstance() == &cache && cache.IsInitialized() && !cache.IsValid(PlayerTypes{-1}) &&
          !cache.IsValid(PlayerTypes{64}) && cache.GetValidPlayer(PlayerTypes{1}) == &player &&
          cache.GetPlayerToIndex()[1] == 0, "cached global and valid ID bounds");
    {
        const int mapping[]{-1, -1};
        GameCore::Cache::Player::Manager nested{players, {}, mapping};
        check(&cache.GetInstance() == &nested && nested.GetPlayer(1) && !nested.GetValidPlayer(PlayerTypes{1}),
              "unmapped cached slot excluded from valid players");
        nested.Uninitialize();
        check(!nested.IsInitialized() && !nested.GetPlayer(1), "cache teardown detaches borrowed slots");
    }
    check(&cache.GetInstance() == &cache, "nested cache release restores the live manager");
    Reports reports;
    GameCore::Player::Operations::Manager registry;
    registry.RegisterHandler(start_observer_mode, [&] { return std::make_unique<Observer>(reports); });
    Manager manager{registry, reports, 1, false, true, true, false};
    Parameters results;
    check(!CanStartPlayerOperation(manager, start_observer_mode, {}, true, &results) &&
          std::get<Hash>(results.at(7)) == 1 && CanStartPlayerOperation(manager, start_observer_mode, {}, false),
          "entry passes visibility and results to initialized handler");
    for (Id id : {-1, 0, 2, 64}) {
        manager.player = id;
        RequestPlayerOperation(cache, manager, start_observer_mode, {});
    }
    manager.player = 1;
    RequestPlayerOperation(cache, manager, unlock_policies, {});
    check(sent.empty(), "missing cache or inactive player");
    RequestPlayerOperation(cache, manager, start_observer_mode, {});
    check(sent.size() == 1 && reports.events.empty(), "observer bypass, execution deferred");
    sent.front().Execute(manager);
    check(reports.events == std::vector<Hash>{1234, Hash(start_observer_mode), 0},
          "handler, report and blocking despite inactive owner");

    player.SetTurnActive(true);
    reports.events.clear();
    sent.clear();
    GameCore::Game::Techs techs;
    techs.definitions = {{10}, {25}};
    Simulation::Test::SetResearchNodes(techs, {{0}, {1}});
    GameCore::Player::Techs science(techs);
    const Hash tech_hashes[]{0x80000000, 0x90000000};
    manager.technologies.emplace(techs, science, tech_hashes);
    Parameters input{{Key::tech, Array{tech_hashes[1], 0}}, {Key::insert_mode, 0x97fea5c6u}};
    check(!CanStartPlayerOperation(manager, research, input, false) &&
          CanStartPlayerOperation(manager, research, input, true), "validation uses live turn");
    RequestPlayerOperation(cache, manager, research, input);
    input.clear();
    check(sent.size() == 1 && sent[0].owner == 1 && sent[0].request.mode == 0,
          "submit uses cached turn and retains request");
    std::stringstream body;
    sent[0].PutInBufferBody(body);
    GameCore::Messages::PlayerOperation received;
    received.SetFromBufferBody(body);
    received.Execute(manager);
    manager.turn_active = true;
    manager.player = 0;
    received.Execute(manager);
    check(science.queue.empty() && reports.events.empty(), "live turn and player checked at dispatch");
    manager.player = 1;
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    std::vector<Id> looked_up;
    delivery.BindPlayerOperations([&](Id id) {
        looked_up.push_back(id);
        return id == manager.player ? &manager : nullptr;
    });
    for (Id owner : {-1, 64, 2, 1}) {
        received.owner = owner;
        delivery.QueueMessage(0, Simulation::Messages::Encode(received));
    }
    check(science.queue.empty(), "defer player operations until dispatch");
    delivery.ProcessMessages();
    check(looked_up == std::vector<Id>{2, 1}, "skip invalid and absent owners");
    check(science.queue == std::vector<Id>{1, 0} && reports.events == std::vector<Hash>{Hash(research), 0},
          "deserialized choice reaches live queue once");

    check(!CanStartPlayerOperation(manager, research, {}, false), "missing technology rejected");
    RequestPlayerOperation(cache, manager, research, {});
    RequestPlayerOperation(cache, manager, Operation(99), {});
    check(sent.size() == 3 && sent[1].request.type == research && sent[1].request.parameters.empty() &&
          Hash(sent[2].request.type) == UINT32_MAX, "failed conversions still sent with partial writes");
    reports.events.clear();
    sent[1].Execute(manager);
    sent[2].Execute(manager);
    check(science.queue == std::vector<Id>{1, 0} &&
          reports.events == std::vector<Hash>{Hash(research), 0, UINT32_MAX, 0},
          "failed conversions reach common reporting");
}
} // namespace

int main() {
    try {
        ownership();
        streams();
        dispatch();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2717a60 Manager::GetAliveIDs
// XP2 test 0x2722890 Manager::GetLocalPlayer
// XP2 test 0x27228a0 Manager::GetLocalObserver
// XP2 test 0x27228b0 Manager::ObserverCanSeePlayer
// XP2 test 0x27228e0 Manager::EditPlayer
// XP2 test 0x278a3d0 Manager::GetWasEverAlive
// XP2 test 0x278a430 Manager::GetAlive
// XP2 test 0x279b5c0 Manager::GetPlayerToID
// XP2 test 0x27a3090 Manager::GetWasEverAliveIDs
// XP2 test 0x27a6480 Manager::GetAliveMajors
// XP2 test 0x27a6490 Manager::GetAliveMajorIDs
// XP2 test 0x27a64a0 Manager::GetWasEverAliveMajors
// XP2 test 0x27a64b0 Manager::GetWasEverAliveMajorIDs
// XP2 test 0x27a64c0 Manager::GetAliveMinors
// XP2 test 0x27a64d0 Manager::GetAliveMinorIDs
// XP2 test 0x27a64e0 Manager::GetAliveBarbarians
// XP2 test 0x27a64f0 Manager::GetAliveBarbarianIDs
// XP2 test 0x27a6560 Manager::GetWasEverAliveCount
// XP2 test 0x27a6570 Manager::GetAliveMajorsCount
// XP2 test 0x27a6580 Manager::GetWasEverAliveMajorsCount
// XP2 test 0x27a6590 Manager::GetAliveMinorsCount
// XP2 test 0x27a65a0 Manager::GetAliveBarbariansCount
// XP2 test 0x27e3910 Manager::ClearLists
// XP2 test 0x27e39b0 Manager::Initialize
// XP2 test 0x27e3b10 Manager::AllocateInstance
// XP2 test 0x27e3cd0 Manager::InitializeLists
// XP2 test 0x27e3d80 Manager::DeallocateInstance
// XP2 test 0x27e3e30 Manager::Update
// XP2 test 0x27e3f00 Manager::UpdateLists
// XP2 test 0x27e4100 Manager::Update
// XP2 test 0x27e4120 Manager::Update
// XP2 test 0x27e41e0 Manager::IsAlive
// XP2 test 0x27e4220 Manager::IsBarbarian
// XP2 test 0x27e4260 Manager::IsMajor
// XP2 test 0x27e42a0 Manager::IsMinor
// XP2 test 0x27e44f0 Manager::EditValidPlayer

// XP2 test 0x2d26de0 PlayerOperation::DebugPrintBody
