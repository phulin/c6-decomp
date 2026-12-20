#include "GameCore/AI/ProposePeaceEvaluator.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    auto value = PeaceDealValue(owner, other, diplo);
    value *= FixedPoint(-1);
    return value;
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

// Linux XP2 RVA 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    using Diplomacy::Deal::Item::Agreements;
    const auto& game = *owner.game;
    const int target = other.GetID();
    const auto* state = game.player_lifecycle.diplomacy;
    if (game.IsMajor(target)) {
        const int last = owner.GetDiplomacy()->GetLastTurnOfferedDeal(target);
        const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS();
        if (int(unsigned(last) + unsigned(delay)) > game.GetCurrentGameTurn()) return false;
        if (owner.GetDiplomaticAI().IsItemExcluded(PlayerTypes{target}, Agreements::type, Agreements::peace))
            return false;
        for (int major : game.GetAliveMajorIDs()) {
            if (major == owner.GetID() || major == target) continue;
            if (state->contacts.sessions.HasPendingDealBetween(owner.GetID(), major) &&
                game.GetTeam(target) == game.GetTeam(major)) return false;
        }
    } else if (!game.IsBarbarian(target) &&
               DiplomaticRelationsFor(owner)->GetWarType(owner.GetID(), target) == 0x5064ce64) {
        return false;
    }
    const auto& world = state->proposals.world;
    return world.treaties().CanMakePeaceWith(world.game, owner.GetID(), target, false);
}

// Linux XP2 RVA 0x20879d0
void ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    using Diplomacy::Deal::Item::Agreements;
    const int from = owner.GetID(), to = opponent.GetID();
    auto& game = *owner.game;
    if (game.config.GetPlayerConfiguration(to).GetCivilizationLevelTypeID() == Simulation::Contact::minor) {
        auto& sessions = game.player_lifecycle.diplomacy->contacts.sessions;
        sessions.SendAction(Diplomacy::Action::SetWarState::Create(from, to, UINT32_MAX, false));
        return;
    }
    auto& manager = Simulation::Deals::ProposalManager(owner);
    auto* deal = manager.GetWorkingDeal(Simulation::Deals::Direction::outgoing, from, to);
    if (!deal) return;
    deal->ClearItems();
    Simulation::Deals::Items items;
    manager.GetPossibleDealItems(deal, from, to, Agreements::type, items);
    for (auto& item : items) {
        if (static_cast<Agreements&>(*item).GetAgreementType() != Agreements::peace) continue;
        deal->AddItem(item)->SetLocked(true);
        deal->Validate();
        break;
    }
    if (!deal->GetItemCount()) return;
    const auto score = owner.GetTargets().GetKnowledgeBase().GetWarKnowledge(PlayerTypes{to}).CurrentWarScore();
    auto& ai = owner.GetDiplomaticAI();
    const auto halfValue = [&] { return FixedPoint::FromRaw(Desirability(owner, opponent, &ai).raw / 2); };
    const bool emergency = score.raw < 0 && int(0u - unsigned(score.raw)) > halfValue().raw;
    const auto worth = DiploActions::GetActionWorth(owner, opponent, &ai, GlobalAi::Get().indices.diplomacy.DIPLOACTION_MAKE_PEACE);
    if (!ai.TryBuildDeal(*deal, halfValue(), worth, emergency, PlayerTypes{-1}, false)) return;
    deal->Validate();
    Simulation::Deals::OfferDeal(owner, opponent, manager, *deal, Simulation::DealMessages::Action::proposed);
}

// Linux XP2 RVA 0x2092ed0
void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}

// Linux XP2 RVA 0x2092ee0
GameCore::FixedPoint ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    return FixedPoint(0);
}

} // namespace GameCore::AI
