#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "RegisteredRequirement.hpp"
#include "GameEffects/Requirements/Unit.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    UnitArguments args{1};
    std::string domains[3]{"SEA", "AIR", "LAND"};
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> definition =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();
    Parameters params{definition, std::make_shared<GameEffects::Objects::ModifierObject>(0),
                      std::make_shared<GameEffects::Objects::ModifierObject>(1)};
    PlotUnit& a = grants.State(0).units.try_emplace(4, PlotUnit{0, 0, 4}).first->second;
    PlotUnit& b = grants.State(1).units.try_emplace(5, PlotUnit{1, 1, 5}).first->second;
    PlotUnit other_unit{1, 1, 0x10005};
    GameCore::Tag::Repository tags{{"UNIT"}, {"FIRST"}, {{101, 0}}, {{0, 0}}};
    GameCore::Game::DiplomaticRelations diplomacy{3};
    GameCore::Player::Diplomacy players[3];
    int turn = 10;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};
    GameCore::Emergency::Instance emergency{};
    PlotConditions plots{terrain, {
        [&](const Object& obj) { return obj == params.context ? neighbor(0) : p; }, {}, {}}};
    UnitConditions data{plots, domains};

    Test::DefinitionContext catalog{game};
    GameEffects::Instance effects{objects.pool};
    GameEffects::RequirementParameters native() {
        return {effects, definition, std::const_pointer_cast<GameEffects::IModifierObject>(params.context),
                std::const_pointer_cast<GameEffects::IModifierObject>(params.subject)};
    }

    Fixture() {
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        auto& eras = const_cast<GameCore::Definition::EraCollection&>(GameCore::Definitions::GetEraDefinitions());
        for (auto index : {1, 2}) {
            auto row = std::make_unique<GameCore::Definition::Era>();
            row->SetEraType(index == 1 ? "EARLY" : "LATE");
            row->SetCollectionIndex(index);
            eras.push_back(std::move(row));
        }
        effects.GetRequirementSystem().units = &data;
        auto& rows = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
        for (auto index : {0, 2}) {
            auto row = std::make_unique<GameCore::Definition::Unit>();
            row->SetUnitType(index == 0 ? "BASE" : "ALTERNATE");
            row->SetCollectionIndex(index);
            rows.push_back(std::move(row));
        }
        definition->arguments = {{"UnitDomain", "LAND"}, {"EraType", "EARLY"}, {"Tag", "FIRST"},
                                 {"UnitPromotionClass", "A"}, {"UnitType", "ALTERNATE"}, {"Invert", "0"}};
        for (int id : {0, 1}) {
            processor.players[id].valid = true;
            game.player_to_index[id] = game.players[id].id = id;
        }
        params.context = objects.MakeObject(&a);
        params.subject = objects.MakeObject(&b);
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
        plots.player = [](const Object& obj) {
            const auto* player = dynamic_cast<const GameEffects::IPlayerInterface*>(obj.get());
            return player ? int(player->GetPlayerId()) : -1;
        };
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

};

void failed_requirement() {
    Fixture f;
    auto& system = f.effects.GetRequirementSystem();
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->id = "unit-tag";
    def->type = GameCore::Utilities::MakeHash(GameEffects::Requirements::UnitTagMatches::GetTypeName());
    system.AddRequirementDefinition(def);
    auto owner = f.objects.MakeObject(&f.a);
    auto target = f.objects.MakeObject(&f.b);
    check(!system.GetRequirement(owner, target, def->id) && system.GetAllRequirements().empty(),
          "invalid tag rejected without caching");
    def->arguments = {{"Tag", "FIRST"}};
    auto leaf = system.GetRequirement(owner, target, def->id);
    check(leaf && leaf->GetInstanceId() == 1 && leaf->IsMet(), "retry consumes first id");
    leaf.reset();
    check(system.GetAllRequirements().empty() && !target->GetRequirement(def->id, owner->GetInstanceId()),
          "subject and system keep only weak references");
}

void registration() {
    Fixture f;
    Test::CheckRegistration<GameEffects::Requirements::GreatPersonTypeMatches>(f, "REQUIREMENT_GREAT_PERSON_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>(f, "REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY");
    Test::CheckRegistration<GameEffects::Requirements::UnitDomainMatches>(f, "REQUIREMENT_UNIT_DOMAIN_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitEraTypeMatches>(f, "REQUIREMENT_UNIT_ERA_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitInEnemyTerritory>(f, "REQUIREMENT_UNIT_IN_ENEMY_TERRITORY");
    Test::CheckRegistration<GameEffects::Requirements::UnitInFormation>(f, "REQUIREMENT_UNIT_IN_FORMATION");
    Test::CheckRegistration<GameEffects::Requirements::UnitInOwnerTerritory>(f, "REQUIREMENT_UNIT_IN_OWNER_TERRITORY");
    Test::CheckRegistration<GameEffects::Requirements::UnitIsBarbarian>(f, "REQUIREMENT_UNIT_IS_BARBARIAN");
    Test::CheckRegistration<GameEffects::Requirements::UnitNearReligiousCity>(f, "REQUIREMENT_NEAR_RELIGIOUS_CITY");
    Test::CheckRegistration<GameEffects::Requirements::UnitOnCoast>(f, "REQUIREMENT_UNIT_ON_COAST");
    Test::CheckRegistration<GameEffects::Requirements::UnitOnHomeContinent>(f, "REQUIREMENT_UNIT_ON_HOME_CONTINENT");
    Test::CheckRegistration<GameEffects::Requirements::UnitPromotionClassMatches>(f, "REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitTagMatches>(f, "REQUIREMENT_UNIT_TAG_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitTypeMatches>(f, "REQUIREMENT_UNIT_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::UnitEmbarked>(f, "REQUIREMENT_UNIT_EMBARKED");
    Test::CheckRegistration<GameEffects::Requirements::UnitInEmergencyTargetTerritory>(f, "REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY");
    Test::CheckRegistration<GameEffects::Requirements::UnitIsLevied>(f, "REQUIREMENT_UNIT_IS_LEVIED");
    Test::CheckRegistration<GameEffects::Requirements::UnitIsCombat>(f, "REQUIREMENT_UNIT_IS_COMBAT");
    check(f.plots.unit_moved.Empty() && f.plots.annexed.Empty() && f.data.city_religion.Empty() &&
          f.data.conquered.Empty() && f.data.formation_changed.Empty() && f.data.levied.Empty(), "unsubscribed");
}

void great_person() {
    Fixture f;
    GameCore::Game::GreatPeople people{.classes = {{.unit = 2}, {.unit = 1}}};
    f.data.people = &people;
    auto& signal = f.game.GetSignals().great_person_created;
    GameEffects::Requirements::GreatPersonTypeMatches leaf(f.data);
    check(leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NotMet, "unit type could become this class");
    f.b.EditGreatPerson().Set(f.b.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(1), 0);
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "assignment also requires an individual");
    f.b.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(4), f.b.GetGreatPerson().GetClass(), 0);
    leaf.OnGreatPersonCreated(&f.other_unit, 4);
    signal.Emit(nullptr, 4, 0, 50);
    signal.Emit(&f.a, 4, 0, 50);
    check(leaf.GetState() == GameEffects::RequirementState::NotMet && leaf.Test() == GameEffects::RequirementState::AlwaysMet, "other component IDs ignored");
    PlotUnit alias{1, 0, 5};
    signal.Emit(&alias, -1, -1, 0);
    check(leaf.GetState() == GameEffects::RequirementState::AlwaysMet, "component identity selects subject, supplied individual ignored");
    f.b.EditGreatPerson().Set(f.b.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(0), 0);
    leaf.OnGreatPersonCreated(&f.b, 4);
    check(leaf.GetState() == GameEffects::RequirementState::NeverMet, "wrong assigned class");
    f.b.EditGreatPerson().Reset();
    f.b.type = 2;
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "unrelated unit type");
    f.b.type = 1;
    people.classes[1].has_unit = false;
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "missing class unit");
    f.args.type = -1;
    check(!leaf.Initialize(f.params) && !signal.Empty(), "subscription precedes argument validity");
    f.args.type = 1;
    f.data.has_unit = [](const Object&) { return false; };
    check(leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NeverMet && signal.Empty(), "missing interface");
    f.data.has_unit = [](const Object&) { return true; };
    f.plots.unit = {};
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "missing instance");
}

void constants() {
    Fixture f;
    GameEffects::Requirements::UnitDomainMatches domain;
    GameEffects::Requirements::UnitEraTypeMatches era;
    GameEffects::Requirements::UnitIsBarbarian barbarian;
    GameEffects::Requirements::UnitIsCombat combat(f.data);
    f.processor.players[1].valid = true;
    f.config.slots[1].level = Initialization::barbarian;
    check(domain.Initialize(f.native()) && domain.GetState() == GameEffects::RequirementState::AlwaysMet &&
          era.Initialize(f.native()) && era.IsMet() && barbarian.Initialize(f.native()) && barbarian.IsMet() &&
          combat.Initialize(f.params) && combat.IsMet(), "domain, earliest era, owner and strength");
    f.grants.types[1].domain = 1;
    f.grants.types[1].class_all_eras = true;
    f.game.players[1].era = 0;
    f.config.slots[1].level = Initialization::major;
    f.grants.State(1).movement.units[5].combat = 0;
    check(domain.IsMet() && era.IsMet() && combat.IsMet() && barbarian.IsMet(), "constant after changes");
    check(domain.Initialize(f.native()) && domain.GetState() == GameEffects::RequirementState::NeverMet &&
          era.Initialize(f.native()) && !era.IsMet() && combat.Initialize(f.params) && !combat.IsMet() &&
          barbarian.Initialize(f.native()) && !barbarian.IsMet(), "fresh constants");
}

void participants() {
    Fixture f;
    GameEffects::Requirements::UnitTagMatches tag;
    GameEffects::Requirements::UnitPromotionClassMatches promotion;
    GameEffects::Requirements::UnitTypeMatches type;
    check(tag.Initialize(f.native()) && tag.IsMet() && promotion.Initialize(f.native()) && promotion.IsMet() &&
          type.Initialize(f.native()) && type.IsMet(), "subject unit and player replacement");
    Test::Argument(*f.definition, "Invert") = "1";
    check(type.Initialize(f.native()) && !type.IsMet(), "invert suppresses a match");
    Test::Argument(*f.definition, "UnitType") = "BASE";
    check(type.Initialize(f.native()) && !type.IsMet(), "invert leaves mismatch false");
    Test::Argument(*f.definition, "Invert") = "0";
    f.params.subject.reset();
    f.plots.unit = {};
    check(!tag.Initialize(f.native()) && !promotion.Initialize(f.native()) && !type.Initialize(f.native()),
          "missing unit and proposal");
    auto subject = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{f.a.health, f.b.health, f.p, Combat::CombatType::melee});
    f.params.subject = subject;
    check(tag.Initialize(f.native()) && !tag.IsMet() && promotion.Initialize(f.native()) && !promotion.IsMet() &&
          type.Initialize(f.native()) && type.IsMet(), "attacker from context player");
    f.params.context = f.objects.MakeObject(&f.b);
    check(tag.Initialize(f.native()) && tag.IsMet() && promotion.Initialize(f.native()) && promotion.IsMet() &&
          type.Initialize(f.native()) && !type.IsMet(), "defender from context player");
    Test::Argument(*f.definition, "Tag").clear();
    check(!tag.Initialize(f.native()), "no tag");
    subject->EditCombat()->defender = nullptr;
    check(!promotion.Initialize(f.native()) && !type.Initialize(f.native()), "defending district lacks unit");
}

void territory() {
    Fixture f;
    GameEffects::Requirements::UnitAdjacentToOwnerTerritory adjacent(f.data);
    GameEffects::Requirements::UnitInOwnerTerritory owns(f.data);
    GameEffects::Requirements::UnitInEnemyTerritory enemy(f.data);
    GameEffects::Requirements::UnitInEmergencyTargetTerritory target(f.data);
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
    check(adjacent.Test() == GameEffects::RequirementState::NeverMet && owns.Test() == GameEffects::RequirementState::NeverMet && enemy.Test() == GameEffects::RequirementState::NeverMet &&
          target.Test() == GameEffects::RequirementState::NeverMet, "missing interfaces");
}

void state() {
    Fixture f;
    GameEffects::Requirements::UnitInFormation formation(f.data);
    GameEffects::Requirements::UnitEmbarked embarked(f.data);
    GameEffects::Requirements::UnitIsLevied levied(f.data);
    check(formation.Initialize(f.params) && embarked.Initialize(f.params) && levied.Initialize(f.params) &&
          !formation.IsMet() && !embarked.IsMet() && !levied.IsMet(), "no formation, embark or levy");
    auto& movement = f.grants.State(0).movement;
    movement.units[4].formation = 12;
    movement.formations[12].members = {4};
    check(formation.Test() == GameEffects::RequirementState::NotMet, "singleton formation");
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
    check(!embarked.Initialize(f.params) && embarked.Test() == GameEffects::RequirementState::NeverMet &&
          formation.Initialize(f.params) && !formation.IsMet() && levied.Initialize(f.params) &&
          !levied.IsMet(), "unit interface required only by embarked");
    f.data.has_unit = [](const Object&) { return true; };
    check(embarked.Initialize(f.params) && embarked.Test() == GameEffects::RequirementState::NotMet, "unresolved unit behind interface");
}

void coast() {
    Fixture f;
    GameEffects::Requirements::UnitOnCoast coast(f.data);
    GameEffects::Requirements::UnitOnHomeContinent home(f.data);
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
    check(coast.Test() == GameEffects::RequirementState::Met, "shallow water");
    f.plots.has_plot = [](const Object&) { return false; };
    check(coast.Test() == GameEffects::RequirementState::NeverMet && home.Test() == GameEffects::RequirementState::NeverMet, "no subject plot");
}

void faith() {
    Fixture f;
    GameEffects::Requirements::UnitNearReligiousCity leaf(f.data);
    f.city.faith.majority = 3;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "unit owner has no founded religion");
    f.religions.religions.Edit().push_back({3, 1, {1, 1}});
    f.data.city_religion.Emit(&f.city, 3, 3);
    check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met, "equal majority ignored");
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
    GameCore::City::Religion* cities[]{&f.city.faith};
    f.religions.ever_alive_cities = cities;
    f.moved(f.b);
    check(leaf.IsMet(), "majority founder fallback");
    f.plot.city_id = UINT32_MAX;
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "no owning city");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::UnitAdjacentToOwnerTerritory(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitInEnemyTerritory(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitInFormation(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitInOwnerTerritory(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitNearReligiousCity(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitOnCoast(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitOnHomeContinent(f.data));
    CheckFreshRequirement(GameEffects::Requirements::GreatPersonTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitEmbarked(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitInEmergencyTargetTerritory(f.data));
    CheckFreshRequirement(GameEffects::Requirements::UnitIsLevied(f.data));
}

} // namespace

int main() try {
    test_constructors();
    registration();
    failed_requirement();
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

// XP2 test 0x255ce50 UnitIsCombat::UnitIsCombat
