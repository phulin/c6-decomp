#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace GameCore::Message;
using namespace GameCore::Message::SignalBase;
using Simulation::PlotCoord;
using Priority = GameCore::Player::Signals::Priority;
using Units = GameCore::Player::Signals::Units;
using Status = GameCore::Player::Signals::Status;
using Continue = std::function<Status()>;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Listener {
    int calls = 0;
    virtual bool start(Priority) { return false; }
    void activate(Priority p, bool ready) { calls += ready ? static_cast<int>(p) : 1; }
    void modify(int& value) { ++value; }
    Status process(Continue next) { return next(); }
    Units request(Priority, int, bool, unsigned id) { return {id, id}; }
};

struct Active : Listener {
    bool start(Priority) override { ++calls; return true; }
};

void slots() {
    Active active;
    Listener& receiver = active;
    auto* ptr = &receiver;
    auto method = &Listener::activate;
    auto first = Slot(ptr, method);
    auto second = Slot(receiver, method);
    method = nullptr;
    ptr = nullptr;
    auto copy = first;
    first = {};
    copy(Priority(7), true);
    second(Priority(7), false);
    check(active.calls == 8, "slots share the live owner and copy the member pointer");
    check(Slot(&receiver, &Listener::start)(Priority{}) && Slot(active, &Listener::start)(Priority{})
          && active.calls == 10, "both bindings honor virtual dispatch");
    int value = 8;
    Slot(&receiver, &Listener::modify)(value);
    check(value == 9, "slot preserves mutable references");
    check(Slot(&receiver, &Listener::request)(Priority{}, 0, false, 5) == Units{5, 5}, "aggregate return");
    auto token = std::make_shared<int>(1);
    Continue next = [token] { return Status::PROCESSED_STOP; };
    auto process = Slot(&receiver, &Listener::process);
    check(process(next) == Status::PROCESSED_STOP && token.use_count() == 2, "callback value released");
    try {
        process([token]() -> Status { throw 42; });
        check(false, "slot should propagate");
    } catch (int code) {
        check(code == 42 && token.use_count() == 2, "slot unwinds copied argument");
    }
}

void invoke() {
    CollectorDefault<void> all;
    check(all(), "void collector continues");
    all.Result();
    int value = 0;
    CollectorInvocation<CollectorDefault<void>, void()> empty;
    check(empty.Invoke(all, [&] { ++value; }) && value == 1, "nullary invocation");
    CollectorInvocation<CollectorDefault<void>, void(int&, const int*, int, int, int, int, int)> many;
    int extra = 4;
    check(many.Invoke(all, [](int& out, const int* add, int a, int b, int c, int d, int e) {
        out += *add + a - b + c - d + e;
    }, value, &extra, 4, 2, 7, 3, 9) && value == 20, "stack arguments and references");
    CollectorOr<bool> any;
    check(!any.Result() && any(false) && !any.Result() && any(true) && any(false) && any.Result(),
          "OR is sticky and always continues");
    CollectorInvocation<CollectorOr<bool>, bool(int&)> test;
    check(test.Invoke(any, [](int& x) { --x; return false; }, value) && value == 19 && any.Result(),
          "return collector continuation, not callback result");
    GameCore::Player::Signals player;
    Active active;
    auto before = player.start_new_turn.Subscribe(Slot<Listener>(&active, &Listener::start));
    auto after = player.start_new_turn.Subscribe([&](Priority) { ++active.calls; return false; });
    check(player.start_new_turn.Dispatch(Priority{}) && active.calls == 2, "OR visits the next subscriber");
    before.Unsubscribe();
    check(!player.start_new_turn.Dispatch(Priority{}) && active.calls == 3, "fresh result per dispatch");
    Signal<void(Priority, bool)> notify(Slot(active, &Listener::activate));
    auto handle = notify.Subscribe(Slot(active, &Listener::activate));
    notify.Dispatch(Priority(2), true);
    check(active.calls == 7, "void dispatch reaches both subscribers");
}

void first_valid() {
    GameCore::Player::Signals::CollectorFirstValid<PlotCoord> first;
    auto& result = first.Result();
    check(result == PlotCoord::Default() && first({7, -9999}) && !result.IsValid(), "invalid plot ignored");
    CollectorInvocation<decltype(first), PlotCoord(GameCore::PlayerTypes, int)> invocation;
    check(invocation.Invoke(first, [](auto, int y) { return PlotCoord{3, y}; }, GameCore::PlayerTypes{}, 6)
          && first({9, 9}) && result == PlotCoord{3, 6}, "first valid plot retained");
    GameCore::Player::Signals player;
    int calls = 0;
    auto a = player.request_camp_location.Subscribe([](auto, int) { return PlotCoord{1, 2}; });
    auto b = player.request_camp_location.Subscribe([&](auto, int) { ++calls; return PlotCoord{8, 8}; });
    check(player.request_camp_location.Dispatch(GameCore::PlayerTypes{}, 5) == PlotCoord{1, 2} && calls == 1,
          "valid result does not end dispatch");
}

void vectors() {
    GameCore::Player::Signals::CollectorVector<Units> values;
    auto& result = values.Result();
    check(result.empty() && values({}) && values({2, 2}) && values({1}) && result == Units{2, 2, 1},
          "ordered append including duplicates");
    CollectorInvocation<decltype(values), Units(Priority, int, bool, unsigned)> invocation;
    check(invocation.Invoke(values, [](auto, int, bool, unsigned n) { return Units{n}; }, Priority{}, 0, false, 3)
          && result == Units{2, 2, 1, 3}, "collector owns appended temporary elements");
    struct Reject {
        bool operator()(std::vector<std::shared_ptr<int>>) { throw 9; }
    } reject;
    CollectorInvocation<Reject, std::vector<std::shared_ptr<int>>()> unwind;
    auto token = std::make_shared<int>(1);
    try {
        unwind.Invoke(reject, [&] { return std::vector{token}; });
        check(false, "collector should propagate");
    } catch (int code) {
        check(code == 9 && token.use_count() == 1, "temporary result released on collector failure");
    }
    GameCore::Player::Signals player;
    Listener listener;
    auto a = player.request_units.Subscribe(Slot(&listener, &Listener::request));
    auto b = player.request_units.Subscribe([](auto, int, bool, unsigned) { return Units{9}; });
    auto saved = player.request_units.Dispatch(Priority{}, 1, true, 8u);
    static_assert(!std::is_reference_v<decltype(player.request_units.Dispatch(Priority{}, 1, true, 8u))>);
    check(player.request_units.Dispatch(Priority{}, 1, true, 4u) == Units{4, 4, 9} && saved == Units{8, 8, 9},
          "returned vector survives collector destruction");
}

void off_turn() {
    GameCore::Player::Signals::CollectorOne one;
    auto& result = one.Result();
    check(!result && one(Status::NOT_PROCESSED) && !result && one(Status::PROCESSED_CONTINUE)
          && one(Status::NOT_PROCESSED) && result && !one(Status::PROCESSED_STOP), "status handling");
    CollectorInvocation<decltype(one), Status(Continue)> invocation;
    auto token = std::make_shared<int>(0);
    Continue next = [token] { ++*token; return Status::PROCESSED_STOP; };
    bool proceed = invocation.Invoke(one, [](Continue fn) { return fn(); }, next);
    check(!proceed && *token == 1 && token.use_count() == 2, "stop and release argument");
    GameCore::Player::Signals player;
    int calls = 0;
    auto a = player.off_turn_processing.Subscribe([&](Continue) { ++calls; return Status::PROCESSED_CONTINUE; });
    auto b = player.off_turn_processing.Subscribe([](Continue fn) { return fn(); });
    auto c = player.off_turn_processing.Subscribe([&](Continue) { ++calls; return Status::NOT_PROCESSED; });
    check(player.off_turn_processing.Dispatch(next) && calls == 1 && *token == 2, "stop skips tail");
    try {
        player.off_turn_processing.Dispatch(Continue([token]() -> Status { throw 7; }));
        check(false, "dispatch should propagate");
    } catch (int code) {
        check(code == 7 && token.use_count() == 2, "callback cleanup on exception");
    }
    b.Unsubscribe();
    check(player.off_turn_processing.Dispatch(next) && calls == 4, "ring usable after unwind");
}
} // namespace

int main() {
    slots();
    invoke();
    first_valid();
    vectors();
    off_turn();
}
