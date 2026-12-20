#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"

#include <stdexcept>
#include <utility>

void checkProposeDealEvaluator() {
    using namespace Simulation;
    using GameCore::AI::ProposeDealEvaluator;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    auto context = std::make_unique<Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::GlobalParameters parameters;
    const auto* previous = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    GameCore::AI::GlobalAi global;
    Test::BehaviorTreeGame active(&global);
    auto& game = context->game;
    auto& owner = game.players[0];
    auto& other = game.players[1];
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy players[2];
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{game, relations, sessions, 0};
    Diplomacy::WarContext wars{context->deal_context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
    game.player_lifecycle.diplomacy = &state;
    for (int i : {0, 1}) {
        game.players[i].game = &game;
        game.players[i].id = i;
        game.turn_state(i).valid = true;
        game.config.slots[i].SetAsAI();
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    game.config.slots[0].level = Initialization::barbarian;
    game.config.slots[1].level = Initialization::major;
    GameCore::AI::Diplomatic ai;
    owner.m_pkDiplomaticAi = &ai;
    ai.Initialize(&owner);
    const auto seed = game.gameplay.GetSeed();
    const auto calls = game.gameplay.GetCallCount();
    ai.ClearRequestedItems();
    int first = -42;
    unsigned second = 123;
    ProposeDealEvaluator::PrepareAction(owner, other);
    check(!ProposeDealEvaluator::Cost(owner, other, &ai).raw &&
          !ProposeDealEvaluator::EvaluateDeal(owner, other, first, second, GameCore::AI::DealDirection{0}).raw &&
          first == -42 && second == 123, "trade zero callbacks preserve deal data");
    players[0].SetLastTurnOfferedDeal(1, 7);
    game.processor.turn = 17;
    check(parameters.AI_TURNS_BETWEEN_TRADES() == 10 && !ai.GetTradeWithHuman() &&
          !ProposeDealEvaluator::IsReady(owner, other, false), "trade cooldown rejects equality");
    check(ProposeDealEvaluator::Desirability(owner, other, &ai).raw == 10000 * 256,
          "empty trade candidates use the inactive diplomatic state worth with zero threat");
    ai.SetTradeWithHuman(true);
    check(!ProposeDealEvaluator::IsReady(owner, other, true), "trade override ignores AI opponents");
    game.config.slots[1].SetAsHuman();
    check(ProposeDealEvaluator::IsReady(owner, other, false) &&
          ProposeDealEvaluator::Desirability(owner, other, &ai).raw == -AICities::invalid_value,
          "human override precedes trade cooldown and negates INVALID_PV");
    // No working deal exists for these unregistered participants.
    ProposeDealEvaluator::TakeAction(owner, other);
    check(ai.GetTradeWithHuman() && players[0].GetLastTurnOfferedDeal(1) == 7,
          "no outgoing proposal preserves the human request");
    ai.SetTradeWithHuman(false);
    game.processor.turn = 18;
    check(!ProposeDealEvaluator::IsReady(owner, other, true) &&
          game.gameplay.GetSeed() == seed && game.gameplay.GetCallCount() == calls,
          "missing working deal after cooldown, no gameplay draws");
    ai.Uninitialize();
    GameCore::Context::Globals::ms_pkParameters = previous;
}
