#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposePeaceEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/ProposePeaceEvaluator.cpp.h"

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo) * FixedPoint(-1);
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

// Linux XP2 RVA 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Types;

    if (other.IsMajor()) {
        const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS();
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if ((owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) + delay) > currentTurn) return false;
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
    } else if (other.IsMajor()) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    if (other.IsBarbarian() ||
               Game::DiplomaticRelations::Get().GetWarType(owner.GetID(), other.GetID()) !=
                   WarTypes::SUZERAIN_WAR) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    return false;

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
