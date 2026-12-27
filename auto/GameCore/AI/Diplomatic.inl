#pragma once
#include "GameCore/AI/Diplomatic.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Diplomatic.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/AI/ActionEvalVector.inl"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/TradeItem.inl"
inline bool GameCore::AI::Diplomatic::GetTradeWithHuman() const {
    return m_tradeWithHuman;
}
namespace GameCore::AI {
inline void Diplomatic::OnPlayerIntroduced(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) {}
}
namespace GameCore::AI {
inline const GameCore::Player::Instance * Diplomatic::GetPlayer() const {
    return m_pPlayer;
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticPreference Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    return alliance == static_cast<AllianceTypes>(-1) ? DiplomaticPreference::NEUTRAL : m_favoredAlliances[int(alliance)];
}
}
namespace GameCore::AI {
inline void Diplomatic::ClearRequestedItems() {
    m_requestedItems.edit().clear();
}
}
namespace GameCore::AI {
inline const ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::GetInfluenceModifiers() const {
    return m_influenceModifiers;
}
}
inline GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> & GameCore::AI::Diplomatic::EditAlliancePreferences() { return m_favoredAlliances; }
inline int GameCore::AI::Diplomatic::GetNumMajorsMet() const { return m_numMajorsMet.get(); }
inline const GameCore::AI::ActionEvalVector & GameCore::AI::Diplomatic::GetDiploActionEvaluators() const { return m_diploActionEvaluator.get(); }
inline bool GameCore::AI::Diplomatic::HasAnalyzedDiplomaticRelations() const { return m_doneOffTurn.get(); }
namespace GameCore::AI {
inline bool Diplomatic::IsMajorThreat(GameCore::PlayerTypes opponent) const {
    return m_playerMajorThreats.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline void Diplomatic::TrackTradedFavor(int favorAmt) {
    m_favorTradedThisTurn = int(unsigned(m_favorTradedThisTurn.get()) + unsigned(favorAmt));
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetTrustValue(GameCore::PlayerTypes opponent) const {
    return m_playerTrusts.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Diplomatic::GetThreatValue(GameCore::PlayerTypes opponent) const {
    return m_playerThreats.get()[int(opponent)];
}
}
namespace GameCore::AI {
inline bool Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    return action != static_cast<DiplomaticActions>(-1) && m_closedPartnerAction.get().at(int(opponent))[int(action)];
}
}
namespace GameCore::AI {
inline void Diplomatic::AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    m_playerTrusts.edit()[int(opponent)] += value;
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticPreference Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions action) const {
    if (action == static_cast<DiplomaticActions>(-1)) return DiplomaticPreference::NEUTRAL;
    if (m_actionPreference.get().at(static_cast<int>(action)) > 0)
        return DiplomaticPreference::FAVORED;
    if (m_actionPreference.get().at(static_cast<int>(action)) < 0)
        return DiplomaticPreference::DISFAVORED;
    return DiplomaticPreference::NEUTRAL;
}
}
namespace GameCore::AI {
inline bool Diplomatic::IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const {
    const auto& items = m_excludedItems.get();
    const auto excluded = std::find_if(items.begin(), items.end(),
        // Linux XP2 RVA 0x2069900
        [otherPlayer, itemType, itemSubtype](const TradeItem& item) {
            return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
        });
    return excluded != items.end();
}
}
