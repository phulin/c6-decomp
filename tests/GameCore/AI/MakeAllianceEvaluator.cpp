#include "Simulation/Religion/Types.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/AI/MakeAllianceEvaluator.hpp"

// XP2 test 0x2089940 MakeAllianceEvaluator::IsReady
// XP2 test 0x2089950 MakeAllianceEvaluator::TakeAction
// XP2 test 0x2092f10 MakeAllianceEvaluator::PrepareAction
// XP2 test 0x2092f20 MakeAllianceEvaluator::EvaluateDeal

#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"

#include <stdexcept>

void TestDiplomaticAllianceEvaluators() {
    using namespace GameCore::AI;
    using GameCore::AllianceTypes;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    auto fixture = std::make_unique<Simulation::Test::DefinitionContext>();
    auto& game = fixture->game;
    auto& global = fixture->global_ai;
    Simulation::Test::BehaviorTreeGame active(&global);
    fixture->context.m_pkDefinitions = std::make_unique<def::Repository>();
    auto& actions = const_cast<def::DiplomaticActionCollection&>(rows::GetDiplomaticActionDefinitions());
    auto& alliances = const_cast<def::AllianceCollection&>(rows::GetAllianceDefinitions());
    for (int i = 0; i < 4; ++i) {
        auto action = std::make_unique<def::DiplomaticAction>();
        action->SetCollectionIndex(i);
        actions.push_back(std::move(action));
    }
    auto row = std::make_unique<def::Alliance>();
    row->SetAllianceType("ALLIANCE_RESEARCH");
    row->SetCollectionIndex(0);
    row->m_ActionCollection.push_back(actions.At(3));
    alliances.push_back(std::move(row));
    global.indices.diplomacy.DIPLOACTION_DECLARE_FRIENDSHIP = DiplomaticActions{0};
    global.indices.diplomacy.DIPLOACTION_ALLIANCE = DiplomaticActions{1};
    global.indices.diplomacy.DIPLOACTION_REQUEST_ASSISTANCE = DiplomaticActions{2};
    global.InitializeAnalyzers();
    for (int i = 0; i < 4; ++i)
        check(global.GetAllianceModifierAnalyzers(i).size() == 1, "one alliance in each level");

    GameCore::Game::DiplomaticRelations world{4};
    GameCore::Diplomacy::Manager sessions;
    Simulation::Contact::Manager contacts{game, world, sessions, 0};
    Simulation::Diplomacy::WarContext wars{fixture->deal_context};
    Simulation::Diplomacy::ProposalEffects proposals{wars};
    Simulation::Diplomacy::DiplomacyState state{contacts, proposals};
    game.player_lifecycle.diplomacy = &state;
    GameCore::Player::Diplomacy relations;
    relations.player = 0;
    world.players[0] = &relations;
    world.level_two = 10;
    world.level_three = 20;
    game.lists.majors = relations.alive_majors = {1, 2, 3};
    auto& owner = game.players[0];
    auto& other = game.players[1];
    owner.id = 0;
    other.id = 1;
    owner.game = other.game = &game;
    owner.ever_alive = true;
    fixture->config.slots[0].level = Simulation::Religion::minor_level;
    fixture->config.slots[0].SetAsAI();
    Military military;
    owner.military_ai = &military;
    GrandStrategic strategy;
    strategy.bind(owner);
    Diplomatic ai;
    owner.m_pkDiplomaticAi = &ai;
    ai.Initialize(&owner);
    ai.EditDiplomaticPreferences().resize(4);
    const auto seed = fixture->gameplay.GetSeed();
    const auto calls = fixture->gameplay.GetCallCount();
    // No matching start state yields the native 10000 base for both callbacks.
    check(ai.GetDiplomaticStateIndex(PlayerTypes{1}) == -1, "inactive diplomatic state");
    ai.AdjustTrustValue(PlayerTypes{1}, FixedPoint{8});
    check(MakeAllianceEvaluator::Cost(owner, other, &ai).raw == 2560000 - 800 &&
          MakeAllianceEvaluator::Desirability(owner, other, &ai).raw == 2560000 + 800,
          "moderate trust uses the Q8 representation of 0.02");
    world.war_types[world.index(0, 2)] = 0;
    check(DeclareFriendEvaluator::Cost(owner, other, &ai).raw == 2560000 - 800 - 5 * 256 &&
          DeclareFriendEvaluator::Desirability(owner, other, &ai).raw == 2560000 + 800 + 20 * 256,
          "friendship adjusts cost and worth differently at war");
    check(RequestAssistanceEvaluator::Cost(owner, other, &ai) == FixedPoint{20000} &&
          RequestAssistanceEvaluator::Desirability(owner, other, &ai).raw == 10000 * 85,
          "one war among three majors truncates the quotient before multiplying");
    game.lists.majors.clear();
    relations.alive_majors.clear();
    check(RequestAssistanceEvaluator::Cost(owner, other, &ai) == FixedPoint{10000} &&
          !RequestAssistanceEvaluator::Desirability(owner, other, &ai).raw, "no majors");

    constexpr AllianceTypes research{0}, none{-1};
    check(ai.GetAllianceDesirability(research) == DiplomaticPreference::NEUTRAL &&
          ai.GetAllianceDesirability(none) == DiplomaticPreference::NEUTRAL &&
          !ProposeAllianceEvaluator::Cost(owner, other, &ai, none).raw &&
          !ProposeAllianceEvaluator::Desirability(owner, other, &ai, none).raw, "no alliance selected");
    ai.EditAlliancePreferences()[0] = DiplomaticPreference::FAVORED;
    check(!ProposeAllianceEvaluator::Cost(owner, other, &ai, research).raw, "favored alliance waives cost");
    ai.EditAlliancePreferences()[0] = DiplomaticPreference::DISFAVORED;
    check(ProposeAllianceEvaluator::Desirability(owner, other, &ai, research) == FixedPoint{-9999},
          "disfavored alliance blocks desirability");
    ai.EditAlliancePreferences()[0] = DiplomaticPreference::NEUTRAL;
    relations.alliance_points[1] = -1;
    check(ProposeAllianceEvaluator::Cost(owner, other, &ai, research) == FixedPoint{10000} &&
          ProposeAllianceEvaluator::Desirability(owner, other, &ai, research) == FixedPoint{10000},
          "proposal looks up the preceding player slot for the alliance level");
    GameCore::Game::Capabilities::Manager capabilities;
    capabilities.Initialize(Simulation::Capabilities::Rules{{Simulation::SecretSocieties::capability}});
    game.capability_manager = &capabilities;
    game.processor.local_player = -1;
    auto societies = GameCore::Game::SecretSocietyManager::CreateComponent();
    societies->session = &game;
    societies->societies.emplace_back(GameCore::SecretSocietyTypes(0)).members = {PlayerTypes(0), PlayerTypes(1)};
    active.components.society_index = active.components.GetComponentCount();
    active.components.AddComponent(std::move(societies), "SecretSocietyManager");
    check(ProposeAllianceEvaluator::Cost(owner, other, &ai, research) == FixedPoint{5000} &&
          ProposeAllianceEvaluator::Desirability(owner, other, &ai, research) == FixedPoint{20000},
          "shared society halves cost and doubles desirability");
    check(fixture->gameplay.GetCallCount() == calls && fixture->gameplay.GetSeed() == seed,
          "contact scoring leaves gameplay RNG unchanged");
    ai.Uninitialize();
    owner.m_pkDiplomaticAi = nullptr;
    owner.grand_strategic_ai = nullptr;
    owner.military_ai = nullptr;
    game.capability_manager = nullptr;
    game.player_lifecycle.diplomacy = nullptr;
}
