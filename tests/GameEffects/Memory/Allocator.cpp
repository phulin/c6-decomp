#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Map/Signal.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <array>
#include <stdexcept>
#include <string_view>
#include <tuple>
#include <vector>

namespace {
using GameEffects::Memory::Allocator;
using Simulation::Initialization::MessageHandle;
using namespace Simulation::Modifiers;

void check(bool result, const char* reason) {
    if (!result) throw std::runtime_error(reason);
}

void lifetimes() {
    using A = Allocator<unsigned>;
    Allocator<std::shared_ptr<GameEffects::IModifierObject>> objects, other;
    check(operator==(objects, other) && !operator!=(objects, other) && objects == A{} && !(A{} != objects),
          "stateless object allocators compare equal across instances and rebound types");
    alignas(A) std::array<unsigned char, sizeof(A)> storage;
    storage.fill(0x5a);
    const auto before = storage;
    auto* first = ::new (storage.data()) A;
    A copy(*first);
    Allocator<std::string> rebound(copy);
    auto* slot = rebound.allocate(1);
    rebound.construct(slot, "unchanged");
    first->~A();
    check(storage == before && *slot == "unchanged", "allocator touched storage or owned its elements");
    rebound.destroy(slot);
    rebound.deallocate(slot, 1);
}

void storage() {
    Allocator<GameEffects::ArgumentDefinition> a;
    auto* p = a.allocate(2, &a);
    a.construct(p, "Name", "Value");
    a.construct(p + 1, *p);
    p->value = "Changed";
    check(p[1].name == "Name" && p[1].value == "Value", "adjacent allocations or argument copy");
    a.destroy(p + 1);
    a.destroy(p);
    a.deallocate(p, 2);
    a.deallocate(nullptr, 0);

    std::vector<std::string, Allocator<std::string>> names;
    names.emplace_back(128, 'A');
    names.emplace_back("B");
    check(names.front() == std::string(128, 'A') && names.back() == "B", "string relocation");
    auto value = std::allocate_shared<std::string>(a, "World");
    check(*value == "World", "shared control block allocation");
}

void arguments() {
    Allocator<GameEffects::ArgumentDefinition> a;
    auto* p = a.allocate(3);
    a.construct(p);
    std::string value = "gold";
    a.construct(p + 1, "YIELD_MODIFIER_X", value);
    a.construct(p + 2, std::string("n"), std::string("v"), std::string("t"),
                std::string("first"), std::string("second"));
    check(p->name.empty() && p[1].value == value && p[1].name == "YIELD_MODIFIER_X" &&
          p[2] == GameEffects::ArgumentDefinition("n", "v", "t", "first", "second"), "forward argument strings");
    a.destroy(p);
    a.construct(p, std::move(p[2]));
    check(p->name == "n" && p->second_extra == "second", "move argument");
    for (int i = 2; i >= 0; --i) a.destroy(p + i);
    a.deallocate(p, 3);

    Allocator<GameEffects::TypeInfoArgument> info;
    auto* q = info.allocate(2);
    const char* key = "subject";
    info.construct(q, key);
    info.construct(q + 1, std::as_const(*q));
    q->Name("owner");
    check(std::string_view(q[1].GetName()) == "subject", "type information copy");
    info.destroy(q + 1);
    info.destroy(q);
    info.deallocate(q, 2);
}

void ownership() {
    Allocator<Object> a;
    auto* p = a.allocate(3);
    auto object = std::make_shared<GameEffects::Objects::ModifierObject>(51);
    std::weak_ptr<GameEffects::Objects::ModifierObject> weak = object;
    a.construct(p);
    a.construct(p + 1, std::as_const(object));
    a.construct(p + 2, std::move(p[1]));
    check(!p[0] && !p[1] && p[2] == object, "default or moved shared owner");
    object.reset();
    check(!weak.expired(), "lost ownership");
    a.destroy(p + 2);
    check(weak.expired(), "leaked shared ownership");
    a.destroy(p + 1);
    a.destroy(p);
    a.deallocate(p, 3);

    using Entry = std::pair<const Object, TrackedSubject>;
    Object key = std::make_shared<GameEffects::Objects::ModifierObject>(12);
    TrackedSubject subject(nullptr, {});
    bool unsubscribed = false;
    subject.changed = [&] { unsubscribed = true; };
    Allocator<Entry> pairs;
    auto* entry = pairs.allocate(1);
    a.construct(entry, key, std::move(subject));
    check(entry->first == key && !unsubscribed && !subject.changed, "tracked subject transfer");
    a.destroy(entry);
    check(unsubscribed, "tracked subject cleanup");
    pairs.deallocate(entry, 1);
}

void subscriptions() {
    Simulation::Initialization::ProtoSignal<void()> signal;
    bool called = false;
    auto sub = signal.Subscribe([&] { called = true; });
    Allocator<MessageHandle> a;
    auto* p = a.allocate(1);
    a.construct(p, std::move(sub));
    check(!sub.get() && p->get(), "subscription transfer");
    signal.Dispatch();
    check(called, "lost subscription");
    a.destroy(p);
    a.deallocate(p, 1);
    called = false;
    signal.Dispatch();
    check(!called, "subscription survived destruction");

    using Entry = std::tuple<Object, Set, MessageHandle>;
    Allocator<Entry> entries;
    auto* q = entries.allocate(2);
    auto object = std::make_shared<GameEffects::Objects::ModifierObject>(7);
    entries.construct(q, object, nullptr, signal.Subscribe([&] { called = true; }));
    entries.construct(q + 1, std::move(*q));
    entries.destroy(q);
    signal.Dispatch();
    check(called && std::get<0>(q[1]) == object && !std::get<1>(q[1]), "tuple move");
    entries.destroy(q + 1);
    entries.deallocate(q, 2);
    called = false;
    signal.Dispatch();
    check(!called, "tuple subscription cleanup");
}

void elements() {
    arguments();
    ownership();
    subscriptions();
    Allocator<unsigned> a;
    const unsigned source = 71;
    auto* p = a.allocate(2);
    a.construct(p, source);
    a.construct(p + 1, 29u);
    check(p[0] == 71 && p[1] == 29, "unsigned construction");
    Allocator<unsigned*> pointers;
    auto** ptr = pointers.allocate(1);
    pointers.construct(ptr, p);
    check(*ptr == p, "pointer construction");
    pointers.destroy(ptr);
    pointers.deallocate(ptr, 1);
    a.destroy(p + 1);
    a.destroy(p);
    a.deallocate(p, 2);
}
} // namespace

int main() {
    lifetimes();
    storage();
    elements();
}
