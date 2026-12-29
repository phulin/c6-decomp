#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"

#include <stdexcept>
#include <vector>

namespace GameCore::Map { class Instance; }

namespace {
using namespace GameCore::Message;
using namespace GameCore::Message::SignalBase;
using Notify = Signal<void(int&), CollectorDefault<void>>;

static_assert(sizeof(Handle) == 16 && sizeof(Notify) == 24);
static_assert(std::is_base_of_v<ISignal, Notify>);
static_assert(std::is_same_v<Notify::CallbackFunction, std::function<void(int&)>>);

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Listener {
    virtual bool visit(int&) { return false; }
    void increment(int& value) { ++value; }
};

struct Active : Listener {
    bool visit(int& value) override { return ++value == 1; }
};

void slots() {
    Active active;
    Listener* receiver = &active;
    auto method = &Listener::visit;
    auto slot = Slot(receiver, method);
    auto copy = slot;
    receiver = nullptr;
    method = nullptr;
    slot = {};
    int value = 0;
    check(copy(value) && value == 1, "slot owns copies of both pointers");
    value = 0;
    check(Slot(active, &Listener::visit)(value) && value == 1, "reference binding dispatches virtually");

    Notify notify(Slot(active, &Listener::increment));
    check(!notify.GetSubscriptionCount(), "initial callback excluded from count");
    {
        auto connection = notify.Subscribe(Slot<Listener>(&active, &Listener::increment));
        notify.Dispatch(value);
        check(value == 3 && notify.GetSubscriptionCount() == 1, "both callbacks mutate the argument");
    }
    notify.Dispatch(value);
    check(value == 4 && !notify.GetSubscriptionCount(), "handle destructor removes subscription");
}

void map_signal() {
    using Map = GameCore::Map::Instance;
    Signal<void(Map*), CollectorDefault<void>> signal;
    int calls = 0;
    auto handle = signal.Subscribe([&](Map* map) {
        check(map == nullptr, "map pointer propagated");
        ++calls;
    });
    signal.Dispatch(nullptr);
    check(signal.Unsubscribe(handle) && !signal.Unsubscribe(handle), "direct removal clears the handle");
    signal.Dispatch(nullptr);
    check(calls == 1 && !signal.GetSubscriptionCount(), "removed map callback skipped");
}

void collectors() {
    using Priority = GameCore::AI::Control::ControlPriority;
    constexpr auto priority = Priority::CP_HIGH_PRIORITY;
    Signal<bool(Priority), CollectorOr<bool>> signal;
    int calls = 0;
    check(!signal.Dispatch(priority), "empty disjunction");
    auto first = signal.Subscribe([&](Priority p) { ++calls; return p == priority; });
    auto second = signal.Subscribe([&](Priority) { ++calls; return false; });
    check(signal.Dispatch(priority) && calls == 2, "OR stays true and visits the tail");
    Handle moved(std::move(first));
    check(!first.get() && moved.get() && moved.Unsubscribe() && !moved.Unsubscribe(), "move then release once");
    check(!signal.Dispatch(priority) && calls == 3, "fresh collector per dispatch");

    struct Stop {
        using CollectorResult = int;
        int value = 0;
        bool operator()(int result) { value += result; return result > 0; }
        int Result() { return value; }
    };
    Signal<int(), Stop> total([] { return 5; });
    auto stop = total.Subscribe([] { return -2; });
    auto tail = total.Subscribe([] { return 9; });
    check(total.Dispatch() == 3, "collector can stop before tail");
    stop.Unsubscribe();
    check(total.Dispatch() == 14, "stopping releases the traversal reference");
}

void nested_dispatch() {
    Notify signal;
    std::vector<int> order;
    Handle current, pending, tail;
    auto edit = [&](int& n) {
        order.push_back(n);
        check(current.Unsubscribe() && pending.Unsubscribe(), "remove active and pending links");
        tail = signal.Subscribe([&](int& arg) { order.push_back(30 + arg); });
        int nested = n + 1;
        signal.Dispatch(nested);
    };
    // Keep the callable outside the ring because self-removal destroys its wrapper.
    current = signal.Subscribe(std::ref(edit));
    pending = signal.Subscribe([&](int& n) { order.push_back(10 + n); });
    auto last = signal.Subscribe([&](int& n) { order.push_back(20 + n); });
    int value = 1;
    signal.Dispatch(value);
    check(order == std::vector<int>{1, 22, 32, 21, 31}, "nested and outer traversal see the new tail");
    check(signal.GetSubscriptionCount() == 2, "only live callbacks counted");
}

void lifetime() {
    std::vector<int> released;
    auto token = [&](int id) {
        return std::shared_ptr<int>(new int(id), [&](int* p) {
            released.push_back(*p);
            delete p;
        });
    };
    {
        Notify signal([t = token(0)](int& x) { ++x; });
        auto throwing = signal.Subscribe([t = token(1)](int&) { throw *t; });
        int value = 0;
        try {
            signal.Dispatch(value);
            check(false, "callback exception should propagate");
        } catch (int code) {
            check(code == 1, "exception payload");
        }
        throwing.Unsubscribe();
        signal.Subscribe([t = token(2)](int& x) { x += *t; }).clear();
        signal.Subscribe([t = token(3)](int& x) { x += *t; }).clear();
        signal.Dispatch(value);
        check(value == 7 && released == std::vector<int>{1}, "ring usable after unwind");
    }
    check(released == std::vector<int>{1, 2, 3, 0}, "teardown releases sentinel last");
}
} // namespace

int main() {
    slots();
    map_signal();
    collectors();
    nested_dispatch();
    lifetime();
}
