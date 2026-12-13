#include "c6/modifiers.hpp"
#include "c6/game_effects_utilities.hpp"
#include "c6/city_yield.hpp"
#include "c6/governors.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace req = c6::requirements;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }
auto definition() {
    auto d = std::make_shared<SimpleModifierDefinition>();
    d->id = "bonus";
    return d;
}
Set make_set(const Object& owner, const Object& subject) {
    auto set = std::make_shared<req::TestAll>();
    set->Initialize({std::make_shared<req::SetDefinition>(), owner, subject, {}});
    return set;
}

void records() {
    SimpleModifierDefinition d{"A", true, false, true, false, 65535, 2, "O", "S"};
    check(d.GetId() == "A" && d.IsPermanent() && !d.IsRunOnce() && d.IsNewOnly() &&
          !d.IsRepeatable() && d.GetOwnerStackLimit() == 65535 && d.GetSubjectStackLimit() == 2 &&
          d.GetOwnerRequirementSetId() == "O" && d.GetSubjectRequirementSetId() == "S", "definition");
    auto o = object(1);
    o->SetInstanceId(10);
    check(o->GetInstanceId() == 10 && o->GetPrimaryObject() == o, "primary identity");
    DynamicModifierComparator less;
    check(less({}, o) && !less({}, {}) && !less(o, {}) && less(o, object(11)) &&
          !less(o, object(10)), "comparison");
    for (auto id : {8, 2, 3, 2}) o->MarkAsOwner(id);
    o->ClearOwner(5);
    o->ClearOwner(3);
    check(o->GetOwnedModifiers() == std::vector<Id>{2,8}, "owner order");
    o->MarkAsAffected("z", 3);
    o->MarkAsAffected("a", 4);
    o->MarkAsAffected("a", 5);
    o->MarkAsAffected("a", 4);
    o->MarkAsAffected("b", 5);
    std::vector<Id> out{9};
    o->GetModifiersAffecting("a", out);
    check(out == std::vector<Id>{9,5,4}, "newest first per name");
    o->ClearAffected(5);
    out.clear();
    o->GetModifiersAffecting(out);
    check(out == std::vector<Id>{4,3} && ModifierSystem::GetModifierAffectedByCount("a", o) == 1 &&
          ModifierSystem::GetModifierAffectedByCount("a", {}) == 0, "clear all with matching ID");
}

void city_stack() {
    namespace py = c6::plot_yield;
    namespace gov = c6::governors;
    c6::Map map{44,26,true,false};
    c6::City city{1,0};
    c6::identity::CulturalIdentity identity{city,0,{20,12}};
    c6::identity::Player player{.id=0};
    c6::identity::Context world{.map=&map};
    py::Definitions defs{{0,1,2,3,4,5}};
    py::Rules plots{map,defs};
    c6::CityCitizens citizens;
    c6::CityBuildQueue queue;
    py::CityState local{{0,65536},502};
    c6::CityYields yields{city,citizens,queue,plots,local};
    gov::Site site{65536,identity,&yields};
    gov::Rules rules;
    gov::Governors governors{player,world,rules};
    gov::AdjustCityYieldModifier bonus{{3},{15}};
    auto owner = object(7);
    auto d = definition();
    d->subject_limit = 1;
    std::vector<Id> calls;
    Effect effect;
    effect.apply = [&](const Object& obj, Id id) {
        check(obj == owner, "owner target");
        calls.push_back(id);
        return bonus.Apply(governors, site);
    };
    effect.remove = [&](const Object&, Id id) {
        calls.push_back(-id);
        return bonus.Remove(governors, site);
    };
    {
        DynamicModifier a(owner,d,effect), b(owner,d,effect);
        a.SetInstanceId(1);
        b.SetInstanceId(2);
        check(a.GetInstanceId() == 1 && a.GetOwner() == owner && a.GetDefinition() == d &&
              owner->GetOwnedModifiers() == std::vector<Id>{1,2}, "assignment");
        a.ApplyEffect(owner);
        b.ApplyEffect(owner);
        check(yields.effects[3].modifier_percent == 15 && calls == std::vector<Id>{1} &&
              ModifierSystem::GetModifierAffectedByCount("bonus",owner) == 2, "limit after mark");
        a.RemoveEffect(owner);
        check(yields.effects[3].modifier_percent == 15, "limit after clearing first");
        b.RemoveEffect(owner);
        check(yields.effects[3].modifier_percent == 0 && calls == std::vector<Id>{1,-2},
              "last instance removes bonus");
    }
    check(owner->GetOwnedModifiers().empty(), "clear owner on detach");
}

struct Collection final : SimpleCollection {
    bool streaming = false;
    std::function<bool(Objects&)> items;
    bool IsStreamingCollection() const override { return streaming; }
    bool GetItems(Objects& out) override { return items(out); }
};

struct Fixture {
    Object owner = object(1), a = object(2), b = object(3);
    std::shared_ptr<SimpleModifierDefinition> d = definition();
    std::vector<Id> log;
    Effect effect{
        [&](Id){log.push_back(10);}, [&](Id){log.push_back(-10);},
        [&](Id){log.push_back(20);}, [&](Id){log.push_back(-20);},
        [&](const Object& obj,Id){log.push_back(obj->instance_id); return false;},
        [&](const Object& obj,Id){log.push_back(-obj->instance_id); return false;}};
    Objects items{b,a};
    std::shared_ptr<Collection> collection = std::make_shared<Collection>();
    Fixture() {
        collection->Initialize(owner);
        collection->items = [&](Objects& out){out = items; return true;};
    }
};

void reconcile_saved_state() {
    Fixture f;
    auto gate = make_set(f.owner, f.owner);
    gate->SetState(req::NotMet, false);
    DynamicModifier m(f.owner, f.d, f.effect, gate, {}, f.collection);
    m.SetInstanceId(12);
    check(m.LoadState({f.b, nullptr, f.a}, {}, {}, true, true) &&
          !m.IsActivated() && m.WasActivated() && m.GetSubjects().empty() &&
          f.log == std::vector<Id>{-2, -3, -10}, "unmet owner removes sorted saved effects");
    Fixture run;
    run.d->run_once = true;
    DynamicModifier one(run.owner, run.d, run.effect, {}, {}, run.collection);
    one.SetInstanceId(13);
    check(one.LoadState({run.b}, {}, {}, true, true) &&
          one.GetSubjects() == Objects{run.b} && run.log == std::vector<Id>{20, -20},
          "run-once restore reconciles saved subjects without querying current collection");
}

void lifecycle() {
    Fixture f;
    auto gate = make_set(f.owner, f.owner);
    gate->SetState(req::NotMet, false);
    DynamicModifier m(f.owner, f.d, f.effect, gate, {}, f.collection);
    m.SetInstanceId(7);
    m.Activate();
    check(!m.OwnerRequirementsMet() && !m.WasActivated() && !m.IsActivated() &&
          m.GetOwnerRequirementSet() == gate, "blocked owner");
    gate->SetState(req::Met,true);
    m.Activate();
    check(m.IsActivated() && m.WasActivated() && m.GetSubjects() == Objects{f.a,f.b} &&
          f.log == std::vector<Id>{10,20,2,3,-20}, "sort and apply even when effect reports failure");
    check(m.References(f.b) && m.References(object(1)) && !m.References({}) &&
          !m.References(object(10)), "references");
    f.log.clear();
    m.OnOwnerRequirementSetStateChanged();
    gate->RequirementChangedState(req::MetOnce);
    check(f.log == std::vector<Id>{20,-20,20,2,3,-20}, "owner trigger");
    f.log.clear();
    f.items = {f.a};
    m.OnCollectionChanged();
    check(f.log == std::vector<Id>{20,-3,-20} && m.GetTrackedObjects() == Objects{f.a}, "refresh");
    m.OnCollectionItemAddedOrRemoved(f.b,true);
    m.OnCollectionItemAddedOrRemoved(f.a,false);
    check(m.GetSubjects() == Objects{f.b}, "incremental change");
    m.RemoveAllEffects();
    check(m.GetSubjects().empty() && m.GetTrackedObjects() == Objects{f.b}, "retain tracking");
    m.UpdateTrackedSubjects({f.a,f.b});
    check(m.GetSubjects() == Objects{f.a,f.b}, "reapply after reset");
    f.log.clear();
    gate->SetState(req::NotMet,true);
    m.Deactivate();
    check(f.log == std::vector<Id>{-2,-3,-10} && !m.IsActivated() && m.WasActivated() &&
          m.GetTrackedObjects().empty() && m.GetSubjects().empty(), "deactivation order");
}

void subjects() {
    Fixture f;
    f.d->subject_set = "eligible";
    auto gate = make_set(f.owner,f.a);
    gate->SetState(req::NotMet,false);
    int resolves = 0;
    f.collection->streaming = true;
    DynamicModifier m(f.owner,f.d,f.effect,{},[&](const Object& ctx,const Object& obj,const auto& name) {
        check(ctx == f.owner && name == "eligible", "resolution arguments");
        ++resolves;
        return obj == f.a ? gate : Set{};
    },f.collection);
    m.SetInstanceId(4);
    m.Activate();
    m.AddTrackedSubject(f.b);
    m.AddTrackedSubject(f.b);
    m.AddTrackedSubject(f.a);
    check(m.GetSubjects().empty() && m.GetTrackedObjectRequirementSet(f.a) == gate &&
          !m.GetTrackedObjectRequirementSet(f.owner) && m.GetIgnoredObjects() == Objects{f.b} &&
          resolves == 2, "missing set ignored");
    m.OnSubjectRequirementSetStateChanged(nullptr);
    m.OnSubjectRequirementSetStateChanged(gate.get());
    gate->SetState(req::Met,true);
    gate->RequirementChangedState(req::MetOnce);
    check(m.GetSubjects() == Objects{f.a} && f.log == std::vector<Id>{10,20,-20,2,2}, "subject trigger");
    gate->SetState(req::NeverMet,true);
    gate->SetState(req::Met,true);
    check(!m.GetTrackedObjectRequirementSet(f.a) && f.log.back() == -2 &&
          m.GetIgnoredObjects() == Objects{f.a,f.b} && m.GetSubjects().empty(), "terminal detach");
    m.RemoveTrackedSubject(f.a);
    m.RemoveTrackedSubject(f.a);
    m.AddTrackedSubject(f.a);
    check(resolves == 3 && f.log.back() == 2, "explicit removal allows retry");
    m.ObjectDestroyed(f.a);
    m.ObjectDestroyed({});
    check(!m.References(f.a) && f.log.back() == -2, "destruction");
    TrackedSubject entry(&m, f.a);
    check(m.CheckApplyEffects(entry) && !m.CheckApplyEffects(entry), "single application");
    m.RemoveEffects(entry);
    check(!entry.applied && m.GetSubjects().empty(), "individual reversal");
}

void policies() {
    Fixture f;
    f.d->new_only = true;
    f.d->permanent = true;
    f.items = {f.a};
    DynamicModifier m(f.owner,f.d,f.effect,{}, {}, f.collection);
    m.SetInstanceId(3);
    m.Activate();
    check(m.GetIgnoredObjects() == Objects{f.a} && m.GetSubjects().empty(), "initial exclusion");
    f.items = {f.b};
    m.TrackSubjectsFromCollection();
    f.items.clear();
    m.TrackSubjectsFromCollection();
    m.RemoveAllEffects();
    m.Deactivate();
    check(m.GetSubjects() == Objects{f.b} && m.GetTrackedObjects() == Objects{f.b} &&
          m.GetIgnoredObjects() == Objects{f.a}, "permanent and ignored survive refresh");
    m.Activate();
    m.RemoveTrackedSubject(f.b);
    check(m.GetTrackedObjects().empty() && m.References(f.b), "permanent subject reference");
    m.ObjectDestroyed(f.b);
    check(!m.References(f.b), "destroy permanent subject");
    auto d = definition();
    d->run_once = true;
    d->repeatable = true;
    check(!d->IsRepeatable(), "repeat flag requires permanent");
    d->permanent = true;
    check(d->IsRepeatable(), "joint flags");
    DynamicModifier r(f.owner,d,f.effect);
    r.SetInstanceId(9);
    r.Activate();
    f.log.clear();
    r.OnCollectionChanged();
    r.TrackSubjectsFromCollection();
    r.AddTrackedSubject(f.owner);
    check(f.log == std::vector<Id>{1,1} && r.GetSubjects() == Objects{f.owner}, "repeatable");
    r.RemoveTrackedSubject(f.owner);
    check(r.GetSubjects() == Objects{f.owner}, "repeatable has no per-entry applied latch");
    r.Deactivate();
    check(f.log == std::vector<Id>{1,1,-10}, "permanent subjects survive deactivation");
    r.Disable();
    r.Activate();
    r.ApplyEffect(f.owner);
    check(!r.IsActivated() && f.log.back() == -10 &&
          ModifierSystem::GetModifierAffectedByCount("bonus",f.owner) == 1, "disabled bookkeeping");
}

void collections() {
    Fixture f;
    auto single = std::make_shared<Owner>();
    check(single->Initialize(f.owner) && single->OnInitialize() && !single->IsStreamingCollection() &&
          single->GetOwner() == f.owner && single->References(object(1)) && !single->References(f.b),
          "collection owner and identity");
    Objects out{f.a};
    check(single->GetItems(out) && out == Objects{f.a, f.owner}, "owner appends");
    single->ObjectDestroyed(f.owner);
    check(single->Items(out) && out == Objects{f.owner}, "wrapper resets output");
    f.collection->items = [&](Objects& items) { items.push_back(f.a); return false; };
    check(!f.collection->Items(out) && out.empty(), "failed collection drops partial items");
    auto stop = single->GetOnChanged().Subscribe([&] { f.log.push_back(30); });
    auto stop_item = single->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& obj, bool add) {
        f.log.push_back(add ? obj->instance_id : -obj->instance_id);
    });
    single->AddItem(f.a);
    single->RemoveItem(f.b);
    single->Invalidate();
    check(f.log == std::vector<Id>{2,-3,30}, "collection signals");
    stop();
    stop_item();
    f.log.clear();
    auto gate = make_set(f.owner, f.owner);
    f.d->owner_set = "live";
    auto resolve = [&](const Object& context, const Object& subject, const auto& key) {
        check(context == f.owner && subject == f.owner && key == "live", "owner requirement context");
        return gate;
    };
    Id cleared = 0;
    {
        DynamicModifier m(f.owner, f.d, f.effect, {}, resolve, single, [&](Id id) { cleared = id; });
        check(m.GetInstanceId() == 0 && m.GetOwnerRequirementSet() == gate, "initial modifier state");
        m.SetInstanceId(22);
        m.Activate();
        f.log.clear();
        single->AddItem(f.a);
        f.a->GetOnDestroyed().Emit(f.a);
        single->AddItem(f.b);
        single->RemoveItem(f.b);
        single->Invalidate();
        check(f.log == std::vector<Id>{20,2,-20,-2,20,3,-20,20,-3,-20,20,-20}, "live delivery");
        f.owner->GetOnDestroyed().Emit(f.owner);
        check(cleared == 22 && m.GetSubjects().empty(), "owner removal request and tracked destruction");
        single->Invalidate();
        f.log.clear();
    }
    single->Invalidate();
    single->AddItem(f.a);
    gate->SetState(req::NotMet, true);
    f.owner->GetOnDestroyed().Emit(f.owner);
    check(f.log == std::vector<Id>{-1,-10} && f.owner->GetOwnedModifiers().empty() &&
          ModifierSystem::GetModifierAffectedByCount("bonus",f.owner) == 0, "detach reverses and unsubscribes");
    f.d->run_once = true;
    DynamicModifier once(f.owner, f.d, f.effect, {}, {}, single);
    once.Activate();
    f.log.clear();
    single->Invalidate();
    single->AddItem(f.a);
    single->RemoveItem(f.owner);
    check(f.log.empty() && once.GetSubjects() == Objects{f.owner}, "run once skips subscriptions");
}

void nested_refresh() {
    Fixture f;
    int passes = 0;
    DynamicModifier m(f.owner,f.d,f.effect,{}, {}, f.collection);
    f.collection->items = [&](Objects& out) {
        ++passes;
        if (passes == 1) {
            m.TrackSubjectsFromCollection();
            m.TrackSubjectsFromCollection();
            out = {f.a};
        } else if (passes == 2) {
            return false;
        } else {
            out = {f.b};
        }
        return true;
    };
    m.Activate();
    check(passes == 3 && f.log == std::vector<Id>{10,20,2,-2,3,-20}, "nested request count");
    f.b->temporary = true;
    m.ObjectDestroyed(f.b);
    check(m.GetSubjects().empty() && f.log.back() == -20, "temporary skips reversal");
}
} // namespace

void owner_defaults() {
    using namespace c6::modifiers;
    unsigned long seed = 42;
    MakeHash(seed);
    check(seed == 42 && StringOrEmpty(nullptr).empty() && StringOrEmpty("abc\0def") == "abc", "utility inputs");
    struct Derived : ModifierObject {
        bool Equal(const ModifierObject&) const override { return true; }
    };
    ModifierObject base;
    check(base.GetInstanceId() == 0 && base.GetOwnedModifiers().empty() && !base.temporary &&
          !base.Equals(*object(7)) && Derived{}.Equals(*object(7)), "default owner and virtual equality");
    int detached = 0;
    {
        TrackedSubject source(nullptr, {});
        source.subject = object(42);
        source.destroyed = [&] { ++detached; };
        source.changed = [&] { detached += 2; };
        source.applied = source.ignored = true;
        TrackedSubject target(std::move(source));
        check(target.applied && target.ignored && !source.subject && !source.changed && !source.destroyed &&
              target.subject->GetInstanceId() == 42 && !detached, "move subject and both subscriptions");
    }
    check(detached == 3, "detach moved subscriptions once");
    using Field = DynamicModifier::ArchiveField;
    static std::vector<Field> reports;
    DynamicModifier live(object(1), definition(), {});
    live.SubscribeToDesyncCallbacks([](const DynamicModifier&, Field field) { reports.push_back(field); });
    for (auto field : {Field::owner, Field::definition, Field::subjects}) live.ReportDesync(field);
    live.SubscribeToDesyncCallbacks(nullptr);
    live.ReportDesync(Field::owner);
    check(reports == std::vector<Field>{Field::owner, Field::definition, Field::subjects}, "archive subscriptions");
}

int main() {
    owner_defaults();
    try {
        records();
        city_stack();
        reconcile_saved_state();
        lifecycle();
        subjects();
        policies();
        nested_refresh();
        collections();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}


#if 0 // XP2 scaffold
// GameEffects::AttachModifierResult
// XP2 test 0x241bd50
void test_0x241bd50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241bd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::Owner
// XP2 test 0x24309c0
void test_0x24309c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24309c0";
}
// XP2 test 0x243e8c0
void test_0x243e8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x243e8c0";
}
// XP2 test 0x2326fa0
void test_0x2326fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2326fa0";
}
// XP2 test 0x2326fb0
void test_0x2326fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2326fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::SimpleCollection
// XP2 test 0x24309e0
void test_0x24309e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24309e0";
}
// XP2 test 0x2430a20
void test_0x2430a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430a20";
}
// XP2 test 0x2327210
void test_0x2327210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327210";
}
// XP2 test 0x2327220
void test_0x2327220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327220";
}
// XP2 test 0x2327230
void test_0x2327230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::DynamicModifierFactory
// XP2 test 0x2430a70
void test_0x2430a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430a70";
}
// XP2 test 0x23280c0
void test_0x23280c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23280c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >
// XP2 test 0x241b8a0
void test_0x241b8a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241b8a0";
}
// XP2 test 0x241b8b0
void test_0x241b8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241b8b0";
}
// XP2 test 0x24399c0
void test_0x24399c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24399c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierLibrary
// XP2 test 0x232ec40
void test_0x232ec40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x232ec40";
}
// XP2 test 0x232ec60
void test_0x232ec60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x232ec60";
}
// XP2 test 0x232ec80
void test_0x232ec80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x232ec80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ModifierSystem
// XP2 test 0x232f040
void test_0x232f040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x232f040";
}
// XP2 test 0x232ffd0
void test_0x232ffd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x232ffd0";
}
// XP2 test 0x23306a0
void test_0x23306a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23306a0";
}
// XP2 test 0x23307d0
void test_0x23307d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23307d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifier
// XP2 test 0x2331920
void test_0x2331920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2331920";
}
// XP2 test 0x23334d0
void test_0x23334d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23334d0";
}
// XP2 test 0x2333060
void test_0x2333060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2333060";
}
// XP2 test 0x2334270
void test_0x2334270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2334270";
}
// XP2 test 0x23343d0
void test_0x23343d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23343d0";
}
// XP2 test 0x23344e0
void test_0x23344e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23344e0";
}
// XP2 test 0x241bd40
void test_0x241bd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241bd40";
}
// XP2 test 0x2333610
void test_0x2333610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2333610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::DynamicModifierComparator
// XP2 test 0x23318c0
void test_0x23318c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23318c0";
}
// XP2 test 0x23318d0
void test_0x23318d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23318d0";
}
// XP2 test 0x23318e0
void test_0x23318e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23318e0";
}
// XP2 test 0x23318f0
void test_0x23318f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23318f0";
}
// XP2 test 0x2331900
void test_0x2331900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2331900";
}
// XP2 test 0x2331910
void test_0x2331910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2331910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Modifiers::TrackedSubject
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject
// XP2 test 0x23358c0
void test_0x23358c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23358c0";
}
// XP2 test 0x2335910
void test_0x2335910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2335910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::ModifierObject::LookupKeyHasher
// XP2 test 0x2336110
void test_0x2336110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2336110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::SimpleModifierDefinition
// XP2 test 0x2430c20
void test_0x2430c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430c20";
}
// XP2 test 0x2430c60
void test_0x2430c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430c60";
}
#endif // XP2 scaffold
