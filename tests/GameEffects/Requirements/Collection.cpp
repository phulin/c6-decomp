#include "RequirementFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "RegisteredRequirement.hpp"
#include "GameEffects/Requirements/Collection.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"


#include <iostream>
#include <stdexcept>

namespace {
namespace mod = Simulation::Modifiers;
using namespace Simulation::Requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct List : GameEffects::Collections::SimpleCollection {
    mod::Objects objects{};
    bool available = true;
    bool GetItems(mod::Objects& out) override {
        out = objects;
        return available;
    }
};

struct Child : GameEffects::RequirementSets::SimpleRequirementSet {
    int value = 0, maximum = 1;
    bool reports = true;
    GameEffects::RequirementState Test() override { return GameEffects::RequirementState::NotMet; }
    bool GetProgress(int& v, int& m) const override {
        if (!reports) return false;
        v = value;
        m = maximum;
        return true;
    }
};

mod::Object object(int id) { return std::make_shared<GameEffects::Objects::ModifierObject>(id); }

struct Fixture {
    GameEffects::ObjectPool pool;
    std::shared_ptr<List> list = std::make_shared<List>();
    mod::Object context = object(1), subject = object(2), a = object(3), b = object(4), c = object(5);
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> definition =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();
    GameEffects::Instance effects;
    GameEffects::RequirementSystem& system = effects.GetRequirementSystem();
    CollectionRules rules{system};

    mod::EffectBindings bindings() {
        mod::EffectBindings bindings;
        bindings.modifiers.collections.push_back(std::make_shared<mod::CollectionFactory>(
            mod::CollectionFactory{GameCore::Utilities::MakeHash("TEST_LIST"), [this](const auto& owner) {
                check(owner == subject && list->Initialize(owner), "collection is owned by subject");
                return list;
            }}));
        return bindings;
    }
    Fixture() : effects(pool, bindings()) {
        system.set_types[1] = [] { return std::make_shared<Child>(); };
        system.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            GameEffects::SimpleRequirementSetDefinition{{}, "CHILD", 1}));
        definition->arguments = {{"CollectionType", "TEST_LIST"}, {"RequirementSetId", "CHILD"},
                                 {"MinimumCount", "0"}, {"Count", "0"}};
    }
    GameEffects::RequirementParameters native() {
        return {effects, definition, context, subject};
    }
    std::string& arg(std::string_view name) { return Simulation::Test::Argument(*definition, name); }
    template<class T> std::shared_ptr<T> make() {
        auto leaf = std::make_shared<T>();
        check(leaf->Initialize(native()), "initialize collection");
        return leaf;
    }
    template<class T> void registration(std::string_view name) {
        Simulation::Test::CheckFreshRequirement(T{});
        const auto type = GameCore::Utilities::MakeHash(T::GetTypeName());
        check(name == T::GetTypeName() && rules.Register(type, name), "factory registration");
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(*definition);
        def->type = type;
        def->id = name;
        system.AddRequirementDefinition(def);
        auto leaf = system.GetRequirement(context, subject, def->id);
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->GetDefinition() == def &&
              leaf == system.GetRequirement(context, subject, def->id), "typed creation and cache");
    }
    auto child(const mod::Object& item) {
        return std::static_pointer_cast<Child>(system.GetRequirementSet(subject, item, "CHILD"));
    }
};

void registration() {
    Fixture f;
    f.registration<GameEffects::Requirements::AlwaysMet>("REQUIREMENT_ALWAYS_MET");
    f.registration<GameEffects::Requirements::NeverMet>("REQUIREMENT_NEVER_MET");
    const auto type = GameCore::Utilities::MakeHash("REQUIREMENT_REQUIREMENTSET_IS_MET");
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>("nested", type);
    def->arguments.emplace_back("RequirementSetId", "CHILD");
    f.system.AddRequirementDefinition(def);
    auto leaf = f.system.GetRequirement(f.context, f.subject, "nested");
    check(std::dynamic_pointer_cast<GameEffects::Requirements::RequirementSetIsMet>(leaf) &&
          leaf->IsActive(), "native nested requirement factory");
    f.registration<GameEffects::Requirements::CollectionAllMet>("REQUIREMENT_COLLECTION_ALL_MET");
    f.registration<GameEffects::Requirements::CollectionAnyMet>("REQUIREMENT_COLLECTION_ANY_MET");
    f.registration<GameEffects::Requirements::CollectionCountAtLeast>("REQUIREMENT_COLLECTION_COUNT_ATLEAST");
    f.registration<GameEffects::Requirements::CollectionCountEquals>("REQUIREMENT_COLLECTION_COUNT_EQUALS");
    f.registration<GameEffects::Requirements::CollectionCountGreaterThan>("REQUIREMENT_COLLECTION_COUNT_GREATERTHAN");
    check(!f.rules.Register(3, "UNKNOWN") && !f.rules.Register(3, "REQUIREMENT_COLLECTION_ALL_MET"),
          "unknown name or mismatched hash");
    check(f.list->GetOnChanged().Empty() && f.list->GetOnItemsAddedOrRemoved().Empty(), "factory leaves released");
    GameEffects::Requirements::AlwaysMet yes;
    GameEffects::Requirements::NeverMet no;
    check(yes.Initialize(f.native()) && yes.GetState() == GameEffects::RequirementState::AlwaysMet &&
          no.Initialize(f.native()) && no.GetState() == GameEffects::RequirementState::NeverMet, "constant leaves");
    auto inverse = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    inverse->inverse = true;
    f.definition = inverse;
    check(yes.Initialize(f.native()) && yes.GetState() == GameEffects::RequirementState::NeverMet &&
          no.Initialize(f.native()) && no.GetState() == GameEffects::RequirementState::AlwaysMet, "inversion");
}

void nested() {
    Fixture f;
    GameEffects::Requirements::RequirementSetIsMet leaf;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    GameEffects::RequirementParameters params{f.effects, def, f.context, f.subject};
    check(GameEffects::Requirements::CollectionCountEquals{}.GetRequirements().empty(), "empty collection before initialization");
    Simulation::Test::CheckFreshRequirement(leaf);
    def->arguments.clear();
    check(!leaf.Initialize(params) && leaf.Test() == GameEffects::RequirementState::NeverMet, "unresolved set");
    def->arguments.emplace_back("RequirementSetId", "CHILD");
    check(leaf.Initialize(params) && leaf.Test() == GameEffects::RequirementState::NotMet, "nested set initialized");
    auto set = f.system.GetRequirementSet(f.context, f.subject, "CHILD");
    check(leaf.References(f.subject) && !leaf.References(f.a), "nested reference");
    set->SetState(GameEffects::RequirementState::AlwaysMet, true);
    check(leaf.GetState() == GameEffects::RequirementState::AlwaysMet, "nested state preserves permanent result");
    int pulses = 0;
    leaf.GetOnStateChanged().Subscribe([&](auto*, GameEffects::RequirementState, GameEffects::RequirementState next) { pulses += next == GameEffects::RequirementState::MetOnce; });
    set->SetState(GameEffects::RequirementState::MetOnce, true);
    set->GetOnStateChanged().Emit(set.get(), GameEffects::RequirementState::MetOnce, GameEffects::RequirementState::MetOnce);
    check(pulses == 2, "repeat nested trigger");
    set->SetState(GameEffects::RequirementState::NotMet, false);
    set->GetOnStateChanged().Emit(set.get(), GameEffects::RequirementState::NotMet, GameEffects::RequirementState::MetOnce);
    check(leaf.GetState() == GameEffects::RequirementState::NotMet, "trigger reads live state");
    set->SetState(GameEffects::RequirementState::Met, false);
    set->GetOnStateChanged().Emit(set.get(), GameEffects::RequirementState::Met, GameEffects::RequirementState::NotMet);
    check(!leaf.IsMet(), "unchanged ordinary signal skipped");
    def->arguments.clear();
    check(!leaf.Initialize(params) && set->GetOnStateChanged().Empty(), "disconnect on failed rebind");
    def->arguments.emplace_back("RequirementSetId", "CHILD");
    {
        GameEffects::Requirements::RequirementSetIsMet listener;
        check(listener.Initialize(params) && !set->GetOnStateChanged().Empty(), "child bound");
    }
    check(set->GetOnStateChanged().Empty(), "released listener disconnects from surviving set");
}

void subscriptions() {
    Fixture f;
    auto leaf = std::make_shared<GameEffects::Requirements::CollectionAnyMet>();
    f.arg("CollectionType") = "OTHER";
    check(!leaf->Initialize(f.native()), "unresolved type");
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(*f.definition);
    def->id = "unresolved";
    def->type = GameCore::Utilities::MakeHash(GameEffects::Requirements::CollectionAnyMet::GetTypeName());
    f.system.AddRequirementDefinition(def);
    check(!f.system.GetRequirement(f.context, f.subject, def->id) && f.system.GetAllRequirements().empty() &&
          f.list->GetOnChanged().Empty(), "failed factory initialization leaves no cache or listener");
    f.arg("CollectionType") = "TEST_LIST";
    f.arg("RequirementSetId") = "MISSING";
    f.list->objects = {f.a, f.b};
    check(leaf->Initialize(f.native()) && leaf->GetRequirements().empty(), "unresolved sets omitted");
    f.arg("RequirementSetId") = "CHILD";
    check(leaf->Initialize(f.native()) && !leaf->IsMet(), "new child sets");
    const auto& rows = leaf->GetRequirements();
    auto a = f.child(f.a), b = f.child(f.b);
    check(rows.size() == 2 && rows[0].set == a && rows[1].set == b && a->GetContext() == f.subject &&
          a->GetSubject() == f.a && leaf->GetInnerRequirementSets().size() == 2, "set binding and sharing");
    check(leaf->References(f.context) && leaf->References(object(3)) && !leaf->References(f.c),
          "context and child instance ids");
    a->SetState(GameEffects::RequirementState::Met, true);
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
    b->SetState(GameEffects::RequirementState::Met, false);
    a->SetState(GameEffects::RequirementState::NotMet, true);
    check(!leaf->IsMet(), "removed child cannot refresh surviving bindings");
    b->GetOnStateChanged().Emit(b.get(), GameEffects::NotMet, GameEffects::Met);
    check(leaf->IsMet(), "surviving child refreshes the parent");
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

template<class T>
void release_collection() {
    Fixture f;
    f.list->objects = {f.a, f.b};
    auto child = f.child(f.a);
    // Drop the last owner before the collection's own callback in the snapshot.
    std::shared_ptr<GameEffects::Requirements::SimpleRequirement> leaf;
    auto detach = f.list->GetOnChanged().Subscribe([&] { leaf.reset(); });
    leaf = f.make<T>();
    const auto& items = static_cast<T&>(*leaf).GetRequirements();
    check(items.size() == 2 && items[0].handle.get() && items[1].handle.get() &&
          !child->GetOnStateChanged().Empty(), "child handles attached");
    std::weak_ptr<GameEffects::Requirements::SimpleRequirement> observed = leaf;
    f.list->Invalidate();
    detach();
    check(observed.expired() && child->GetOnStateChanged().Empty() &&
          f.list->GetOnChanged().Empty() && f.list->GetOnItemsAddedOrRemoved().Empty(),
          "release during dispatch cancels pending and child callbacks");
    child->SetState(GameEffects::RequirementState::Met, true);
    f.list->Invalidate();
}

template<class T>
void release_constant() {
    std::unique_ptr<GameEffects::IRequirement> leaf(new T);
    std::vector<int> order;
    auto tracked = [&](auto* value, int n) {
        return std::shared_ptr<std::remove_pointer_t<decltype(value)>>(value, [&, n](auto* object) {
            order.push_back(n);
            delete object;
        });
    };
    check(leaf->Initialize({tracked(new GameEffects::SimpleRequirementDefinition("LONG_CONSTANT_REQUIREMENT_NAME", 1), 4),
                            tracked(new GameEffects::Objects::ModifierObject(41), 3),
                            tracked(new GameEffects::Objects::ModifierObject(42), 2)}), "constant setup");
    check(leaf->ToString() == "-1:LONG_CONSTANT_REQUIREMENT_NAME", "populate heap-backed cache");
    auto detach = leaf->GetOnStateChanged().Subscribe(
        [sentinel = tracked(new int, 1)](auto*, GameEffects::RequirementState, GameEffects::RequirementState) {});
    leaf.reset();
    check(order == std::vector<int>{1, 2, 3, 4}, "release signal, subject, context, then definition");
    detach();
}

void counts() {
    Fixture f;
    f.arg("Count") = "2.00390625";
    f.arg("MinimumCount") = "2";
    auto all = f.make<GameEffects::Requirements::CollectionAllMet>();
    auto any = f.make<GameEffects::Requirements::CollectionAnyMet>();
    auto least = f.make<GameEffects::Requirements::CollectionCountAtLeast>();
    auto equal = f.make<GameEffects::Requirements::CollectionCountEquals>();
    auto greater = f.make<GameEffects::Requirements::CollectionCountGreaterThan>();
    int value = 4, total = 5;
    check(!all->IsMet() && !any->IsMet() && all->GetProgress(value, total) && value == 1 && total == 1,
          "empty all minimum and progress");
    value = total = 0;
    check(any->GetProgress(value, total) && value == 1 && total == 1 &&
          !equal->GetProgress(value, total) && value == 1 && total == 1, "any empty and equals no progress");
    f.list->objects = {f.a, f.b, f.c};
    f.list->Invalidate();
    auto a = f.child(f.a), b = f.child(f.b), c = f.child(f.c);
    a->SetState(GameEffects::RequirementState::AlwaysMet, true);
    b->SetState(GameEffects::RequirementState::Met, true);
    check(any->Test() == GameEffects::RequirementState::Met && least->Test() == GameEffects::RequirementState::Met && equal->Test() == GameEffects::RequirementState::Met &&
          greater->Test() == GameEffects::RequirementState::NotMet && all->Test() == GameEffects::RequirementState::NotMet, "two of three");
    c->SetState(GameEffects::RequirementState::MetOnce, true);
    check(all->Test() == GameEffects::RequirementState::Met && equal->IsMet(), "all accepts met-once, count requires IsMet");
    c->SetState(GameEffects::RequirementState::Met, true);
    check(all->IsMet() && greater->IsMet() && !equal->IsMet(), "three of three");
    a->SetState(GameEffects::RequirementState::NeverMet, true);
    check(!all->IsMet(), "never-met blocks all");
    f.arg("MinimumCount") = f.arg("Count") = "-0.00390625";
    f.list->objects.clear();
    f.list->Invalidate();
    check(f.make<GameEffects::Requirements::CollectionAllMet>()->Test() == GameEffects::RequirementState::NotMet && f.make<GameEffects::Requirements::CollectionCountAtLeast>()->Test() == GameEffects::RequirementState::Met,
          "unsigned minimum and signed count");
    f.arg("RequirementSetId").clear();
    f.arg("MinimumCount") = "1";
    f.arg("Count") = "2";
    f.list->objects = {f.a, f.b};
    auto direct = f.make<GameEffects::Requirements::CollectionCountEquals>();
    check(direct->IsMet() && direct->GetInnerRequirementSets().empty() && direct->References(f.b) &&
          f.make<GameEffects::Requirements::CollectionAllMet>()->Test() == GameEffects::RequirementState::NotMet && f.make<GameEffects::Requirements::CollectionAnyMet>()->Test() == GameEffects::RequirementState::Met,
          "setless items count in any and equals but do not contribute to all minimum");
}

void progress() {
    Fixture f;
    f.list->objects = {f.a, f.b, f.c};
    auto all = f.make<GameEffects::Requirements::CollectionAllMet>();
    auto any = f.make<GameEffects::Requirements::CollectionAnyMet>();
    auto a = f.child(f.a), b = f.child(f.b), c = f.child(f.c);
    a->value = 2;
    a->maximum = 3;
    b->value = 4;
    b->maximum = 6;
    c->reports = false;
    int value = 10, total = 8;
    check(all->GetProgress(value, total) && value == 6 && total == 18, "all preserves incoming total and adds fallback");
    check(any->GetProgress(value, total) && value == 2 && total == 3, "first ratio wins tie");
    c->SetState(GameEffects::RequirementState::Met, true);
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
    release_constant<GameEffects::Requirements::AlwaysMet>();
    release_constant<GameEffects::Requirements::NeverMet>();
    release_collection<GameEffects::Requirements::CollectionAllMet>();
    release_collection<GameEffects::Requirements::CollectionAnyMet>();
    release_collection<GameEffects::Requirements::CollectionCountAtLeast>();
    release_collection<GameEffects::Requirements::CollectionCountEquals>();
    release_collection<GameEffects::Requirements::CollectionCountGreaterThan>();
    counts();
    progress();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
