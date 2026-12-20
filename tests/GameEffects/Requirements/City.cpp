#include "GameCore/City/Instance.hpp"
#include "Simulation/DistrictYields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameEffects/Requirements/PlayerHasFeature.hpp"
#include "GameEffects/Requirements/Player.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameCore/Player/Resources.hpp"

#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture {
    City base{1,0};
    GameCore::City::CulturalIdentity identity{base,0,{4,3}}, rival{base,1,{1,1}};
    CityView city{65536,identity}, other{65536,rival}, second{65537,identity};
    Identity::Rules rules;
    CitySignals signals;
    Object subject = std::make_shared<ModifierObject>();
    Object no_city = std::make_shared<ModifierObject>();
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(),{},subject};
    CityQueries queries{signals, [&](const Object& o) -> std::optional<const CityView*> {
        if (o == subject) return &city;
        if (o == no_city) return nullptr;
        return {};
    }, &rules};
};

void buildings() {
    Fixture f;
    GameCore::City::Buildings records;
    records.entries.resize(3);
    PlayerBuildingProduction player;
    player.build_buildings = {0,2,2};
    std::optional<std::uint32_t> tiers[]{std::nullopt,33,44};
    BuildingView view{records,player,tiers};
    f.city.buildings = &view;
    GameEffects::Requirements::CityHasBuilding building(f.queries,1), missing(f.queries,-1);
    GameEffects::Requirements::CityHasBuildingTier tier(f.queries,44);
    records.entries[0].location = 1;
    check(building.Initialize(f.params) && !building.IsMet() && tier.Initialize(f.params) &&
          !tier.IsMet() && missing.Initialize(f.params) && !missing.IsMet(),
          "unresolved or absent building");
    records.entries[2].location = 0;
    building.OnBuildingChanged(f.other,2);
    tier.OnBuildingConstructed(f.second,2);
    check(!building.IsMet() && !tier.IsMet() && building.Test() == GameEffects::RequirementState::Met && tier.Test() == GameEffects::RequirementState::Met,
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
    Simulation::Map::LiveCityMap map{8,6,false,false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields world{map,defs};
    ZoningDefinition types[4]{};
    types[2].requires_population = true;
    GameCore::Player::Districts player{types,{}};
    std::int32_t builds[]{0,2,2,3};
    player.build_districts = builds;
    PlotYield::DistrictState state{2};
    DistrictWork district{state,1};
    GameCore::City::Districts zoning{player,world,{nullptr,&district}};
    CaptureDistrict capture{};
    GameCore::Rules::Districts::Shared::Instance rules;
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
    PlotYield::DistrictState other_state{3};
    DistrictWork other{other_state,2};
    check(rules.DistrictsMatch(nullptr,nullptr,true) && rules.DistrictsMatch(&district,&district,true) &&
          !rules.DistrictsMatch(nullptr,&district,false) && !rules.DistrictsMatch(&other,nullptr,true) &&
          rules.DistrictsMatch(&district,&other,false) && !rules.DistrictsMatch(&district,&other,true),
          "identity, absent districts and sibling replacements");
    other_state.type = -1;
    check(rules.DistrictsMatch(nullptr,&other,true), "missing district uses sentinel type");
    GameEffects::Requirements::CityHasDistrict generic(f.queries,3), exact(f.queries,1,true), missing(f.queries,-1);
    GameEffects::Requirements::CityHasDistrict complete(f.queries,2,true,false);
    check(!missing.Initialize(f.params) && generic.Initialize(f.params) &&
          complete.Initialize(f.params) && exact.Initialize(f.params) &&
          exact.Test() == GameEffects::RequirementState::NeverMet && !generic.IsMet() && !complete.IsMet(),
          "unavailable exact district can never be built");
    GameEffects::Requirements::CityHasXSpecialtyDistricts specialty(f.queries,511), any(f.queries,256,false);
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
          generic.Test() == GameEffects::RequirementState::NotMet, "deletion suppresses activity");
    capture.marked_for_delete = false;
    specialty.OnDistrictUpdated(nullptr);
    specialty.OnDistrictUpdated(&second);
    f.signals.constructed.Emit(&rival,true);
    check(!generic.IsMet() && !specialty.IsMet(), "wrong owner or city ignored");
    f.signals.constructed.Emit(&key,false);
    check(generic.IsMet() && complete.IsMet() && specialty.IsMet() && any.IsMet() &&
          specialty.Test() == GameEffects::RequirementState::Met, "construction rechecks matching component");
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
    check(!specialty.Initialize(context) && specialty.Test() == GameEffects::RequirementState::NeverMet, "no city interface");
    context.subject = f.no_city;
    check(specialty.Initialize(context) && specialty.Test() == GameEffects::RequirementState::NotMet, "interface without a city");
}

void population() {
    Fixture f;
    GameEffects::Requirements::CityHasXPopulation condition(f.queries, 2 * 256 + 255), any(f.queries);
    check(condition.Initialize(f.params) && !condition.IsMet() &&
          any.Initialize(f.params) && any.IsMet(), "default and supplied population");
    f.base.population = 2;
    condition.OnCityPopulationChanged(nullptr,1);
    f.signals.population.Emit(&f.second,1);
    check(!condition.IsMet() && condition.Test() == GameEffects::RequirementState::Met, "wrong city and fractional amount");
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
    check(!condition.IsMet() && condition.Test() == GameEffects::RequirementState::Met, "only test falls back to context");
    f.params.subject = f.no_city;
    check(condition.Initialize(f.params) && !condition.IsMet(), "null city suppresses fallback");
}

void loyalty() {
    Fixture f;
    using Loyalty = GameEffects::Requirements::CityHasFullLoyalty;
    GameEffects::RequirementSystem system;
    const auto type = GameCore::Utilities::MakeHash("REQUIREMENT_CITY_HAS_FULL_LOYALTY");
    check(RegisterLeaf<Loyalty>(system, type, "REQUIREMENT_CITY_HAS_FULL_LOYALTY", f.queries),
          "register loyalty with city queries");
    auto condition = std::dynamic_pointer_cast<Loyalty>(system.leaf_types.at(type).create());
    check(condition && condition->Initialize(f.params) && condition->IsMet(), "exact maximum");
    --f.identity.loyalty_q8;
    f.signals.loyalty.Emit(f.other);
    f.signals.loyalty.Emit(f.second);
    check(condition->IsMet() && condition->Test() == GameEffects::RequirementState::NotMet, "loyalty matches both owner and city ID");
    f.signals.loyalty.Emit(f.city);
    check(!condition->IsMet(), "one Q8 unit below full");
    f.rules.maximum = 95;
    condition->OnCityLoyaltyScoreChanged(f.city);
    check(condition->IsMet(), "above changed maximum");
    f.queries.rules = nullptr;
    auto missing = std::make_shared<GameEffects::Requirements::CityHasFullLoyalty>(f.queries);
    check(missing->Initialize(f.params) && !missing->IsMet(), "no global parameters");
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition->Initialize(f.params) && !condition->IsMet(), "no loyalty context fallback");
    missing.reset();
    condition.reset();
    check(f.signals.loyalty.Empty(), "loyalty subscriptions released after reinitialization");
}

void garrison() {
    Fixture f;
    GarrisonUnit unit{0,{4,3},2,true}, visitor{1,{4,3},2,true}, civilian{0,{4,3},2,false};
    GarrisonDistrict district{{4,3},true,false,false,&unit};
    GarrisonDistrict skipped{{4,3},false,false,true,&unit};
    const GarrisonDistrict* rows[]{nullptr,&skipped,&district};
    f.city.districts = rows;
    GameEffects::Requirements::CityHasGarrisonUnit any(f.queries), corps(f.queries,2), other(f.queries,3);
    check(any.Initialize(f.params) && corps.Initialize(f.params) && other.Initialize(f.params) &&
          !any.IsMet() && !corps.IsMet(), "requires defensible and reported garrison");
    district.has_garrison = true;
    district.garrison = nullptr;
    check(any.Test() == GameEffects::RequirementState::NotMet, "missing unit lookup");
    district.garrison = &unit;
    district.internal_only = true;
    check(any.Test() == GameEffects::RequirementState::Met && corps.Test() == GameEffects::RequirementState::Met && other.Test() == GameEffects::RequirementState::NotMet,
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
    check(any.Test() == GameEffects::RequirementState::NotMet, "moved unit location read live");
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

struct MapFixture : Test::ConstructionFixture {
    CityTransfer::World transfers{cities};
    CityView view{city.key.id, city.identity};
    CityView second{43, city.identity};
    GameCore::City::CulturalIdentity rival{city.city, 1, {1,1}};
    CityView other{city.key.id, rival};
    CitySignals signals;
    Object subject = std::make_shared<ModifierObject>();
    Object no_city = std::make_shared<ModifierObject>();
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, subject};
    CityQueries queries{signals, [&](const Object& o) -> std::optional<const CityView*> {
        if (o == subject) return &view;
        if (o == no_city) return nullptr;
        return {};
    }, nullptr, nullptr, &transfers, &yields};
};

void any_wonder() {
    Fixture f;
    GameCore::City::Buildings records;
    records.entries.resize(3);
    PlayerBuildingProduction player;
    player.build_buildings = {2, 1, 0};
    BuildingView view{records, player};
    f.city.buildings = &view;
    BuildingDefinition rows[3]{};
    rows[2].rules.wonder = true;
    records.entries[0].location = 1;
    {
        GameEffects::Requirements::CityHasAnyWonder wonder;
        check(!wonder.Initialize(f.params) && wonder.Test() == GameEffects::RequirementState::NotMet, "unbound wonder");
        wonder.Bind(f.queries, rows);
        check(wonder.OnInitialize(f.params) && wonder.Initialize(f.params) && !wonder.IsMet(),
              "ordinary building does not qualify through a replacement");
        records.entries[2].location = 0;
        records.entries[2].pillaged = true;
        wonder.OnBuildingConstructed(f.other, 2);
        f.signals.building_constructed.Emit(f.second, 2, 0, false);
        check(!wonder.IsMet() && wonder.Test() == GameEffects::RequirementState::Met, "component mismatch and pillaged wonder");
        f.signals.building_constructed.Emit(f.city, 0, 7, true);
        check(wonder.IsMet(), "any building event in subject city");
        records.entries[2].location = -1;
        wonder.OnBuildingDestroyed(f.other, 2);
        f.signals.building_destroyed.Emit(f.second, 2, 0, false);
        check(wonder.IsMet() && wonder.Test() == GameEffects::RequirementState::NotMet, "destroyed event compares full component");
        f.signals.building_destroyed.Emit(f.city, 1, 0, false);
        check(!wonder.IsMet(), "destruction refreshes the live building list");
        records.entries[2].location = 1;
        f.params.context = f.subject;
        f.params.subject.reset();
        check(wonder.Initialize(f.params) && wonder.Test() == GameEffects::RequirementState::NotMet, "no context fallback for wonders");
        f.params.subject = f.no_city;
        check(wonder.Initialize(f.params) && !wonder.IsMet(), "null city");
    }
    check(f.signals.building_constructed.Empty() && f.signals.building_destroyed.Empty(),
          "wonder subscriptions released");
}

void improved_resource() {
    MapFixture f;
    ResourceQueries resources{f.yields};
    GameCore::Player::Instance owner, rival;
    owner.id = 0;
    rival.id = 1;
    PlayerView player{owner}, other{rival};
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"ResourceType", "RESOURCE_IRON"}};
    f.params.definition = def;
    f.defs.resources[1].name = "RESOURCE_IRON";
    f.defs.conditions = {PlotYield::Condition{401, true}};
    auto& site = f.cities.plots.at(f.p->index);
    site.owner = 0;
    site.SetWorkingCity(0, f.view.id);
    site.purchased = f.second.key();
    f.plot.resource = 1;
    f.plot.improvement = 2;
    {
        GameEffects::Requirements::CityHasResourceTypeImproved improved;
        check(!improved.Initialize(f.params) && improved.Test() == GameEffects::RequirementState::NotMet, "unbound resource");
        improved.Bind(f.queries, resources);
        check(improved.OnInitialize(f.params) && improved.Initialize(f.params) && !improved.IsMet(),
              "hidden resource");
        f.viewer.unlocked[1] = true;
        improved.OnPlayerResourcesChanged(&other, 1);
        resources.resources.Emit(&player, 0, ResourceOwnership::Owned, 3);
        check(!improved.IsMet() && improved.Test() == GameEffects::RequirementState::Met, "player and resource must match");
        resources.resources.Emit(&player, 1, ResourceOwnership::Imported, -2);
        check(improved.IsMet(), "stock event ignores quantity and ownership kind");
        f.plot.pillaged = true;
        improved.OnPlotChanged(nullptr);
        improved.OnImprovementConstructedOrDestroyed(nullptr);
        f.signals.plot_annexed.Emit(0, &f.view, f.p, {});
        resources.pillaged.Emit(&f.plot);
        check(improved.IsMet() && improved.Test() == GameEffects::RequirementState::NotMet, "unrelated purchased plot");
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
        check(improved.Initialize(f.params) && improved.Test() == GameEffects::RequirementState::NotMet, "missing resource resets index");
        def->arguments = {{"ResourceType", "unknown"}};
        check(improved.Initialize(f.params) && !improved.IsMet(), "unknown resource still initializes");
        def->arguments = {{"ResourceType", "RESOURCE_IRON"}};
        f.params.context = f.subject;
        f.params.subject.reset();
        check(improved.Initialize(f.params) && !improved.IsMet(), "no context fallback for resources");
        f.params.subject = f.no_city;
        check(improved.Initialize(f.params) && improved.Test() == GameEffects::RequirementState::NotMet, "no live city");
    }
    check(resources.resources.Empty() && resources.constructed.Empty() && resources.destroyed.Empty() &&
          resources.pillaged.Empty() && resources.repaired.Empty() && f.signals.plot_annexed.Empty() &&
          f.signals.city_built.Empty() && f.signals.city_destroyed.Empty(), "resource subscriptions released");
}

void player_feature() {
    MapFixture f;
    f.game.players[0].id = 0;
    PlayerView view{f.game.players[0]};
    PlayerSignals signals;
    PlayerQueries players{signals,
        [&](const Object& subject) -> std::optional<int> {
            if (subject == f.subject) return 0;
            return {};
        },
        [&](int) { return &view; }};
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    definition->arguments = {{"FeatureType", "FEATURE_ZHANGYE_DANXIA"}};
    f.params.definition = definition;
    f.defs.features[2].name = "FEATURE_ZHANGYE_DANXIA";
    f.plot.feature = 2;
    auto& purchased = f.cities.plots.at(f.p->index).purchased;
    purchased = f.other.key();
    {
        GameEffects::Requirements::PlayerHasFeature feature;
        feature.Bind(players, f.queries);
        check(!feature.Initialize({definition, f.subject, f.no_city}) && feature.Test() == GameEffects::RequirementState::NotMet,
              "context cannot supply a missing subject player");
        check(feature.Initialize(f.params) && !feature.IsMet(), "rival city with same ID excluded");
        purchased = f.city.key;
        f.plot.owner = 1;
        f.signals.feature_placed.Emit(f.p, 2);
        check(!feature.IsMet() && feature.Test() == GameEffects::RequirementState::Met, "events filter by plot owner, test by city purchase");
        f.plot.owner = 0;
        feature.OnFeatureChanged(f.p, 1);
        check(!feature.IsMet(), "wrong event type");
        f.signals.plot_annexed.Emit(1, nullptr, f.p, f.other.key());
        check(feature.IsMet(), "annexation reads the current feature and owner");
        f.plot.feature = -1;
        f.signals.feature_removed.Emit(f.p, 2);
        check(!feature.IsMet(), "removal forwards old feature");
        f.plot.feature = 2;
        f.signals.feature_placed.Emit(f.p, 2);
        check(feature.IsMet(), "placement rechecks purchased plots");
        f.game.players[0].id = -1;
        check(feature.Initialize(f.params) && !feature.IsMet() && f.signals.feature_removed.Empty(),
              "invalid live player ID skips subscription");
        f.game.players[0].id = 0;
        f.plot.feature = -1;
        definition->arguments.clear();
        check(feature.Initialize(f.params) && feature.IsMet() && f.signals.feature_placed.Empty() &&
              f.signals.plot_annexed.Empty(), "unresolved feature matches empty purchased plot without listeners");
        definition->arguments = {{"FeatureType", "FEATURE_ZHANGYE_DANXIA"}};
        check(feature.Initialize(f.params) && !f.signals.feature_placed.Empty(), "subscriptions rebound");
    }
    check(f.signals.feature_placed.Empty() && f.signals.feature_removed.Empty() && f.signals.plot_annexed.Empty(),
          "all feature handles disconnected");
}

void purchased_feature() {
    MapFixture f;
    const auto* far = f.map.GetPlot(12, 6);
    const auto* near = f.map.GetPlot(6, 6);
    f.yields.plots[near->index].feature = 7;
    f.cities.plots[near->index].purchased = f.second.key();
    f.cities.plots[far->index].purchased = f.view.key();
    GameEffects::Requirements::CityHasFeature feature(f.queries, 7), empty(f.queries);
    check(feature.Initialize(f.params) && !feature.IsMet() && empty.Initialize(f.params) &&
          empty.IsMet(), "purchased plots only and unresolved feature matches empty tile");
    f.yields.plots[far->index].feature = 7;
    feature.OnFeatureChanged(nullptr, 7);
    f.signals.feature_placed.Emit(far, 1);
    check(feature.Test() == GameEffects::RequirementState::Met && !feature.IsMet(), "null plot and other type ignored");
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
    check(feature.Initialize(f.params) && feature.Test() == GameEffects::RequirementState::NotMet, "no fallback to context");
}

void national_park() {
    MapFixture f;
    GameCore::Game::NationalParks parks{f.builder};
    f.queries.parks = &parks;
    GameEffects::Requirements::CityHasNationalPark park(f.queries);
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
    check(park.Test() == GameEffects::RequirementState::Met && !park.IsMet(), "park signal matches both owner and city");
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
    GameEffects::Requirements::CityIsOwnerCapitalContinent condition(f.queries);
    check(condition.Initialize(f.params) && condition.IsMet(), "no capital qualifies");
    f.city.identity.capital = true;
    f.signals.capital_changed.Emit(f.other);
    check(condition.IsMet() && condition.Test() == GameEffects::RequirementState::NotMet, "capital exists on a different home continent");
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
    check(condition.Initialize(f.params) && condition.Test() == GameEffects::RequirementState::NotMet, "null city blocks context");
    f.params.subject = f.subject;
    f.city.identity.owner = -1;
    check(condition.Initialize(f.params) && !condition.IsMet(), "ownerless city");
}

void high_adjacency() {
    MapFixture f;
    f.defs.districts[1].replaced_by = {2};
    ZoningDefinition types[3]{};
    GameCore::Player::Districts player{types, {}};
    PlotYield::DistrictState state{2};
    DistrictWork district{state, f.p->index};
    GameCore::City::Districts zoning{player, f.yields, {&district}};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(2, 2);
    yields.ChangeAdjacencyYieldModifier(2, 100);
    GameCore::Rules::Districts::Shared::Instance rules;
    rules.yields[&district] = &yields;
    f.queries.district_rules = &rules;
    f.view.zoning = &zoning;
    GameEffects::Requirements::CityHasHighAdjacencyDistrict condition(f.queries, 1, 2, 3 * 256 + 255), missing(f.queries, -1, 2);
    check(condition.Initialize(f.params) && !condition.IsMet() &&
          missing.Initialize(f.params) && !missing.IsMet(), "unmodified yield and unresolved district");
    const auto other = f.other.key(), second = f.second.key(), key = f.view.key();
    yields.ChangeBaseYieldChange(2, 1);
    condition.OnDistrictConstructed(nullptr);
    condition.OnDistrictConstructed(&second);
    f.signals.repaired.Emit(&key);
    check(!condition.IsMet() && condition.Test() == GameEffects::RequirementState::Met, "incomplete replacement qualifies at whole threshold");
    f.signals.constructed.Emit(&other, false);
    check(condition.IsMet(), "same numeric city ID across owners");
    state.pillaged = true;
    condition.OnDistrictDestroyed(nullptr);
    condition.OnDistrictDestroyed(&second);
    f.signals.pillaged.Emit(&key);
    check(condition.IsMet() && condition.Test() == GameEffects::RequirementState::NotMet, "pillage affects yield without a subscription");
    f.signals.destroyed.Emit(&key);
    check(!condition.IsMet(), "destruction updates adjacency");
    state.pillaged = false;
    f.params.context = f.subject;
    f.params.subject.reset();
    check(condition.Initialize(f.params) && condition.IsMet(), "adjacency context fallback");
    zoning.districts.clear();
    condition.OnDistrictDestroyed(&key);
    check(condition.IsMet() && condition.Test() == GameEffects::RequirementState::NotMet, "only test falls back to context");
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
    GameEffects::Requirements::CityHasXFeatureType two(f.queries, 7, 767), one(f.queries, 7, 256), none(f.queries, 8);
    check(two.Initialize(f.params) && !two.IsMet() && one.Initialize(f.params) && one.IsMet() &&
          none.Initialize(f.params) && none.IsMet(), "feature includes center, excludes fourth ring and foreign tile");
    edge.owner = 0;
    two.OnConstCityInstancePlayerTypes(nullptr, 0);
    f.signals.feature_placed.Emit(f.p, 7);
    f.signals.city_conquered.Emit(1, &f.view);
    check(!two.IsMet() && two.Test() == GameEffects::RequirementState::Met, "third ring of another friendly city qualifies");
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
        GameEffects::Requirements::CityHasXTerrainType with_hills(f.queries, terrain, 512, true);
        GameEffects::Requirements::CityHasXTerrainType exact(f.queries, terrain, 512);
        check(with_hills.Initialize(f.params) && exact.Initialize(f.params) && !exact.IsMet() &&
              with_hills.IsMet() == (terrain <= 12 && terrain % 3 == 0), "XP2 hills table");
    }
    auto& edge = f.yields.plots[f.map.GetPlotIndex(8, 6)];
    auto& outside = f.yields.plots[f.map.GetPlotIndex(9, 6)];
    edge.owner = 1;
    outside.owner = 0;
    edge.terrain = outside.terrain = 3;
    GameEffects::Requirements::CityHasXTerrainType one(f.queries, 3, 511), three(f.queries, 3, 768, true);
    check(one.Initialize(f.params) && one.IsMet() && three.Initialize(f.params) && !three.IsMet(),
          "terrain begins at one even with no qualifying plot");
    center.terrain = 3;
    check(three.Test() == GameEffects::RequirementState::NotMet, "foreign and distant terrain excluded");
    edge.owner = 0;
    edge.city_id = f.second.id;
    edge.terrain = 4;
    three.OnConstCityInstancePlayerTypes(nullptr, 0);
    f.signals.plot_annexed.Emit(1, &f.view, f.p, {});
    check(three.Test() == GameEffects::RequirementState::Met && !three.IsMet(), "center and another city's hills in third ring");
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
    auto& rules = f.city.turn.power_rules;
    PowerCity source{f.view.key(), f.map.GetPlotIndex(f.city.identity.location),
                     f.city.turn.power, {f.city.buildings, f.queue, rules}};
    f.view.power = &source;
    rules.signal = [&](bool first) { f.signals.power_changed.Emit(f.view, first); };
    GameEffects::Requirements::CityIsPowered condition(f.queries);
    check(condition.Initialize(f.params) && condition.IsMet(), "zero power demand qualifies");
    source.power.m_xRequiredPowerTotal.raw = 256;
    condition.OnCityPowerChanged(f.other, false);
    f.signals.power_changed.Emit(f.second, true);
    check(condition.IsMet() && condition.Test() == GameEffects::RequirementState::NotMet, "power event matches full city key");
    condition.OnCityPowerChanged(f.view, true);
    check(!condition.IsMet(), "event flag cannot satisfy demand");
    source.power.m_xRequiredPowerFromModifiers.raw = 256;
    source.power.ChangeFreePower(GameCore::FixedPoint(1), GameCore::FreePowerSourceTypes(1), f.city.identity.location);
    check(condition.IsMet() && source.power.ever_powered, "live first power signal");
    source.power.ChangeFreePower(GameCore::FixedPoint(-1), GameCore::FreePowerSourceTypes(1), f.city.identity.location);
    check(!condition.IsMet(), "lost power signal");
    f.params.context = f.subject;
    f.params.subject.reset();
    source.power.m_xFreePower.raw = 256;
    check(condition.Initialize(f.params) && !condition.IsMet(), "power ignores context");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::CityHasBuilding(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::CityHasFeature(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasNationalPark(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityIsOwnerCapitalContinent(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasDistrict(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::CityHasFullLoyalty(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasGarrisonUnit(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasHighAdjacencyDistrict(f.queries, 1, 2));
    CheckFreshRequirement(GameEffects::Requirements::CityHasXFeatureType(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::CityHasXPopulation(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasXSpecialtyDistricts(f.queries));
    CheckFreshRequirement(GameEffects::Requirements::CityHasXTerrainType(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::CityHasBuildingTier(f.queries, 1));
    CheckFreshRequirement(GameEffects::Requirements::CityIsPowered(f.queries));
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
        player_feature();
        purchased_feature();
        any_wonder();
        improved_resource();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
