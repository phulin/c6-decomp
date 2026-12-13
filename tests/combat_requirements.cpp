#include "c6/combat_requirements.hpp"

#include "c6/combat_strength.hpp"
#include "c6/emergency_requirements.hpp"
#include "c6/espionage.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/terrain.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
namespace ops = skip_turn;
using Type = combat::CombatType;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture : test::ConstructionFixture {
    visibility::Manager sight{game};
    harvest::World harvest{builder, sight};
    terrain::Builder terrain{harvest, world};
    PlotUnit& a = grants.State(0).units.try_emplace(4, PlotUnit{0, 0, 4}).first->second;
    PlotUnit& d = grants.State(1).units.try_emplace(5, PlotUnit{1, 1, 5}).first->second;
    std::shared_ptr<combat::ProposalObject> subject = std::make_shared<combat::ProposalObject>(
        combat::StrengthProposal{a.health, d.health, p, Type::melee});
    combat::StrengthProposal& proposal = subject->EditCombat();
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0), subject};
    PlotConditions plots{terrain, {[this](const Object& obj) {
        return obj == subject ? subject->GetPlot() : nullptr;
    }}};
    std::string domains[3]{"SEA", "AIR", "LAND"};
    UnitConditions units{plots, domains};
    CombatConditions data{units, [this](const Object& obj) {
        return obj == subject ? &subject->GetCombat() : nullptr;
    }};
    TagRepository tags{{"UNIT"}, {"SPECIAL"}, {{101, 0}}, {{0, 0}}};
    UnitArguments unit_args{0, -1, "SPECIAL", "LAND", "CLASS"};
    PlotArguments plot_args;
    CombatArguments args{"COMBAT_MELEE", "COMBAT_UNIT_VS_UNIT"};
    plot_yield::DistrictState state{2};
    DistrictWork district{state, neighbor(0)->index};
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    diplomacy::DiplomaticRelations diplomacy{3};
    diplomacy::PlayerDiplomacy players[3];
    int turn = 3;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};

    Fixture() {
        plots.tags = &tags;
        plots.player = [](const Object& o) { return o ? o->instance_id : -1; };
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
            config.slots[id].level = initialization::major;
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
        modifiers::RequirementSystem system;
        check(name == T::GetTypeName() && data.Register(system, 6, name), "factory registration");
        auto leaf = system.leaf_types.at(6).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "factory result");
    }

    template<class T> State state_of() {
        T leaf(data);
        check(leaf.Initialize(params), "expected successful initialization");
        return leaf.GetState();
    }
};

void registration() {
    Fixture f;
    congress::Manager session;
    diplomacy::Manager diplomacy;
    emergency::Events events;
    emergency::Manager manager{session, diplomacy};
    EmergencyQueries queries{manager, events,
        [](const Object&) -> std::optional<congress::EmergencyStore::Key> { return {}; },
        f.plots.player, f.data.proposal};
    f.data.emergencies = &queries;
    f.registration<AttackerPlotImprovementDefenseStrength>("REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH");
    f.registration<AttackerPlotImprovementTypeMatches>("REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES");
    f.registration<CombatTypeMatches>("REQUIREMENT_COMBAT_TYPE_MATCHES");
    f.registration<DistrictTypeMatches>("REQUIREMENT_DISTRICT_TYPE_MATCHES");
    f.registration<OpponentIsDistrict>("REQUIREMENT_OPPONENT_IS_DISTRICT");
    f.registration<OpponentIsFortified>("REQUIREMENT_OPPONENT_IS_FORTIFIED");
    f.registration<OpponentIsOtherReligion>("REQUIREMENT_OPPONENT_IS_OTHER_RELIGION");
    f.registration<OpponentIsStronger>("REQUIREMENT_OPPONENT_IS_STRONGER");
    f.registration<OpponentUnitDomainMatches>("REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES");
    f.registration<OpponentUnitPromotionClassMatches>("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES");
    f.registration<OpponentUnitTagMatches>("REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES");
    f.registration<OpponentUnitTypeMatches>("REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES");
    f.registration<AllianceAtWarWithCombatTarget>("REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET");
    f.registration<CombatAttackerIsEmergencyMember>("REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER");
    f.registration<CombatAttackerIsPlayer>("REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER");
    f.registration<CombatDefenderIsEmergencyMember>("REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER");
    f.registration<CombatDefenderIsPlayer>("REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER");
    f.registration<AllianceNotCombatTargetReligion>("REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION");
    f.registration<CombatResultsUnitDied>("REQUIREMENT_COMBAT_RESULTS_UNIT_DIED");
    f.registration<CombatVersusTypeMatches>("REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES");
    f.registration<OpponentEraAgeMatches>("REQUIREMENT_OPPONENT_ERA_AGE_MATCHES");
    f.registration<OpponentEraAtLeast>("REQUIREMENT_OPPONENT_ERA_AT_LEAST");
    f.registration<OpponentIsBarbarian>("REQUIREMENT_OPPONENT_IS_BARBARIAN");
    f.registration<OpponentIsFreeCity>("REQUIREMENT_OPPONENT_IS_FREE_CITY");
    f.registration<OpponentIsMinorCiv>("REQUIREMENT_OPPONENT_IS_MINOR_CIV");
    f.registration<OpponentWasKilled>("REQUIREMENT_OPPONENT_WAS_KILLED");
    f.registration<CombatAttackerIsEmergencyMemberWithScore>("REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE");
    f.registration<CombatDefenderIsEmergencyMemberWithScore>("REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE");
    modifiers::RequirementSystem system;
    f.data.emergencies = nullptr;
    check(!f.data.Register(system, 0, CombatAttackerIsEmergencyMember::GetTypeName()) &&
          !f.data.Register(system, 0, "OTHER") && system.leaf_types.empty(), "unavailable factory");
}

void attacker_plot() {
    Fixture f;
    auto& plots = f.plots;
    f.args.amount_q8 = 4 * 256 + 255;
    {
        AttackerPlotImprovementDefenseStrength strength(f.data);
        AttackerPlotImprovementTypeMatches type(f.data);
        check(type.AttackerPlotRequirement::AttackerPlotRequirement_OnInitialize(f.params), "base hook");
        check(strength.Initialize(f.params) && type.Initialize(f.params) &&
              !strength.IsFixedPlot() && strength.GetPlot() == f.neighbor(0) &&
              !strength.IsMet() && type.Test() == NotMet, "mobile origin");
        check(strength.TestPlot(nullptr) == NeverMet && type.TestPlot(nullptr) == NotMet, "null plot states");
        f.other(0).improvement = 1;
        check(strength.TestPlot(f.neighbor(0)) == Met && type.TestPlot(f.neighbor(0)) == Met,
              "Q8 threshold truncates and matches at equality");
        plots.constructed.Emit(f.neighbor(0), 1);
        check(!strength.IsMet() && !type.IsMet(), "event filter reads proposal plot");
        plots.constructed.Emit(f.p, 9);
        check(strength.IsMet() && type.IsMet(), "construction rechecks attacker plot ignoring event type");
        f.other(0).pillaged = true;
        plots.pillaged.Emit(f.p, 1);
        check(!strength.IsMet() && type.Test() == Met && type.IsMet(), "pillaged improvement still matches type");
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
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    AttackerPlotImprovementTypeMatches type(f.data);
    check(type.Initialize(f.params) && type.IsFixedPlot() && type.GetPlot() == f.neighbor(0) &&
          type.IsMet() && plots.unit_moved.Empty(), "district attacker");
    f.params.subject.reset();
    check(type.Initialize(f.params) && !type.IsFixedPlot() && !type.GetPlot() && type.Test() == NotMet,
          "missing proposal");
}

void types_and_players() {
    Fixture f;
    check(f.state_of<CombatTypeMatches>() == AlwaysMet && f.state_of<CombatVersusTypeMatches>() == AlwaysMet &&
          f.state_of<CombatAttackerIsPlayer>() == AlwaysMet && f.state_of<CombatDefenderIsPlayer>() == NeverMet,
          "attacking player and proposal hashes");
    f.proposal = combat::StrengthProposal{f.a.health, 1, f.p, Type::ranged};
    check(f.state_of<CombatTypeMatches>() == NeverMet && f.state_of<CombatVersusTypeMatches>() == NeverMet &&
          f.state_of<OpponentIsDistrict>() == AlwaysMet, "unit versus district");
    f.context(1);
    check(f.state_of<CombatDefenderIsPlayer>() == AlwaysMet && f.state_of<OpponentIsDistrict>() == NeverMet,
          "district owner sees a unit");
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<OpponentIsDistrict>() == AlwaysMet && f.state_of<CombatAttackerIsPlayer>() == NeverMet,
          "district versus unit");
    f.context(0);
    check(f.state_of<CombatAttackerIsPlayer>() == AlwaysMet, "attacking district owner");
    f.processor.players[0].valid = false;
    check(f.state_of<CombatAttackerIsPlayer>() == NeverMet, "absent live player");
    f.params.subject.reset();
    check(f.state_of<CombatTypeMatches>() == NeverMet && f.state_of<CombatVersusTypeMatches>() == NeverMet &&
          f.state_of<CombatDefenderIsPlayer>() == NeverMet, "missing subject");
    check(f.state_of<DistrictTypeMatches>() == NeverMet, "no district interface");
    f.data.district = [&](const Object&) { return &f.district; };
    check(f.state_of<DistrictTypeMatches>() == NeverMet, "unrelated district");
    f.defs.districts[1].replaced_by.push_back(2);
    check(f.state_of<DistrictTypeMatches>() == AlwaysMet, "unfinished replacement accepted");
}

void opponent_units() {
    Fixture f;
    fortify::SetFortifyTurns(f.d.operations, 1);
    check(f.state_of<OpponentIsFortified>() == AlwaysMet && f.state_of<OpponentIsStronger>() == AlwaysMet &&
          f.state_of<OpponentUnitDomainMatches>() == AlwaysMet &&
          f.state_of<OpponentUnitPromotionClassMatches>() == AlwaysMet &&
          f.state_of<OpponentUnitTagMatches>() == AlwaysMet &&
          f.state_of<OpponentUnitTypeMatches>() == AlwaysMet, "defender definition and owner replacement");
    f.grants.types[1].combat = 10;
    fortify::SetFortifyTurns(f.d.operations, 0);
    check(f.state_of<OpponentIsStronger>() == NeverMet && f.state_of<OpponentIsFortified>() == NeverMet,
          "equal strengths and zero fortification");
    f.context(1);
    f.grants.types[1].combat = 9;
    fortify::SetFortifyTurns(f.a.operations, 2);
    f.unit_args.type = 1;
    check(f.state_of<OpponentIsStronger>() == AlwaysMet && f.state_of<OpponentIsFortified>() == NeverMet &&
          f.state_of<OpponentUnitDomainMatches>() == NeverMet &&
          f.state_of<OpponentUnitPromotionClassMatches>() == NeverMet &&
          f.state_of<OpponentUnitTagMatches>() == NeverMet && f.state_of<OpponentUnitTypeMatches>() == NeverMet,
          "defender context reads attacker but cannot claim fortification");
    f.unit_args.promotion_class.clear();
    check(f.state_of<OpponentUnitPromotionClassMatches>() == NeverMet, "null promotion class");
    f.data.has_promotion_class = [](const auto&) { return true; };
    check(f.state_of<OpponentUnitPromotionClassMatches>() == AlwaysMet, "present empty promotion class");
    f.grants.types[0].domain = -1;
    f.unit_args.domain.clear();
    check(f.state_of<OpponentUnitDomainMatches>() == NeverMet, "absent domain");
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<OpponentIsStronger>() == NeverMet &&
          f.state_of<OpponentUnitPromotionClassMatches>() == NeverMet &&
          f.state_of<OpponentUnitTagMatches>() == NeverMet, "district has no unit definition");
}

void religions() {
    Fixture f;
    OpponentIsOtherReligion religion(f.data);
    auto& rows = f.religions.religions.Edit();
    rows.push_back({2, 1, {}});
    check(!religion.ArePlayersFollowingDifferentReligions(0, 1) && religion.Initialize(f.params) &&
          religion.GetState() == NotMet, "both players need a religion");
    f.city.faith.parent = &f.city.view;
    f.city.faith.majority = 3;
    religion::CityReligion* cities[]{&f.city.faith};
    f.religions.ever_alive_cities = cities;
    check(religion.ArePlayersFollowingDifferentReligions(0, 1) && religion.GetState() == NotMet &&
          religion.Initialize(f.params) && religion.GetState() == Met, "majority fallback and constant state");
    rows.push_back({2, 0, {}});
    check(!religion.ArePlayersFollowingDifferentReligions(1, 0), "created religion overrides majority");
    rows.back().type = 3;
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    f.context(1);
    check(f.state_of<OpponentIsOtherReligion>() == Met, "attacking district religion");
    f.params.context.reset();
    check(f.state_of<OpponentIsOtherReligion>() == NotMet, "missing context");
}

void alliances() {
    Fixture f;
    auto& wars = f.diplomacy;
    wars.war_types[wars.index(1, 0)] = 0;
    check(f.state_of<AllianceAtWarWithCombatTarget>() == NeverMet, "only one ally at war");
    wars.war_types[wars.index(1, 2)] = 0;
    check(f.state_of<AllianceAtWarWithCombatTarget>() == AlwaysMet, "common enemy");
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<AllianceAtWarWithCombatTarget>() == NeverMet, "defending unit needs attacking unit");
    f.proposal = combat::StrengthProposal{1, f.a.health, f.p, Type::ranged};
    f.config.slots[1].level = religion::minor_level;
    check(f.state_of<AllianceAtWarWithCombatTarget>() == AlwaysMet, "attacking minor district");
    f.config.slots[1].level = initialization::barbarian;
    check(f.state_of<AllianceAtWarWithCombatTarget>() == NeverMet, "barbarian excluded");
    f.proposal = combat::StrengthProposal{f.a.health, 1, f.p, Type::ranged};
    f.config.slots[1].level = initialization::major;
    check(f.state_of<AllianceAtWarWithCombatTarget>() == AlwaysMet, "defending district");
    check(f.state_of<AllianceNotCombatTargetReligion>() == NeverMet, "ordinary proposal");
    f.proposal = combat::StrengthProposal{f.a.health, f.d.health, f.p, Type::religious};
    auto& rows = f.religions.religions.Edit();
    rows.push_back({2, 0, {}});
    rows.push_back({3, 2, {}});
    check(f.state_of<AllianceNotCombatTargetReligion>() == Met, "third religion returns ordinary Met");
    auto& mover = f.grants.State(1).movement.units[5];
    mover.religion = 3;
    check(f.state_of<AllianceNotCombatTargetReligion>() == NeverMet, "second ally founded unit religion");
    f.proposal = combat::StrengthProposal{f.d.health, f.a.health, f.p, Type::religious};
    mover.religion = 2;
    check(f.state_of<AllianceNotCombatTargetReligion>() == NeverMet, "first ally founded attacker religion");
    mover.religion = 5;
    check(f.state_of<AllianceNotCombatTargetReligion>() == Met, "outside attacker");
    f.processor.players[2].valid = false;
    check(f.state_of<AllianceNotCombatTargetReligion>() == NeverMet, "both allies must exist");
    f.params.context.reset();
    check(f.state_of<AllianceAtWarWithCombatTarget>() == NeverMet &&
          f.state_of<AllianceNotCombatTargetReligion>() == NeverMet, "missing alliance interface");
}

void era_checks() {
    Fixture f;
    check(f.state_of<OpponentEraAgeMatches>() == AlwaysMet, "normal by default");
    f.ages.dark[1] = true;
    check(f.state_of<OpponentEraAgeMatches>() == NeverMet, "dark excludes normal");
    f.args.age = "DARK";
    check(f.state_of<OpponentEraAgeMatches>() == AlwaysMet, "dark defender");
    f.context(1);
    f.proposal = combat::StrengthProposal{0, f.d.health, f.p, Type::ranged};
    f.args.age = "GOLDEN";
    f.ages.golden[0] = true;
    check(f.state_of<OpponentEraAgeMatches>() == AlwaysMet, "golden attacking district");
    f.args.age = "HEROIC";
    OpponentEraAgeMatches age(f.data);
    check(!age.Initialize(f.params), "unknown age rejected");
    f.context(0);
    f.techs.eras = {{4}, {1}, {4}};
    auto& unit = f.grants.types[1];
    unit.class_all_eras = true;
    f.game.players[1].era = 2;
    using ranged_operations::GetEraOfPrereqs;
    check(GetEraOfPrereqs(f.grants, -1) == -1 && GetEraOfPrereqs(f.grants, 1) == -1 &&
          f.state_of<OpponentEraAtLeast>() == NeverMet, "no fallback to current or earliest era");
    unit.tech = unit.civic = 0;
    f.techs.definitions = {{10, 1}};
    f.culture.definitions = {{10, 0}};
    f.args.minimum_era_type = 1;
    check(GetEraOfPrereqs(f.grants, 1) == 0 && f.state_of<OpponentEraAtLeast>() == NeverMet,
          "later chronology wins, threshold compares collection indices");
    f.techs.definitions[0].era = 2;
    f.args.minimum_era_type = 2;
    check(GetEraOfPrereqs(f.grants, 1) == 2 && f.state_of<OpponentEraAtLeast>() == AlwaysMet,
          "technology wins ties and minimum is inclusive");
    f.techs.definitions[0].present = false;
    f.techs.eras[0].chronology = INT32_MIN;
    check(GetEraOfPrereqs(f.grants, 1) == -1, "absent technology and sentinel civic");
}

void opponents() {
    Fixture f;
    f.config.slots[1].level = initialization::free_cities;
    check(f.state_of<OpponentIsFreeCity>() == AlwaysMet && f.state_of<OpponentIsBarbarian>() == NeverMet &&
          f.state_of<OpponentIsMinorCiv>() == NeverMet, "free cities separate from minors and barbarians");
    f.config.slots[1].level = initialization::barbarian;
    check(f.state_of<OpponentIsBarbarian>() == AlwaysMet && f.state_of<OpponentIsFreeCity>() == NeverMet,
          "barbarian defender");
    f.proposal = combat::StrengthProposal{1, f.a.health, f.p, Type::ranged};
    check(f.state_of<OpponentIsBarbarian>() == AlwaysMet, "hostile district");
    f.config.slots[1].level = religion::minor_level;
    check(f.state_of<OpponentIsMinorCiv>() == AlwaysMet, "minor attacking district");
    f.config.slots[1].level = initialization::free_cities;
    check(f.state_of<OpponentIsFreeCity>() == AlwaysMet, "free city attacking district");
    OpponentIsBarbarian barb(f.data);
    OpponentIsFreeCity free(f.data);
    f.params.context.reset();
    check(!barb.Initialize(f.params) && !free.Initialize(f.params) && f.state_of<OpponentIsMinorCiv>() == NeverMet,
          "context failure differs by requirement");
    f.context(0);
    f.params.subject.reset();
    check(!barb.Initialize(f.params) && !free.Initialize(f.params), "unsupported subject rejected");
}

struct ResultActor : ops::Effects {
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void Send(int, movement::Id, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}

    PlotUnit& unit;
    movement::Unit& mover;
    ops::Context context{};
    ops::Manager orders{mover, unit.operations, nullptr, context, *this};
    TurnUnit turn{mover, unit.health, unit.operations};
    UnitMaintenance maintenance{turn};
    bool promote = false, notice = false;
    PlayerPromotions promotions;
    UnitExperience xp{unit, unit.health, promotions, promote, notice};
    ranged_operations::Actor actor{orders, maintenance, {xp}};
    ResultActor(Fixture& f, PlotUnit& u) : unit(u), mover(f.grants.State(u.owner).movement.units.at(u.id)),
        promotions{f.gameplay, 5, {}, {}} {}
};

void results() {
    Fixture f;
    ResultActor attack(f, f.a), defense(f, f.d);
    ranged_operations::Results result{&attack.actor, &defense.actor};
    result.attack.maximum = result.defense.maximum = 100;
    f.data.results = [&](const Object&) { return &result; };
    f.params.subject = std::make_shared<ModifierObject>(8);
    f.config.slots[1].level = initialization::barbarian;
    check(f.state_of<OpponentIsBarbarian>() == AlwaysMet &&
          f.state_of<CombatResultsUnitDied>() == NeverMet &&
          f.state_of<OpponentWasKilled>() == NeverMet, "result members and surviving units");
    result.defense.final_damage_to = 100;
    f.args.only_barbs = true;
    check(f.state_of<CombatResultsUnitDied>() == AlwaysMet && f.state_of<OpponentWasKilled>() == NeverMet,
          "recorded damage can precede live damage");
    f.d.owner = 2;
    check(f.state_of<CombatResultsUnitDied>() == AlwaysMet && f.state_of<OpponentIsBarbarian>() == AlwaysMet,
          "stored owner survives change to the live defender");
    f.d.owner = 1;
    result.defense.SetID({1, 3, 7});
    check(f.state_of<CombatResultsUnitDied>() == NeverMet, "district entry cannot trigger unit death");
    result.SetUnit(ranged_operations::Slot::defender, &defense.actor);
    f.d.health.damage = 100;
    check(f.state_of<OpponentWasKilled>() == AlwaysMet, "defender dead");
    f.config.slots[1].level = initialization::free_cities;
    result.attack.final_damage_to = 105;
    check(f.state_of<CombatResultsUnitDied>() == AlwaysMet, "defender checked first and free cities grouped");
    f.args.exclude_barbs = true;
    check(f.state_of<CombatResultsUnitDied>() == NeverMet, "conflicting flags");
    result.defense.final_damage_to = 99;
    f.args.only_barbs = false;
    f.context(1);
    f.a.health.damage = 101;
    check(f.state_of<CombatResultsUnitDied>() == AlwaysMet && f.state_of<OpponentWasKilled>() == AlwaysMet,
          "attacker death and non-barbarian match");
    f.config.slots[0].level = initialization::barbarian;
    check(f.state_of<OpponentIsBarbarian>() == AlwaysMet && f.state_of<CombatResultsUnitDied>() == NeverMet,
          "defender context and excluded barbarian");
    f.context(2);
    check(f.state_of<OpponentIsBarbarian>() == NeverMet && f.state_of<OpponentWasKilled>() == NeverMet,
          "unrelated player");
    result.SetUnit(ranged_operations::Slot::attacker, nullptr);
    f.context(1);
    check(f.state_of<OpponentWasKilled>() == NeverMet && f.state_of<CombatResultsUnitDied>() == NeverMet,
          "missing attacker");
}
} // namespace

int main() {
    try {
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceAtWarWithCombatTarget
// XP2 test 0x2436f90
void test_0x2436f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436f90";
}
// XP2 test 0x25a47f0
void test_0x25a47f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a47f0";
}
// XP2 test 0x23af840
void test_0x23af840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23af840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceNotCombatTargetReligion
// XP2 test 0x2437030
void test_0x2437030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437030";
}
// XP2 test 0x25b0d90
void test_0x25b0d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b0d90";
}
// XP2 test 0x23b4900
void test_0x23b4900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementDefenseStrength
// XP2 test 0x24fcf80
void test_0x24fcf80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fcf80";
}
// XP2 test 0x2374420
void test_0x2374420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374420";
}
// XP2 test 0x2374550
void test_0x2374550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374550";
}
// XP2 test 0x2374150
void test_0x2374150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotImprovementTypeMatches
// XP2 test 0x24fd840
void test_0x24fd840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fd840";
}
// XP2 test 0x23747f0
void test_0x23747f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23747f0";
}
// XP2 test 0x2374870
void test_0x2374870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374870";
}
// XP2 test 0x2374650
void test_0x2374650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::AttackerPlotRequirement
// XP2 test 0x24fd020
void test_0x24fd020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24fd020";
}
// XP2 test 0x23744f0
void test_0x23744f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23744f0";
}
// XP2 test 0x2374920
void test_0x2374920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2374920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsPlayer
// XP2 test 0x2436fd0
void test_0x2436fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436fd0";
}
// XP2 test 0x25af5f0
void test_0x25af5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25af5f0";
}
// XP2 test 0x23b4670
void test_0x23b4670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsPlayer
// XP2 test 0x2437010
void test_0x2437010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437010";
}
// XP2 test 0x25b05b0
void test_0x25b05b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b05b0";
}
// XP2 test 0x23b4830
void test_0x23b4830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatResultsUnitDied
// XP2 test 0x2437050
void test_0x2437050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437050";
}
// XP2 test 0x25b1570
void test_0x25b1570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b1570";
}
// XP2 test 0x23b4a80
void test_0x23b4a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatTypeMatches
// XP2 test 0x2435080
void test_0x2435080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435080";
}
// XP2 test 0x25080c0
void test_0x25080c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25080c0";
}
// XP2 test 0x2378080
void test_0x2378080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2378080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatVersusTypeMatches
// XP2 test 0x2437070
void test_0x2437070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437070";
}
// XP2 test 0x25b1d50
void test_0x25b1d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b1d50";
}
// XP2 test 0x23b4c80
void test_0x23b4c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b4c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DistrictTypeMatches
// XP2 test 0x24350a0
void test_0x24350a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24350a0";
}
// XP2 test 0x250c3a0
void test_0x250c3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x250c3a0";
}
// XP2 test 0x2379600
void test_0x2379600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2379600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAgeMatches
// XP2 test 0x2437090
void test_0x2437090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437090";
}
// XP2 test 0x25b5760
void test_0x25b5760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b5760";
}
// XP2 test 0x23b6230
void test_0x23b6230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentEraAtLeast
// XP2 test 0x24370b0
void test_0x24370b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24370b0";
}
// XP2 test 0x25b5f40
void test_0x25b5f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b5f40";
}
// XP2 test 0x23b65d0
void test_0x23b65d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b65d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsBarbarian
// XP2 test 0x24370d0
void test_0x24370d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24370d0";
}
// XP2 test 0x25b6720
void test_0x25b6720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b6720";
}
// XP2 test 0x23b67a0
void test_0x23b67a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b67a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsDistrict
// XP2 test 0x2435100
void test_0x2435100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435100";
}
// XP2 test 0x2512e20
void test_0x2512e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2512e20";
}
// XP2 test 0x237b380
void test_0x237b380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFortified
// XP2 test 0x2435120
void test_0x2435120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435120";
}
// XP2 test 0x2513600
void test_0x2513600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2513600";
}
// XP2 test 0x237b430
void test_0x237b430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsFreeCity
// XP2 test 0x24370f0
void test_0x24370f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24370f0";
}
// XP2 test 0x25b6f00
void test_0x25b6f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b6f00";
}
// XP2 test 0x23b6a20
void test_0x23b6a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsMinorCiv
// XP2 test 0x2437110
void test_0x2437110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437110";
}
// XP2 test 0x25b76e0
void test_0x25b76e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b76e0";
}
// XP2 test 0x23b6bb0
void test_0x23b6bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsOtherReligion
// XP2 test 0x2435140
void test_0x2435140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435140";
}
// XP2 test 0x2513de0
void test_0x2513de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2513de0";
}
// XP2 test 0x237b530
void test_0x237b530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsStronger
// XP2 test 0x2435160
void test_0x2435160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435160";
}
// XP2 test 0x25145c0
void test_0x25145c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25145c0";
}
// XP2 test 0x237b740
void test_0x237b740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitDomainMatches
// XP2 test 0x24351a0
void test_0x24351a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24351a0";
}
// XP2 test 0x2515580
void test_0x2515580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2515580";
}
// XP2 test 0x237b9c0
void test_0x237b9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237b9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitPromotionClassMatches
// XP2 test 0x24351c0
void test_0x24351c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24351c0";
}
// XP2 test 0x2515d60
void test_0x2515d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2515d60";
}
// XP2 test 0x237bb90
void test_0x237bb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237bb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTagMatches
// XP2 test 0x24351e0
void test_0x24351e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24351e0";
}
// XP2 test 0x2516540
void test_0x2516540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2516540";
}
// XP2 test 0x237bd60
void test_0x237bd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237bd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentUnitTypeMatches
// XP2 test 0x2435200
void test_0x2435200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435200";
}
// XP2 test 0x2516d20
void test_0x2516d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2516d20";
}
// XP2 test 0x237bef0
void test_0x237bef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237bef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentWasKilled
// XP2 test 0x2437130
void test_0x2437130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437130";
}
// XP2 test 0x25b7ed0
void test_0x25b7ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b7ed0";
}
// XP2 test 0x23b6cf0
void test_0x23b6cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b6cf0";
}
#endif // XP2 scaffold
