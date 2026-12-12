#include "c6/city_operation_requests.hpp"
#include "c6/turn.hpp"

#include <iostream>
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
    messages[0].Execute(cache);
    check(calls == "fb" && queue.GetSize() == 1, "resolved city refreshes blocking after rejected Add");
    manager.paused = false;
    messages[2].Execute(cache);
    check(calls == "fbfb" && !queue.Front(), "remove front at delivery");
}
} // namespace

int main() {
    try {
        messages();
        dispatch();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
