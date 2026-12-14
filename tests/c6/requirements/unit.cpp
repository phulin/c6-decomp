#include "requirement_fixture.hpp"
#include "c6/requirements/unit.hpp"

#include "c6/congress/congress.hpp"
#include "c6/healing.hpp"
#include "c6/great_people/great_people.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/requirements/relation.hpp"
#include "c6/diplomacy/relations.hpp"
#include "c6/requirements/requirement_system.hpp"
#include "c6/terrain/terrain.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    visibility::Manager sight{game};
    harvest::World harvest{builder, sight};
    terrain::Builder terrain{harvest, world};
    UnitArguments args{1, 1, "FIRST", "LAND", "A"};
    std::string domains[3]{"SEA", "AIR", "LAND"};
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlotUnit& a = grants.State(0).units.try_emplace(4, PlotUnit{0, 0, 4}).first->second;
    PlotUnit& b = grants.State(1).units.try_emplace(5, PlotUnit{1, 1, 5}).first->second;
    PlotUnit other_unit{1, 1, 0x10005};
    TagRepository tags{{"UNIT"}, {"FIRST"}, {{101, 0}}, {{0, 0}}};
    diplomacy::DiplomaticRelations diplomacy{3};
    diplomacy::PlayerDiplomacy players[3];
    int turn = 10;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};
    congress::Emergency emergency{};
    PlotConditions plots{terrain, {
        [&](const Object& obj) { return obj == params.context ? neighbor(0) : p; }, {}, {}}};
    UnitConditions data{plots, domains};

    Fixture() {
        techs.eras = {{1}, {0}};
        for (auto& row : yields.plots) row.terrain = 0;
        grants.types.resize(3);
        grants.types[1].hash = 101;
        grants.types[1].promotion_class = "A";
        grants.types[0].promotion_class = "B";
        a.operations.location = neighbor(0)->location;
        b.operations.location = p->location;
        grants.State(0).movement.units[a.id].combat = 0;
        grants.State(1).movement.units[b.id].combat = 3;
        grants.State(0).build_units = {0, 1, 2};
        grants.State(1).build_units = {0, 1, 1};
        plots.unit = [&](const Object& obj) { return obj == params.context ? &a : &b; };
        plots.player = [](const Object& obj) { return obj ? obj->instance_id : -1; };
        plots.tags = &tags;
        plots.relations = &relations;
        for (int i = 0; i < 3; ++i) {
            players[i].player = i;
            diplomacy.players[i] = &players[i];
        }
        relations.emergency = [&](const Object& obj) { return obj == params.context ? &emergency : nullptr; };
        data.arguments = [&](const Parameters&) { return args; };
    }

    void moved(const PlotUnit& unit) { plots.unit_moved.Emit(unit, {0, 1}, {1, 2}); }
    template<class T> void registration(std::string_view name) {
        modifiers::RequirementSystem system;
        check(T::GetTypeName() == name && data.Register(system, 6, name), "name");
        auto leaf = system.leaf_types.at(6).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed initialization");
    }
};

void registration() {
    Fixture f;
    f.registration<GreatPersonTypeMatches>("REQUIREMENT_GREAT_PERSON_TYPE_MATCHES");
    f.registration<UnitAdjacentToOwnerTerritory>("REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY");
    f.registration<UnitDomainMatches>("REQUIREMENT_UNIT_DOMAIN_MATCHES");
    f.registration<UnitEraTypeMatches>("REQUIREMENT_UNIT_ERA_TYPE_MATCHES");
    f.registration<UnitInEnemyTerritory>("REQUIREMENT_UNIT_IN_ENEMY_TERRITORY");
    f.registration<UnitInFormation>("REQUIREMENT_UNIT_IN_FORMATION");
    f.registration<UnitInOwnerTerritory>("REQUIREMENT_UNIT_IN_OWNER_TERRITORY");
    f.registration<UnitIsBarbarian>("REQUIREMENT_UNIT_IS_BARBARIAN");
    f.registration<UnitNearReligiousCity>("REQUIREMENT_NEAR_RELIGIOUS_CITY");
    f.registration<UnitOnCoast>("REQUIREMENT_UNIT_ON_COAST");
    f.registration<UnitOnHomeContinent>("REQUIREMENT_UNIT_ON_HOME_CONTINENT");
    f.registration<UnitPromotionClassMatches>("REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES");
    f.registration<UnitTagMatches>("REQUIREMENT_UNIT_TAG_MATCHES");
    f.registration<UnitTypeMatches>("REQUIREMENT_UNIT_TYPE_MATCHES");
    f.registration<UnitEmbarked>("REQUIREMENT_UNIT_EMBARKED");
    f.registration<UnitInEmergencyTargetTerritory>("REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY");
    f.registration<UnitIsLevied>("REQUIREMENT_UNIT_IS_LEVIED");
    f.registration<UnitIsCombat>("REQUIREMENT_UNIT_IS_COMBAT");
    check(f.plots.unit_moved.Empty() && f.plots.annexed.Empty() && f.data.city_religion.Empty() &&
          f.data.conquered.Empty() && f.data.formation_changed.Empty() && f.data.levied.Empty(), "unsubscribed");
}

void great_person() {
    Fixture f;
    great_people::GreatPeople people{.classes = {{.unit = 2}, {.unit = 1}}};
    f.data.people = &people;
    auto& signal = f.game.GetSignals().great_person_created;
    GreatPersonTypeMatches leaf(f.data);
    check(leaf.Initialize(f.params) && leaf.GetState() == NotMet, "unit type could become this class");
    f.b.great_person_class = 1;
    check(leaf.Test() == NotMet, "assignment also requires an individual");
    f.b.great_person_individual = 4;
    leaf.OnGreatPersonCreated(&f.other_unit, 4);
    signal.Emit(nullptr, 4, 0, 50);
    signal.Emit(&f.a, 4, 0, 50);
    check(leaf.GetState() == NotMet && leaf.Test() == AlwaysMet, "other component IDs ignored");
    PlotUnit alias{1, 0, 5};
    signal.Emit(&alias, -1, -1, 0);
    check(leaf.GetState() == AlwaysMet, "component identity selects subject, supplied individual ignored");
    f.b.great_person_class = 0;
    leaf.OnGreatPersonCreated(&f.b, 4);
    check(leaf.GetState() == NeverMet, "wrong assigned class");
    f.b.ResetGreatPerson();
    f.b.type = 2;
    check(leaf.Test() == NeverMet, "unrelated unit type");
    f.b.type = 1;
    people.classes[1].has_unit = false;
    check(leaf.Test() == NeverMet, "missing class unit");
    f.args.type = -1;
    check(!leaf.Initialize(f.params) && !signal.Empty(), "subscription precedes argument validity");
    f.args.type = 1;
    f.data.has_unit = [](const Object&) { return false; };
    check(leaf.Initialize(f.params) && leaf.GetState() == NeverMet && signal.Empty(), "missing interface");
    f.data.has_unit = [](const Object&) { return true; };
    f.plots.unit = {};
    check(leaf.Test() == NeverMet, "missing instance");
}

void constants() {
    Fixture f;
    UnitDomainMatches domain(f.data);
    UnitEraTypeMatches era(f.data);
    UnitIsBarbarian barbarian(f.data);
    UnitIsCombat combat(f.data);
    f.processor.players[1].valid = true;
    f.config.slots[1].level = initialization::barbarian;
    check(domain.Initialize(f.params) && domain.GetState() == AlwaysMet &&
          era.Initialize(f.params) && era.IsMet() && barbarian.Initialize(f.params) && barbarian.IsMet() &&
          combat.Initialize(f.params) && combat.IsMet(), "domain, earliest era, owner and strength");
    f.grants.types[1].domain = 1;
    f.grants.types[1].class_all_eras = true;
    f.game.players[1].era = 0;
    f.config.slots[1].level = initialization::major;
    f.grants.State(1).movement.units[5].combat = 0;
    check(domain.IsMet() && era.IsMet() && combat.IsMet() && barbarian.IsMet(), "constant after changes");
    check(domain.Initialize(f.params) && domain.GetState() == NeverMet &&
          era.Initialize(f.params) && !era.IsMet() && combat.Initialize(f.params) && !combat.IsMet() &&
          barbarian.Initialize(f.params) && !barbarian.IsMet(), "fresh constants");
}

void participants() {
    Fixture f;
    UnitTagMatches tag(f.data);
    UnitPromotionClassMatches promotion(f.data);
    UnitTypeMatches type(f.data);
    f.args.type = 2;
    check(tag.Initialize(f.params) && tag.IsMet() && promotion.Initialize(f.params) && promotion.IsMet() &&
          type.Initialize(f.params) && type.IsMet(), "subject unit and player replacement");
    f.args.invert = true;
    check(type.Initialize(f.params) && !type.IsMet(), "invert suppresses a match");
    f.args.type = 0;
    check(type.Initialize(f.params) && !type.IsMet(), "invert leaves mismatch false");
    f.args.invert = false;
    f.plots.unit = {};
    check(!tag.Initialize(f.params) && !promotion.Initialize(f.params) && !type.Initialize(f.params),
          "missing unit and proposal");
    combat::ProposedCombat proposal{&f.a.health, {}, &f.b.health};
    f.data.proposal = [&](const Object& o) { return o == f.params.subject ? &proposal : nullptr; };
    check(tag.Initialize(f.params) && !tag.IsMet() && promotion.Initialize(f.params) && !promotion.IsMet() &&
          type.Initialize(f.params) && type.IsMet(), "attacker from context player");
    f.plots.player = [](const Object&) { return 1; };
    check(tag.Initialize(f.params) && tag.IsMet() && promotion.Initialize(f.params) && promotion.IsMet() &&
          type.Initialize(f.params) && !type.IsMet(), "defender from context player");
    f.args.tag.clear();
    check(!tag.Initialize(f.params), "no tag");
    proposal.defender = nullptr;
    check(!promotion.Initialize(f.params) && !type.Initialize(f.params), "defending district lacks unit");
}

void territory() {
    Fixture f;
    UnitAdjacentToOwnerTerritory adjacent(f.data);
    UnitInOwnerTerritory owns(f.data);
    UnitInEnemyTerritory enemy(f.data);
    UnitInEmergencyTargetTerritory target(f.data);
    f.emergency.target = 0;
    check(adjacent.Initialize(f.params) && owns.Initialize(f.params) && enemy.Initialize(f.params) &&
          target.Initialize(f.params) && adjacent.IsMet() && owns.IsMet() && !enemy.IsMet() && target.IsMet(),
          "context on unowned neighbor, subject inside emergency target");
    f.other(0).owner = 2;
    f.diplomacy.war_types[f.diplomacy.index(0, 2)] = 1;
    f.plot.owner = 1;
    f.emergency.target = 1;
    f.moved(f.other_unit);
    check(!enemy.IsMet() && owns.IsMet() && adjacent.IsMet(), "wrong generation");
    f.moved(f.a);
    check(enemy.IsMet() && !owns.IsMet() && !adjacent.IsMet() && target.IsMet(), "context refresh excludes emergency");
    f.moved(f.b);
    check(!target.IsMet(), "self-owned territory excluded even when targeted");
    f.plot.owner = 0;
    f.plots.annexed.Emit(nullptr);
    check(!owns.IsMet(), "null annexation ignored");
    f.plots.annexed.Emit(f.neighbor(3));
    check(owns.IsMet(), "any annexation refreshes subject plot");
    f.other(0).owner = 0;
    f.moved(f.b);
    check(!adjacent.IsMet() && !enemy.IsMet(), "owner plot excluded from adjacent territory");
    f.plots.has_plot = [](const Object&) { return false; };
    f.relations.emergency = {};
    check(adjacent.Test() == NeverMet && owns.Test() == NeverMet && enemy.Test() == NeverMet &&
          target.Test() == NeverMet, "missing interfaces");
}

void state() {
    Fixture f;
    UnitInFormation formation(f.data);
    UnitEmbarked embarked(f.data);
    UnitIsLevied levied(f.data);
    check(formation.Initialize(f.params) && embarked.Initialize(f.params) && levied.Initialize(f.params) &&
          !formation.IsMet() && !embarked.IsMet() && !levied.IsMet(), "no formation, embark or levy");
    auto& movement = f.grants.State(0).movement;
    movement.units[4].formation = 12;
    movement.formations[12].members = {4};
    check(formation.Test() == NotMet, "singleton formation");
    movement.formations[12].members.push_back(8);
    f.grants.State(1).movement.units[5].embarked = true;
    f.b.levied = true;
    f.data.formation_changed.Emit(f.a);
    f.moved(f.other_unit);
    f.data.levied.Emit(f.other_unit);
    check(!formation.IsMet() && !embarked.IsMet() && levied.IsMet(), "levy refresh is unfiltered");
    f.data.formation_changed.Emit(f.b);
    f.moved(f.b);
    check(formation.IsMet() && embarked.IsMet(), "formation tests context, embarked tests subject");
    f.plots.unit = {};
    check(!embarked.Initialize(f.params) && embarked.Test() == NeverMet &&
          formation.Initialize(f.params) && !formation.IsMet() && levied.Initialize(f.params) &&
          !levied.IsMet(), "unit interface required only by embarked");
    f.data.has_unit = [](const Object&) { return true; };
    check(embarked.Initialize(f.params) && embarked.Test() == NotMet, "unresolved unit behind interface");
}

void coast() {
    Fixture f;
    UnitOnCoast coast(f.data);
    UnitOnHomeContinent home(f.data);
    auto& tile = f.cities.plots.at(f.neighbor(1)->index);
    tile.water = true;
    tile.landmass = 3;
    f.cities.landmass_sizes[3] = 10;
    f.plot.continent = 4;
    f.cities.players.at(0).home_continent = 2;
    check(home.Initialize(f.params) && !home.IsMet() && coast.Initialize(f.params) && !coast.IsMet(),
          "default water flag blocks coastal land");
    f.args.water = true;
    check(coast.Initialize(f.params) && coast.IsMet(), "coastal land");
    f.cities.landmass_sizes[3] = 9;
    f.cities.players.at(0).home_continent = 4;
    f.moved(f.a);
    check(coast.IsMet() && !home.IsMet(), "context movement ignored");
    f.moved(f.b);
    check(!coast.IsMet() && home.IsMet(), "small lake and new home continent");
    f.plot.terrain = 1;
    f.cities.plots.at(f.p->index).water = true;
    f.world.shallow_terrains.insert(1);
    check(coast.Test() == Met, "shallow water");
    f.plots.has_plot = [](const Object&) { return false; };
    check(coast.Test() == NeverMet && home.Test() == NeverMet, "no subject plot");
}

void faith() {
    Fixture f;
    UnitNearReligiousCity leaf(f.data);
    f.city.faith.majority = 3;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "unit owner has no founded religion");
    f.religions.religions.Edit().push_back({3, 1, {1, 1}});
    f.data.city_religion.Emit(&f.city, 3, 3);
    check(!leaf.IsMet() && leaf.Test() == Met, "equal majority ignored");
    f.data.city_religion.Emit(nullptr, 2, 3);
    check(leaf.IsMet(), "foreign city with matching faith");
    f.city.faith.majority = 2;
    f.data.conquered.Emit(nullptr);
    check(leaf.IsMet(), "null conquest");
    f.data.conquered.Emit(&f.city);
    check(!leaf.IsMet(), "conquest refresh");
    f.city.faith.majority = 3;
    f.moved(f.a);
    check(leaf.IsMet(), "context movement");
    f.args.friendly_city = true;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "friendly flag requires own city");
    f.b.owner = 0;
    auto& belief = f.grants.State(0).religion;
    belief.SetFounderBeliefOfMajorityReligion(true);
    religion::CityReligion* cities[]{&f.city.faith};
    f.religions.ever_alive_cities = cities;
    f.moved(f.b);
    check(leaf.IsMet(), "majority founder fallback");
    f.plot.city_id = UINT32_MAX;
    check(leaf.Test() == NotMet, "no owning city");
}

void test_constructors() {
    Fixture f;
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(UnitAdjacentToOwnerTerritory(f.data));
    CheckFreshRequirement(UnitInEnemyTerritory(f.data));
    CheckFreshRequirement(UnitInFormation(f.data));
    CheckFreshRequirement(UnitInOwnerTerritory(f.data));
    CheckFreshRequirement(UnitNearReligiousCity(f.data));
    CheckFreshRequirement(UnitOnCoast(f.data));
    CheckFreshRequirement(UnitOnHomeContinent(f.data));
    CheckFreshRequirement(GreatPersonTypeMatches(f.data));
    CheckFreshRequirement(UnitEmbarked(f.data));
    CheckFreshRequirement(UnitInEmergencyTargetTerritory(f.data));
    CheckFreshRequirement(UnitIsLevied(f.data));
}

} // namespace

int main() try {
    test_constructors();
    registration();
    great_person();
    constants();
    participants();
    territory();
    state();
    coast();
    faith();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x23b57a0 GreatPersonTypeMatches::GetTypeInfo
// XP2 test 0x23b58e0 GreatPersonTypeMatches::~GreatPersonTypeMatches
// XP2 test 0x23b5940 GreatPersonTypeMatches::~GreatPersonTypeMatches

// XP2 test 0x2395ef0 UnitAdjacentToOwnerTerritory::GetTypeInfo
// XP2 test 0x2395fd0 UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory
// XP2 test 0x2396030 UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory

// XP2 test 0x23968d0 UnitDomainMatches::GetTypeInfo
// XP2 test 0x2435630 UnitDomainMatches::~UnitDomainMatches
// XP2 test 0x2558460 UnitDomainMatches::UnitDomainMatches

// XP2 test 0x23c9c90 UnitEmbarked::GetTypeInfo
// XP2 test 0x23c9d60 UnitEmbarked::~UnitEmbarked
// XP2 test 0x23c9dc0 UnitEmbarked::~UnitEmbarked

// XP2 test 0x2396a50 UnitEraTypeMatches::GetTypeInfo
// XP2 test 0x2435650 UnitEraTypeMatches::~UnitEraTypeMatches
// XP2 test 0x2558c40 UnitEraTypeMatches::UnitEraTypeMatches

// XP2 test 0x23c9ea0 UnitInEmergencyTargetTerritory::GetTypeInfo
// XP2 test 0x23c9f80 UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory
// XP2 test 0x23c9fe0 UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory

// XP2 test 0x23970b0 UnitInEnemyTerritory::GetTypeInfo
// XP2 test 0x2397190 UnitInEnemyTerritory::~UnitInEnemyTerritory
// XP2 test 0x23971f0 UnitInEnemyTerritory::~UnitInEnemyTerritory

// XP2 test 0x2397390 UnitInFormation::GetTypeInfo
// XP2 test 0x2397460 UnitInFormation::~UnitInFormation
// XP2 test 0x23974c0 UnitInFormation::~UnitInFormation

// XP2 test 0x23975b0 UnitInOwnerTerritory::GetTypeInfo
// XP2 test 0x2397720 UnitInOwnerTerritory::~UnitInOwnerTerritory
// XP2 test 0x23977a0 UnitInOwnerTerritory::~UnitInOwnerTerritory

// XP2 test 0x2397910 UnitIsBarbarian::GetTypeInfo
// XP2 test 0x24356b0 UnitIsBarbarian::~UnitIsBarbarian
// XP2 test 0x255c670 UnitIsBarbarian::UnitIsBarbarian

// XP2 test 0x23979c0 UnitIsCombat::GetTypeInfo
// XP2 test 0x24356d0 UnitIsCombat::~UnitIsCombat
// XP2 test 0x255ce50 UnitIsCombat::UnitIsCombat

// XP2 test 0x23f4380 UnitIsLevied::GetTypeInfo
// XP2 test 0x23f4450 UnitIsLevied::~UnitIsLevied
// XP2 test 0x23f44b0 UnitIsLevied::~UnitIsLevied

// XP2 test 0x2397a30 UnitNearReligiousCity::GetTypeInfo
// XP2 test 0x2397c90 UnitNearReligiousCity::~UnitNearReligiousCity
// XP2 test 0x2397d40 UnitNearReligiousCity::~UnitNearReligiousCity

// XP2 test 0x2397fc0 UnitOnCoast::GetTypeInfo
// XP2 test 0x2398100 UnitOnCoast::~UnitOnCoast
// XP2 test 0x2398160 UnitOnCoast::~UnitOnCoast

// XP2 test 0x2398270 UnitOnHomeContinent::GetTypeInfo
// XP2 test 0x2398350 UnitOnHomeContinent::~UnitOnHomeContinent
// XP2 test 0x23983b0 UnitOnHomeContinent::~UnitOnHomeContinent

// XP2 test 0x23984e0 UnitPromotionClassMatches::GetTypeInfo
// XP2 test 0x24356f0 UnitPromotionClassMatches::~UnitPromotionClassMatches
// XP2 test 0x255eeb0 UnitPromotionClassMatches::UnitPromotionClassMatches

// XP2 test 0x23986e0 UnitTagMatches::GetTypeInfo
// XP2 test 0x2435710 UnitTagMatches::~UnitTagMatches
// XP2 test 0x255f690 UnitTagMatches::UnitTagMatches

// XP2 test 0x23988b0 UnitTypeMatches::GetTypeInfo
// XP2 test 0x2435730 UnitTypeMatches::~UnitTypeMatches
// XP2 test 0x255fe70 UnitTypeMatches::UnitTypeMatches
