#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "au/GameCore/AI/ProposeDealEvaluator.cpp.h"

#include <algorithm>

// Both by-value copies in IsReady have unwind edges in XP2.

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
        if (!item)
            continue;

        switch (static_cast<Item::Types>(item->GetType())) {
        case Item::Types::GOLD:
        case Item::Types::CITIES:
            break;
        case Item::Types::RESOURCES:
            if (GameCore::Player::Manager::GetInstance().GetPlayer(other.GetID())
                    .GetResources().GetResourceAmount(
                        static_cast<GameCore::ResourceTypes>(static_cast<uint>(item->GetValueType())),
                        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 1) {
                const int MAX_RESOURCE_PURCHASE_VALUE = 1;
                item->SetAmount(MAX_RESOURCE_PURCHASE_VALUE);
                itemValue = diplo->EvaluateDealItem(*item, false);
            }
            break;
        default:
            itemValue = diplo->EvaluateDealItem(*item, false);
            break;
        }
        bestValue = std::max(bestValue, itemValue);
    }

    bestValue -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_PROPOSE_TRADE,
        DiploActions::ActionScaling::MODERATE, true);
    return bestValue + DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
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
        *deal, allowedDelta, requestedItems, worth, false, static_cast<GameCore::PlayerTypes>(-1), false);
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

    if (!owner.GetDiplomaticAI().TryBuildDeal(
            *deal, allowedDelta, worth, false, static_cast<GameCore::PlayerTypes>(-1), worth > FixedPoint(0)))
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
            bool recheckDeal = true;
            if (owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(static_cast<GameCore::PlayerTypes>(opponent.GetID())).CurrentWarScore() <=
                FixedPoint(-50)) {
                recheckDeal = false;
                deal->ClearItems();
            } else if (static_cast<int>(
                           static_cast<unsigned>(owner.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false)) -
                           static_cast<unsigned>(opponent.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false))) <= -20) {
                recheckDeal = false;
                deal->ClearItems();
            }

            while (recheckDeal) {
                recheckDeal = false;
                for (auto dealIt = deal->GetItems().begin(); dealIt != deal->GetItems().end(); ++dealIt) {
                    if ((*dealIt)->GetDuration() == 0) {
                        deal->RemoveItem(dealIt->get());
                        recheckDeal = true;
                        break;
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

} // namespace GameCore::AI
