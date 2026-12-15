#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/Collections/Combat.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "RegisteredRequirement.hpp"
#include "GameEffects/Requirements/Combat.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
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
    Modifiers::Events::Objects objects{cities, yields, {}};
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    PlotUnit& a = grants.State(0).units.try_emplace(4, PlotUnit{0, 0, 4}).first->second;
    PlotUnit& d = grants.State(1).units.try_emplace(5, PlotUnit{1, 1, 5}).first->second;
    std::shared_ptr<GameEffects::Objects::ProposedCombat> subject = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{a.health, d.health, p, Type::melee}, &objects);
    GameEffects::ProposedCombat& proposal = *subject->EditCombat();
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> definition =
        std::make_shared<GameEffects::SimpleRequirementDefinition>();
    Parameters params{definition, std::make_shared<GameEffects::Objects::ModifierObject>(0), subject};
    PlotConditions plots{terrain, {[this](const Object& obj) {
        return obj == subject ? subject->GeometryPlot() : nullptr;
    }}};
    std::string domains[3]{"SEA", "AIR", "LAND"};
    UnitConditions units{plots, domains};
    CombatConditions data{units, [this](const Object& obj) {
        return obj == subject ? subject->GetCombat() : nullptr;
    }};
    UnitArguments unit_args{0};
    PlotArguments plot_args;
    CombatArguments args;
    PlotYield::DistrictState state{2};
    DistrictWork district{state, neighbor(0)->index};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras ages{game, people, techs, culture, scores};
    GameCore::Game::DiplomaticRelations diplomacy{3};
    GameCore::Player::Diplomacy players[3];
    int turn = 3;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};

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
        effects.GetRequirementSystem().combat = &data;
        auto district_row = std::make_unique<GameCore::Definition::District>();
        district_row->SetDistrictType("DISTRICT_TEST");
        district_row->SetCollectionIndex(1);
        const_cast<GameCore::Definition::DistrictCollection&>(
            GameCore::Definitions::GetDistrictDefinitions()).push_back(std::move(district_row));
        definition->arguments = {{"CombatType", "COMBAT_MELEE"}, {"CombatVersusType", "COMBAT_UNIT_VS_UNIT"},
                                 {"DistrictType", "DISTRICT_TEST"}, {"UnitDomain", "LAND"},
                                 {"UnitPromotionClass", "CLASS"}, {"Tag", "SPECIAL"}};
        auto& rows = const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions());
        for (auto name : {"ATTACKER", "DEFENDER"}) {
            auto row = std::make_unique<GameCore::Definition::Unit>();
            row->SetUnitType(name);
            row->SetCollectionIndex(rows.size());
            rows.push_back(std::move(row));
        }
        rows.m_Definitions[1]->SetPromotionClass("CLASS");
        using Tags = GameCore::Tag::Repository;
        catalog.context.m_pkTags = std::make_unique<Tags>(Tags{
            {"DEFENDER"}, {"SPECIAL"}, {{rows.At(1)->GetTypeHash(), 0}}, {{0, 0}}});
        plots.tags = catalog.context.m_pkTags.get();
        plots.player = [](const Object& o) {
            const auto* view = dynamic_cast<const GameEffects::IPlayerInterface*>(o.get());
            return view ? int(view->GetPlayerId()) : -1;
        };
        plots.relations = &relations;
        plots.arguments = [&](const Parameters&) { return plot_args; };
        units.arguments = [&](const Parameters&) { return unit_args; };
        data.arguments = [&](const Parameters&) { return args; };
        data.eras = [&](const Object& obj) { return obj == subject ? &ages : nullptr; };
        data.attacking_district = [&](const Object&) { return &district; };
        for (int id = 0; id < 3; ++id) {
            game.players[id].id = players[id].player = id;
            diplomacy.players[id] = &players[id];
            game.player_to_index[id] = id;
            processor.players[id].valid = true;
            config.slots[id].level = Initialization::major;
            grants.State(id).build_units = {id, 1};
        }
        context(0);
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

    void context(int id) { params.context = objects.MakeObject(&game.players[id]); }



    template<class T> GameEffects::RequirementState state_of() {
        if constexpr (std::is_constructible_v<T, CombatConditions&>) {
            T leaf(data);
            check(leaf.Initialize(params), "expected successful initialization");
            return leaf.GetState();
        } else {
            T leaf;
            check(leaf.Initialize(native()), "expected successful initialization");
            return leaf.GetState();
        }
    }
};

void barbarian_bonus() {
    Fixture f;
    using GameCore::Utilities::MakeHash;
    using Leaf = GameEffects::Requirements::OpponentIsBarbarian;
    using Set = GameEffects::RequirementSets::TestAll;
    namespace col = Modifiers::Collections;
    auto& requirements = f.effects.GetRequirementSystem();
    requirements.combat = nullptr;
    auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    leaf->id = "REQUIRES_OPPONENT_IS_BARBARIAN";
    leaf->type = MakeHash(Leaf::GetTypeName());
    requirements.AddRequirementDefinition(leaf);
    auto condition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    condition->id = "REQUIREMENTS_OPPONENT_IS_BARBARIAN";
    condition->type = MakeHash(Set::GetTypeName());
    condition->members = {leaf->id};
    requirements.set_types[condition->type] = [] { return std::make_shared<Set>(); };
    requirements.AddRequirementSetDefinition(condition);

    auto& system = f.effects.GetModifierSystem();
    auto& proposals = f.effects.GetCombatProposals();
    col::Roster players;
    Congress::EmergencyStore store;
    col::DiplomaticRoster groups{players, store, f.diplomacy};
    col::CombatRoster roster{groups, proposals};
    auto owner = f.objects.MakeObject(&f.a);
    const auto type = MakeHash("COLLECTION_UNIT_COMBAT");
    auto collection = roster.Factory(type, "COLLECTION_UNIT_COMBAT");
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->id = "TRAIT_BONUS_AGAINST_BARBS";
    def->type = MakeHash("MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH");
    def->subject_set = condition->id;
    def->arguments = {{"Amount", "10", "ARGTYPE_IDENTITY", "", ""}};
    Modifiers::ModifierRegistry registry;
    registry.resolve = requirements.Resolver();
    registry.rows.push_back({type, MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER"), def->type});
    registry.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(collection.value()));
    Modifiers::RegisterEffects(registry, f.effects);
    system.Initialize(registry);
    auto result = system.AttachModifier(owner, def, true);
    check(result.modifier && !result.code, "stock barbarian trait attaches");

    Combat::MeleeContext ctx{};
    ctx.proposals = &proposals;
    for (bool barbarian : {false, true}) {
        f.config.slots[1].level = barbarian ? Initialization::barbarian : Initialization::major;
        ctx.proposal_id = proposals.ProposeCombat(f.proposal);
        check(Combat::GetAttackStrengthModifier(f.a.health, f.d.health, ctx) == (barbarian ? 10 * 256 : 0) &&
              !Combat::GetDefenseStrengthModifier(f.d.health, f.a.health, ctx), "stock barbarian bonus");
        proposals.ForgetCombat(ctx.proposal_id);
    }
    system.ClearAllModifiers();
}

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
    Test::CheckRegistration<GameEffects::Requirements::PlayerIsAttacking>(f, "REQUIREMENT_PLAYER_IS_ATTACKING");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsWounded>(f, "REQUIREMENT_OPPONENT_IS_WOUNDED");
    Test::CheckRegistration<GameEffects::Requirements::UnitDamageMinimum>(f, "REQUIREMENT_UNIT_DAMAGE_MINIMUM");
    Test::CheckRegistration<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>(f, "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_DEFENSE_STRENGTH");
    Test::CheckRegistration<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>(f, "REQUIREMENT_ATTACKER_PLOT_IMPROVEMENT_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::CombatTypeMatches>(f, "REQUIREMENT_COMBAT_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::DistrictTypeMatches>(f, "REQUIREMENT_DISTRICT_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsDistrict>(f, "REQUIREMENT_OPPONENT_IS_DISTRICT");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsFortified>(f, "REQUIREMENT_OPPONENT_IS_FORTIFIED");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsOtherReligion>(f, "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsStronger>(f, "REQUIREMENT_OPPONENT_IS_STRONGER");
    Test::CheckRegistration<GameEffects::Requirements::OpponentUnitDomainMatches>(f, "REQUIREMENT_OPPONENT_UNIT_DOMAIN_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentUnitPromotionClassMatches>(f, "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentUnitTagMatches>(f, "REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentUnitTypeMatches>(f, "REQUIREMENT_OPPONENT_UNIT_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::AllianceAtWarWithCombatTarget>(f, "REQUIREMENT_ALLIANCE_AT_WAR_WITH_COMBAT_TARGET");
    Test::CheckRegistration<GameEffects::Requirements::CombatAttackerIsEmergencyMember>(f, "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER");
    Test::CheckRegistration<GameEffects::Requirements::CombatAttackerIsPlayer>(f, "REQUIREMENT_COMBAT_ATTACKER_IS_PLAYER");
    Test::CheckRegistration<GameEffects::Requirements::CombatDefenderIsEmergencyMember>(f, "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER");
    Test::CheckRegistration<GameEffects::Requirements::CombatDefenderIsPlayer>(f, "REQUIREMENT_COMBAT_DEFENDER_IS_PLAYER");
    Test::CheckRegistration<GameEffects::Requirements::AllianceNotCombatTargetReligion>(f, "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION");
    Test::CheckRegistration<GameEffects::Requirements::CombatResultsUnitDied>(f, "REQUIREMENT_COMBAT_RESULTS_UNIT_DIED");
    Test::CheckRegistration<GameEffects::Requirements::CombatVersusTypeMatches>(f, "REQUIREMENT_COMBAT_VERSUS_TYPE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentEraAgeMatches>(f, "REQUIREMENT_OPPONENT_ERA_AGE_MATCHES");
    Test::CheckRegistration<GameEffects::Requirements::OpponentEraAtLeast>(f, "REQUIREMENT_OPPONENT_ERA_AT_LEAST");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsBarbarian>(f, "REQUIREMENT_OPPONENT_IS_BARBARIAN");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsFreeCity>(f, "REQUIREMENT_OPPONENT_IS_FREE_CITY");
    Test::CheckRegistration<GameEffects::Requirements::OpponentIsMinorCiv>(f, "REQUIREMENT_OPPONENT_IS_MINOR_CIV");
    Test::CheckRegistration<GameEffects::Requirements::OpponentWasKilled>(f, "REQUIREMENT_OPPONENT_WAS_KILLED");
    Test::CheckRegistration<GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore>(f, "REQUIREMENT_COMBAT_ATTACKER_IS_EMERGENCY_MEMBER_WITH_SCORE");
    Test::CheckRegistration<GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore>(f, "REQUIREMENT_COMBAT_DEFENDER_IS_EMERGENCY_MEMBER_WITH_SCORE");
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
    f.processor.players[0].valid = true;
    f.other(0).owner = 0;
    GameCore::District::Instance district(f.district, nullptr);
    f.objects.district = [&](auto) { return &district; };
    f.params.subject = f.objects.MakeObject(&district);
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
    Test::Argument(*f.definition, "UnitPromotionClass").clear();
    check(f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::NeverMet, "null promotion class");
    GameCore::Definitions::GetUnitDefinitions().m_Definitions[0]->SetPromotionClass("");
    check(f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::AlwaysMet, "present empty promotion class");
    f.grants.types[0].domain = -1;
    Test::Argument(*f.definition, "UnitDomain").clear();
    check(f.state_of<GameEffects::Requirements::OpponentUnitDomainMatches>() == GameEffects::RequirementState::NeverMet, "absent domain");
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    check(f.state_of<GameEffects::Requirements::OpponentIsStronger>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitPromotionClassMatches>() == GameEffects::RequirementState::NeverMet &&
          f.state_of<GameEffects::Requirements::OpponentUnitTagMatches>() == GameEffects::RequirementState::NeverMet, "district has no unit definition");
}

void religions() {
    Fixture f;
    GameEffects::Requirements::OpponentIsOtherReligion religion;
    auto& rows = f.religions.religions.Edit();
    rows.push_back({2, 1, {}});
    check(religion.Initialize(f.native()) && !religion.ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes(0), GameCore::PlayerTypes(1)) &&
          religion.GetState() == GameEffects::RequirementState::NotMet, "both players need a religion");
    f.city.faith.parent = &f.city.view;
    f.city.faith.majority = 3;
    GameCore::City::Religion* cities[]{&f.city.faith};
    f.religions.ever_alive_cities = cities;
    check(religion.ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes(0), GameCore::PlayerTypes(1)) && religion.GetState() == GameEffects::RequirementState::NotMet &&
          religion.Initialize(f.native()) && religion.GetState() == GameEffects::RequirementState::Met, "majority fallback and constant state");
    rows.push_back({2, 0, {}});
    check(!religion.ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes(1), GameCore::PlayerTypes(0)), "created religion overrides majority");
    rows.back().type = 3;
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    f.context(1);
    check(f.state_of<GameEffects::Requirements::OpponentIsOtherReligion>() == GameEffects::RequirementState::Met, "attacking district religion");
    f.params.context.reset();
    check(f.state_of<GameEffects::Requirements::OpponentIsOtherReligion>() == GameEffects::RequirementState::NotMet, "missing context");
}

void alliances() {
    Fixture f;
    f.params.context = std::make_shared<GameEffects::Objects::Alliance>(
        f.objects, Modifiers::Collections::AllianceReference{0, 2, 4});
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
    f.definition->arguments.emplace_back("Type", "DARK");
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::AlwaysMet, "dark defender");
    f.context(1);
    f.proposal = GameEffects::ProposedCombat{0, f.d.health, f.p, Type::ranged};
    f.definition->arguments.back().value = "GOLDEN";
    f.ages.golden[0] = true;
    check(f.state_of<GameEffects::Requirements::OpponentEraAgeMatches>() == GameEffects::RequirementState::AlwaysMet, "golden attacking district");
    f.definition->arguments.back().value = "HEROIC";
    GameEffects::Requirements::OpponentEraAgeMatches age;
    check(!age.Initialize(f.native()), "unknown age rejected");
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
    f.definition->arguments.emplace_back("MinimumEraType", "EARLY");
    check(GetEraOfPrereqs(f.grants, 1) == 0 && f.state_of<GameEffects::Requirements::OpponentEraAtLeast>() == GameEffects::RequirementState::NeverMet,
          "later chronology wins, threshold compares collection indices");
    f.techs.definitions[0].era = 2;
    f.definition->arguments.back().value = "LATE";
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
    GameEffects::Requirements::OpponentIsBarbarian barb;
    GameEffects::Requirements::OpponentIsFreeCity free;
    f.params.context.reset();
    check(!barb.Initialize(f.native()) && !free.Initialize(f.native()) && f.state_of<GameEffects::Requirements::OpponentIsMinorCiv>() == GameEffects::RequirementState::NeverMet,
          "context failure differs by requirement");
    f.context(0);
    f.params.subject.reset();
    check(!barb.Initialize(f.native()) && !free.Initialize(f.native()), "unsupported subject rejected");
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
    f.params.subject = Modifiers::Events::MakeObject(f.objects, &result);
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
        barbarian_bonus();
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

// XP2 test 0x25b1570 CombatResultsUnitDied::CombatResultsUnitDied

// XP2 test 0x25145c0 OpponentIsStronger::OpponentIsStronger

// XP2 test 0x2516d20 OpponentUnitTypeMatches::OpponentUnitTypeMatches
