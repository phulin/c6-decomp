#include "c6/collection_requirements.hpp"

#include "c6/starting_grants.hpp"

#include <iostream>
#include <stdexcept>

namespace {
namespace mod = c6::modifiers;
using namespace c6::requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct List : mod::SimpleCollection {
    mod::Objects objects{};
    bool available = true;
    bool GetItems(mod::Objects& out) override {
        out = objects;
        return available;
    }
};

struct Child : SimpleRequirementSet {
    int value = 0, maximum = 1;
    bool reports = true;
    State Test() override { return NotMet; }
    bool GetProgress(int& v, int& m) const override {
        if (!reports) return false;
        v = value;
        m = maximum;
        return true;
    }
};

mod::Object object(int id) { return std::make_shared<mod::ModifierObject>(id); }

struct Fixture {
    mod::RequirementSystem system;
    CollectionRules rules{system};
    CollectionArguments args{"TEST_LIST", "CHILD"};
    std::shared_ptr<List> list = std::make_shared<List>();
    mod::Object context = object(1), subject = object(2), a = object(3), b = object(4), c = object(5);
    Parameters p{std::make_shared<Definition>(), context, subject};
    Fixture() {
        system.set_types[1] = [] { return std::make_shared<Child>(); };
        system.AddRequirementSetDefinition(std::make_shared<SetDefinition>(SetDefinition{{}, "CHILD", 1}));
        rules.arguments = [&](const Parameters&) { return args; };
        rules.object = [&](const Object& o) { return o == subject ? subject : o == context ? context : nullptr; };
        rules.factories.push_back({0, {}});
        rules.factories.push_back({c6::initialization::MakeHash("TEST_LIST"), [&](const auto& owner) {
            check(owner == subject && list->Initialize(owner), "collection is owned by subject");
            return list;
        }});
    }
    template<class T> std::shared_ptr<T> make() {
        auto leaf = std::make_shared<T>(rules);
        check(leaf->Initialize(p), "initialize collection");
        return leaf;
    }
    template<class T> void registration(std::string_view name) {
        check(T::GetTypeName() == name && rules.Register(3, name), "factory registration");
        auto leaf = system.leaf_types.at(3).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(p), "typed creation");
    }
    auto child(const mod::Object& item) {
        return std::static_pointer_cast<Child>(system.GetRequirementSet(subject, item, "CHILD"));
    }
};

void registration() {
    Fixture f;
    f.registration<AlwaysMetRequirement>("REQUIREMENT_ALWAYS_MET");
    f.registration<NeverMetRequirement>("REQUIREMENT_NEVER_MET");
    f.registration<RequirementSetIsMet>("REQUIREMENT_REQUIREMENTSET_IS_MET");
    f.registration<CollectionAllMet>("REQUIREMENT_COLLECTION_ALL_MET");
    f.registration<CollectionAnyMet>("REQUIREMENT_COLLECTION_ANY_MET");
    f.registration<CollectionCountAtLeast>("REQUIREMENT_COLLECTION_COUNT_ATLEAST");
    f.registration<CollectionCountEquals>("REQUIREMENT_COLLECTION_COUNT_EQUALS");
    f.registration<CollectionCountGreaterThan>("REQUIREMENT_COLLECTION_COUNT_GREATERTHAN");
    check(!f.rules.Register(3, "UNKNOWN"), "unknown name");
    AlwaysMetRequirement yes;
    NeverMetRequirement no;
    check(yes.Initialize(f.p) && yes.GetState() == AlwaysMet &&
          no.Initialize(f.p) && no.GetState() == NeverMet, "constant leaves");
    auto inverse = std::make_shared<Definition>();
    inverse->inverse = true;
    f.p.definition = inverse;
    check(yes.Initialize(f.p) && yes.GetState() == NeverMet &&
          no.Initialize(f.p) && no.GetState() == AlwaysMet, "inversion");
}

void nested() {
    Fixture f;
    RequirementSetIsMet leaf(f.rules);
    f.args.requirement_set.clear();
    check(!leaf.Initialize(f.p) && leaf.Test() == NeverMet, "unresolved set");
    f.args.requirement_set = "CHILD";
    check(leaf.Initialize(f.p) && leaf.Test() == NotMet, "nested set initialized");
    auto set = f.system.GetRequirementSet(f.context, f.subject, "CHILD");
    check(leaf.References(f.subject) && !leaf.References(f.a), "nested reference");
    set->SetState(AlwaysMet, true);
    check(leaf.GetState() == AlwaysMet, "nested state preserves permanent result");
    int pulses = 0;
    leaf.GetOnStateChanged().Subscribe([&](auto*, State, State next) { pulses += next == MetOnce; });
    set->SetState(MetOnce, true);
    set->GetOnStateChanged().Emit(set.get(), MetOnce, MetOnce);
    check(pulses == 2, "repeat nested trigger");
    set->SetState(NotMet, false);
    set->GetOnStateChanged().Emit(set.get(), NotMet, MetOnce);
    check(leaf.GetState() == NotMet, "trigger reads live state");
    set->SetState(Met, false);
    set->GetOnStateChanged().Emit(set.get(), Met, NotMet);
    check(!leaf.IsMet(), "unchanged ordinary signal skipped");
    f.args.requirement_set.clear();
    check(!leaf.Initialize(f.p) && set->GetOnStateChanged().Empty(), "disconnect on failed rebind");
}

void subscriptions() {
    Fixture f;
    auto leaf = std::make_shared<CollectionAnyMet>(f.rules);
    f.args.collection_type = "OTHER";
    check(!leaf->Initialize(f.p), "unresolved type");
    f.args.collection_type = "TEST_LIST";
    f.args.requirement_set = "MISSING";
    f.list->objects = {f.a, f.b};
    check(leaf->Initialize(f.p) && leaf->GetRequirements().empty(), "unresolved sets omitted");
    f.args.requirement_set = "CHILD";
    check(leaf->Initialize(f.p) && !leaf->IsMet(), "new child sets");
    const auto& rows = leaf->GetRequirements();
    auto a = f.child(f.a), b = f.child(f.b);
    check(rows.size() == 2 && rows[0].set == a && rows[1].set == b && a->GetContext() == f.subject &&
          a->GetSubject() == f.a && leaf->GetInnerRequirementSets().size() == 2, "set binding and sharing");
    check(leaf->References(f.context) && leaf->References(object(3)) && !leaf->References(f.c),
          "context and child instance ids");
    a->SetState(Met, true);
    check(leaf->IsMet(), "child signal invalidates leaf");
    f.list->objects = {f.b, f.c, f.a, f.b};
    f.list->AddItem(f.c);
    check(rows.size() == 4 && rows[0].object == f.a && rows[1].set == b && rows[2].object == f.c &&
          rows[3].set == b, "old order and one pending duplicate");
    f.list->available = false;
    f.list->objects = {f.b};
    f.list->Invalidate();
    check(rows.size() == 4 && leaf->IsMet(), "enumeration failure retains previous bindings");
    f.list->available = true;
    f.list->RemoveItem(f.a);
    check(rows.size() == 1 && rows[0].object == f.b && !leaf->IsMet() && a->GetOnStateChanged().Empty(),
          "removed children disconnected");
    b->SetState(Met, false);
    leaf->OnRequirementStateChanged();
    check(leaf->IsMet(), "explicit child invalidation");
    f.list->objects = {object(4)};
    leaf->UpdateRequirements();
    check(rows.size() == 1 && rows[0].set != b && leaf->IsMet(), "matching uses identity and update alone preserves state");
    leaf->OnCollectionUpdated();
    check(!leaf->IsMet(), "collection invalidation");
    auto last = rows.front().set;
    leaf.reset();
    check(last->GetOnStateChanged().Empty() && f.list->GetOnChanged().Empty() &&
          f.list->GetOnItemsAddedOrRemoved().Empty(), "lifetime cleanup");
}

void counts() {
    Fixture f;
    f.args.count_q8 = 2 * 256 + 1;
    f.args.minimum_count_q8 = 2 * 256;
    auto all = f.make<CollectionAllMet>();
    auto any = f.make<CollectionAnyMet>();
    auto least = f.make<CollectionCountAtLeast>();
    auto equal = f.make<CollectionCountEquals>();
    auto greater = f.make<CollectionCountGreaterThan>();
    int value = 4, total = 5;
    check(!all->IsMet() && !any->IsMet() && all->GetProgress(value, total) && value == 1 && total == 1,
          "empty all minimum and progress");
    value = total = 0;
    check(any->GetProgress(value, total) && value == 1 && total == 1 &&
          !equal->GetProgress(value, total) && value == 1 && total == 1, "any empty and equals no progress");
    f.list->objects = {f.a, f.b, f.c};
    f.list->Invalidate();
    auto a = f.child(f.a), b = f.child(f.b), c = f.child(f.c);
    a->SetState(AlwaysMet, true);
    b->SetState(Met, true);
    check(any->Test() == Met && least->Test() == Met && equal->Test() == Met &&
          greater->Test() == NotMet && all->Test() == NotMet, "two of three");
    c->SetState(MetOnce, true);
    check(all->Test() == Met && equal->IsMet(), "all accepts met-once, count requires IsMet");
    c->SetState(Met, true);
    check(all->IsMet() && greater->IsMet() && !equal->IsMet(), "three of three");
    a->SetState(NeverMet, true);
    check(!all->IsMet(), "never-met blocks all");
    f.args.minimum_count_q8 = f.args.count_q8 = -1;
    f.list->objects.clear();
    f.list->Invalidate();
    check(f.make<CollectionAllMet>()->Test() == NotMet && f.make<CollectionCountAtLeast>()->Test() == Met,
          "unsigned minimum and signed count");
    f.args.requirement_set.clear();
    f.args.minimum_count_q8 = 256;
    f.args.count_q8 = 512;
    f.list->objects = {f.a, f.b};
    auto direct = f.make<CollectionCountEquals>();
    check(direct->IsMet() && direct->GetInnerRequirementSets().empty() && direct->References(f.b) &&
          f.make<CollectionAllMet>()->Test() == NotMet && f.make<CollectionAnyMet>()->Test() == Met,
          "setless items count in any and equals but do not contribute to all minimum");
}

void progress() {
    Fixture f;
    f.list->objects = {f.a, f.b, f.c};
    auto all = f.make<CollectionAllMet>();
    auto any = f.make<CollectionAnyMet>();
    auto a = f.child(f.a), b = f.child(f.b), c = f.child(f.c);
    a->value = 2;
    a->maximum = 3;
    b->value = 4;
    b->maximum = 6;
    c->reports = false;
    int value = 10, total = 8;
    check(all->GetProgress(value, total) && value == 6 && total == 18, "all preserves incoming total and adds fallback");
    check(any->GetProgress(value, total) && value == 2 && total == 3, "first ratio wins tie");
    c->SetState(Met, true);
    check(any->GetProgress(value, total) && value == 1 && total == 1, "fallback when progress unavailable");
    a->maximum = b->maximum = 0;
    c->reports = true;
    c->maximum = -1;
    check(any->GetProgress(value, total) && value == 0 && total == 0, "ignore nonpositive denominators");
}
} // namespace

int main() try {
    registration();
    nested();
    subscriptions();
    counts();
    progress();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::AlwaysMet
// XP2 test 0x2430ae0
void test_0x2430ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430ae0";
}
// XP2 test 0x2450830
void test_0x2450830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2450830";
}
// XP2 test 0x2338ca0
void test_0x2338ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2338ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAllMet
// XP2 test 0x2430b00
void test_0x2430b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430b00";
}
// XP2 test 0x2451030
void test_0x2451030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2451030";
}
// XP2 test 0x2338d10
void test_0x2338d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2338d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionAnyMet
// XP2 test 0x2430b20
void test_0x2430b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430b20";
}
// XP2 test 0x24518d0
void test_0x24518d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24518d0";
}
// XP2 test 0x2338f60
void test_0x2338f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2338f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountAtLeast
// XP2 test 0x2430b40
void test_0x2430b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430b40";
}
// XP2 test 0x24520d0
void test_0x24520d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24520d0";
}
// XP2 test 0x2339120
void test_0x2339120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2339120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountEquals
// XP2 test 0x2430b60
void test_0x2430b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430b60";
}
// XP2 test 0x24528d0
void test_0x24528d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24528d0";
}
// XP2 test 0x2339280
void test_0x2339280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2339280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionCountGreaterThan
// XP2 test 0x2430b80
void test_0x2430b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430b80";
}
// XP2 test 0x24530d0
void test_0x24530d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24530d0";
}
// XP2 test 0x23393f0
void test_0x23393f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23393f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CollectionRequirement
// XP2 test 0x2451050
void test_0x2451050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2451050";
}
// XP2 test 0x2339540
void test_0x2339540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2339540";
}
// XP2 test 0x23f8980
void test_0x23f8980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f8980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::NeverMet
// XP2 test 0x2430be0
void test_0x2430be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430be0";
}
// XP2 test 0x2454cb0
void test_0x2454cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2454cb0";
}
// XP2 test 0x233aa70
void test_0x233aa70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233aa70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::RequirementSetIsMet
// XP2 test 0x254eea0
void test_0x254eea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254eea0";
}
// XP2 test 0x23913a0
void test_0x23913a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23913a0";
}
// XP2 test 0x2391430
void test_0x2391430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2391430";
}
// XP2 test 0x23911e0
void test_0x23911e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23911e0";
}
#endif // XP2 scaffold
