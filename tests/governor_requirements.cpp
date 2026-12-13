#include "c6/governor_requirements.hpp"
#include "c6/requirement_system.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::governors;
namespace req = c6::requirements;
namespace mods = c6::modifiers;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    c6::Map map{12,9,true,false};
    c6::City base{1,0};
    c6::identity::CulturalIdentity city{base,0,{4,5}};
    c6::identity::Player player{.id=0};
    c6::identity::Context world{.map=&map};
    Site site{65536,city}, other{131072,city};
    Rules rules;
    Governors manager{player,world,rules,{&site,1}};
    GovernorSignals signals;
    mods::Object subject = std::make_shared<mods::ModifierObject>(1);
    mods::Object missing = std::make_shared<mods::ModifierObject>(2);
    mods::Object no_city = std::make_shared<mods::ModifierObject>(3);
    Instance* g;
    GovernorQueries queries{signals,
        [&](const req::Object& o) -> std::optional<const Site*> {
            if (o == subject) return &site;
            if (o == no_city) return nullptr;
            return {};
        },
        [&](Int id) { return id == player.id ? &manager : nullptr; }};
    Fixture() {
        rules.governors.resize(1);
        rules.promotions.resize(3);
        g = manager.Add();
        g->type = 0;
        g->owner = 0;
        g->SetPromotion(0);
        manager.events.signal = [&](Signal event, const Instance& governor, Site* city, Int promotion) {
            signals.Dispatch(event,governor,city,promotion);
        };
    }
    req::Parameters params() const { return {std::make_shared<req::Definition>(),missing,subject}; }
};

void registry() {
    Fixture f;
    f.world.rules.max_loyalty = 0;
    f.world.alive = {&f.player,1};
    mods::RequirementSystem system;
    f.queries.arguments = [](const req::Parameters& p) -> GovernorArguments {
        if (p.definition->id == "assigned") return {.established=false};
        if (p.definition->id == "two") return {.amount_q8=2*256+1};
        if (p.definition->id == "promoted") return {.promotion=1};
        return {};
    };
    check(CityHasGovernor::GetTypeName() == "REQUIREMENT_CITY_HAS_GOVERNOR" &&
          CityHasGovernorWithXTitles::GetTypeName() == "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES" &&
          CityHasSpecificGovernorPromotion::GetTypeName() ==
              "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE", "definition type names");
    check(f.queries.Register(system,1,CityHasGovernor::GetTypeName()) &&
          f.queries.Register(system,2,CityHasGovernorWithXTitles::GetTypeName()) &&
          f.queries.Register(system,3,CityHasSpecificGovernorPromotion::GetTypeName()) &&
          !f.queries.Register(system,4,"unknown") && !system.leaf_types.contains(4), "register leaves");
    auto leaf = [&](Hash type, std::string id) {
        system.AddRequirementDefinition(std::make_shared<req::Definition>(req::Definition{.id=id,.type=type}));
        return system.GetRequirement(f.subject,f.subject,id);
    };
    auto assigned = leaf(1,"assigned"), established = leaf(1,"established");
    auto two = leaf(2,"two"), promoted = leaf(3,"promoted"), missing = leaf(3,"missing");
    auto& m = f.manager;
    m.AssignGovernor(0,f.site.key());
    check(assigned->IsMet() && !established->IsMet() && !two->IsMet(), "definition-specific arguments");
    for (Int turn = 0; turn < 5; ++turn) m.DoTurn();
    check(established->IsMet() && !two->IsMet() && !promoted->IsMet() && !missing->IsMet(),
          "established at threshold");
    check(m.PromoteGovernor(0,1) && two->IsMet() && !promoted->IsMet() &&
          promoted->Test() == req::Met, "promotion updates only subscribed leaves");
    m.UnassignGovernor(*f.g,true,false);
    check(!two->IsMet() && !established->IsMet() && assigned->IsMet() &&
          assigned->Test() == req::NotMet, "removal observes old city before ID clears");
    m.AssignGovernor(0,f.site.key());
    check(established->IsMet() && two->IsMet() && promoted->IsMet() && !missing->IsMet(),
          "retained site reestablishes promoted governor");
}

void assignment() {
    Fixture f;
    CityHasGovernor established(f.queries), assigned(f.queries,false);
    check(established.Initialize(f.params()) && assigned.Initialize(f.params()) &&
          !established.IsMet() && !assigned.IsMet(), "empty assignment");
    f.g->assigned = f.site.key();
    assigned.OnGovernorAssigned(f.other);
    check(!assigned.IsMet(), "filter by city component");
    f.signals.assigned.Emit(f.site);
    check(!f.g->IsEstablished() && !established.IsMet() && assigned.IsMet(), "assigned vs established");
    f.g->SetEstablished(f.manager,true);
    check(f.g->IsEstablished() && established.IsMet() && assigned.Test() == req::Met,
          "live establishment signal");
    f.g->established = false;
    established.OnGovernorEstablished(f.other);
    check(established.IsMet(), "ignore other establishment");
    established.OnGovernorRemoved(f.site);
    check(!established.IsMet(), "matching removal");
    f.g->assigned = unassigned;
    f.signals.removed.Emit(f.site);
    check(!assigned.IsMet(), "remove assignment");
    f.g->assigned = f.site.key();
    assigned.OnGovernorAssigned(f.site);
    check(assigned.IsMet(), "matching assignment");
    req::Parameters params = f.params();
    params.context = f.subject;
    params.subject = f.missing;
    assigned.Initialize(params);
    check(assigned.Test() == req::Met, "context fallback");
    f.g->assigned = unassigned;
    f.signals.removed.Emit(f.site);
    check(assigned.IsMet() && assigned.Test() == req::NotMet, "callbacks only inspect subject");
    f.g->assigned = f.site.key();
    params.subject = f.no_city;
    assigned.Initialize(params);
    check(!assigned.IsMet(), "present interface without city stops fallback");
}

void titles() {
    Fixture f;
    CityHasGovernorWithXTitles titles(f.queries, 2*256+255), any(f.queries, {}, false);
    f.g->assigned = f.site.key();
    check(titles.Initialize(f.params()) && any.Initialize(f.params()) &&
          !titles.IsMet() && any.IsMet(), "default title requirement");
    f.g->SetEstablished(f.manager,true);
    check(!titles.IsMet(), "one below threshold");
    f.g->SetPromotion(1);
    titles.OnGovernorEstablished(f.other);
    check(!titles.IsMet() && titles.Test() == req::Met, "wrong city ignored");
    f.signals.promoted.Emit(Instance{},0);
    check(titles.IsMet(), "any promotion retests live titles");
    f.g->established = false;
    titles.OnGovernorPromoted(*f.g,1);
    check(!titles.IsMet(), "promotion rechecks establishment");
    f.g->established = true;
    titles.OnGovernorEstablished(f.site);
    check(titles.IsMet(), "title threshold inclusive");
    f.g->assigned = unassigned;
    titles.OnGovernorRemoved(f.other);
    check(titles.IsMet(), "ignore unrelated removal");
    f.signals.removed.Emit(f.site);
    check(!titles.IsMet() && !any.IsMet(), "remove title sources");
}

void promotion() {
    Fixture f;
    f.g->assigned = f.site.key();
    CityHasSpecificGovernorPromotion base(f.queries,0,false), specific(f.queries,1);
    check(base.Initialize(f.params()) && specific.Initialize(f.params()) &&
          base.IsMet() && !specific.IsMet(), "specific base before establishment");
    f.g->SetEstablished(f.manager,true);
    check(!specific.IsMet(), "missing promotion");
    f.g->SetPromotion(1);
    f.signals.promoted.Emit(*f.g,1);
    check(!specific.IsMet() && specific.Test() == req::Met, "no subscription to promotion");
    specific.OnGovernorEstablished(f.other);
    check(!specific.IsMet(), "wrong city");
    f.signals.established.Emit(f.site);
    check(specific.IsMet(), "matching establishment");
    f.g->assigned = unassigned;
    specific.OnGovernorRemoved(f.other);
    check(specific.IsMet(), "other city removed");
    f.signals.removed.Emit(f.site);
    check(!specific.IsMet() && !base.IsMet(), "matching removal");
}
} // namespace

int main() {
    try {
        registry();
        assignment();
        titles();
        promotion();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernor
// XP2 test 0x25a8530
void test_0x25a8530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a8530";
}
// XP2 test 0x23b1360
void test_0x23b1360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1360";
}
// XP2 test 0x23b1410
void test_0x23b1410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1410";
}
// XP2 test 0x23b1140
void test_0x23b1140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernorWithXTitles
// XP2 test 0x25a8fa0
void test_0x25a8fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a8fa0";
}
// XP2 test 0x23b18e0
void test_0x23b18e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b18e0";
}
// XP2 test 0x23b1990
void test_0x23b1990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1990";
}
// XP2 test 0x23b1650
void test_0x23b1650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasSpecificGovernorPromotion
// XP2 test 0x25aa220
void test_0x25aa220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25aa220";
}
// XP2 test 0x23b2190
void test_0x23b2190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2190";
}
// XP2 test 0x23b2210
void test_0x23b2210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2210";
}
// XP2 test 0x23b1fb0
void test_0x23b1fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1fb0";
}
#endif // XP2 scaffold
