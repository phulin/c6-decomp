#include "GameCore/IndexList.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/DealItemEval.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x208ea70
void GameCore::AI::Diplomatic::SetTradeWithHuman(bool trade) {
    this->m_tradeWithHuman = trade;
}

// Linux XP2 RVA 0x208ebe0
bool GameCore::AI::Diplomatic::GetTradeWithHuman() const {
    return m_tradeWithHuman;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x205d390
void Diplomatic::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{GetPlayerId(), 0, Player::ComponentID::AI_DIPLOMACY}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2061fb0
void Diplomatic::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    const auto self = GetPlayerId();
    if (self == a || self == b) AdjustTrustValue(self == a ? b : a, 2);
}

// Linux XP2 RVA 0x2062020
void Diplomatic::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    if (GetPlayerId() == b) AdjustTrustValue(a, -10);
}

// Linux XP2 RVA 0x2062500
void Diplomatic::OnPlayerIntroduced(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) {}

// Linux XP2 RVA 0x20629e0
void Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    if (action != DiplomaticActions{-1})
        m_partnerActionWorth.edit()[static_cast<int>(opponent)][static_cast<int>(action)] += amount;
}

// Linux XP2 RVA 0x2063230
void Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    if (action == DiplomaticActions{-1}) return;
    m_diploActionEvaluator.edit()[static_cast<int>(opponent)].ChangeDesirability(action, value);
}

// Linux XP2 RVA 0x2063310
void Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    if (action != DiplomaticActions{-1}) m_closedPartnerAction.edit()[int(opponent)][int(action)] = close;
}

// Linux XP2 RVA 0x20637c0
void Diplomatic::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    auto& items = m_excludedItems.edit();
    // Linux XP2 RVA 0x2069920
    const auto matches = [=](const TradeItem& item) {
        return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
    };
    const auto tail = std::remove_if(items.begin(), items.end(), matches);
    while (tail != items.end()) items.erase(items.end() - 1);
}

// Linux XP2 RVA 0x2063bc0
void Diplomatic::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitArchive();
    m_pPlayer = owner;
}

// Linux XP2 RVA 0x2067ec0
bool Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requested;
    const bool built = CanBuildDeal(deal, allowedDelta, requested, baseWorth, isEmergencyDeal, noChange, goldChangeOnly);
    if (built && noChange == PlayerTypes{-1} && !requested.empty()) {
        auto& history = m_requestedItems.edit();
        for (const auto& item : requested) history.push_back(item);
    }
    return built;
}

// Linux XP2 RVA 0x206e300
const GameCore::Player::Instance * Diplomatic::GetPlayer() const {
    return m_pPlayer;
}

// Linux XP2 RVA 0x208eb70
GameCore::AI::DiplomaticPreference Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    return alliance == AllianceTypes{-1} ? DiplomaticPreference::NEUTRAL : m_favoredAlliances[int(alliance)];
}

// Linux XP2 RVA 0x208ec00
void Diplomatic::ClearRequestedItems() {
    m_requestedItems.edit().clear();
}

// Linux XP2 RVA 0x208ec30
const ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::GetInfluenceModifiers() const {
    return m_influenceModifiers;
}

// Linux XP2 RVA 0x20a09a0
GameCore::AI::ActionEvalVector & Diplomatic::EditDiploActionEvaluators() {
    return m_diploActionEvaluator.edit();
}

// Linux XP2 RVA 0x2112ed0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::EditDiplomaticPreferences() {
    return m_actionPreference.edit();
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2112e60
GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> & GameCore::AI::Diplomatic::EditAlliancePreferences() { return m_favoredAlliances; }

// Linux XP2 RVA 0x208c540
int GameCore::AI::Diplomatic::GetNumMajorsMet() const { return m_numMajorsMet.get(); }

// Linux XP2 RVA 0x206f310
int GameCore::AI::Diplomatic::GetFavorTradedThisTurn() const { return m_favorTradedThisTurn.get(); }

// Linux XP2 RVA 0x206de90
const GameCore::AI::ActionEvalVector & GameCore::AI::Diplomatic::GetDiploActionEvaluators() const { return m_diploActionEvaluator.get(); }

// Linux XP2 RVA 0x1fe5120
bool GameCore::AI::Diplomatic::HasAnalyzedDiplomaticRelations() const { return m_doneOffTurn.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x2063c90
void Diplomatic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& alliances = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
    auto& actions = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
    Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    alliances.ExecuteAgendaQuery(m_favoredAlliances.edit(), agenda, m_pPlayer->GetHandicap());
    actions.ExecuteAgendaQuery(m_actionPreference.edit(), agenda, m_pPlayer->GetHandicap());
}

// Linux XP2 RVA 0x2062ca0
GameCore::PlayerTypes Diplomatic::GetPlayerId() const {
    return m_pPlayer->GetID();
}

} // namespace GameCore::AI
