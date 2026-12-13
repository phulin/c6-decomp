#include "c6/city_requirements.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture {
    City base{1,0};
    identity::CulturalIdentity identity{base,0,{4,3}}, rival{base,1,{1,1}};
    CityView city{65536,identity}, other{65536,rival}, second{65537,identity};
    identity::Rules rules;
    CitySignals signals;
    Object subject = std::make_shared<ModifierObject>();
    Object no_city = std::make_shared<ModifierObject>();
    Parameters params{std::make_shared<Definition>(),{},subject};
    CityQueries queries{signals, [&](const Object& o) -> std::optional<const CityView*> {
        if (o == subject) return &city;
        if (o == no_city) return nullptr;
        return {};
    }, &rules};
};

void population() {
    Fixture f;
    CityHasXPopulation condition(f.queries, 2 * 256 + 255), any(f.queries);
    check(condition.Initialize(f.params) && !condition.IsMet() &&
          any.Initialize(f.params) && any.IsMet(), "default and supplied population");
    f.base.population = 2;
    condition.OnCityPopulationChanged(nullptr,1);
    f.signals.population.Emit(&f.second,1);
    check(!condition.IsMet() && condition.Test() == Met, "wrong city and fractional amount");
    f.signals.population.Emit(&f.other,0);
    check(condition.IsMet(), "population compares numeric ID regardless of owner");
    f.base.population = 1;
    condition.OnCityPopulationChanged(&f.city,7);
    check(!condition.IsMet(), "live population supersedes event argument");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition.Initialize(f.params), "context initialization");
    f.base.population = 3;
    f.signals.population.Emit(&f.city,2);
    check(!condition.IsMet() && condition.Test() == Met, "only test falls back to context");
    f.params.subject = f.no_city;
    check(condition.Initialize(f.params) && !condition.IsMet(), "null city suppresses fallback");
}

void loyalty() {
    Fixture f;
    CityHasFullLoyalty condition(f.queries);
    check(condition.Initialize(f.params) && condition.IsMet(), "exact maximum");
    --f.identity.loyalty_q8;
    condition.OnCityLoyaltyScoreChanged(f.other);
    f.signals.loyalty.Emit(f.second);
    check(condition.IsMet() && condition.Test() == NotMet, "loyalty matches both owner and city ID");
    f.signals.loyalty.Emit(f.city);
    check(!condition.IsMet(), "one Q8 unit below full");
    f.rules.maximum = 95;
    condition.OnCityLoyaltyScoreChanged(f.city);
    check(condition.IsMet(), "above changed maximum");
    f.queries.rules = nullptr;
    CityHasFullLoyalty missing(f.queries);
    check(missing.Initialize(f.params) && !missing.IsMet(), "no global parameters");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition.Initialize(f.params) && !condition.IsMet(), "no loyalty context fallback");
}

void garrison() {
    Fixture f;
    GarrisonUnit unit{0,{4,3},2,true}, visitor{1,{4,3},2,true}, civilian{0,{4,3},2,false};
    GarrisonDistrict district{{4,3},true,false,false,&unit};
    GarrisonDistrict skipped{{4,3},false,false,true,&unit};
    const GarrisonDistrict* rows[]{nullptr,&skipped,&district};
    f.city.districts = rows;
    CityHasGarrisonUnit any(f.queries), corps(f.queries,2), other(f.queries,3);
    check(any.Initialize(f.params) && corps.Initialize(f.params) && other.Initialize(f.params) &&
          !any.IsMet() && !corps.IsMet(), "requires defensible and reported garrison");
    district.has_garrison = true;
    district.garrison = nullptr;
    check(any.Test() == NotMet, "missing unit lookup");
    district.garrison = &unit;
    district.internal_only = true;
    check(any.Test() == Met && corps.Test() == Met && other.Test() == NotMet,
          "regular lookup permits internal district, filters formation");
    district.has_garrison = false;
    const PlotCoord away{6,2};
    any.OnUnitMoved(unit,away,unit.location);
    check(!any.IsMet(), "moved unit skips internal district");
    district.internal_only = false;
    f.signals.moved.Emit(visitor,away,unit.location);
    f.signals.moved.Emit(civilian,away,unit.location);
    check(!any.IsMet(), "foreign and noncombat moves ignored");
    f.signals.moved.Emit(unit,away,unit.location);
    check(any.IsMet() && corps.IsMet() && !other.IsMet(), "moving onto center before roster update");
    unit.location = away;
    check(any.Test() == NotMet, "moved unit location read live");
    f.signals.moved.Emit(unit,f.identity.location,away);
    check(!any.IsMet() && !corps.IsMet(), "leaving resets moving unit");
    district.has_garrison = true;
    any.OnUnitMoved(unit,away,away);
    check(any.IsMet(), "other friendly move rechecks stored garrison");
    f.params.subject.reset();
    check(any.Initialize(f.params) && !any.IsMet(), "unbound subject");
    f.signals.moved.Emit(unit,away,away);
    check(!any.IsMet(), "unbound subject unsubscribes");
}
} // namespace

int main() {
    try {
        population();
        loyalty();
        garrison();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
