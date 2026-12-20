#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/AI/GlobalAi.hpp"

// XP2 test 0x208a570 OpenBordersEvaluator::IsReady
// XP2 test 0x208a580 OpenBordersEvaluator::TakeAction
// XP2 test 0x20922b0 OpenBordersEvaluator::PrepareAction
// XP2 test 0x20922c0 OpenBordersEvaluator::EvaluateDeal

#include "BehaviorTreeGame.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"

void TestDiplomaticAccessEvaluators() {
    using namespace GameCore::AI;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    namespace transfer = Simulation::CityTransfer;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    auto world = std::make_unique<Simulation::Test::ConstructionFixture>();
    auto& game = world->game;
    auto* previous = GameCore::Context::Globals::GetContext();
    Simulation::Test::DefinitionContext context(game);
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    auto& indices = global.indices;
    indices.diplomacy.DIPLOACTION_OPEN_BORDERS = DiplomaticActions{0};
    indices.diplomacy.DIPLOACTION_DEMAND_TRIBUTE = DiplomaticActions{1};
    indices.diplomacy.DIPLOACTION_DIPLOMATIC_DELEGATION = DiplomaticActions{2};
    indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY = DiplomaticActions{3};
    auto& actions = const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions());
    for (int i = 0; i < 4; ++i) {
        auto action = std::make_unique<def::DiplomaticAction>();
        action->SetCollectionIndex(i);
        actions.push_back(std::move(action));
    }
    auto& eras = const_cast<def::EraCollection&>(rows::GetEraDefinitions());
    for (int order : {4, 2}) {
        auto era = std::make_unique<def::Era>();
        era->SetCollectionIndex(eras.size());
        era->SetChronologyIndex(order);
        eras.push_back(std::move(era));
    }

    // A city-state contact can have a valid state with no autonomous actions.
    auto& levels = const_cast<def::CivilizationLevelCollection&>(rows::GetCivilizationLevelDefinitions());
    auto major = std::make_unique<def::CivilizationLevel>();
    auto minor = std::make_unique<def::CivilizationLevel>();
    major->m_CivilizationLevelTypeHash = Simulation::Initialization::major;
    minor->m_CivilizationLevelTypeHash = Simulation::Religion::minor_level;
    auto state = std::make_unique<def::DiplomaticState>();
    state->SetStateType("CONTACT");
    state->SetCollectionIndex(0);
    def::DiplomaticStartState start;
    start.SetOpponentCivLevelReference(major.get());
    start.SetDiplomaticStateReference(state.get());
    minor->m_DiplomaticStartCollection.push_back(&start);
    levels.push_back(std::move(major));
    levels.push_back(std::move(minor));
    const_cast<def::DiplomaticStateCollection&>(rows::GetDiplomaticStateDefinitions()).push_back(std::move(state));

    auto& owner = game.players[0];
    auto& other = game.players[1];
    for (int i : {0, 1}) {
        game.players[i].id = i;
        game.players[i].game = &game;
        game.turn_state(i).valid = true;
        game.config.slots[i].SetAsAI();
    }
    game.config.slots[0].level = Simulation::Religion::minor_level;
    game.config.slots[1].level = Simulation::Initialization::major;
    transfer::World transfers{world->cities};
    transfer::Player minorPlayer{transfers, 0}, majorPlayer{transfers, 1};
    transfer::Roster ours{minorPlayer}, theirs{majorPlayer};
    GameCore::Player::Congress voter;
    auto ownStats = GameCore::Player::Stats::Construct(ours.grants, voter);
    auto otherStats = GameCore::Player::Stats::Construct(theirs.grants, voter);
    ours.grants.statistics = &ownStats;
    theirs.grants.statistics = &otherStats;
    GameCore::Map::Instance map{world->map, world->world};
    game.map_instance = &map;
    Targets targets;
    owner.external_targets = &targets;
    auto& ai = owner.GetDiplomaticAI();
    ai.Initialize(&owner);
    ai.EditDiplomaticPreferences().resize(4);
    const PlayerTypes target{1};
    check(ai.GetDiplomaticStateIndex(target) == 0, "city-state access contact state");
    ai.ChangePartnerActionWorth(target, indices.diplomacy.DIPLOACTION_OPEN_BORDERS, FixedPoint::FromRaw(91));
    ai.ChangePartnerActionWorth(target, indices.diplomacy.DIPLOACTION_DEMAND_TRIBUTE, FixedPoint{-4});
    ai.ChangePartnerActionWorth(target, indices.diplomacy.DIPLOACTION_DIPLOMATIC_DELEGATION, FixedPoint{-7});
    ai.ChangePartnerActionWorth(target, indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY, FixedPoint{3});
    ai.AdjustTrustValue(target, FixedPoint::FromRaw(192));
    const auto seed = world->gameplay.GetSeed();
    const auto draws = world->gameplay.GetCallCount();
    check(OpenBordersEvaluator::Cost(owner, other, &ai).raw == -30 &&
          DemandTributeEvaluator::Cost(owner, other, &ai).raw == 0 &&
          DiplomaticDelegationEvaluator::Cost(owner, other, &ai).raw == 0 &&
          DiplomaticEmbassyEvaluator::Cost(owner, other, &ai).raw == 0, "only open borders subtracts minor trust");
    check(DiplomaticDelegationEvaluator::Desirability(owner, other, &ai) == FixedPoint{-7} &&
          DiplomaticEmbassyEvaluator::Desirability(owner, other, &ai) == FixedPoint{3}, "distinct partner values");
    ms_bForceDelegationWithAI = true;
    check(DiplomaticDelegationEvaluator::Desirability(owner, other, &ai) == FixedPoint{20} &&
          DiplomaticEmbassyEvaluator::Desirability(owner, other, &ai) == FixedPoint{23}, "forced AI contact floor");
    ms_bForceDelegationWithAI = false;

    auto& known = targets.EditKnowledgeBase().m_knownCities;
    const auto observe = [&](int id, int x) {
        auto& city = known.emplace_back();
        city.m_id = GameCore::Player::CityID{PlayerTypes{id}, static_cast<unsigned>(known.size())};
        city.m_location = {x, 6};
    };
    observe(2, 6);
    check(OpenBordersEvaluator::Desirability(owner, other, &ai).raw == 91, "ignore third party city");
    observe(1, 15);
    check(OpenBordersEvaluator::Desirability(owner, other, &ai).raw == 91 + 17 * 256,
          "wrapped city distance is six");
    observe(1, 12);
    observe(1, 8);
    check(OpenBordersEvaluator::Desirability(owner, other, &ai).raw == 91 + 18 * 256,
          "nearest city at distance three rounds down");
    game.config.slots[1].SetAsHuman();
    ms_bForceDelegationWithHuman = ms_bForceOpenBordersWithHuman = true;
    check(OpenBordersEvaluator::Desirability(owner, other, &ai).raw == 91 + 20 * 256 &&
          DiplomaticEmbassyEvaluator::Desirability(owner, other, &ai) == FixedPoint{23} &&
          DiplomaticDelegationEvaluator::Desirability(owner, other, &ai) == FixedPoint{20},
          "forced human contact bypasses distance");
    ms_bForceDelegationWithHuman = ms_bForceOpenBordersWithHuman = false;
    observe(1, 5);
    check(OpenBordersEvaluator::Desirability(owner, other, &ai).raw == 91, "zero distance suppresses bonus");

    owner.era = other.era = 0;
    ownStats.history.military = 60;
    ownStats.history.gold_strength = 15;
    otherStats.history.military = 30;
    check(DemandTributeEvaluator::Desirability(owner, other, &ai) == FixedPoint{-4}, "double strength is insufficient");
    ownStats.history.military = 61;
    check(DemandTributeEvaluator::Desirability(owner, other, &ai) == FixedPoint{16}, "strength includes gold");
    ownStats.history.military = 5;
    other.era = 1;
    check(DemandTributeEvaluator::Desirability(owner, other, &ai) == FixedPoint{16}, "tribute uses era chronology");
    owner.era = 1;
    other.era = 0;
    check(DemandTributeEvaluator::Desirability(owner, other, &ai) == FixedPoint{-4}, "earlier era has no advantage");
    check(ai.GetTrustValue(target).raw == 192 && ai.GetDiplomaticStateIndex(target) == 0 &&
          world->gameplay.GetSeed() == seed && world->gameplay.GetCallCount() == draws,
          "access scoring preserves trust, state and gameplay RNG");
    owner.external_targets = nullptr;
    game.map_instance = nullptr;
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}
