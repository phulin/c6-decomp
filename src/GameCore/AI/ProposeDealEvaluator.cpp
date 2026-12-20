#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Serialization/GameStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208a8b0
GameCore::FixedPoint ProposeDealEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    namespace Item = Diplomacy::Deal::Item;
    auto& manager = Simulation::Deals::ProposalManager(owner);
    auto* deal = manager.GetWorkingDeal(Simulation::Deals::Direction::outgoing, owner.GetID(), other.GetID());
    Simulation::Deals::Items items;
    manager.GetPossibleDealItems(deal, other.GetID(), owner.GetID(), Diplomacy::Deal::Instance::any_type, items);
    if (owner.game->IsHuman(other.GetID()) && owner.GetDiplomaticAI().GetTradeWithHuman())
        return FixedPoint::FromRaw(-Simulation::AICities::invalid_value);

    FixedPoint value(0);
    for (const auto& item : items) {
        if (!item) continue;
        const auto type = item->GetType();
        if (type == Item::Gold::type || type == Item::Cities::type) continue;
        if (type == Item::Resources::type) {
            const auto* resources = owner.game->GetPlayer(other.GetID())->GetResources();
            if (resources->GetResourceAmount(int(item->GetValueType().AsUnsigned()),
                                              Simulation::ResourceOwnership::Owned, true) < 2) continue;
            item->SetAmount(1);
        }
        value = std::max(value, diplo->EvaluateDealItem(*item, false));
    }
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_PROPOSE_TRADE;
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    value += DiploActions::GetActionWorth(owner, other, &owner.GetDiplomaticAI(), action);
    return value;
}

// Linux XP2 RVA 0x208ab70
bool ProposeDealEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    const auto& game = *owner.game;
    const auto& ai = owner.GetDiplomaticAI();
    const int target = other.GetID();
    if (game.IsHuman(target) && ai.GetTradeWithHuman()) return true;
    const auto worth = DiploActions::GetActionWorth(owner, other, &ai, GlobalAi::Get().indices.diplomacy.DIPLOACTION_PROPOSE_TRADE);
    const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_TRADES();
    const int turn = game.GetCurrentGameTurn();
    const int last = owner.GetDiplomacy()->GetLastTurnOfferedDeal(target);
    if (int(unsigned(last) + unsigned(delay)) >= turn) return false;
    if (game.IsHuman(target)) {
        const int offered = DiplomaticRelationsFor(owner)->GetLastTurnPlayerWasOfferedDeal(target, game.GetAliveMajorIDs());
        if (int(unsigned(offered) + 2u) >= turn) return false;
    }
    auto* deal = Simulation::Deals::ProposalManager(owner).GetWorkingDeal(
        Simulation::Deals::Direction::outgoing, owner.GetID(), target);
    if (!deal) return false;
    deal->ClearItems();
    const int delta = game.IsHuman(target) && ai.GetTradeWithHuman() ? 5000 : 20;
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requested;
    const bool ready = ai.CanBuildDeal(*deal, FixedPoint(delta), requested, worth, false, PlayerTypes{-1}, false);
    deal->ClearItems();
    return ready;
}

// Linux XP2 RVA 0x208ad70
void ProposeDealEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    using Simulation::DealMessages::Action;
    auto& manager = Simulation::Deals::ProposalManager(owner);
    auto* deal = manager.GetWorkingDeal(Simulation::Deals::Direction::outgoing, owner.GetID(), opponent.GetID());
    if (!deal) return;
    deal->ClearItems();
    auto& ai = owner.GetDiplomaticAI();
    const auto worth = DiploActions::GetActionWorth(owner, opponent, &ai, GlobalAi::Get().indices.diplomacy.DIPLOACTION_PROPOSE_TRADE);
    FixedPoint delta(20);
    if (owner.game->IsHuman(opponent.GetID()) && ai.GetTradeWithHuman()) {
        delta = 5000;
        ai.ClearRequestedItems();
    }
    if (!ai.TryBuildDeal(*deal, delta, worth, false, PlayerTypes{-1}, worth.raw > 0)) return;
    deal->Validate();
    auto action = Action::proposed;
    if (worth.raw < 0) {
        action = Action::demanded;
        for (const auto& item : deal->GetItems())
            if (item->GetFromPlayer() == owner.GetID()) action = Action::proposed;
        if (action == Action::demanded) {
            const auto score = owner.GetTargets().GetKnowledgeBase().GetWarKnowledge(
                PlayerTypes{opponent.GetID()}).CurrentWarScore();
            if (score.raw <= FixedPoint(-50).raw ||
                int(unsigned(owner.GetStats()->GetMilitaryStrength(-1, false)) -
                    unsigned(opponent.GetStats()->GetMilitaryStrength(-1, false))) <= -20) {
                deal->ClearItems();
            } else {
                for (std::size_t i = 0; i < deal->GetItems().size();) {
                    if (deal->GetItems()[i]->GetDuration() == 0) {
                        deal->RemoveItem(i);
                        i = 0;
                    } else ++i;
                }
            }
        }
    } else if (worth.raw > 0) {
        action = Action::gifted;
        for (const auto& item : deal->GetItems())
            if (item->GetFromPlayer() != owner.GetID()) action = Action::proposed;
    }
    if (deal->GetItemCount()) Simulation::Deals::OfferDeal(owner, opponent, manager, *deal, action);
}

// Linux XP2 RVA 0x2092f50
GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2092f60
void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2092f70
GameCore::FixedPoint ProposeDealEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    return FixedPoint(0);
}

} // namespace GameCore::AI

namespace Simulation::Deals {

GameCore::Diplomacy::Deal::Manager& ProposalManager(const GameCore::Player::Instance& owner) {
    const auto* state = owner.game->player_lifecycle.diplomacy;
    if (state && state->contacts.sessions.deal_manager) return *state->contacts.sessions.deal_manager;
    auto* context = GameCore::Context::Globals::GetContext();
    if (!context || &context->GetStream().game != owner.game) throw std::logic_error("missing proposal manager");
    return context->GetStream().deals;
}

void OfferDeal(GameCore::Player::Instance& owner, const GameCore::Player::Instance& opponent,
               GameCore::Diplomacy::Deal::Manager& manager, GameCore::Diplomacy::Deal::Instance& deal,
               DealMessages::Action action) {
    auto* messages = manager.GetContext().messages;
    if (!messages) throw std::logic_error("missing deal message transport");
    auto& sessions = owner.game->player_lifecycle.diplomacy->contacts.sessions;
    owner.game->GetSignals().deal_offered.Emit(&owner, &opponent, int(action), deal);
    DealMessages::Requests{*messages, sessions, manager}.SendWorkingDeal(action, owner.GetID(), opponent.GetID());
    owner.EditDiplomacy()->SetLastTurnOfferedDeal(opponent.GetID(), owner.game->GetCurrentGameTurn());
    if (owner.game->IsHuman(opponent.GetID())) owner.GetDiplomaticAI().SetTradeWithHuman(false);
}

} // namespace Simulation::Deals
