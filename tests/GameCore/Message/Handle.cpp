#include "GameCore/Message/Handle.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace {
using GameCore::Message::Handle;
using GameCore::Message::ISignal;
using GameCore::Message::Signal;

static_assert(sizeof(Handle) == 16 && sizeof(ISignal) == 8);
static_assert(std::is_abstract_v<ISignal> && !std::has_virtual_destructor_v<ISignal>);
static_assert(!std::is_copy_constructible_v<Handle> && !std::is_copy_assignable_v<Handle>);
static_assert(std::is_base_of_v<ISignal, Signal<void()>>);

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void message_handles() {
    struct Receiver final : ISignal {
        std::vector<std::size_t> calls;
        bool Unsubscribe(Handle& handle) override {
            calls.push_back(handle.get());
            return handle.get() && handle.clear();
        }
    } receiver;
    Handle empty;
    check(!empty.get() && !empty.Unsubscribe() && !empty.clear(), "empty handle");
    constexpr std::size_t key = 0x123456789abcdef0ull;
    {
        Handle attached(key, &receiver);
        check(attached.get() == key && attached.get() == key, "non-consuming full-width ID");
        Handle moved(std::move(attached));
        check(!attached.get() && !attached.Unsubscribe() && moved.get() == key, "transfer the pair");
        Handle previous(23, &receiver);
        check(&(previous = std::move(moved)) == &previous && !moved.get() && !moved.Unsubscribe() &&
              previous.get() == key && receiver.calls.empty(), "overwrite without unsubscribe");
        Handle discarded(99, &receiver);
        check(discarded.clear() == 99 && !discarded.get() && !discarded.Unsubscribe(), "clear only");
        Handle direct(31, &receiver);
        check(direct.Unsubscribe() && !direct.get() && !direct.Unsubscribe(), "unsubscribe once");
        Handle rejected(0, &receiver);
        check(!rejected.Unsubscribe(), "receiver controls rejection");
    }
    check(receiver.calls == std::vector<std::size_t>{31, 0, 0, key},
          "destruction retries a rejected subscription and releases the remaining pair");
}

void nested_dispatch() {
    Signal<void(int)> signal;
    std::vector<int> order;
    Handle current, pending, tail;
    current = signal.Subscribe([&](int n) {
        order.push_back(n);
        check(current.Unsubscribe() && pending.Unsubscribe(), "drop current and next");
        tail = signal.Subscribe([&](int arg) { order.push_back(30 + arg); });
        signal.Dispatch(n + 1);
    });
    pending = signal.Subscribe([&](int n) { order.push_back(10 + n); });
    {
        auto last = signal.Subscribe([&](int n) { order.push_back(20 + n); });
        signal.Dispatch(1);
        check(order == std::vector<int>{1, 22, 32, 21, 31}, "both traversals see the new tail");
    }
    check(signal.GetSubscriptionCount() == 1 && tail.Unsubscribe(), "scope exit removes last");
    int calls = 0;
    {
        auto handle = signal.Subscribe([&](int) { calls += 1; });
        handle = signal.Subscribe([&](int) { calls += 2; });
        signal.Dispatch(0);
        check(calls == 3, "overwritten registration remains linked");
    }
    signal.Dispatch(0);
    check(calls == 4 && signal.GetSubscriptionCount() == 1, "only the replacement was removed");
}

void signal_lifetime() {
    using namespace GameCore::Message::SignalBase;
    using Base = ProtoSignal<void(int&), CollectorDefault<void>>;
    static_assert(std::is_base_of_v<Base, Signal<void(int&)>>);
    static_assert(std::is_base_of_v<CollectorInvocation<CollectorDefault<void>, void(int&)>, Base>);
    static_assert(std::is_same_v<decltype(&Base::Dispatch), void (Base::*)(int&)>);
    static_assert(!std::is_move_constructible_v<Base> && !std::is_copy_constructible_v<Base>);

    std::vector<int> released;
    auto token = [&](int id) {
        return std::shared_ptr<int>(new int(id), [&](int* p) {
            released.push_back(*p);
            delete p;
        });
    };
    {
        Base signal([t = token(0)](int& x) { ++x; });
        Handle current;
        current = signal.Subscribe([&, t = token(1)](int& x) {
            check(current.Unsubscribe() && !signal.GetSubscriptionCount(), "remove active registration");
            signal.Dispatch(x);
            check(released.empty() && *t == 1, "captures survive nested dispatch after disconnect");
        });
        int value = 0;
        signal.Dispatch(value);
        check(value == 2 && released == std::vector<int>{1}, "active capture released on return");
        signal.Subscribe([t = token(2)](int&) {}).clear();
        signal.Subscribe([t = token(3)](int&) {}).clear();
        check(signal.GetSubscriptionCount() == 2, "clear relinquishes only the handle");
    }
    check(released == std::vector<int>{1, 2, 3, 0}, "unlink in ring order before the initial callback");
}

void player_signal_lifetime() {
    std::vector<int> released;
    auto token = [&](int id) {
        return std::shared_ptr<int>(new int(id), [&](int* p) {
            released.push_back(*p);
            delete p;
        });
    };
    {
        GameCore::Player::Signals player;
        player.civic_completed.Subscribe([t = token(1)](int) {});
        player.needs_unit_efficiency.Subscribe([t = token(2)](auto) { return false; }).clear();
        player.start_new_turn.Subscribe([t = token(3)](auto) { return true; }).clear();
        player.unit_event.Subscribe([t = token(4)](auto, auto) {});
        check(released.empty(), "cleared handles leave callbacks on the player");
    }
    check(released == std::vector<int>{4, 3, 2, 1}, "player releases channels in reverse order");
}
} // namespace

int main() {
    message_handles();
    nested_dispatch();
    signal_lifetime();
    player_signal_lifetime();
}
