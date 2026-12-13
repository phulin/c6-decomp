#include "requirement_fixture.hpp"
#include "c6/city_requirements.hpp"
#include "c6/city_transfer.hpp"
#include "c6/city_yield.hpp"
#include "c6/culture_operations.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/plot_yield.hpp"
#include "c6/power.hpp"
#include "c6/production.hpp"
#include "c6/requirements/game_effects_requirements_city_has_any_wonder.hpp"
#include "c6/requirements/game_effects_requirements_city_has_resource_type_improved.hpp"
#include "c6/stockpile.hpp"

#include "construction_fixture.hpp"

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
    district.marked_for_delete = true;
    check(!rules.IsActive(&district) && !rules.IsFunctioning(&district), "live removal during destruction signal");
    district.marked_for_delete = false;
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

struct MapFixture : test::ConstructionFixture {
    city_transfer::World transfers{cities};
    CityView view{city.key.id, city.identity};
    CityView second{43, city.identity};
    identity::CulturalIdentity rival{city.city, 1, {1,1}};
    CityView other{city.key.id, rival};
    CitySignals signals;
    Object subject = std::make_shared<ModifierObject>();
    Object no_city = std::make_shared<ModifierObject>();
    Parameters params{std::make_shared<Definition>(), {}, subject};
    CityQueries queries{signals, [&](const Object& o) -> std::optional<const CityView*> {
        if (o == subject) return &view;
        if (o == no_city) return nullptr;
        return {};
    }, nullptr, nullptr, &transfers, &yields};
};

void any_wonder() {
    Fixture f;
    CityBuildings records;
    records.entries.resize(3);
    PlayerBuildingProduction player;
    player.build_buildings = {2, 1, 0};
    BuildingView view{records, player};
    f.city.buildings = &view;
    BuildingDefinition rows[3]{};
    rows[2].rules.wonder = true;
    records.entries[0].location = 1;
    {
        CityHasAnyWonder wonder;
        check(!wonder.Initialize(f.params) && wonder.Test() == NotMet, "unbound wonder");
        wonder.Bind(f.queries, rows);
        check(wonder.OnInitialize(f.params) && wonder.Initialize(f.params) && !wonder.IsMet(),
              "ordinary building does not qualify through a replacement");
        records.entries[2].location = 0;
        records.entries[2].pillaged = true;
        wonder.OnBuildingConstructed(f.other, 2);
        f.signals.building_constructed.Emit(f.second, 2, 0, false);
        check(!wonder.IsMet() && wonder.Test() == Met, "component mismatch and pillaged wonder");
        f.signals.building_constructed.Emit(f.city, 0, 7, true);
        check(wonder.IsMet(), "any building event in subject city");
        records.entries[2].location = -1;
        wonder.OnBuildingDestroyed(f.other, 2);
        f.signals.building_destroyed.Emit(f.second, 2, 0, false);
        check(wonder.IsMet() && wonder.Test() == NotMet, "destroyed event compares full component");
        f.signals.building_destroyed.Emit(f.city, 1, 0, false);
        check(!wonder.IsMet(), "destruction refreshes the live building list");
        records.entries[2].location = 1;
        f.params.context = f.subject;
        f.params.subject.reset();
        check(wonder.Initialize(f.params) && wonder.Test() == NotMet, "no context fallback for wonders");
        f.params.subject = f.no_city;
        check(wonder.Initialize(f.params) && !wonder.IsMet(), "null city");
    }
    check(f.signals.building_constructed.Empty() && f.signals.building_destroyed.Empty(),
          "wonder subscriptions released");
}

void improved_resource() {
    MapFixture f;
    ResourceQueries resources{f.yields};
    initialization::Player owner, rival;
    owner.id = 0;
    rival.id = 1;
    PlayerView player{owner}, other{rival};
    auto def = std::make_shared<Definition>();
    def->arguments = {{"ResourceType", "RESOURCE_IRON"}};
    f.params.definition = def;
    f.defs.resources[1].name = "RESOURCE_IRON";
    f.defs.conditions = {plot_yield::Condition{401, true}};
    auto& site = f.cities.plots.at(f.p->index);
    site.owner = 0;
    site.SetWorkingCity(0, f.view.id);
    site.purchased = f.second.key();
    f.plot.resource = 1;
    f.plot.improvement = 2;
    {
        CityHasResourceTypeImproved improved;
        check(!improved.Initialize(f.params) && improved.Test() == NotMet, "unbound resource");
        improved.Bind(f.queries, resources);
        check(improved.OnInitialize(f.params) && improved.Initialize(f.params) && !improved.IsMet(),
              "hidden resource");
        f.viewer.unlocked[1] = true;
        improved.OnPlayerResourcesChanged(&other, 1);
        resources.resources.Emit(&player, 0, ResourceOwnership::Owned, 3);
        check(!improved.IsMet() && improved.Test() == Met, "player and resource must match");
        resources.resources.Emit(&player, 1, ResourceOwnership::Imported, -2);
        check(improved.IsMet(), "stock event ignores quantity and ownership kind");
        f.plot.pillaged = true;
        improved.OnPlotChanged(nullptr);
        improved.OnImprovementConstructedOrDestroyed(nullptr);
        f.signals.plot_annexed.Emit(0, &f.view, f.p, {});
        resources.pillaged.Emit(&f.plot);
        check(improved.IsMet() && improved.Test() == NotMet, "unrelated purchased plot");
        site.purchased = f.view.key();
        f.signals.plot_annexed.Emit(1, nullptr, f.p, f.other.key());
        check(!improved.IsMet(), "annexation uses current purchases");
        f.plot.pillaged = false;
        resources.repaired.Emit(&f.plot);
        check(improved.IsMet(), "repaired improvement");
        f.plot.pillaged = true;
        resources.pillaged.Emit(&f.plot);
        check(!improved.IsMet(), "pillaged improvement");
        f.plot.pillaged = false;
        resources.constructed.Emit(&f.plot);
        check(improved.IsMet(), "construction");
        f.plot.improvement = -1;
        resources.destroyed.Emit(&f.plot);
        check(!improved.IsMet(), "destruction");
        f.plot.improvement = 0;
        improved.OnCityChanged(nullptr);
        improved.OnCityChanged(&f.second);
        check(!improved.IsMet(), "other city ignored");
        f.signals.city_built.Emit(&f.other, true);
        check(improved.IsMet(), "city construction compares numeric ID alone");
        site.SetWorkingCity(0, f.second.id);
        f.signals.city_destroyed.Emit(&f.view);
        check(!improved.IsMet(), "purchased but no longer working for the subject");
        site.SetWorkingCity(0, f.view.id);
        def->arguments.clear();
        check(improved.Initialize(f.params) && improved.Test() == NotMet, "missing resource resets index");
        def->arguments = {{"ResourceType", "unknown"}};
        check(improved.Initialize(f.params) && !improved.IsMet(), "unknown resource still initializes");
        def->arguments = {{"ResourceType", "RESOURCE_IRON"}};
        f.params.context = f.subject;
        f.params.subject.reset();
        check(improved.Initialize(f.params) && !improved.IsMet(), "no context fallback for resources");
        f.params.subject = f.no_city;
        check(improved.Initialize(f.params) && improved.Test() == NotMet, "no live city");
    }
    check(resources.resources.Empty() && resources.constructed.Empty() && resources.destroyed.Empty() &&
          resources.pillaged.Empty() && resources.repaired.Empty() && f.signals.plot_annexed.Empty() &&
          f.signals.city_built.Empty() && f.signals.city_destroyed.Empty(), "resource subscriptions released");
}

void purchased_feature() {
    MapFixture f;
    const auto* far = f.map.GetPlot(12, 6);
    const auto* near = f.map.GetPlot(6, 6);
    f.yields.plots[near->index].feature = 7;
    f.cities.plots[near->index].purchased = f.second.key();
    f.cities.plots[far->index].purchased = f.view.key();
    CityHasFeature feature(f.queries, 7), empty(f.queries);
    check(feature.Initialize(f.params) && !feature.IsMet() && empty.Initialize(f.params) &&
          empty.IsMet(), "purchased plots only and unresolved feature matches empty tile");
    f.yields.plots[far->index].feature = 7;
    feature.OnFeatureChanged(nullptr, 7);
    f.signals.feature_placed.Emit(far, 1);
    check(feature.Test() == Met && !feature.IsMet(), "null plot and other type ignored");
    f.signals.feature_placed.Emit(near, 7);
    check(feature.IsMet(), "same feature elsewhere triggers a new search");
    f.yields.plots[far->index].feature = 8;
    f.signals.feature_removed.Emit(far, 7);
    check(!feature.IsMet(), "removal checks old type");
    feature.OnPlotChanged(nullptr);
    f.signals.plot_annexed.Emit(0, &f.view, near, {});
    check(!feature.IsMet(), "annexation of another city's tile");
    f.cities.plots[near->index].purchased = f.view.key();
    f.signals.plot_annexed.Emit(1, nullptr, near, f.other.key());
    check(feature.IsMet(), "annexation uses updated purchased indices");
    f.cities.plots[near->index].purchased.reset();
    feature.OnCityChanged(nullptr);
    feature.OnCityChanged(&f.second);
    check(feature.IsMet(), "unrelated city change");
    f.signals.city_destroyed.Emit(&f.other);
    check(!feature.IsMet(), "city destruction matches numeric ID alone");
    f.cities.plots[near->index].purchased = f.view.key();
    f.signals.city_built.Emit(&f.view, false);
    check(feature.IsMet(), "city construction rechecks purchased plots");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(feature.Initialize(f.params) && feature.Test() == NotMet, "no fallback to context");
}

void national_park() {
    MapFixture f;
    culture_operations::NationalParks parks{f.builder};
    f.queries.parks = &parks;
    CityHasNationalPark park(f.queries);
    check(park.Initialize(f.params) && !park.IsMet(), "no parks");
    for (auto& tile : f.yields.plots) {
        tile.owner = 0;
        tile.city_id = f.view.id;
    }
    parks.constructed = [&](int owner, PlotCoord location) {
        f.signals.park_constructed.Emit(owner, location);
    };
    const auto base = f.p->location;
    f.plot.appeal = 1;
    parks.DesignatePark(0, base);
    check(park.IsMet(), "designation forwards construction with live park tourism");
    f.plot.appeal = 0;
    park.OnNationalParkBuilt(0, base);
    check(!park.IsMet(), "zero tourism does not qualify");
    f.plot.appeal = 1;
    auto& elsewhere = f.yields.plots[17];
    elsewhere.owner = 1;
    elsewhere.city_id = f.view.id;
    park.OnNationalParkBuilt(0, {-1, -1});
    f.signals.park_constructed.Emit(0, f.map.GetPlotXY(17));
    check(park.Test() == Met && !park.IsMet(), "park signal matches both owner and city");
    f.signals.park_constructed.Emit(1, base);
    check(park.IsMet(), "park signal checks the plot even for another event player");
    f.yields.plots[parks.parks.front().plots[1]].appeal = -2;
    park.OnNationalParkBuilt(0, base);
    check(!park.IsMet(), "negative tourism");
}

void capital_continent() {
    MapFixture f;
    f.queries.player = [&](const Object& o) { return o == f.subject ? 0 : 1; };
    auto& home = f.cities.players.at(0).home_continent;
    home = 5;
    f.yields.plots[f.map.GetPlotIndex(f.city.identity.location)].continent = 3;
    CityIsOwnerCapitalContinent condition(f.queries);
    check(condition.Initialize(f.params) && condition.IsMet(), "no capital qualifies");
    f.city.identity.capital = true;
    f.signals.capital_changed.Emit(f.other);
    check(condition.IsMet() && condition.Test() == NotMet, "capital exists on a different home continent");
    f.signals.capital_changed.Emit(f.second);
    check(!condition.IsMet(), "capital change filters subject player");
    home = 3;
    condition.OnCapitalChanged(0);
    check(condition.IsMet(), "matching home continent");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition.Initialize(f.params) && condition.IsMet(), "context city fallback");
    home = 4;
    condition.OnCapitalChanged(0);
    check(condition.IsMet(), "player comes from subject, city comes from context");
    condition.OnCapitalChanged(1);
    check(!condition.IsMet(), "matching subject player rechecks context");
    home = 3;
    f.params.subject = f.no_city;
    check(condition.Initialize(f.params) && condition.Test() == NotMet, "null city blocks context");
    f.params.subject = f.subject;
    f.city.identity.owner = -1;
    check(condition.Initialize(f.params) && !condition.IsMet(), "ownerless city");
}

void high_adjacency() {
    MapFixture f;
    f.defs.districts[1].replaced_by = {2};
    ZoningDefinition types[3]{};
    PlayerDistrictProduction player{types, {}};
    plot_yield::DistrictState state{2};
    DistrictWork district{state, f.p->index};
    DistrictProduction zoning{player, f.yields, {&district}};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(2, 2);
    yields.ChangeAdjacencyYieldModifier(2, 100);
    DistrictRules rules;
    rules.yields[&district] = &yields;
    f.queries.district_rules = &rules;
    f.view.zoning = &zoning;
    CityHasHighAdjacencyDistrict condition(f.queries, 1, 2, 3 * 256 + 255), missing(f.queries, -1, 2);
    check(condition.Initialize(f.params) && !condition.IsMet() &&
          missing.Initialize(f.params) && !missing.IsMet(), "unmodified yield and unresolved district");
    const auto other = f.other.key(), second = f.second.key(), key = f.view.key();
    yields.ChangeBaseYieldChange(2, 1);
    condition.OnDistrictConstructed(nullptr);
    condition.OnDistrictConstructed(&second);
    f.signals.repaired.Emit(&key);
    check(!condition.IsMet() && condition.Test() == Met, "incomplete replacement qualifies at whole threshold");
    f.signals.constructed.Emit(&other, false);
    check(condition.IsMet(), "same numeric city ID across owners");
    state.pillaged = true;
    condition.OnDistrictDestroyed(nullptr);
    condition.OnDistrictDestroyed(&second);
    f.signals.pillaged.Emit(&key);
    check(condition.IsMet() && condition.Test() == NotMet, "pillage affects yield without a subscription");
    f.signals.destroyed.Emit(&key);
    check(!condition.IsMet(), "destruction updates adjacency");
    state.pillaged = false;
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition.Initialize(f.params) && condition.IsMet(), "adjacency context fallback");
    zoning.districts.clear();
    condition.OnDistrictDestroyed(&key);
    check(condition.IsMet() && condition.Test() == NotMet, "only test falls back to context");
}

void nearby_features() {
    MapFixture f;
    auto& center = f.yields.plots[f.map.GetPlotIndex(f.city.identity.location)];
    auto& edge = f.yields.plots[f.map.GetPlotIndex(8, 6)];
    auto& outside = f.yields.plots[f.map.GetPlotIndex(9, 6)];
    center.feature = edge.feature = outside.feature = 7;
    center.owner = outside.owner = 0;
    edge.owner = 1;
    edge.city_id = f.second.id;
    CityHasXFeatureType two(f.queries, 7, 767), one(f.queries, 7, 256), none(f.queries, 8);
    check(two.Initialize(f.params) && !two.IsMet() && one.Initialize(f.params) && one.IsMet() &&
          none.Initialize(f.params) && none.IsMet(), "feature includes center, excludes fourth ring and foreign tile");
    edge.owner = 0;
    two.OnConstCityInstancePlayerTypes(nullptr, 0);
    f.signals.feature_placed.Emit(f.p, 7);
    f.signals.city_conquered.Emit(1, &f.view);
    check(!two.IsMet() && two.Test() == Met, "third ring of another friendly city qualifies");
    f.signals.city_conquered.Emit(0, &f.other);
    check(two.IsMet(), "conquest uses player argument");
    center.feature = -1;
    f.signals.plot_annexed.Emit(0, nullptr, f.p, {});
    check(two.IsMet(), "missing event city ignored");
    f.signals.plot_annexed.Emit(0, &f.second, nullptr, {});
    check(!two.IsMet(), "annexation anywhere rechecks same player");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(none.Initialize(f.params) && !none.IsMet(), "zero amount still needs a subject city");
}

void nearby_terrain() {
    MapFixture f;
    auto& center = f.yields.plots[f.map.GetPlotIndex(f.city.identity.location)];
    center.owner = 0;
    for (int terrain = 0; terrain <= 15; ++terrain) {
        f.plot.terrain = terrain + 1;
        CityHasXTerrainType with_hills(f.queries, terrain, 512, true);
        CityHasXTerrainType exact(f.queries, terrain, 512);
        check(with_hills.Initialize(f.params) && exact.Initialize(f.params) && !exact.IsMet() &&
              with_hills.IsMet() == (terrain <= 12 && terrain % 3 == 0), "XP2 hills table");
    }
    auto& edge = f.yields.plots[f.map.GetPlotIndex(8, 6)];
    auto& outside = f.yields.plots[f.map.GetPlotIndex(9, 6)];
    edge.owner = 1;
    outside.owner = 0;
    edge.terrain = outside.terrain = 3;
    CityHasXTerrainType one(f.queries, 3, 511), three(f.queries, 3, 768, true);
    check(one.Initialize(f.params) && one.IsMet() && three.Initialize(f.params) && !three.IsMet(),
          "terrain begins at one even with no qualifying plot");
    center.terrain = 3;
    check(three.Test() == NotMet, "foreign and distant terrain excluded");
    edge.owner = 0;
    edge.city_id = f.second.id;
    edge.terrain = 4;
    three.OnConstCityInstancePlayerTypes(nullptr, 0);
    f.signals.plot_annexed.Emit(1, &f.view, f.p, {});
    check(three.Test() == Met && !three.IsMet(), "center and another city's hills in third ring");
    f.signals.plot_annexed.Emit(0, &f.other, nullptr, {});
    check(three.IsMet(), "annexation matches player");
    center.terrain = 5;
    f.signals.city_conquered.Emit(0, &f.second);
    check(!three.IsMet(), "conquest rechecks even for another city ID");
    f.params.subject = f.no_city;
    check(one.Initialize(f.params) && !one.IsMet(), "terrain requires a city");
}

void powered() {
    MapFixture f;
    PowerRules rules;
    PowerCity source{f.view.key(), f.map.GetPlotIndex(f.city.identity.location),
                     f.city.turn.power, {f.city.buildings, f.queue, rules}};
    f.view.power = &source;
    rules.signal = [&](bool first) { f.signals.power_changed.Emit(f.view, first); };
    CityIsPowered condition(f.queries);
    check(condition.Initialize(f.params) && condition.IsMet(), "zero power demand qualifies");
    source.power.required_q8 = 256;
    condition.OnCityPowerChanged(f.other, false);
    f.signals.power_changed.Emit(f.second, true);
    check(condition.IsMet() && condition.Test() == NotMet, "power event matches full city key");
    condition.OnCityPowerChanged(f.view, true);
    check(!condition.IsMet(), "event flag cannot satisfy demand");
    source.power.required_from_modifiers_q8 = 256;
    source.power.ChangeFreePower(256, 1, f.city.identity.location, source.context);
    check(condition.IsMet() && source.power.ever_powered, "live first power signal");
    source.power.ChangeFreePower(-256, 1, f.city.identity.location, source.context);
    check(!condition.IsMet(), "lost power signal");
    f.params.context = f.subject;
    f.params.subject.reset();
    source.power.free_q8 = 256;
    check(condition.Initialize(f.params) && !condition.IsMet(), "power ignores context");
}

void test_constructors() {
    Fixture f;
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(CityHasBuilding(f.queries, 1));
    CheckFreshRequirement(CityHasFeature(f.queries));
    CheckFreshRequirement(CityHasNationalPark(f.queries));
    CheckFreshRequirement(CityIsOwnerCapitalContinent(f.queries));
    CheckFreshRequirement(CityHasDistrict(f.queries, 1));
    CheckFreshRequirement(CityHasFullLoyalty(f.queries));
    CheckFreshRequirement(CityHasGarrisonUnit(f.queries));
    CheckFreshRequirement(CityHasHighAdjacencyDistrict(f.queries, 1, 2));
    CheckFreshRequirement(CityHasXFeatureType(f.queries, 1));
    CheckFreshRequirement(CityHasXPopulation(f.queries));
    CheckFreshRequirement(CityHasXSpecialtyDistricts(f.queries));
    CheckFreshRequirement(CityHasXTerrainType(f.queries, 1));
    CheckFreshRequirement(CityHasBuildingTier(f.queries, 1));
    CheckFreshRequirement(CityIsPowered(f.queries));
}

} // namespace

int main() {
    try {
        test_constructors();
        buildings();
        districts();
        population();
        loyalty();
        garrison();
        powered();
        nearby_terrain();
        nearby_features();
        high_adjacency();
        capital_continent();
        national_park();
        purchased_feature();
        any_wonder();
        improved_resource();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Shared::Instance
// XP2 test 0x26ad550
void test_0x26ad550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ad550";
}
// XP2 test 0x26ad670
void test_0x26ad670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ad670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuilding
// XP2 test 0x2375620
void test_0x2375620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2375620";
}
// XP2 test 0x23756d0
void test_0x23756d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23756d0";
}
// XP2 test 0x23753d0
void test_0x23753d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23753d0";
}
// XP2 test 0x23753e0
void test_0x23753e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23753e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasBuildingTier
// XP2 test 0x23f1ef0
void test_0x23f1ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1ef0";
}
// XP2 test 0x23f1f70
void test_0x23f1f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1f70";
}
// XP2 test 0x23f1d00
void test_0x23f1d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1d00";
}
// XP2 test 0x23f1d10
void test_0x23f1d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f1d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasDistrict
// XP2 test 0x23b0720
void test_0x23b0720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0720";
}
// XP2 test 0x23b07f0
void test_0x23b07f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b07f0";
}
// XP2 test 0x23b0340
void test_0x23b0340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0340";
}
// XP2 test 0x23b0350
void test_0x23b0350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFeature
// XP2 test 0x2376190
void test_0x2376190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2376190";
}
// XP2 test 0x2376280
void test_0x2376280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2376280";
}
// XP2 test 0x2375e20
void test_0x2375e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2375e20";
}
// XP2 test 0x2375e30
void test_0x2375e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2375e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasFullLoyalty
// XP2 test 0x23b0b40
void test_0x23b0b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0b40";
}
// XP2 test 0x23b0ba0
void test_0x23b0ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0ba0";
}
// XP2 test 0x23b0950
void test_0x23b0950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0950";
}
// XP2 test 0x23b0960
void test_0x23b0960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGarrisonUnit
// XP2 test 0x23b0e50
void test_0x23b0e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0e50";
}
// XP2 test 0x23b0eb0
void test_0x23b0eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0eb0";
}
// XP2 test 0x23b0cd0
void test_0x23b0cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0cd0";
}
// XP2 test 0x23b0ce0
void test_0x23b0ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b0ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasHighAdjacencyDistrict
// XP2 test 0x23b1db0
void test_0x23b1db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1db0";
}
// XP2 test 0x23b1e30
void test_0x23b1e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1e30";
}
// XP2 test 0x23b1b60
void test_0x23b1b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1b60";
}
// XP2 test 0x23b1b70
void test_0x23b1b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b1b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasNationalPark
// XP2 test 0x2376660
void test_0x2376660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2376660";
}
// XP2 test 0x23766c0
void test_0x23766c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23766c0";
}
// XP2 test 0x2376590
void test_0x2376590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2376590";
}
// XP2 test 0x23765a0
void test_0x23765a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23765a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXFeatureType
// XP2 test 0x23b2600
void test_0x23b2600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2600";
}
// XP2 test 0x23b2680
void test_0x23b2680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2680";
}
// XP2 test 0x23b23e0
void test_0x23b23e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b23e0";
}
// XP2 test 0x23b23f0
void test_0x23b23f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b23f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXPopulation
// XP2 test 0x23b2980
void test_0x23b2980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2980";
}
// XP2 test 0x23b29e0
void test_0x23b29e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b29e0";
}
// XP2 test 0x23b2830
void test_0x23b2830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2830";
}
// XP2 test 0x23b2840
void test_0x23b2840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXSpecialtyDistricts
// XP2 test 0x23b2e60
void test_0x23b2e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2e60";
}
// XP2 test 0x23b2f30
void test_0x23b2f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2f30";
}
// XP2 test 0x23b2ac0
void test_0x23b2ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2ac0";
}
// XP2 test 0x23b2ad0
void test_0x23b2ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b2ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasXTerrainType
// XP2 test 0x23b32c0
void test_0x23b32c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b32c0";
}
// XP2 test 0x23b3340
void test_0x23b3340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3340";
}
// XP2 test 0x23b3070
void test_0x23b3070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3070";
}
// XP2 test 0x23b3080
void test_0x23b3080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b3080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOwnerCapitalContinent
// XP2 test 0x2377360
void test_0x2377360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2377360";
}
// XP2 test 0x23773c0
void test_0x23773c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23773c0";
}
// XP2 test 0x2377270
void test_0x2377270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2377270";
}
// XP2 test 0x2377280
void test_0x2377280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2377280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsPowered
// XP2 test 0x23f21d0
void test_0x23f21d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f21d0";
}
// XP2 test 0x23f2230
void test_0x23f2230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2230";
}
// XP2 test 0x23f2100
void test_0x23f2100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2100";
}
// XP2 test 0x23f2110
void test_0x23f2110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f2110";
}
#endif // XP2 scaffold
