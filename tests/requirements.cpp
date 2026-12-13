#include "c6/requirements.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::requirements;

void definition_values() {
    using namespace c6::modifiers;
    ArgumentDefinition value{"key", "data", "kind", "extra", "other"};
    ArgumentDefinition clone(value);
    ArgumentDefinition moved(std::move(clone));
    if (moved != value || !clone.name.empty() || !clone.value.empty() || !clone.type.empty() ||
        !clone.extra.empty() || !clone.second_extra.empty()) throw std::runtime_error("argument move");
    ModifierArguments args{value};
    std::string id = "REQUIREMENT_TEST";
    auto definition = c6::requirements::Definition::Create(
        std::move(id), 17, -42, 35, 15, true, false, true, false, std::move(args));
    if (definition.GetId() != "REQUIREMENT_TEST" || definition.GetTypeId() != 17 ||
        definition.GetProgressWeight() != 15 || !definition.IsInverse() || definition.IsPersistent() ||
        definition.IsTriggered() || !definition.IsReverse() || definition.GetImpact() != -42 ||
        definition.GetLikeliness() != 35 || definition.GetArguments() != args ||
        id != definition.GetId() || args.size() != 1) throw std::runtime_error("requirement fields");
    definition.EditArguments().front().name = "changed";
    if (definition.GetArguments().front().name != "changed" || args.front().name != "key")
        throw std::runtime_error("independent argument storage");
    std::vector<std::string> members{id, "NEXT", id};
    const auto* storage = members.data();
    auto set = SetDefinition::Create(std::move(id), 9, std::move(members));
    if (set.GetTypeId() != 9 || set.GetId() != definition.GetId() ||
        set.GetRequirements().data() != storage || set.members.size() != 3 || set.members[1] != "NEXT" ||
        set.members.front() != set.members.back()) throw std::runtime_error("set member transfer");
}

using Changes = std::vector<std::pair<State, State>>;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Probe : SimpleRequirement {
    State next = NotMet;
    int tests = 0;
    State Test() override {
        ++tests;
        return next;
    }
};

struct Reject final : Probe {
    bool OnInitialize(const Parameters& params) override {
        Check(GetSubject() == params.subject && !IsActive(), "stored before hook");
        return false;
    }
};

struct Nested final : Probe {
    std::vector<Leaf> inner;
    std::vector<Leaf> GetInnerRequirements() const override { return inner; }
};

std::shared_ptr<Probe> Make(State state, Definition flags = {}) {
    auto leaf = std::make_shared<Probe>();
    leaf->next = state;
    Check(leaf->Initialize({std::make_shared<Definition>(flags)}), "probe setup");
    return leaf;
}

template <class Set>
std::shared_ptr<Set> Group(std::vector<Leaf> leaves) {
    auto definition = std::make_shared<SetDefinition>();
    definition->members.resize(leaves.size(), "child");
    auto set = std::make_shared<Set>();
    std::size_t i = 0;
    Check(set->Initialize({definition, {}, {}, [&](auto&, auto&, auto) { return leaves.at(i++); }}),
          "set setup");
    return set;
}

void CheckConstant() {
    auto constant = std::make_shared<ConstRequirement>();
    Leaf leaf = constant;
    Check(leaf->GetInstanceId() == -1 && leaf->GetState() == NotMet && !leaf->IsMet() &&
          !leaf->IsActive() && !leaf->IsEphemeral(), "constant defaults");
    leaf->SetInstanceId(17);
    auto definition = std::make_shared<Definition>();
    definition->inverse = definition->triggered = true;
    auto a = std::make_shared<ModifierObject>(5);
    auto b = std::make_shared<ModifierObject>(8);
    Parameters p{definition, a, b};
    Check(leaf->Initialize(p) && leaf->GetDefinition() == definition && leaf->GetContext() == a &&
          leaf->GetSubject() == b && leaf->GetInstanceId() == 17, "constant registry binding");
    Check(leaf->GetInnerRequirements().empty() && leaf->GetInnerRequirementSets().empty() &&
          leaf->References(std::make_shared<ModifierObject>(5)) &&
          leaf->References(std::make_shared<ModifierObject>(8)) && !leaf->References({}) &&
          !leaf->References(std::make_shared<ModifierObject>(7)), "references use member IDs");
    int notifications = 0;
    auto off = leaf->GetOnStateChanged().Subscribe([&](auto, State, State) { ++notifications; });
    leaf->Activate();
    Check(!leaf->IsActive(), "constant never activates");
    const std::array<State, 5> inverse{NotMet, Met, NeverMet, AlwaysMet, NotMet};
    for (int i = 0; i < 5; ++i) {
        auto state = static_cast<State>(i);
        constant->SetState(state);
        Check(ConstRequirement::Inverse(state) == inverse[i] && leaf->GetState() == inverse[i],
              "inverse without trigger conversion");
        leaf->ForceState(state);
        leaf->Invalidate();
        std::int32_t current = -1, total = -1;
        const bool met = state == Met || state == AlwaysMet;
        Check(leaf->GetState() == state && leaf->IsMet() == met && leaf->GetProgress(current, total) &&
              current == met && total == met, "both progress values follow membership");
    }
    leaf->Deactivate();
    definition->inverse = false;
    constant->SetState(AlwaysMet);
    Check(leaf->Initialize({definition, b, a}) && leaf->GetState() == AlwaysMet &&
          leaf->GetContext() == b && leaf->GetSubject() == a && !notifications, "silent rebind");
    off();

    struct Refuse final : ConstRequirement {
        bool OnInitialize(const Parameters& p) override {
            Check(p.context == GetContext() && p.subject == GetSubject(), "bind before hook");
            return false;
        }
    } refused;
    Check(!refused.Initialize(p), "failed constant hook");
}

void CheckLeaf() {
    auto context = std::make_shared<ModifierObject>(23);
    auto subject = std::make_shared<ModifierObject>(24);
    auto definition = std::make_shared<Definition>(3, true, true, false);
    Parameters parameters{definition, context, subject};
    auto leaf = std::make_shared<Probe>();
    Check(leaf->GetInstanceId() == -1 && !leaf->IsActive() && !leaf->IsEphemeral() &&
          leaf->GetState() == NotMet && !leaf->IsMet() && !leaf->GetDefinition() &&
          !leaf->GetContext() && !leaf->GetSubject(), "leaf defaults");
    leaf->SetInstanceId(57);
    Check(leaf->GetInstanceId() == 57 && leaf->OnInitialize(parameters), "ID and base hook");
    Check(definition->GetProgressWeight() == 3 && definition->IsInverse() &&
          definition->IsPersistent() && !definition->IsTriggered(), "definition fields");
    Reject rejected;
    Check(!rejected.Initialize(parameters) && !rejected.IsActive() && !rejected.tests &&
          rejected.GetDefinition() == definition, "rejected before activation");
    Changes changes;
    auto cancel = leaf->GetOnStateChanged().Subscribe([&](auto* from, State old, State value) {
        Check(from == leaf.get() && leaf->GetState() == value, "leaf stores state first");
        changes.emplace_back(old, value);
    });
    Check(leaf->Initialize(parameters) && leaf->IsActive() && leaf->GetDefinition() == definition &&
          leaf->GetSubject() == subject && leaf->GetContext() == context &&
          leaf->GetState() == Met && leaf->tests == 1 && changes.empty(), "silent inverse test");
    Check(leaf->GetInnerRequirements().empty() && leaf->GetInnerRequirementSets().empty() &&
          !leaf->References({}) && leaf->References(std::make_shared<ModifierObject>(23)) &&
          leaf->References(subject) && !leaf->References(std::make_shared<ModifierObject>(25)),
          "context and subject use instance IDs");
    Nested outer;
    outer.inner = {Make(NotMet), leaf};
    Check(outer.References(subject) && !outer.References(std::make_shared<ModifierObject>(29)),
          "recursive child references");
    leaf->Invalidate();
    Check(leaf->tests == 2 && changes.empty(), "same result suppressed");
    leaf->Deactivate();
    leaf->SetState(Met, true);
    leaf->Invalidate();
    Check(!leaf->IsActive() && changes.empty() && leaf->tests == 2 && leaf->IsMet(),
          "inactive rejects both paths");
    leaf->ForceState(NeverMet);
    Check(!leaf->IsMet() && leaf->GetState() == NeverMet && changes.empty(), "raw state restore");
    leaf->Activate();
    leaf->next = NeverMet;
    leaf->SetState(true);
    Check(leaf->tests == 3 && changes == Changes{{NeverMet, AlwaysMet}}, "reactivation");
    leaf->SetState(Met, false);
    Check(leaf->GetState() == NotMet && changes.size() == 1, "silent explicit result");
    cancel();
    constexpr std::array inverse{NotMet, Met, NeverMet, AlwaysMet, NotMet, NotMet};
    for (int i = 0; i <= 5; ++i) {
        auto state = static_cast<State>(i);
        Check(SimpleRequirement::Inverse(state) == inverse[i], "inverse table and default");
        leaf->ForceState(state);
        int value = -1, maximum = -1;
        Check(leaf->GetProgress(value, maximum) && maximum == 1 &&
              value == (i == 0 || i == 2) && leaf->IsMet() == (value == 1), "leaf progress");
    }
}

void CheckSet() {
    auto context = std::make_shared<ModifierObject>(30);
    auto subject = std::make_shared<ModifierObject>(31);
    auto other = std::make_shared<ModifierObject>(32);
    auto a = Make(Met);
    auto b = std::make_shared<Probe>();
    b->Initialize({std::make_shared<Definition>(), {}, other});
    auto set = std::make_shared<TestAll>();
    Check(set->GetInstanceId() == -1 && set->GetState() == NotMet && !set->IsMet() &&
          !set->IsTriggered() && !set->GetDefinition() && !set->GetSubject() &&
          !set->GetContext() && set->GetRequirements().empty(), "set defaults");
    set->SetInstanceId(52);
    auto definition = std::make_shared<SetDefinition>();
    definition->members = {"a", "missing", "absent"};
    std::vector<std::string> lookup;
    Changes changes;
    set->GetOnStateChanged().Subscribe([&](auto* from, State old, State state) {
        Check(from == set.get() && set->GetState() == state, "set stores state first");
        changes.emplace_back(old, state);
    });
    Check(set->Initialize({definition, context, subject, [&](auto& c, auto& s, auto id) -> Leaf {
        Check(c == context && s == subject, "forward both handles");
        lookup.emplace_back(id);
        if (id == "a") return a;
        if (id == "NEVER_MET" && lookup.size() == 3) return b;
        return {};
    }}), "skip unresolved fallback");
    Check(lookup == std::vector<std::string>{"a", "missing", "NEVER_MET", "absent", "NEVER_MET"}
          && set->GetRequirements() == std::vector<Leaf>{a, b} && changes.empty(), "lookup order");
    Check(set->GetInstanceId() == 52 && set->GetContext() == context &&
          set->GetSubject() == subject && set->GetDefinition() == definition &&
          set->References(std::make_shared<ModifierObject>(30)) && set->References(subject) &&
          set->References(other) && !set->References({}) &&
          !set->References(std::make_shared<ModifierObject>(99)), "set references");
    int value = 4, total = 5;
    Check(!set->SimpleRequirementSet::GetProgress(value, total) && value == 4 && total == 5,
          "base progress leaves outputs untouched");
    set->Detach();
    b->SetState(Met, true);
    Check(!set->IsMet() && changes.empty() && set->Has(b), "detach keeps members");
    set->OnStateInvalid();
    Check(set->IsMet() && changes == Changes{{NotMet, Met}}, "manual retest");
    set->Attach();
    b->SetState(NotMet, true);
    set->SetState(NotMet, true);
    Check(changes == Changes{{NotMet, Met}, {Met, NotMet}}, "reattach and suppress unchanged");
    set->SetState(AlwaysMet, false);
    set->ResetTrigger();
    Check(set->IsMet() && set->GetState() == AlwaysMet && changes.size() == 2, "no reset");
    set->SetState(MetOnce, true);
    set->SetState(MetOnce, true);
    Check(set->IsTriggered() && !set->IsMet() && changes.size() == 3, "explicit trigger");
    set->ResetTrigger();
    Check(set->GetState() == Met && changes.size() == 3, "reset without notification");
    set->RemoveRequirement(Make(Met));
    Check(set->Has(a) && !set->Has(Make(Met)) && set->Has(b), "identity comparison");
    set->RemoveRequirement(b);
    Check(!set->Has(b) && !set->References(other), "removed leaf no longer referenced");
    set->RemoveAllRequirements();
    set->RemoveAllRequirements();
    a->SetState(NotMet, true);
    Check(set->IsMet() && set->GetRequirements().empty() && changes.size() == 3,
          "remove all does not retest");
    TestAll fallback;
    fallback.GetOnStateChanged().Subscribe([&](auto*, State old, State state) {
        changes.emplace_back(old, state);
    });
    Check(fallback.Initialize({definition, {}, {}, [&](auto&, auto&, auto id) -> Leaf {
        return id == "NEVER_MET" ? Make(NeverMet) : nullptr;
    }}) && fallback.GetState() == NeverMet && fallback.GetRequirements().empty() &&
          changes.size() == 3, "resolved fallback makes TestAll fail silently at initialization");
}

void CheckAll() {
    Check(Group<TestAll>({})->Test() == Met, "empty all");
    auto a = Make(NotMet), b = Make(Met), c = Make(NotMet);
    auto done = Make(AlwaysMet);
    auto kept = Make(AlwaysMet, {.persistent = true});
    auto all = Group<TestAll>({a, done, done, b, c});
    Check(all->GetRequirements() == std::vector<Leaf>{a, c, b} && all->Test() == NotMet,
          "prune by original order and swap last twice");
    all->RemoveRequirement(c);
    Check(all->GetRequirements() == std::vector<Leaf>{a, b}, "nonterminal removal");
    b->ForceState(NotMet);
    a->SetState(Met, true);
    b->SetState(Met, true);
    Check(all->IsMet(), "moved member retained its subscription");
    b->ForceState(NotMet);
    c->SetState(Met, true);
    done->SetState(NotMet, true);
    Check(all->IsMet(), "removed duplicate subscriptions disconnected");
    all->RequirementChangedState(MetOnce);
    Check(all->GetState() == NotMet, "unmet suppresses trigger");
    b->SetState(NeverMet, true);
    Check(all->GetState() == NeverMet && all->GetRequirements().empty(), "never wins all");
    all = Group<TestAll>({kept, Make(AlwaysMet)});
    Check(all->GetState() == Met && all->GetRequirements() == std::vector<Leaf>{kept},
          "persistent success survives");
    kept->SetState(NotMet, true);
    Check(!all->IsMet(), "persistent requirement remains live");
    kept->ForceState(NeverMet);
    all->RequirementChangedState(MetOnce);
    Check(all->GetState() == NeverMet, "never suppresses trigger");
    all = Group<TestAll>({Make(AlwaysMet), Make(AlwaysMet)});
    Check(all->GetState() == AlwaysMet && all->GetRequirements().empty(), "pruned to success");
}

void CheckAny() {
    Check(Group<TestAny>({})->Test() == NotMet, "empty any");
    auto a = Make(NeverMet, {.persistent = true}), b = Make(NotMet), c = Make(MetOnce);
    auto any = Group<TestAny>({a, b, c});
    Check(any->Test() == Met && any->GetRequirements() == std::vector<Leaf>{c, b},
          "any counts a pulse and prunes even persistent failure");
    c->SetState(NotMet, true);
    Check(!any->IsMet(), "remaining alternatives unmet");
    b->SetState(Met, true);
    Check(any->GetState() == Met, "ordinary success");
    c->SetState(AlwaysMet, true);
    Check(any->GetState() == AlwaysMet && any->GetRequirements().empty(), "always wins any");
    any = Group<TestAny>({a, Make(NeverMet)});
    Check(any->GetState() == NeverMet && any->GetRequirements().empty(), "pruned to failure");
}

void CheckTrigger() {
    auto trigger = Make(NotMet, {.inverse = true, .triggered = true});
    Check(!trigger->tests && trigger->GetState() == NotMet, "trigger skips initial test");
    auto all = Group<TestAll>({trigger, Make(Met)});
    auto any = Group<TestAny>({trigger});
    Changes leaf_events, set_events;
    trigger->GetOnStateChanged().Subscribe([&](auto*, State old, State next) {
        leaf_events.emplace_back(old, next);
    });
    auto stop = all->GetOnStateChanged().Subscribe([&](auto* set, State old, State next) {
        Check(set->IsTriggered() && !set->IsMet(), "pulse during dispatch");
        set_events.emplace_back(old, next);
    });
    trigger->Invalidate();
    trigger->Invalidate();
    Check(leaf_events == Changes{{NotMet, MetOnce}, {MetOnce, MetOnce}} &&
          set_events == Changes{{NotMet, MetOnce}, {Met, MetOnce}} &&
          trigger->GetState() == MetOnce && all->GetState() == Met && any->GetState() == Met,
          "repeated pulse after inversion and silent set reset");
    stop();
    auto unsubscribe = any->Subscribe([&](const auto*) { any->SetState(NeverMet, false); });
    trigger->Invalidate();
    Check(any->GetState() == NeverMet, "reentrant state survives reset");
    unsubscribe();
    trigger->SetState(NeverMet, true);
    Check(trigger->GetState() == AlwaysMet && any->GetState() == AlwaysMet,
          "trigger leaves permanent results alone");
}

struct Fraction final : Probe {
    int current, total;
    bool available = true;
    mutable int calls = 0;
    bool GetProgress(int& value, int& maximum) const override {
        ++calls;
        if (available) {
            value = current;
            maximum = total;
        }
        return available;
    }
};

std::shared_ptr<Fraction> Progress(int value, int total, int weight) {
    auto leaf = std::make_shared<Fraction>();
    leaf->current = value;
    leaf->total = total;
    leaf->Initialize({std::make_shared<Definition>(weight)});
    return leaf;
}

void CheckLifetime() {
    std::vector<int> releases;
    auto set = std::make_shared<TestAll>();
    auto definition = std::make_shared<SetDefinition>();
    definition->members = {"a", "b", "c"};
    std::weak_ptr<SimpleRequirement> last;
    auto shared = Make(NotMet);
    set->Initialize({definition, {}, {}, [&](auto&, auto&, auto name) -> Leaf {
        if (name == "b") return shared;
        auto leaf = Make(NotMet);
        last = leaf;
        auto guard = std::shared_ptr<SimpleRequirement>(leaf.get(), [&](SimpleRequirement* raw) {
            releases.push_back(raw->IsActive() ? -1 : raw->GetInstanceId());
        });
        leaf->SetInstanceId(name == "a" ? 1 : 3);
        leaf->GetOnStateChanged().Subscribe([guard](auto*, State, State) {});
        return leaf;
    }});
    set->Attach();
    set.reset();
    Check(last.expired() && releases == std::vector<int>{3, 1},
          "set releases in reverse order and leaf deactivates before releasing listeners");
    shared->SetState(Met, true);
    Check(shared->IsMet() && shared->IsActive(), "surviving leaf has no stale callbacks");
}

void CheckProgress() {
    int current = 3, total = 4;
    auto a = Progress(1, 3, 2), b = Progress(4, 6, 1), tie = Progress(2, 3, 5);
    auto bad = Progress(1, 1, 2), skip = Progress(8, 9, 0), negative = Progress(8, 9, -1);
    bad->available = false;
    auto all = Group<TestAll>({a, b, skip, bad, negative});
    auto any = Group<TestAny>({a, b, tie, skip, bad, negative});
    Check(all->GetProgress(current, total) && current == 132 && total == 300,
          "truncate each ratio before weighting");
    Check(any->GetProgress(current, total) && current == 4 && total == 6 &&
          skip->calls == 0 && negative->calls == 0 && bad->calls == 2, "first largest ratio");
    Check(Group<TestAll>({skip, bad})->GetProgress(current, total) && current == 0 && total == 0,
          "no eligible weight");
    Check(Group<TestAny>({skip, bad})->GetProgress(current, total) && current == 0 && total == 1,
          "no eligible ratio");
    Check(!Group<TestAll>({bad})->GetProgress(current, total) && current == 0 && total == 0,
          "all singleton passes cleared outputs");
    Check(!Group<TestAny>({bad})->GetProgress(current, total) && current == 0 && total == 1,
          "any singleton passes zero over one");
    Check(Group<TestAll>({skip})->GetProgress(current, total) && current == 8 && total == 9 &&
          Group<TestAny>({negative})->GetProgress(current, total) && current == 8 && total == 9,
          "singleton ignores weight");
    Check(Group<TestAll>({Make(NeverMet)})->GetProgress(current, total) && current == 0 &&
          total == 1 && Group<TestAny>({})->GetProgress(current, total) && current == 0 &&
          total == 1, "empty failed sets");
    auto zero = Progress(3, 0, 1), below = Progress(-1, 2, 1);
    Check(Group<TestAny>({zero, below, Progress(-3, 2, 1)})->GetProgress(current, total) &&
          current == -1 && total == 2, "positive denominator and strict floor of minus one");
    Check(Group<TestAll>({zero, skip})->GetProgress(current, total) &&
          current == INT32_MIN && total == 100, "invalid quotient uses native conversion result");
    Check(Group<TestAll>({Progress(2, 1, INT32_MAX), skip})->GetProgress(current, total) &&
          current == -200 && total == -100, "unclamped wrapping arithmetic");
    all->SetState(Met, false);
    any->SetState(AlwaysMet, false);
    Check(all->GetProgress(current, total) && current == 1 && total == 1 &&
          any->GetProgress(current, total) && current == 1 && total == 1,
          "met bypasses children");
}
} // namespace

int main() {
    definition_values();
    try {
        CheckConstant();
        CheckLeaf();
        CheckSet();
        CheckAll();
        CheckAny();
        CheckTrigger();
        CheckLifetime();
        CheckProgress();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::SimpleRequirementSet
// XP2 test 0x2336710
void test_0x2336710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2336710";
}
// XP2 test 0x23372b0
void test_0x23372b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23372b0";
}
// XP2 test 0x23374e0
void test_0x23374e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23374e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAll
// XP2 test 0x244d4a0
void test_0x244d4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x244d4a0";
}
// XP2 test 0x2430aa0
void test_0x2430aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430aa0";
}
// XP2 test 0x23376c0
void test_0x23376c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23376c0";
}
// XP2 test 0x23376d0
void test_0x23376d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23376d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSets::TestAny
// XP2 test 0x244dab0
void test_0x244dab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x244dab0";
}
// XP2 test 0x2430ac0
void test_0x2430ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430ac0";
}
// XP2 test 0x23379f0
void test_0x23379f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23379f0";
}
// XP2 test 0x2337a00
void test_0x2337a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2337a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::ConstRequirement
// XP2 test 0x2430ba0
void test_0x2430ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430ba0";
}
// XP2 test 0x2436f40
void test_0x2436f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436f40";
}
// XP2 test 0x233a7c0
void test_0x233a7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233a7c0";
}
// XP2 test 0x233a9e0
void test_0x233a9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233a9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::SimpleRequirement
// XP2 test 0x233abb0
void test_0x233abb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233abb0";
}
// XP2 test 0x233ae30
void test_0x233ae30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233ae30";
}
// XP2 test 0x233b050
void test_0x233b050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233b050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementDefinition
// XP2 test 0x2430c80
void test_0x2430c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430c80";
}
// XP2 test 0x2430cb0
void test_0x2430cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430cb0";
}
// XP2 test 0x233b720
void test_0x233b720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x233b720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleRequirementSetDefinition
// XP2 test 0x2430cd0
void test_0x2430cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430cd0";
}
// XP2 test 0x2430d00
void test_0x2430d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430d00";
}
#endif // XP2 scaffold
