#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/DealDirection.hpp"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ProposeAllianceEvaluator.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DiplomaticAction.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.inl"
#include "Data/TypedVariant.hpp"
#include "au/GameCore/AI/ProposeAllianceEvaluator.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2089960
GameCore::FixedPoint ProposeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint cost{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::FAVORED)
        return GameCore::FixedPoint{0};

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return cost;

                cost = GameCore::AI::DiploActions::GetActionCost(
                    owner, other, diplo, allianceAction);
                cost -= diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return -GameCore::AI::ValueManager::INVALID_PV;

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                cost -= GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    cost *= GameCore::FixedPoint{0.5f};
                break;
            }
        }
    }
    return cost;
}

// Linux XP2 RVA 0x2089ba0
GameCore::FixedPoint ProposeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint worth{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return worth;

                worth = GameCore::AI::DiploActions::GetActionWorth(
                    owner, other, diplo, allianceAction);
                worth += diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return GameCore::FixedPoint{0};

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                worth += GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    worth *= GameCore::FixedPoint{2};
                break;
            }
        }
    }
    return worth;
}

// Linux XP2 RVA 0x2089df0
void ProposeAllianceEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::AllianceTypes allianceType) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    Deal::ItemArray agreements;
    Deal::Manager::GetPossibleDealItems(
        deal, owner.GetID(), opponent.GetID(), Item::Types::AGREEMENTS,
        static_cast<unsigned int>(Item::ActionTypes::ALLIANCE), agreements);

    bool hasAlliance = false;
    unsigned int allianceHash = GameCore::Definitions::GetAllianceDefinitions().At(
        static_cast<unsigned int>(allianceType))
        ? GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType))->GetAllianceTypeHash()
        : static_cast<unsigned int>(-1);

    for (auto & agreement : agreements) {
        if (static_cast<unsigned int>(agreement->GetValueType()) != allianceHash) continue;
        auto * pkItem = deal->AddItem(agreement);
        pkItem->SetValueType(Data::TypedVariant(static_cast<int>(allianceType)));
        pkItem->SetLocked(true);
        deal->Validate();
        hasAlliance = true;
        break;
    }

    if (!hasAlliance) return;
    if (opponent.IsAI()) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        auto allianceAction = static_cast<DiplomaticActions>(-1);
        for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
            allianceAction = static_cast<DiplomaticActions>(actionDef->GetCollectionIndex());
            break;
        }

        if (allianceAction != static_cast<DiplomaticActions>(-1)) {
            const auto costNeeded = opponent.GetDiplomaticAI().GetDiploActionEvaluators()
                [static_cast<int>(owner.GetID())].Cost(
                    allianceAction, nullptr, nullptr, GameCore::AI::DealDirection::FROM_B_TO_A);
            const auto goldValue = GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint{1}, GameCore::YIELD_GOLD, nullptr);
            const auto goldNeeded = costNeeded / goldValue;
            if (goldNeeded > GameCore::FixedPoint{0}) {
                Deal::ItemArray gold;
                Deal::Manager::GetPossibleDealItems(
                    deal, owner.GetID(), opponent.GetID(), Item::Types::GOLD, gold);
                for (auto & goldItem : gold) {
                    if (goldItem->GetDuration() != 0 ||
                        goldItem->GetAmount() < goldNeeded.AsInt())
                        continue;
                    auto * pkItem = deal->AddItem(goldItem);
                    pkItem->SetAmount(goldNeeded.AsInt());
                    deal->Validate();
                    break;
                }
            }
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
        &owner, &opponent, Deal::ProposalAction::PROPOSED, *deal);
    Deal::Manager::SendWorkingDeal(
        Deal::ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(),
        Deal::ProposalAction::NONE, nullptr);
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        opponent.GetID(), GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
}

// Linux XP2 RVA 0x2093040
void ProposeAllianceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2093090
GameCore::FixedPoint ProposeAllianceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}

} // namespace GameCore::AI
