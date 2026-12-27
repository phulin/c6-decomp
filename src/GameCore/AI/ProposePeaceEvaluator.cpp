#include "FixedPointT.inl"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.inl"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/WarTypes.hpp"
#include "au/GameCore/AI/ProposePeaceEvaluator.cpp.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2092ed0
void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo) * FixedPoint(-1);
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

// Linux XP2 RVA 0x2092ee0
GameCore::FixedPoint ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection) {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Types;

    if (other.IsMajor()) {
        const int lastTurn = owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID());
        const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS();
        const int nextOfferTurn = lastTurn + delay;
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if (nextOfferTurn > currentTurn) return false;
        if (owner.GetDiplomaticAI().IsItemExcluded(other.GetID(),
                                                   static_cast<uint>(Types::AGREEMENTS),
                                                   static_cast<uint>(ActionTypes::MAKE_PEACE)))
            return false;

        for (const auto majorCiv : Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (majorCiv == owner.GetID()) continue;
            if (majorCiv == other.GetID()) continue;
            if (!Diplomacy::Deal::Manager::HasPendingDeal(owner.GetID(), majorCiv)) continue;
            if (other.GetTeam() != Player::Manager::GetInstance().GetPlayer(majorCiv).GetTeam()) continue;
            return false;
        }
    } else if (other.IsMajor() || other.IsBarbarian() ||
               Game::DiplomaticRelations::Get().GetWarType(owner.GetID(), other.GetID()) !=
                   WarTypes::SUZERAIN_WAR) {
        return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    } else {
        return false;
    }

    return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
}

// Linux XP2 RVA 0x20879d0
void ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    using GameCore::Diplomacy::Deal::Direction;
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;
    using GameCore::Diplomacy::Deal::Item::Types;
    using GameCore::Diplomacy::Deal::ProposalAction;

    const auto opponentCivLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<uint>(opponent.GetID())).GetCivilizationLevelTypeID();
    if (opponentCivLevel == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
        Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), WarTypes::NO_WAR, false));
        return;
    } else {
        auto *deal = Diplomacy::Deal::Manager::GetWorkingDeal(
            Direction::OUTGOING, owner.GetID(), opponent.GetID());
        if (deal) {
            deal->ClearItems();
            Diplomacy::Deal::ItemArray agreements;
            Diplomacy::Deal::Manager::GetPossibleDealItems(
                deal, owner.GetID(), opponent.GetID(), Types::AGREEMENTS, agreements);
            for (auto &agreement : agreements) {
                auto *item = static_cast<Agreements *>(agreement.get());
                if (item->GetAgreementType() != ActionTypes::MAKE_PEACE) continue;
                deal->AddItem(agreement)->SetLocked(true);
                deal->Validate();
                break;
            }
            if (deal->GetItemCount() != 0) {
                FixedPoint warTrack = owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(opponent.GetID()).CurrentWarScore();
                bool isEmergency = warTrack < FixedPoint{0} &&
                    warTrack.Abs() > Desirability(owner, opponent, nullptr) / FixedPoint{2};
                FixedPoint worth = DiploActions::GetActionWorth(
                    owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_MAKE_PEACE);
                if (owner.GetDiplomaticAI().TryBuildDeal(
                        *deal, Desirability(owner, opponent, nullptr) / FixedPoint{2}, worth,
                        isEmergency, static_cast<PlayerTypes>(-1), false)) {
                    deal->Validate();
                    Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                        &owner, &opponent, ProposalAction::PROPOSED, *deal);
                    Diplomacy::Deal::Manager::SendWorkingDeal(
                        ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(), ProposalAction::NONE, nullptr);
                    owner.EditDiplomacy().SetLastTurnOfferedDeal(
                        opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
                    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
                }
            }
        }
    }
}

} // namespace GameCore::AI
