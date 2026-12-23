#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Direction.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Data/TypedVariant.hpp"

#include <algorithm>

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x208a8b0
GameCore::FixedPoint ProposeDealEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    Deal::ItemArray items;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    Deal::Manager::GetPossibleDealItems(
        deal, other.GetID(), owner.GetID(), Item::Types::ALL, items);

    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        return -ValueManager::INVALID_PV;

    FixedPoint bestValue(0);
    for (const auto & item : items) {
        FixedPoint itemValue(0);
        if (item) {
            const uint type = item->GetType();
            if (type != static_cast<uint>(Item::Types::GOLD) &&
                type != static_cast<uint>(Item::Types::CITIES)) {
                if (type == static_cast<uint>(Item::Types::RESOURCES)) {
                    const auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(other.GetID());
                    const int MAX_RESOURCE_PURCHASE_VALUE = 2;
                    if (player.GetResources().GetResourceAmount(
                            static_cast<GameCore::ResourceTypes>(static_cast<uint>(item->GetValueType())),
                            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >=
                        MAX_RESOURCE_PURCHASE_VALUE) {
                        item->SetAmount(1);
                        itemValue = diplo->EvaluateDealItem(*item, false);
                    }
                } else {
                    itemValue = diplo->EvaluateDealItem(*item, false);
                }
            }
        }
        bestValue = std::max(bestValue, itemValue);
    }

    const auto & action = INDEX_DIPLOACTION_PROPOSE_TRADE;
    bestValue -= DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return bestValue + DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), action);
}

// Linux XP2 RVA 0x208ab70
bool ProposeDealEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool) {
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) return true;

    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    const int AI_MIN_TURNS_BETWEEN_ANY_OFFERS =
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_TRADES();
    (void)(worth > FixedPoint(0));
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int minTurnsSinceLastDeal = owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID());
    if (minTurnsSinceLastDeal + AI_MIN_TURNS_BETWEEN_ANY_OFFERS >= gameTurn) return false;

    if (other.IsHuman() &&
        GameCore::Game::DiplomaticRelations::Get().GetLastTurnPlayerWasOfferedDeal(other.GetID()) + 2 >= gameTurn)
        return false;

    auto * deal = GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(
        GameCore::Diplomacy::Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    if (!deal) return false;
    deal->ClearItems();

    FixedPoint allowedDelta(20);
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        allowedDelta = 5000;

    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requestedItems;
    const bool canMakeDeal = owner.GetDiplomaticAI().CanBuildDeal(
        *deal, allowedDelta, requestedItems, worth, false, GameCore::PlayerTypes{-1}, false);
    deal->ClearItems();
    return canMakeDeal;
}

// Linux XP2 RVA 0x208ad70
void ProposeDealEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent) {
    namespace Deal = GameCore::Diplomacy::Deal;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    FixedPoint allowedDelta(20);
    if (opponent.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) {
        allowedDelta = 5000;
        owner.GetDiplomaticAI().ClearRequestedItems();
    }

    auto & ai = owner.GetDiplomaticAI();
    const bool recheckDeal = worth > FixedPoint(0);
    if (!ai.TryBuildDeal(
            *deal, allowedDelta, worth, false, GameCore::PlayerTypes{-1}, recheckDeal))
        return;

    deal->Validate();
    Deal::ProposalAction dealType = Deal::ProposalAction::PROPOSED;
    if (worth < FixedPoint(0)) {
        dealType = Deal::ProposalAction::DEMANDED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() == owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }

        if (dealType == Deal::ProposalAction::DEMANDED) {
            if (owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(GameCore::PlayerTypes{opponent.GetID()}).CurrentWarScore() <=
                FixedPoint(-50)) {
                deal->ClearItems();
                dealType = Deal::ProposalAction::DEMANDED;
            } else {
                const int militaryStrengthDifference =
                    static_cast<int>(static_cast<unsigned>(owner.GetStats().GetMilitaryStrength(
                                     static_cast<GameCore::DomainTypes>(-1), false)) -
                                     static_cast<unsigned>(opponent.GetStats().GetMilitaryStrength(
                                     static_cast<GameCore::DomainTypes>(-1), false)));
                if (militaryStrengthDifference <= -20) {
                    deal->ClearItems();
                    dealType = Deal::ProposalAction::DEMANDED;
                } else {
                    auto dealIt = deal->GetItems().begin();
                    const auto dealEnd = deal->GetItems().end();
                    dealType = Deal::ProposalAction::DEMANDED;
                    if (dealIt != dealEnd) {
                        while (dealIt != deal->GetItems().end()) {
                            if ((*dealIt)->GetDuration() == 0) {
                                deal->RemoveItem(dealIt->get());
                                dealIt = deal->GetItems().begin();
                            } else {
                                ++dealIt;
                            }
                        }
                    }
                }
            }
        }
    } else if (worth > FixedPoint(0)) {
        dealType = Deal::ProposalAction::GIFTED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() != owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }
    }

    if (deal->GetItemCount()) {
        Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
            &owner, &opponent, dealType, *deal);
        Deal::Manager::SendWorkingDeal(
            dealType, owner.GetID(), opponent.GetID(), Deal::ProposalAction::NONE, nullptr);
        owner.EditDiplomacy().SetLastTurnOfferedDeal(
            opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
        if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
    }
}

// Linux XP2 RVA 0x2092f70
GameCore::FixedPoint ProposeDealEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2092f50
GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2092f60
void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI
