#include "GameEffects/TrimWeakList.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;
namespace req = Simulation::Requirements;
using Leaves = std::vector<req::Leaf>;
using Sets = std::vector<Set>;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Probe final : GameEffects::Requirements::SimpleRequirement {
    bool valid = true;
    bool OnInitialize(const req::Parameters&) override { return valid; }
    GameEffects::RequirementState Test() override { return GameEffects::RequirementState::NotMet; }
};

struct SetProbe : GameEffects::IRequirementSet {
    bool Initialize(const GameEffects::RequirementSetParameters&) override { return true; }
};

template<class Interface, class Concrete>
void trim() {
    std::vector<std::weak_ptr<Interface>> items;
    items.reserve(6);
    auto a = std::make_shared<Concrete>(), b = std::make_shared<Concrete>();
    items = {a, {}, b, std::make_shared<Concrete>()};
    RequirementSystem_TrimWeakList(items, false);
    check(items.size() == 4 && items.back().expired(), "spare capacity delays cleanup");
    items.resize(items.capacity());
    RequirementSystem_TrimWeakList(items, false);
    check(items.size() == 2 && items.front().lock() == a && items.back().lock() == b,
          "full cleanup preserves order");
    a.reset();
    RequirementSystem_TrimWeakList(items, true);
    check(items.size() == 1 && b.use_count() == 1 && items.front().lock() == b, "forced weak cleanup");
}

struct Fixture {
    Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(11);
    Object subject = std::make_shared<GameEffects::Objects::ModifierObject>(12);
    Object other = std::make_shared<GameEffects::Objects::ModifierObject>(13);
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    std::shared_ptr<GameEffects::SimpleRequirementSetDefinition> set = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    GameEffects::RequirementSystem system;
    int registrations = 0;
    Fixture() {
        leaf->id = "eligible";
        leaf->type = 4;
        set->id = "condition";
        set->type = 5;
        set->members = {"eligible","eligible"};
        system.leaf_types[4] = {[] { return std::make_shared<Probe>(); }, [&](const auto& entry) {
            ++registrations;
            check(entry == leaf, "registered definition");
        }};
        system.set_types[5] = [] { return std::make_shared<GameEffects::RequirementSets::TestAll>(); };
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(set);
    }
};

void definitions() {
    Fixture f;
    f.system.Initialize();
    auto& s = f.system;
    check(f.leaf->GetId() == "eligible" && f.leaf->GetTypeId() == 4 &&
          f.set->GetId() == "condition" && f.set->GetTypeId() == 5 &&
          f.set->GetRequirements().size() == 2, "definition fields");
    s.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(*f.leaf));
    s.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(*f.set));
    check(f.registrations == 1 && s.GetRequirementDefinition("eligible") == f.leaf &&
          s.GetRequirementSetDefinition("condition") == f.set, "first registration wins");
    check(!s.GetRequirementDefinition("") && !s.GetRequirementSetDefinition("") &&
          !s.GetRequirement(f.owner,f.subject,"missing") &&
          !s.GetRequirementSet(f.owner,f.subject,"missing"), "unknown definitions");
    check(!s.GetRequirement({},f.subject,"eligible") && !s.GetRequirement(f.owner,{},"eligible") &&
          !s.GetRequirementSet({},f.subject,"condition") && !s.GetRequirementSet(f.owner,{},"condition"),
          "both objects required");
    s.leaf_types[4].create = [] {
        auto bad = std::make_shared<Probe>();
        bad->valid = false;
        return bad;
    };
    check(!s.GetRequirement(f.owner,f.subject,"eligible"), "rejected initialization");
    s.leaf_types.clear();
    s.set_types.clear();
    check(!s.GetRequirement(f.owner,f.subject,"eligible") &&
          !s.GetRequirementSet(f.owner,f.subject,"condition"), "unregistered type");
    s.ClearAllRequirementDefinitions();
    s.ClearAllRequirementSetDefinitions();
    check(!s.GetRequirementDefinition("eligible") && !s.GetRequirementSetDefinition("condition"),
          "cleared definitions");
}

void lookup() {
    Fixture f;
    auto& s = f.system;
    auto first = s.GetRequirementSet(f.owner,f.subject,"condition");
    auto a = s.GetRequirement(f.owner,f.subject,"eligible");
    check(first && a && first->GetRequirements() == Leaves{a,a} && a->GetInstanceId() == 1 &&
          first->GetInstanceId() == 2 && s.GetRequirement(1) == a && s.GetRequirementSet(2) == first &&
          !s.GetRequirement(2) && !s.GetRequirementSet(1), "shared sequence and duplicate members");
    auto alias = std::make_shared<GameEffects::Objects::ModifierObject>(11);
    check(s.GetRequirementSet(alias,f.subject,"condition") == first &&
          s.GetRequirement(alias,f.subject,"eligible") == a, "context key uses instance ID");
    auto second = s.GetRequirementSet(f.other,f.subject,"condition");
    auto b = s.GetRequirement(3);
    check(second != first && second->GetInstanceId() == 4 && b && b != a, "context isolation");
    check(s.GetRequirementsOwnedBy(f.owner) == Leaves{a} &&
          s.GetRequirementSetsOwnedBy(f.other) == Sets{second} && s.GetRequirementsOwnedBy(alias).empty() &&
          s.GetRequirementSetsOwnedBy(alias).empty(), "owner lookup uses identity");
    check(s.GetAllRequirements() == Leaves{a,b} && s.GetAllRequirementSets() == Sets{first,second} &&
          s.GetRequirementsReferencing(f.subject) == Leaves{a,b} &&
          s.GetRequirementSetsReferencing(f.subject) == Sets{first,second} &&
          s.GetRequirementsReferencing(alias) == Leaves{a} && s.GetRequirementSetsReferencing(alias) == Sets{first},
          "reference lookup and order");
    check(s.GetRequirementsById("eligible") == Leaves{a,b} &&
          s.GetRequirementSetsById("condition") == Sets{first,second} &&
          s.GetRequirementsById("condition").empty() && s.GetRequirementSetsById("eligible").empty(),
          "definition filters");
    f.subject->CacheRequirement(a);
    f.subject->CacheRequirementSet(first);
    s.ClearAllRequirementDefinitions();
    s.ClearAllRequirementSetDefinitions();
    check(f.subject->GetRequirement("eligible",11) == a &&
          f.subject->GetRequirementSet("condition",11) == first &&
          s.GetRequirementSet(f.owner,f.subject,"condition") == first &&
          s.GetRequirement(f.owner,f.subject,"eligible") == a, "cache precedes definition lookup");
    first.reset();
    a.reset();
    check(!f.subject->GetRequirement("eligible",11) && !f.subject->GetRequirementSet("condition",11) &&
          s.GetAllRequirements() == Leaves{b} && s.GetAllRequirementSets() == Sets{second}, "weak entries");
}

void lifetime() {
    Fixture f;
    auto& s = f.system;
    s.ReserveTemporaryRequirements(2);
    s.AddTemporaryRequirement(s.GetRequirement(f.owner,f.subject,"eligible"));
    check(s.GetRequirement(1) != nullptr, "temporary retention");
    s.ReleaseTemporaryRequirements();
    check(!s.GetRequirement(1), "temporary release");
    auto created = s.GetRequirement(f.owner,f.subject,"eligible");
    check(created->GetInstanceId() == 2, "expired entry replaced");
    auto same_id = std::make_shared<GameEffects::Objects::ModifierObject>(12);
    auto distinct = s.GetRequirement(f.owner,same_id,"eligible");
    check(distinct != created && distinct->GetInstanceId() == 3, "subject caches are separate");
}

void shutdown() {
    std::weak_ptr<const GameEffects::SimpleRequirementDefinition> definition;
    std::weak_ptr<const GameEffects::SimpleRequirementSetDefinition> set_definition;
    std::weak_ptr<GameEffects::IRequirement> temporary;
    std::weak_ptr<int> factory;
    std::vector<int> order;
    {
        Fixture f;
        definition = f.leaf;
        set_definition = f.set;
        auto token = std::shared_ptr<int>(new int(42), [&](int* p) {
            delete p;
            order.push_back(1);
        });
        factory = token;
        f.system.leaf_types[8].create = [token] { return std::make_shared<Probe>(); };
        f.system.library.Initialize();
        check(f.system.GetRequirementFactoryByType(8), "library initialization preserves registry");
        auto set = f.system.GetRequirementSet(f.owner, f.subject, "condition");
        set.reset();
        auto leaf = f.system.GetRequirement(f.owner, f.subject, "eligible");
        temporary = leaf;
        auto guard = std::shared_ptr<int>(new int(0), [&](int* p) {
            delete p;
            if (!definition.expired() && !set_definition.expired()) order.push_back(2);
        });
        leaf->GetOnStateChanged().Subscribe([guard](auto...) {});
        f.system.AddTemporaryRequirement(leaf);
        auto last = std::make_shared<Probe>();
        auto last_guard = std::shared_ptr<int>(new int(0), [&](int* p) {
            delete p;
            order.push_back(3);
        });
        last->GetOnStateChanged().Subscribe([last_guard](auto...) {});
        f.system.AddTemporaryRequirement(std::move(last));
        leaf.reset();
        f.leaf.reset();
        f.set.reset();
        token.reset();
        check(!factory.expired() && !temporary.expired() && !definition.expired() &&
              !set_definition.expired(), "system owns factories, temporary requirements and definitions");
    }
    check(order == std::vector<int>{1, 3, 2}, "factory before temporary before definitions");
    check(factory.expired() && temporary.expired() && definition.expired() && set_definition.expired(),
          "system shutdown releases registry and temporary owners");
}

void activation() {
    Fixture f;
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "bonus";
    definition->owner_set = "condition";
    definition->subject_set = "condition";
    auto collection = std::make_shared<GameEffects::Collections::Owner>();
    collection->Initialize(f.subject);
    int balance = 0;
    Effect effect;
    effect.apply = [&](const Object& obj,Id) { check(obj == f.subject,"target"); ++balance; return true; };
    effect.remove = [&](const Object&,Id) { --balance; return true; };
    auto& s = f.system;
    {
        GameEffects::Modifiers::DynamicModifier m(f.owner, definition, effect, {}, s.Resolver(), collection);
        m.SetInstanceId(17);
        m.Activate();
        check(!m.IsActivated() && !s.GetRequirement(3), "gated owner");
        std::static_pointer_cast<Probe>(s.GetRequirement(1))->SetState(GameEffects::RequirementState::Met,true);
        check(m.IsActivated() && s.GetRequirement(3) && balance == 0, "subject not met");
        std::static_pointer_cast<Probe>(s.GetRequirement(3))->SetState(GameEffects::RequirementState::Met,true);
        check(balance == 1 && m.GetSubjects() == Objects{f.subject}, "subject event");
        std::static_pointer_cast<Probe>(s.GetRequirement(1))->SetState(GameEffects::RequirementState::NotMet,true);
        check(balance == 0 && !s.GetRequirement(3) && !s.GetRequirementSet(4), "drop subject listeners");
    }
    check(s.GetAllRequirementSets().empty() && s.GetAllRequirements().empty(), "no retained graph");
}
} // namespace

int main() {
    try {
        trim<GameEffects::IRequirement, Probe>();
        trim<GameEffects::IRequirementSet, SetProbe>();
        definitions();
        lookup();
        lifetime();
        shutdown();
        activation();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
