#include "c6/city_requirements.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/plot_yield.hpp"
#include "c6/production.hpp"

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

void buildings() {
    Fixture f;
    CityBuildings records;
    records.entries.resize(3);
    PlayerBuildingProduction player;
    player.build_buildings = {0,2,2};
    std::optional<std::uint32_t> tiers[]{std::nullopt,33,44};
    BuildingView view{records,player,tiers};
    f.city.buildings = &view;
    CityHasBuilding building(f.queries,1), missing(f.queries,-1);
    CityHasBuildingTier tier(f.queries,44);
    records.entries[0].location = 1;
    check(building.Initialize(f.params) && !building.IsMet() && tier.Initialize(f.params) &&
          !tier.IsMet() && missing.Initialize(f.params) && !missing.IsMet(),
          "unresolved or absent building");
    records.entries[2].location = 0;
    building.OnBuildingChanged(f.other,2);
    tier.OnBuildingConstructed(f.second,2);
    check(!building.IsMet() && !tier.IsMet() && building.Test() == Met && tier.Test() == Met,
          "construction in another city ignored");
    f.signals.building_constructed.Emit(f.city,0,1,false);
    check(building.IsMet() && tier.IsMet(), "any matching city event rechecks replacement");
    records.entries[2].pillaged = true;
    f.signals.building_pillaged.Emit(f.city,2,true);
    check(!building.IsMet() && tier.IsMet() && view.HasGovernmentTierBuilding(44) &&
          !view.HasGovernmentTierBuilding(33) && !view.HasGovernmentTierBuilding(0),
          "pillaged buildings still qualify for their tier");
    records.entries[2].pillaged = false;
    building.OnBuildingChanged(f.city,2);
    check(building.IsMet(), "repair restores building");
    records.entries[2].location = -1;
    tier.OnBuildingDestroyed(f.other,2);
    check(tier.IsMet(), "different owner ignored");
    f.signals.building_destroyed.Emit(f.city,2,0,true);
    check(!tier.IsMet() && !building.IsMet(), "destruction clears both checks");
}

void districts() {
    Fixture f;
    Map map{8,6,false,false};
    plot_yield::Definitions defs{};
    plot_yield::Rules world{map,defs};
    ZoningDefinition types[4]{};
    types[2].requires_population = true;
    PlayerDistrictProduction player{types,{}};
    std::int32_t builds[]{0,2,2,3};
    player.build_districts = builds;
    plot_yield::DistrictState state{2};
    DistrictWork district{state,1};
    DistrictProduction zoning{player,world,{nullptr,&district}};
    CaptureDistrict capture{};
    DistrictRules rules;
    rules.replaces = {{1,{0}}, {2,{1,0}}, {3,{1}}};
    rules.capture[&district] = &capture;
    f.city.zoning = &zoning;
    f.queries.district_rules = &rules;
    check(!district.IsComplete() && !rules.IsActive(&district) && !rules.IsActive(nullptr) &&
          !rules.IsFunctioning(nullptr), "incomplete and absent district");
    check(rules.GetGenericEquivalent(0) == 0 && rules.GetGenericEquivalent(2) == 1 &&
          rules.GetGenericEquivalent(&district) == 1 && rules.GetGenericEquivalent(nullptr) == -1,
          "first replacement row without recursive resolution");
    check(rules.DistrictsMatch(2,2,true) && rules.DistrictsMatch(2,3,false) &&
          !rules.DistrictsMatch(2,3,true) && rules.DistrictsMatch(&district,3,false) &&
          rules.DistrictsMatch(nullptr,-1,true), "sibling replacements and missing type");
    CityHasDistrict generic(f.queries,3), exact(f.queries,1,true), missing(f.queries,-1);
    CityHasDistrict complete(f.queries,2,true,false);
    check(!missing.Initialize(f.params) && generic.Initialize(f.params) &&
          complete.Initialize(f.params) && exact.Initialize(f.params) &&
          exact.Test() == NeverMet && !generic.IsMet() && !complete.IsMet(),
          "unavailable exact district can never be built");
    CityHasXSpecialtyDistricts specialty(f.queries,511), any(f.queries,256,false);
    auto context = f.params;
    context.context = f.subject;
    context.subject.reset();
    check(specialty.Initialize(context) && any.Initialize(context) && !specialty.IsMet() &&
          !any.IsMet(), "specialty falls back to context");
    const auto key = f.city.key(), rival = f.other.key(), second = f.second.key();
    state.complete = true;
    check(district.IsComplete() && rules.IsActive(&district) && rules.IsFunctioning(&district),
          "completed district");
    capture.marked_for_delete = true;
    check(!rules.IsActive(&district) && !rules.IsFunctioning(&district) &&
          generic.Test() == NotMet, "deletion suppresses activity");
    capture.marked_for_delete = false;
    specialty.OnDistrictUpdated(nullptr);
    specialty.OnDistrictUpdated(&second);
    f.signals.constructed.Emit(&rival,true);
    check(!generic.IsMet() && !specialty.IsMet(), "wrong owner or city ignored");
    f.signals.constructed.Emit(&key,false);
    check(generic.IsMet() && complete.IsMet() && specialty.IsMet() && any.IsMet() &&
          specialty.Test() == Met, "construction rechecks matching component");
    state.pillaged = true;
    f.signals.pillaged.Emit(&key);
    check(rules.IsActive(&district) && !rules.IsFunctioning(&district) &&
          !generic.IsMet() && complete.IsMet() && !specialty.IsMet() && any.IsMet(),
          "functioning excludes pillaged districts");
    state.pillaged = false;
    types[2].internal = true;
    f.signals.repaired.Emit(&key);
    check(generic.IsMet() && !specialty.IsMet() && !any.IsMet(), "specialty excludes internal districts");
    types[2].internal = false;
    specialty.OnDistrictUpdated(&key);
    check(specialty.IsMet(), "direct update rechecks current city");
    zoning.districts.clear();
    f.signals.pillaged.Emit(&key);
    check(complete.IsMet() && !specialty.IsMet(), "functioning disabled skips district pillage event");
    f.signals.destroyed.Emit(&key);
    check(!complete.IsMet(), "destruction always subscribed");
    context.context.reset();
    check(!specialty.Initialize(context) && specialty.Test() == NeverMet, "no city interface");
    context.subject = f.no_city;
    check(specialty.Initialize(context) && specialty.Test() == NotMet, "interface without a city");
}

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
        buildings();
        districts();
        population();
        loyalty();
        garrison();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
