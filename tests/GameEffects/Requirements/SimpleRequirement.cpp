#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Requirements;

void definition_values() {
    using namespace Simulation::Modifiers;
    GameEffects::ArgumentDefinition value{"key", "data", "kind", "extra", "other"};
    GameEffects::ArgumentDefinition clone(value);
    GameEffects::ArgumentDefinition moved(std::move(clone));
    if (moved != value || !clone.name.empty() || !clone.value.empty() || !clone.type.empty() ||
        !clone.extra.empty() || !clone.second_extra.empty()) throw std::runtime_error("argument move");
    ModifierArguments args{value};
    std::string id = "REQUIREMENT_TEST";
    auto definition = GameEffects::SimpleRequirementDefinition::Create(
        std::move(id), 17, -42, 35, 15, true, false, true, false, std::move(args));
    if (definition.GetId() != "REQUIREMENT_TEST" || definition.GetTypeId() != 17 ||
        definition.GetProgressWeight() != 15 || !definition.IsInverse() || definition.IsPersistent() ||
        definition.IsTriggered() || !definition.IsReverse() || definition.GetImpact() != -42 ||
        definition.GetLikeliness() != 35 || !std::ranges::equal(definition.GetArguments(), args) ||
        id != definition.GetId() || args.size() != 1) throw std::runtime_error("requirement fields");
    auto peer = definition;
    peer.id = "OTHER";
    if (definition.Matches(nullptr) || !definition.Matches(&peer))
        throw std::runtime_error("matching ignores requirement id");
    peer.arguments[0].second_extra.clear();
    if (definition.Matches(&peer)) throw std::runtime_error("match compares all argument fields");
    peer = definition;
    peer.reverse = false;
    if (definition.Matches(&peer)) throw std::runtime_error("match compares reverse flag");
    definition.EditArguments().front().name = "changed";
    if (definition.GetArguments().front().name != "changed" || args.front().name != "key")
        throw std::runtime_error("independent argument storage");
    std::vector<std::string> members{id, "NEXT", id};
    const auto* storage = members.data();
    auto set = GameEffects::SimpleRequirementSetDefinition::Create(std::move(id), 9, std::move(members));
    if (set.GetTypeId() != 9 || set.GetId() != definition.GetId() ||
        set.GetRequirements().data() != storage || set.members.size() != 3 || set.members[1] != "NEXT" ||
        set.members.front() != set.members.back()) throw std::runtime_error("set member transfer");
}

using Changes = std::vector<std::pair<GameEffects::RequirementState, GameEffects::RequirementState>>;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Probe : GameEffects::Requirements::SimpleRequirement {
    GameEffects::RequirementState next = GameEffects::RequirementState::NotMet;
    int tests = 0;
    GameEffects::RequirementState Test() override {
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

std::shared_ptr<Probe> Make(GameEffects::RequirementState state, GameEffects::SimpleRequirementDefinition flags = {}) {
    auto leaf = std::make_shared<Probe>();
    leaf->next = state;
    Check(leaf->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(flags)}), "probe setup");
    return leaf;
}

template <class Set>
std::shared_ptr<Set> Group(std::vector<Leaf> leaves) {
    auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    definition->members.resize(leaves.size(), "child");
    auto set = std::make_shared<Set>();
    std::size_t i = 0;
    Check(set->Initialize({definition, {}, {}, [&](auto&, auto&, auto) { return leaves.at(i++); }}),
          "set setup");
    return set;
}

void CheckCachedName() {
    auto check = [](Leaf leaf) {
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>("LONG_REQUIREMENT_DEFINITION_FOR_CACHE", 0);
        Check(leaf->Initialize({def}), "initialize named leaf");
        leaf->SetInstanceId(-32);
        const auto& cached = leaf->ToString();
        Check(cached == "-32:LONG_REQUIREMENT_DEFINITION_FOR_CACHE", "format instance and definition IDs");
        leaf->SetInstanceId(12);
        def->id = "later";
        Check(&leaf->ToString() == &cached && cached == "-32:LONG_REQUIREMENT_DEFINITION_FOR_CACHE",
              "name computed once");
    };
    check(std::make_shared<GameEffects::Requirements::ConstRequirement>());
    check(std::make_shared<Probe>());
}

void CheckConstant() {
    auto constant = std::make_shared<GameEffects::Requirements::ConstRequirement>();
    Leaf leaf = constant;
    Check(leaf->GetInstanceId() == -1 && leaf->GetState() == GameEffects::RequirementState::NotMet && !leaf->IsMet() &&
          !leaf->IsActive() && !leaf->IsEphemeral(), "constant defaults");
    leaf->SetInstanceId(17);
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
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
    auto off = leaf->GetOnStateChanged().Subscribe([&](auto, GameEffects::RequirementState, GameEffects::RequirementState) { ++notifications; });
    leaf->Activate();
    Check(!leaf->IsActive(), "constant never activates");
    const std::array<GameEffects::RequirementState, 5> inverse{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::Met, GameEffects::RequirementState::NeverMet, GameEffects::RequirementState::AlwaysMet, GameEffects::RequirementState::NotMet};
    for (int i = 0; i < 5; ++i) {
        auto state = static_cast<GameEffects::RequirementState>(i);
        constant->SetState(state);
        Check(GameEffects::Requirements::ConstRequirement::Inverse(state) == inverse[i] && leaf->GetState() == inverse[i],
              "inverse without trigger conversion");
        leaf->ForceState(state);
        std::int32_t current = -1, total = -1;
        const bool met = state == GameEffects::RequirementState::Met || state == GameEffects::RequirementState::AlwaysMet;
        Check(leaf->GetState() == state && leaf->IsMet() == met && leaf->GetProgress(current, total) &&
              current == met && total == met, "both progress values follow membership");
    }
    leaf->Deactivate();
    definition->inverse = false;
    constant->SetState(GameEffects::RequirementState::AlwaysMet);
    Check(leaf->Initialize({definition, b, a}) && leaf->GetState() == GameEffects::RequirementState::AlwaysMet &&
          leaf->GetContext() == b && leaf->GetSubject() == a && !notifications, "silent rebind");
    off();

    struct Refuse final : GameEffects::Requirements::ConstRequirement {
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
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>(3, true, true, false);
    Parameters parameters{definition, context, subject};
    auto leaf = std::make_shared<Probe>();
    Check(leaf->GetInstanceId() == -1 && !leaf->IsActive() && !leaf->IsEphemeral() &&
          leaf->GetState() == GameEffects::RequirementState::NotMet && !leaf->IsMet() && !leaf->GetDefinition() &&
          !leaf->GetContext() && !leaf->GetSubject(), "leaf defaults");
    leaf->SetInstanceId(57);
    Check(leaf->GetInstanceId() == 57 && leaf->OnInitialize(parameters), "ID and base hook");
    Check(definition->GetProgressWeight() == 3 && definition->IsInverse() &&
          definition->IsPersistent() && !definition->IsTriggered(), "definition fields");
    Reject rejected;
    Check(!rejected.Initialize(parameters) && !rejected.IsActive() && !rejected.tests &&
          rejected.GetDefinition() == definition, "rejected before activation");
    Changes changes;
    auto cancel = leaf->GetOnStateChanged().Subscribe([&](auto* from, GameEffects::RequirementState old, GameEffects::RequirementState value) {
        Check(from == leaf.get() && leaf->GetState() == value, "leaf stores state first");
        changes.emplace_back(old, value);
    });
    Check(leaf->Initialize(parameters) && leaf->IsActive() && leaf->GetDefinition() == definition &&
          leaf->GetSubject() == subject && leaf->GetContext() == context &&
          leaf->GetState() == GameEffects::RequirementState::Met && leaf->tests == 1 && changes.empty(), "silent inverse test");
    Check(leaf->GetInnerRequirements().empty() && leaf->GetInnerRequirementSets().empty() &&
          !leaf->References({}) && leaf->References(std::make_shared<ModifierObject>(23)) &&
          leaf->References(subject) && !leaf->References(std::make_shared<ModifierObject>(25)),
          "context and subject use instance IDs");
    Nested outer;
    outer.inner = {Make(GameEffects::RequirementState::NotMet), leaf};
    Check(outer.References(subject) && !outer.References(std::make_shared<ModifierObject>(29)),
          "recursive child references");
    leaf->Invalidate();
    Check(leaf->tests == 2 && changes.empty(), "same result suppressed");
    leaf->Deactivate();
    leaf->SetState(GameEffects::RequirementState::Met, true);
    leaf->Invalidate();
    Check(!leaf->IsActive() && changes.empty() && leaf->tests == 2 && leaf->IsMet(),
          "inactive rejects both paths");
    leaf->ForceState(GameEffects::RequirementState::NeverMet);
    Check(!leaf->IsMet() && leaf->GetState() == GameEffects::RequirementState::NeverMet && changes.empty(), "raw state restore");
    leaf->Activate();
    leaf->next = GameEffects::RequirementState::NeverMet;
    leaf->SetState(true);
    Check(leaf->tests == 3 && changes == Changes{{GameEffects::RequirementState::NeverMet, GameEffects::RequirementState::AlwaysMet}}, "reactivation");
    leaf->SetState(GameEffects::RequirementState::Met, false);
    Check(leaf->GetState() == GameEffects::RequirementState::NotMet && changes.size() == 1, "silent explicit result");
    cancel();
    constexpr std::array inverse{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::Met, GameEffects::RequirementState::NeverMet, GameEffects::RequirementState::AlwaysMet, GameEffects::RequirementState::NotMet, GameEffects::RequirementState::NotMet};
    for (int i = 0; i <= 5; ++i) {
        auto state = static_cast<GameEffects::RequirementState>(i);
        Check(GameEffects::Requirements::SimpleRequirement::Inverse(state) == inverse[i], "inverse table and default");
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
    auto a = Make(GameEffects::RequirementState::Met);
    auto b = std::make_shared<Probe>();
    b->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, other});
    auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
    Check(set->GetInstanceId() == -1 && set->GetState() == GameEffects::RequirementState::NotMet && !set->IsMet() &&
          !set->IsTriggered() && !set->GetDefinition() && !set->GetSubject() &&
          !set->GetContext() && set->GetRequirements().empty(), "set defaults");
    set->SetInstanceId(52);
    auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    definition->members = {"a", "missing", "absent"};
    std::vector<std::string> lookup;
    Changes changes;
    set->GetOnStateChanged().Subscribe([&](auto* from, GameEffects::RequirementState old, GameEffects::RequirementState state) {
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
    Check(!set->GameEffects::RequirementSets::SimpleRequirementSet::GetProgress(value, total) && value == 4 && total == 5,
          "base progress leaves outputs untouched");
    set->Detach();
    b->SetState(GameEffects::RequirementState::Met, true);
    Check(!set->IsMet() && changes.empty() && set->Has(b), "detach keeps members");
    set->OnStateInvalid();
    Check(set->IsMet() && changes == Changes{{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::Met}}, "manual retest");
    set->Attach();
    b->SetState(GameEffects::RequirementState::NotMet, true);
    set->SetState(GameEffects::RequirementState::NotMet, true);
    Check(changes == Changes{{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::Met}, {GameEffects::RequirementState::Met, GameEffects::RequirementState::NotMet}}, "reattach and suppress unchanged");
    set->SetState(GameEffects::RequirementState::AlwaysMet, false);
    set->ResetTrigger();
    Check(set->IsMet() && set->GetState() == GameEffects::RequirementState::AlwaysMet && changes.size() == 2, "no reset");
    set->SetState(GameEffects::RequirementState::MetOnce, true);
    set->SetState(GameEffects::RequirementState::MetOnce, true);
    Check(set->IsTriggered() && !set->IsMet() && changes.size() == 3, "explicit trigger");
    set->ResetTrigger();
    Check(set->GetState() == GameEffects::RequirementState::Met && changes.size() == 3, "reset without notification");
    set->RemoveRequirement(Make(GameEffects::RequirementState::Met));
    Check(set->Has(a) && !set->Has(Make(GameEffects::RequirementState::Met)) && set->Has(b), "identity comparison");
    const Simulation::Requirements::Leaf alias{b, a.get()};
    Check(set->Has(alias) && !set->Has({}), "stored pointer identity independent of control block");
    set->RemoveRequirement(b);
    Check(!set->Has(Simulation::Requirements::Leaf{a, b.get()}), "shared ownership alone does not match");
    Check(!set->Has(b) && !set->References(other), "removed leaf no longer referenced");
    set->RemoveAllRequirements();
    set->RemoveAllRequirements();
    a->SetState(GameEffects::RequirementState::NotMet, true);
    Check(set->IsMet() && set->GetRequirements().empty() && changes.size() == 3,
          "remove all does not retest");
    GameEffects::RequirementSets::TestAll fallback;
    fallback.GetOnStateChanged().Subscribe([&](auto*, GameEffects::RequirementState old, GameEffects::RequirementState state) {
        changes.emplace_back(old, state);
    });
    Check(fallback.Initialize({definition, {}, {}, [&](auto&, auto&, auto id) -> Leaf {
        return id == "NEVER_MET" ? Make(GameEffects::RequirementState::NeverMet) : nullptr;
    }}) && fallback.GetState() == GameEffects::RequirementState::NeverMet && fallback.GetRequirements().empty() &&
          changes.size() == 3, "resolved fallback makes TestAll fail silently at initialization");
}

void CheckAll() {
    Check(Group<GameEffects::RequirementSets::TestAll>({})->Test() == GameEffects::RequirementState::Met, "empty all");
    auto a = Make(GameEffects::RequirementState::NotMet), b = Make(GameEffects::RequirementState::Met), c = Make(GameEffects::RequirementState::NotMet);
    auto done = Make(GameEffects::RequirementState::AlwaysMet);
    auto kept = Make(GameEffects::RequirementState::AlwaysMet, {1, false, true});
    auto all = Group<GameEffects::RequirementSets::TestAll>({a, done, done, b, c});
    Check(all->GetRequirements() == std::vector<Leaf>{a, c, b} && all->Test() == GameEffects::RequirementState::NotMet,
          "prune by original order and swap last twice");
    all->RemoveRequirement(c);
    Check(all->GetRequirements() == std::vector<Leaf>{a, b}, "nonterminal removal");
    b->ForceState(GameEffects::RequirementState::NotMet);
    a->SetState(GameEffects::RequirementState::Met, true);
    b->SetState(GameEffects::RequirementState::Met, true);
    Check(all->IsMet(), "moved member retained its subscription");
    b->ForceState(GameEffects::RequirementState::NotMet);
    c->SetState(GameEffects::RequirementState::Met, true);
    done->SetState(GameEffects::RequirementState::NotMet, true);
    Check(all->IsMet(), "removed duplicate subscriptions disconnected");
    all->RequirementChangedState(GameEffects::RequirementState::MetOnce);
    Check(all->GetState() == GameEffects::RequirementState::NotMet, "unmet suppresses trigger");
    b->SetState(GameEffects::RequirementState::NeverMet, true);
    Check(all->GetState() == GameEffects::RequirementState::NeverMet && all->GetRequirements().empty(), "never wins all");
    all = Group<GameEffects::RequirementSets::TestAll>({kept, Make(GameEffects::RequirementState::AlwaysMet)});
    Check(all->GetState() == GameEffects::RequirementState::Met && all->GetRequirements() == std::vector<Leaf>{kept},
          "persistent success survives");
    kept->SetState(GameEffects::RequirementState::NotMet, true);
    Check(!all->IsMet(), "persistent requirement remains live");
    kept->ForceState(GameEffects::RequirementState::NeverMet);
    all->RequirementChangedState(GameEffects::RequirementState::MetOnce);
    Check(all->GetState() == GameEffects::RequirementState::NeverMet, "never suppresses trigger");
    all = Group<GameEffects::RequirementSets::TestAll>({Make(GameEffects::RequirementState::AlwaysMet), Make(GameEffects::RequirementState::AlwaysMet)});
    Check(all->GetState() == GameEffects::RequirementState::AlwaysMet && all->GetRequirements().empty(), "pruned to success");
}

void CheckAny() {
    Check(Group<GameEffects::RequirementSets::TestAny>({})->Test() == GameEffects::RequirementState::NotMet, "empty any");
    auto a = Make(GameEffects::RequirementState::NeverMet, {1, false, true}), b = Make(GameEffects::RequirementState::NotMet), c = Make(GameEffects::RequirementState::MetOnce);
    auto any = Group<GameEffects::RequirementSets::TestAny>({a, b, c});
    Check(any->Test() == GameEffects::RequirementState::Met && any->GetRequirements() == std::vector<Leaf>{c, b},
          "any counts a pulse and prunes even persistent failure");
    c->SetState(GameEffects::RequirementState::NotMet, true);
    Check(!any->IsMet(), "remaining alternatives unmet");
    b->SetState(GameEffects::RequirementState::Met, true);
    Check(any->GetState() == GameEffects::RequirementState::Met, "ordinary success");
    c->SetState(GameEffects::RequirementState::AlwaysMet, true);
    Check(any->GetState() == GameEffects::RequirementState::AlwaysMet && any->GetRequirements().empty(), "always wins any");
    any = Group<GameEffects::RequirementSets::TestAny>({a, Make(GameEffects::RequirementState::NeverMet)});
    Check(any->GetState() == GameEffects::RequirementState::NeverMet && any->GetRequirements().empty(), "pruned to failure");
}

void CheckTrigger() {
    auto trigger = Make(GameEffects::RequirementState::NotMet, {1, true, false, true});
    Check(!trigger->tests && trigger->GetState() == GameEffects::RequirementState::NotMet, "trigger skips initial test");
    auto all = Group<GameEffects::RequirementSets::TestAll>({trigger, Make(GameEffects::RequirementState::Met)});
    auto any = Group<GameEffects::RequirementSets::TestAny>({trigger});
    Changes leaf_events, set_events;
    trigger->GetOnStateChanged().Subscribe([&](auto*, GameEffects::RequirementState old, GameEffects::RequirementState next) {
        leaf_events.emplace_back(old, next);
    });
    auto stop = all->GetOnStateChanged().Subscribe([&](auto* set, GameEffects::RequirementState old, GameEffects::RequirementState next) {
        Check(set->IsTriggered() && !set->IsMet(), "pulse during dispatch");
        set_events.emplace_back(old, next);
    });
    trigger->Invalidate();
    trigger->Invalidate();
    Check(leaf_events == Changes{{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::MetOnce}, {GameEffects::RequirementState::MetOnce, GameEffects::RequirementState::MetOnce}} &&
          set_events == Changes{{GameEffects::RequirementState::NotMet, GameEffects::RequirementState::MetOnce}, {GameEffects::RequirementState::Met, GameEffects::RequirementState::MetOnce}} &&
          trigger->GetState() == GameEffects::RequirementState::MetOnce && all->GetState() == GameEffects::RequirementState::Met && any->GetState() == GameEffects::RequirementState::Met,
          "repeated pulse after inversion and silent set reset");
    stop();
    auto unsubscribe = any->Subscribe([&](const auto*) { any->SetState(GameEffects::RequirementState::NeverMet, false); });
    trigger->Invalidate();
    Check(any->GetState() == GameEffects::RequirementState::NeverMet, "reentrant state survives reset");
    unsubscribe();
    trigger->SetState(GameEffects::RequirementState::NeverMet, true);
    Check(trigger->GetState() == GameEffects::RequirementState::AlwaysMet && any->GetState() == GameEffects::RequirementState::AlwaysMet,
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
    leaf->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(weight)});
    return leaf;
}

template<class T>
void CheckReleaseDuringNotification() {
    auto member = Make(GameEffects::RequirementState::NotMet);
    std::shared_ptr<GameEffects::RequirementSets::SimpleRequirementSet> set = Group<T>({member});
    std::weak_ptr<GameEffects::RequirementSets::SimpleRequirementSet> weak = set;
    bool notified = false;
    set->Subscribe([&](const RequirementSet*) { set.reset(); });
    set->Subscribe([&](const RequirementSet*) { notified = !weak.expired(); });
    member->SetState(GameEffects::RequirementState::Met, true);
    Check(notified && weak.expired() && member->GetOnStateChanged().Empty(),
          "set survives its own dispatch and detaches from the member on return");
    member->SetState(GameEffects::RequirementState::NotMet, true);
}

void CheckLifetime() {
    std::vector<int> releases;
    auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
    auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    definition->members = {"a", "b", "c"};
    std::weak_ptr<GameEffects::Requirements::SimpleRequirement> last;
    auto shared = Make(GameEffects::RequirementState::NotMet);
    set->Initialize({definition, {}, {}, [&](auto&, auto&, auto name) -> Leaf {
        if (name == "b") return shared;
        auto leaf = Make(GameEffects::RequirementState::NotMet);
        last = leaf;
        auto guard = std::shared_ptr<GameEffects::Requirements::SimpleRequirement>(leaf.get(), [&](GameEffects::Requirements::SimpleRequirement* raw) {
            releases.push_back(raw->IsActive() ? -1 : raw->GetInstanceId());
        });
        leaf->SetInstanceId(name == "a" ? 1 : 3);
        leaf->GetOnStateChanged().Subscribe([guard](auto*, GameEffects::RequirementState, GameEffects::RequirementState) {});
        return leaf;
    }});
    set->Attach();
    set.reset();
    Check(last.expired() && releases == std::vector<int>{3, 1},
          "set releases in reverse order and leaf deactivates before releasing listeners");
    shared->SetState(GameEffects::RequirementState::Met, true);
    Check(shared->IsMet() && shared->IsActive(), "surviving leaf has no stale callbacks");
}

void CheckProgress() {
    int current = 3, total = 4;
    auto a = Progress(1, 3, 2), b = Progress(4, 6, 1), tie = Progress(2, 3, 5);
    auto bad = Progress(1, 1, 2), skip = Progress(8, 9, 0), negative = Progress(8, 9, -1);
    bad->available = false;
    auto all = Group<GameEffects::RequirementSets::TestAll>({a, b, skip, bad, negative});
    auto any = Group<GameEffects::RequirementSets::TestAny>({a, b, tie, skip, bad, negative});
    Check(all->GetProgress(current, total) && current == 132 && total == 300,
          "truncate each ratio before weighting");
    Check(any->GetProgress(current, total) && current == 4 && total == 6 &&
          skip->calls == 0 && negative->calls == 0 && bad->calls == 2, "first largest ratio");
    Check(Group<GameEffects::RequirementSets::TestAll>({skip, bad})->GetProgress(current, total) && current == 0 && total == 0,
          "no eligible weight");
    Check(Group<GameEffects::RequirementSets::TestAny>({skip, bad})->GetProgress(current, total) && current == 0 && total == 1,
          "no eligible ratio");
    Check(!Group<GameEffects::RequirementSets::TestAll>({bad})->GetProgress(current, total) && current == 0 && total == 0,
          "all singleton passes cleared outputs");
    Check(!Group<GameEffects::RequirementSets::TestAny>({bad})->GetProgress(current, total) && current == 0 && total == 1,
          "any singleton passes zero over one");
    Check(Group<GameEffects::RequirementSets::TestAll>({skip})->GetProgress(current, total) && current == 8 && total == 9 &&
          Group<GameEffects::RequirementSets::TestAny>({negative})->GetProgress(current, total) && current == 8 && total == 9,
          "singleton ignores weight");
    Check(Group<GameEffects::RequirementSets::TestAll>({Make(GameEffects::RequirementState::NeverMet)})->GetProgress(current, total) && current == 0 &&
          total == 1 && Group<GameEffects::RequirementSets::TestAny>({})->GetProgress(current, total) && current == 0 &&
          total == 1, "empty failed sets");
    auto zero = Progress(3, 0, 1), below = Progress(-1, 2, 1);
    Check(Group<GameEffects::RequirementSets::TestAny>({zero, below, Progress(-3, 2, 1)})->GetProgress(current, total) &&
          current == -1 && total == 2, "positive denominator and strict floor of minus one");
    Check(Group<GameEffects::RequirementSets::TestAll>({zero, skip})->GetProgress(current, total) &&
          current == INT32_MIN && total == 100, "invalid quotient uses native conversion result");
    Check(Group<GameEffects::RequirementSets::TestAll>({Progress(2, 1, INT32_MAX), skip})->GetProgress(current, total) &&
          current == -200 && total == -100, "unclamped wrapping arithmetic");
    all->SetState(GameEffects::RequirementState::Met, false);
    any->SetState(GameEffects::RequirementState::AlwaysMet, false);
    Check(all->GetProgress(current, total) && current == 1 && total == 1 &&
          any->GetProgress(current, total) && current == 1 && total == 1,
          "met bypasses children");
}
} // namespace

int main() {
    definition_values();
    try {
        CheckConstant();
        CheckCachedName();
        CheckLeaf();
        CheckSet();
        CheckAll();
        CheckAny();
        CheckTrigger();
        CheckLifetime();
        CheckReleaseDuringNotification<GameEffects::RequirementSets::TestAll>();
        CheckReleaseDuringNotification<GameEffects::RequirementSets::TestAny>();
        CheckProgress();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x23372b0 SimpleRequirementSet::ToString
// XP2 test 0x23374e0 SimpleRequirementSet::PushTextArguments

// XP2 test 0x233a9e0 ConstRequirement::PushTextArguments

// XP2 test 0x233b050 SimpleRequirement::PushTextArguments
