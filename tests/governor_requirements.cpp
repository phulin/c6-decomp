#include "c6/governor_requirements.hpp"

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
        assignment();
        titles();
        promotion();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
