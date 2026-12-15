#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Combat.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace Simulation;
using namespace Simulation::Requirements;
namespace ops = SkipTurn;
using Type = Combat::CombatType;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    PlotUnit& a = grants.State(0).units.try_emplace(4, PlotUnit{0, 0, 4}).first->second;
    PlotUnit& d = grants.State(1).units.try_emplace(5, PlotUnit{1, 1, 5}).first->second;
    std::shared_ptr<GameEffects::Objects::ProposedCombat> subject = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{a.health, d.health, p, Type::melee});
    GameEffects::ProposedCombat& proposal = *subject->EditCombat();
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> definition =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();
    Parameters params{definition, std::make_shared<ModifierObject>(0), subject};
    PlotConditions plots{terrain, {[this](const Object& obj) {
        return obj == subject ? subject->GeometryPlot() : nullptr;
    }}};
    std::string domains[3]{"SEA", "AIR", "LAND"};
    UnitConditions units{plots, domains};
    CombatConditions data{units, [this](const Object& obj) {
        return obj == subject ? subject->GetCombat() : nullptr;
    }};
    GameCore::Tag::Repository tags{{"UNIT"}, {"SPECIAL"}, {{101, 0}}, {{0, 0}}};
    UnitArguments unit_args{0, -1, "SPECIAL", "LAND", "CLASS"};
    PlotArguments plot_args;
    CombatArguments args{"COMBAT_MELEE", "COMBAT_UNIT_VS_UNIT"};
    PlotYield::DistrictState state{2};
    DistrictWork district{state, neighbor(0)->index};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Game::DiplomaticRelations diplomacy{3};
    GameCore::Player::Diplomacy players[3];
    int turn = 3;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};

    Fixture() {
        definition->arguments.emplace_back("CombatType", "COMBAT_MELEE");
        plots.tags = &tags;
        plots.player = [](const Object& o) { return o ? o->GetInstanceId() : -1; };
        plots.relations = &relations;
        plots.arguments = [&](const Parameters&) { return plot_args; };
        units.arguments = [&](const Parameters&) { return unit_args; };
        data.arguments = [&](const Parameters&) { return args; };
        data.eras = [&](const Object& obj) { return obj == subject ? &ages : nullptr; };
        data.attacking_district = [&](const Object&) { return &district; };
        data.alliance = [](const Object& obj) -> std::optional<CombatConditions::Alliance> {
            if (!obj) return {};
            return CombatConditions::Alliance{0, 2};
        };
        for (int id = 0; id < 3; ++id) {
            game.players[id].id = players[id].player = id;
            diplomacy.players[id] = &players[id];
            processor.players[id].valid = true;
            config.slots[id].level = Initialization::major;
            grants.State(id).build_units = {id, 1};
        }
        grants.types.resize(2);
        grants.types[0].domain = 0;
        grants.types[0].combat = 10;
        grants.types[1].hash = 101;
        grants.types[1].promotion_class = "CLASS";
        grants.types[1].combat = 15;
        a.operations.location = neighbor(0)->location;
        d.operations.location = p->location;
        grants.State(0).movement.units[4].religion = 4;
        grants.State(1).movement.units[5].religion = 5;
        ages.dark.resize(3);
        ages.golden.resize(3);
        plot_args.improvement = plot_args.district = 1;
        builder.definitions.resize(2);
        builder.definitions[1].defense_modifier = 4;
    }

    void context(int id) { params.context = std::make_shared<ModifierObject>(id); }

    template<class T> void registration(std::string_view name) {
        GameEffects::RequirementSystem system;
        check(name == T::GetTypeName() && data.Register(system, 6, name), "factory registration");
        auto leaf = system.leaf_types.at(6).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "factory result");
        if constexpr (std::is_same_v<T, GameEffects::Requirements::CombatTypeMatches>)
            check(leaf->GetState() == GameEffects::RequirementState::AlwaysMet, "factory native-path state");
    }

    template<class T> GameEffects::RequirementState state_of() {
        if constexpr (std::is_constructible_v<T, CombatConditions&>) {
            T leaf(data);
            check(leaf.Initialize(params), "expected successful initialization");
            return leaf.GetState();
        } else {
            T leaf;
            check(leaf.Initialize(params), "expected successful initialization");
            return leaf.GetState();
        }
    }
};

void registration() {
    Fixture f;
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    Emergency::Events events;
    GameCore::Emergency::Manager manager{session, diplomacy};
    EmergencyQueries queries{manager, events,
        [](const Object&) -> std::optional<Congress::EmergencyStore::Key> { return {}; },
        f.plots.player, f.data.proposal};
    f.data.emergencies = &queries;
    f.registration<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>("REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH");
    f.registration<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>("REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::CombatTypeMatches>("REQUIREMENT_COMBAT_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::DistrictTypeMatches>("REQUIREMENT_DISTRICT_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::OpponentIsDistrict>("REQUIREMENT_OPPONENT_IS_DISTRICT");
    f.registration<GameEffects::Requirements::OpponentIsFortified>("REQUIREMENT_OPPONENT_IS_FORTIFIED");
    f.registration<GameEffects::Requirements::OpponentIsOtherReligion>("REQUIREMENT_OPPONENT_IS_OTHER_RELIGION");
    f.registration<GameEffects::Requirements::OpponentIsStronger>("REQUIREMENT_OPPONENT_IS_STRONGER");
    f.registration<GameEffects::Requirements::OpponentUnitDomainMatches>("REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES");
    f.registration<GameEffects::Requirements::OpponentUnitPromotionClassMatches>("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES");
    f.registration<GameEffects::Requirements::OpponentUnitTagMatches>("REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES");
    f.registration<GameEffects::Requirements::OpponentUnitTypeMatches>("REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::AllianceAtWarWithCombatTarget>("REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET");
    f.registration<GameEffects::Requirements::CombatAttackerIsEmergencyMember>("REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER");
    f.registration<GameEffects::Requirements::CombatAttackerIsPlayer>("REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER");
    f.registration<GameEffects::Requirements::CombatDefenderIsEmergencyMember>("REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER");
    f.registration<GameEffects::Requirements::CombatDefenderIsPlayer>("REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER");
    f.registration<GameEffects::Requirements::AllianceNotCombatTargetReligion>("REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION");
    f.registration<GameEffects::Requirements::CombatResultsUnitDied>("REQUIREMENT_COMBAT_RESULTS_UNIT_DIED");
    f.registration<GameEffects::Requirements::CombatVersusTypeMatches>("REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES");
    f.registration<GameEffects::Requirements::OpponentEraAgeMatches>("REQUIREMENT_OPPONENT_ERA_AGE_MATCHES");
    f.registration<GameEffects::Requirements::OpponentEraAtLeast>("REQUIREMENT_OPPONENT_ERA_AT_LEAST");
    f.registration<GameEffects::Requirements::OpponentIsBarbarian>("REQUIREMENT_OPPONENT_IS_BARBARIAN");
    f.registration<GameEffects::Requirements::OpponentIsFreeCity>("REQUIREMENT_OPPONENT_IS_FREE_CITY");
    f.registration<GameEffects::Requirements::OpponentIsMinorCiv>("REQUIREMENT_OPPONENT_IS_MINOR_CIV");
    f.registration<GameEffects::Requirements::OpponentWasKilled>("REQUIREMENT_OPPONENT_WAS_KILLED");
    f.registration<GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore>("REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE");
    f.registration<GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore>("REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE");
    GameEffects::RequirementSystem system;
    f.data.emergencies = nullptr;
    check(!f.data.Register(system, 0, GameEffects::Requirements::CombatAttackerIsEmergencyMember::GetTypeName()) &&
          !f.data.Register(system, 0, "OTHER") && system.leaf_types.empty(), "unavailable factory");
}

void attacker_plot() {
    Fixture f;
    auto& plots = f.plots;
    f.args.amount_q8 = 4 * 256 + 255;
    {
        GameEffects::Requirements::AttackerPlotImprovementDefenseStrength strength(f.data);
        GameEffects::Requirements::AttackerPlotImprovementTypeMatches type(f.data);
        check(type.AttackerPlotRequirement::AttackerPlotRequirement_OnInitialize(f.params), "base hook");
        check(strength.Initialize(f.params) && type.Initialize(f.params) &&
              !strength.IsFixedPlot() && strength.GetPlot() == f.neighbor(0) &&
              !strength.IsMet() && type.Test() == GameEffects::RequirementState::NotMet, "mobile origin");
        check(strength.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet && type.TestPlot(nullptr) == GameEffects::RequirementState::NotMet, "null plot states");
        f.other(0).improvement = 1;
        check(strength.TestPlot(f.neighbor(0)) == GameEffects::RequirementState::Met && type.TestPlot(f.neighbor(0)) == GameEffects::RequirementState::Met,
              "Q8 threshold truncates and matches at equality");
        plots.constructed.Emit(f.neighbor(0), 1);
        check(!strength.IsMet() && !type.IsMet(), "event filter reads proposal plot");
        plots.constructed.Emit(f.p, 9);
        check(strength.IsMet() && type.IsMet(), "construction rechecks attacker plot ignoring event type");
        f.other(0).pillaged = true;
        plots.pillaged.Emit(f.p, 1);
        check(!strength.IsMet() && type.Test() == GameEffects::RequirementState::Met && type.IsMet(), "pillaged improvement still matches type");
        f.other(0).pillaged = false;
        plots.repaired.Emit(f.p, 1);
        check(strength.IsMet(), "repair");
        f.other(0).improvement = -1;
        plots.destroyed.Emit(f.p, 1, 1);
        check(!strength.IsMet() && !type.IsMet(), "destruction");
        f.other(0).improvement = 1;
        f.builder.definitions[1].defense_modifier = 3;
        strength.OnImprovementConstructedOrDestroyed(f.p, 1);
        type.OnImprovementConstructedOrDestroyed(f.p, 1);
        check(!strength.IsMet() && type.IsMet(), "below minimum");
        f.a.operations.location = f.neighbor(1)->location;
        type.OnUnitMoved(nullptr);
        type.OnUnitMoved(&f.d);
        PlotUnit generation{0, 0, 0x10004};
        type.OnUnitMoved(&generation);
        check(type.IsMet(), "null, unrelated and stale generation leave cached state alone");
        plots.unit_moved.Emit(f.a, {}, {});
        check(!type.IsMet(), "matched movement reads new location");
        f.a.operations.location = f.neighbor(0)->location;
        type.OnUnitMoved(&f.a);
        check(type.IsMet(), "direct movement");
    }
    check(plots.constructed.Empty() && plots.destroyed.Empty() && plots.pillaged.Empty() &&
          plots.repaired.Empty() && plots.unit_moved.Empty(), "listener lifetime");
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    GameEffects::Requirements::AttackerPlotImprovementTypeMatches type(f.data);
    check(type.Initialize(f.params) && type.IsFixedPlot() && type.GetPlot() == f.neighbor(0) &&
          type.IsMet() && plots.unit_moved.Empty(), "district attacker");
    f.params.subject.reset();
    check(type.Initialize(f.params) && !type.IsFixedPlot() && !type.GetPlot() && type.Test() == GameEffects::RequirementState::NotMet,
          "missing proposal");
}

void types_and_players() {
    Fixture f;
    check(f.state_of<GameEffects::Requirements::CombatTypeMatches>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::CombatVersusTypeMatches>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::CombatAttackerIsPlayer>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::CombatDefenderIsPlayer>() == GameEffects::RequirementState::NeverMet,
          "attacking player and proposal hashes");
    f.proposal = GameEffects::ProposedCombat{f.a.health, 1, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::CombatTypeMatches>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::CombatVersusTypeMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentIsDistrict>() == GameEffects::RequirementState::AlwaysMet, "unit versus district");
    f.context(1);
    check(f.state_of<GameEffects::Requirements::CombatDefenderIsPlayer>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsDistrict>() == GameEffects::RequirementState::NeverMet,
          "district owner sees a unit");
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::OpponentIsDistrict>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::CombatAttackerIsPlayer>() == GameEffects::RequirementState::NeverMet,
          "district versus unit");
    f.context(0);
    check(f.state_of<GameEffects::Requirements::CombatAttackerIsPlayer>() == GameEffects::RequirementState::AlwaysMet, "attacking district owner");
    f.processor.players[0].valid = false;
    check(f.state_of<GameEffects::Requirements::CombatAttackerIsPlayer>() == GameEffects::RequirementState::NeverMet, "absent live player");
    f.params.subject.reset();
    check(f.state_of<GameEffects::Requirements::CombatTypeMatches>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::CombatVersusTypeMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::CombatDefenderIsPlayer>() == GameEffects::RequirementState::NeverMet, "missing subject");
    check(f.state_of<GameEffects::Requirements::DistrictTypeMatches>() == GameEffects::RequirementState::NeverMet, "no district interface");
    f.data.district = [&](const Object&) { return &f.district; };
    check(f.state_of<GameEffects::Requirements::DistrictTypeMatches>() == GameEffects::RequirementState::NeverMet, "unrelated district");
    f.defs.districts[1].replaced_by.push_back(2);
    check(f.state_of<GameEffects::Requirements::DistrictTypeMatches>() == GameEffects::RequirementState::AlwaysMet, "unfinished replacement accepted");
}

void opponent_units() {
    Fixture f;
    Fortify::SetFortifyTurns(f.d.operations, 1);
    check(f.state_of<GameEffects::Requirements::OpponentIsFortified>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsStronger>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitDomainMatches>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitTagMatches>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitTypeMatches>() == GameEffects::RequirementState::AlwaysMet, "defender definition and owner replacement");
    f.grants.types[1].combat = 10;
    Fortify::SetFortifyTurns(f.d.operations, 0);
    check(f.state_of<GameEffects::Requirements::OpponentIsStronger>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::OpponentIsFortified>() == GameEffects::RequirementState::NeverMet,
          "equal strengths and zero fortification");
    f.context(1);
    f.grants.types[1].combat = 9;
    Fortify::SetFortifyTurns(f.a.operations, 2);
    f.unit_args.type = 1;
    check(f.state_of<GameEffects::Requirements::OpponentIsStronger>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsFortified>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitDomainMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitTagMatches>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::OpponentUnitTypeMatches>() == GameEffects::RequirementState::NeverMet,
          "defender context reads attacker but cannot claim fortification");
    f.unit_args.promotion_class.clear();
    check(f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::NeverMet, "null promotion class");
    f.data.has_promotion_class = [](const auto&) { return true; };
    check(f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::AlwaysMet, "present empty promotion class");
    f.grants.types[0].domain = -1;
    f.unit_args.domain.clear();
    check(f.state_of<GameEffects::Requirements::OpponentUnitDomainMatches>() == GameEffects::RequirementState::NeverMet, "absent domain");
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::OpponentIsStronger>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitTagMatches>() == GameEffects::RequirementState::NeverMet, "district has no unit definition");
}

void religions() {
    Fixture f;
    GameEffects::Requirements::OpponentIsOtherReligion religion(f.data);
    auto& rows = f.religions.religions.Edit();
    rows.push_back({2, 1, {}});
    check(!religion.ArePlayersFollowingDifferentReligions(0, 1) && religion.Initialize(f.params) &&
          religion.GetState() == GameEffects::RequirementState::NotMet, "both players need a religion");
    f.city.faith.parent = &f.city.view;
    f.city.faith.majority = 3;
    GameCore::City::Religion* cities[]{&f.city.faith};
    f.religions.ever_alive_cities = cities;
    check(religion.ArePlayersFollowingDifferentReligions(0, 1) && religion.GetState() == GameEffects::RequirementState::NotMet &&
          religion.Initialize(f.params) && religion.GetState() == GameEffects::RequirementState::Met, "majority fallback and constant state");
    rows.push_back({2, 0, {}});
    check(!religion.ArePlayersFollowingDifferentReligions(1, 0), "created religion overrides majority");
    rows.back().type = 3;
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    f.context(1);
    check(f.state_of<GameEffects::Requirements::OpponentIsOtherReligion>() == GameEffects::RequirementState::Met, "attacking district religion");
    f.params.context.reset();
    check(f.state_of<GameEffects::Requirements::OpponentIsOtherReligion>() == GameEffects::RequirementState::NotMet, "missing context");
}

void alliances() {
    Fixture f;
    auto& wars = f.diplomacy;
    wars.war_types[wars.index(1, 0)] = 0;
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::NeverMet, "only one ally at war");
    wars.war_types[wars.index(1, 2)] = 0;
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::AlwaysMet, "common enemy");
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::NeverMet, "defending unit needs attacking unit");
    f.proposal = GameEffects::ProposedCombat{1, f.a.health, f.p, Type::ranged};
    f.config.slots[1].level = Simulation::Religion::minor_level;
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::AlwaysMet, "attacking minor district");
    f.config.slots[1].level = Initialization::barbarian;
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::NeverMet, "barbarian excluded");
    f.proposal = GameEffects::ProposedCombat{f.a.health, 1, f.p, Type::ranged};
    f.config.slots[1].level = Initialization::major;
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::AlwaysMet, "defending district");
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::NeverMet, "ordinary proposal");
    f.proposal = GameEffects::ProposedCombat{f.a.health, f.d.health, f.p, Type::religious};
    auto& rows = f.religions.religions.Edit();
    rows.push_back({2, 0, {}});
    rows.push_back({3, 2, {}});
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::Met, "third religion returns ordinary Met");
    auto& mover = f.grants.State(1).movement.units[5];
    mover.religion = 3;
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::NeverMet, "second ally founded unit religion");
    f.proposal = GameEffects::ProposedCombat{f.d.health, f.a.health, f.p, Type::religious};
    mover.religion = 2;
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::NeverMet, "first ally founded attacker religion");
    mover.religion = 5;
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::Met, "outside attacker");
    f.processor.players[2].valid = false;
    check(f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::NeverMet, "both allies must exist");
    f.params.context.reset();
    check(f.state_of<GameEffects::Requirements::AllianceAtWarWithCombatTarget>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::AllianceNotCombatTargetReligion>() == GameEffects::RequirementState::NeverMet, "missing alliance interface");
}

void era_checks() {
    Fixture f;
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::AlwaysMet, "normal by default");
    f.ages.dark[1] = true;
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::NeverMet, "dark excludes normal");
    f.args.age = "DARK";
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::AlwaysMet, "dark defender");
    f.context(1);
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    f.args.age = "GOLDEN";
    f.ages.golden[0] = true;
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::AlwaysMet, "golden attacking district");
    f.args.age = "HEROIC";
    GameEffects::Requirements::OpponentEraAgeMatches age(f.data);
    check(!age.Initialize(f.params), "unknown age rejected");
    f.context(0);
    f.techs.eras = {{4}, {1}, {4}};
    auto& unit = f.grants.types[1];
    unit.class_all_eras = true;
    f.game.players[1].era = 2;
    using RangedOperations::GetEraOfPrereqs;
    check(GetEraOfPrereqs(f.grants, -1) == -1 && GetEraOfPrereqs(f.grants, 1) == -1 &&
          f.state_of<GameEffects::Requirements::OpponentEraAtLeast>() == GameEffects::RequirementState::NeverMet, "no fallback to current or earliest era");
    unit.tech = unit.civic = 0;
    f.techs.definitions = {{10, 1}};
    f.culture.definitions = {{10, 0}};
    f.args.minimum_era_type = 1;
    check(GetEraOfPrereqs(f.grants, 1) == 0 && f.state_of<GameEffects::Requirements::OpponentEraAtLeast>() == GameEffects::RequirementState::NeverMet,
          "later chronology wins, threshold compares collection indices");
    f.techs.definitions[0].era = 2;
    f.args.minimum_era_type = 2;
    check(GetEraOfPrereqs(f.grants, 1) == 2 && f.state_of<GameEffects::Requirements::OpponentEraAtLeast>() == GameEffects::RequirementState::AlwaysMet,
          "technology wins ties and minimum is inclusive");
    f.techs.definitions[0].present = false;
    f.techs.eras[0].chronology = INT32_MIN;
    check(GetEraOfPrereqs(f.grants, 1) == -1, "absent technology and sentinel civic");
}

void opponents() {
    Fixture f;
    f.config.slots[1].level = Initialization::free_cities;
    check(f.state_of<GameEffects::Requirements::OpponentIsFreeCity>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentIsMinorCiv>() == GameEffects::RequirementState::NeverMet, "free cities separate from minors and barbarians");
    f.config.slots[1].level = Initialization::barbarian;
    check(f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsFreeCity>() == GameEffects::RequirementState::NeverMet,
          "barbarian defender");
    f.proposal = GameEffects::ProposedCombat{1, f.a.health, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::AlwaysMet, "hostile district");
    f.config.slots[1].level = Simulation::Religion::minor_level;
    check(f.state_of<GameEffects::Requirements::OpponentIsMinorCiv>() == GameEffects::RequirementState::AlwaysMet, "minor attacking district");
    f.config.slots[1].level = Initialization::free_cities;
    check(f.state_of<GameEffects::Requirements::OpponentIsFreeCity>() == GameEffects::RequirementState::AlwaysMet, "free city attacking district");
    GameEffects::Requirements::OpponentIsBarbarian barb(f.data);
    GameEffects::Requirements::OpponentIsFreeCity free(f.data);
    f.params.context.reset();
    check(!barb.Initialize(f.params) && !free.Initialize(f.params) && f.state_of<GameEffects::Requirements::OpponentIsMinorCiv>() == GameEffects::RequirementState::NeverMet,
          "context failure differs by requirement");
    f.context(0);
    f.params.subject.reset();
    check(!barb.Initialize(f.params) && !free.Initialize(f.params), "unsupported subject rejected");
}

struct ResultActor : ops::Effects {
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, Simulation::Movement::Id, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}

    PlotUnit& unit;
    Simulation::Movement::Unit& mover;
    ops::Context context{};
    GameCore::Unit::Operations::Manager orders{mover, unit.operations, nullptr, context, *this};
    TurnUnit turn{mover, unit.health, unit.operations};
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    PlayerPromotions promotions;
    GameCore::Unit::Experience xp{unit, unit.health, promotions, promote, notice};
    RangedOperations::Actor actor{orders, maintenance, {xp}};
    ResultActor(Fixture& f, PlotUnit& u) : unit(u), mover(f.grants.State(u.owner).movement.units.at(u.id)),
        promotions{f.gameplay, 5, {}, {}} {}
};

void results() {
    Fixture f;
    ResultActor attack(f, f.a), defense(f, f.d);
    GameCore::Combat::Results result{&attack.actor, &defense.actor};
    result.attack.maximum = result.defense.maximum = 100;
    f.data.results = [&](const Object&) { return &result; };
    f.params.subject = std::make_shared<ModifierObject>(8);
    f.config.slots[1].level = Initialization::barbarian;
    check(f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::AlwaysMet &&
          f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::NeverMet, "result members and surviving units");
    result.defense.final_damage_to = 100;
    f.args.only_barbs = true;
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::NeverMet,
          "recorded damage can precede live damage");
    f.d.owner = 2;
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::AlwaysMet,
          "stored owner survives change to the live defender");
    f.d.owner = 1;
    result.defense.SetID({1, 3, 7});
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::NeverMet, "district entry cannot trigger unit death");
    result.SetUnit(RangedOperations::Slot::defender, &defense.actor);
    f.d.health.damage = 100;
    check(f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::AlwaysMet, "defender dead");
    f.config.slots[1].level = Initialization::free_cities;
    result.attack.final_damage_to = 105;
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::AlwaysMet, "defender checked first and free cities grouped");
    f.args.exclude_barbs = true;
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::NeverMet, "conflicting flags");
    result.defense.final_damage_to = 99;
    f.args.only_barbs = false;
    f.context(1);
    f.a.health.damage = 101;
    check(f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::AlwaysMet,
          "attacker death and non-barbarian match");
    f.config.slots[0].level = Initialization::barbarian;
    check(f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::AlwaysMet && f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::NeverMet,
          "defender context and excluded barbarian");
    f.context(2);
    check(f.state_of<GameEffects::Requirements::OpponentIsBarbarian>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::NeverMet,
          "unrelated player");
    result.SetUnit(RangedOperations::Slot::attacker, nullptr);
    f.context(1);
    check(f.state_of<GameEffects::Requirements::OpponentWasKilled>() == GameEffects::RequirementState::NeverMet && f.state_of<GameEffects::Requirements::CombatResultsUnitDied>() == GameEffects::RequirementState::NeverMet,
          "missing attacker");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::AttackerPlotImprovementDefenseStrength(f.data));
    CheckFreshRequirement(GameEffects::Requirements::AttackerPlotImprovementTypeMatches(f.data));
}

} // namespace

int main() {
    try {
        test_constructors();
        registration();
        attacker_plot();
        types_and_players();
        opponent_units();
        religions();
        alliances();
        era_checks();
        opponents();
        results();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x25a47f0 AllianceAtWarWithCombatTarget::AllianceAtWarWithCombatTarget

// XP2 test 0x25b0d90 AllianceNotCombatTargetReligion::AllianceNotCombatTargetReligion

// XP2 test 0x25af5f0 CombatAttackerIsPlayer::CombatAttackerIsPlayer

// XP2 test 0x25b05b0 CombatDefenderIsPlayer::CombatDefenderIsPlayer

// XP2 test 0x25b1570 CombatResultsUnitDied::CombatResultsUnitDied

// XP2 test 0x25b1d50 CombatVersusTypeMatches::CombatVersusTypeMatches

// XP2 test 0x250c3a0 DistrictTypeMatches::DistrictTypeMatches

// XP2 test 0x25b5760 OpponentEraAgeMatches::OpponentEraAgeMatches

// XP2 test 0x25b5f40 OpponentEraAtLeast::OpponentEraAtLeast

// XP2 test 0x25b6720 OpponentIsBarbarian::OpponentIsBarbarian

// XP2 test 0x2512e20 OpponentIsDistrict::OpponentIsDistrict

// XP2 test 0x2513600 OpponentIsFortified::OpponentIsFortified

// XP2 test 0x25b6f00 OpponentIsFreeCity::OpponentIsFreeCity

// XP2 test 0x25b76e0 OpponentIsMinorCiv::OpponentIsMinorCiv

// XP2 test 0x2513de0 OpponentIsOtherReligion::OpponentIsOtherReligion

// XP2 test 0x25145c0 OpponentIsStronger::OpponentIsStronger

// XP2 test 0x2515580 OpponentUnitDomainMatches::OpponentUnitDomainMatches

// XP2 test 0x2515d60 OpponentUnitPromotionClassMatches::OpponentUnitPromotionClassMatches

// XP2 test 0x2516540 OpponentUnitTagMatches::OpponentUnitTagMatches

// XP2 test 0x2516d20 OpponentUnitTypeMatches::OpponentUnitTypeMatches

// XP2 test 0x25b7ed0 OpponentWasKilled::OpponentWasKilled
