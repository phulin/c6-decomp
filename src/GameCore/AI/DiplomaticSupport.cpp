#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/AI/DiplomaticEvaluators.inl"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/Diplomacy/AI/AiStateInformation.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/DiplomaticSupport.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "au/GameCore/AI/DiplomaticSupport.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
extern DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
extern DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL;

extern DiplomaticStates INDEX_DIPLO_STATE_ALLIED;
extern DiplomaticStates INDEX_DIPLO_STATE_DECLARED_FRIEND;
extern DiplomaticStates INDEX_DIPLO_STATE_FRIENDLY;
extern DiplomaticStates INDEX_DIPLO_STATE_NEUTRAL;
extern DiplomaticStates INDEX_DIPLO_STATE_UNFRIENDLY;
extern DiplomaticStates INDEX_DIPLO_STATE_DENOUNCED;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR;
extern DiplomaticStates INDEX_DIPLO_STATE_NO_INFLUENCE;
extern DiplomaticStates INDEX_DIPLO_STATE_INFLUENTIAL;
extern DiplomaticStates INDEX_DIPLO_STATE_MAX_INFLUENCE;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MINOR;
extern DiplomaticStates INDEX_DIPLO_STATE_AWARE;
extern DiplomaticStates INDEX_DIPLO_STATE_PATRON;
extern DiplomaticStates INDEX_DIPLO_STATE_PROTECTOR;
extern DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MAJOR;
extern DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR;
extern DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR_WAR;

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x209bab0
bool DiplomaticSupport::ReadyForWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return false;
}

// Linux XP2 RVA 0x209be50
bool DiplomaticSupport::DeclaredFriend(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return owner.GetDiplomacy().HasDeclaredFriendship(opponent.GetID());
}

// Linux XP2 RVA 0x209c900
bool DiplomaticSupport::OnWarDeclared(GameCore::Player::Instance & diplo, const GameCore::Player::Instance &) {
    return true;
}

// Linux XP2 RVA 0x209c910
void DiplomaticSupport::Uninitialize() {
    m_conditionFunctions.clear();
    m_transitionFunctions.clear();
}

// Linux XP2 RVA 0x209c930
void DiplomaticSupport::SetupFunctions(GameCore::AI::DiplomaticTransition & state) const {
    state.m_condition = nullptr;
    if (state.m_conditionHash != UINT32_MAX && m_conditionFunctions.count(state.m_conditionHash)) {
        state.m_condition = &m_conditionFunctions.find(state.m_conditionHash)->second;
    }

    state.m_transition = nullptr;
    if (state.m_transitionHash != UINT32_MAX && m_transitionFunctions.count(state.m_transitionHash)) {
        state.m_transition = &m_transitionFunctions.find(state.m_transitionHash)->second;
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {


// Linux XP2 RVA 0x209ac70
void DiplomaticSupport::Initialize() {
#define SET_CONDITION(Name) \
    m_conditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash(#Name))] = \
        GameCore::Message::Slot(this, &DiplomaticSupport::Name)
#define SET_TRANSITION(Name) \
    m_transitionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash(#Name))] = \
        GameCore::Message::Slot(this, &DiplomaticSupport::Name)

    SET_CONDITION(AtWar);
    SET_CONDITION(AtPeace);
    SET_CONDITION(CanDenounce);
    SET_CONDITION(CanGoToWar);
    SET_CONDITION(ReadyForWar);
    SET_CONDITION(CanDeclareFriendship);
    SET_CONDITION(CanOfferAlliance);
    SET_CONDITION(DeclaredFriend);
    SET_CONDITION(HasMaxInfluence);
    SET_CONDITION(NotMaxInfluence);

    SET_TRANSITION(GoToWar);
    SET_TRANSITION(MakePeace);
    SET_TRANSITION(OnDenouncePlayer);
    SET_TRANSITION(OnDeclareFriendship);
    SET_TRANSITION(OnOfferAlliance);
    SET_TRANSITION(OnWarDeclared);

#undef SET_CONDITION
#undef SET_TRANSITION

#define SET_DIPLO_ACTION(Name, Index) \
    Index = GameCore::Types::GetIndex(static_cast<GameCore::AI::DiplomaticActions>( \
        GameCore::Utilities::MakeHash(#Name)))

    SET_DIPLO_ACTION(DIPLOACTION_RESIDENT_EMBASSY, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    SET_DIPLO_ACTION(DIPLOACTION_DEMAND_TRIBUTE, INDEX_DIPLOACTION_DEMAND_TRIBUTE);
    SET_DIPLO_ACTION(DIPLOACTION_OPEN_BORDERS, INDEX_DIPLOACTION_OPEN_BORDERS);
    SET_DIPLO_ACTION(DIPLOACTION_DEFENSIVE_PACT, INDEX_DIPLOACTION_DEFENSIVE_PACT);
    SET_DIPLO_ACTION(DIPLOACTION_JOINT_WAR, INDEX_DIPLOACTION_JOINT_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_THIRD_PARTY_WAR, INDEX_DIPLOACTION_THIRD_PARTY_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_RESEARCH_AGREEMENT, INDEX_DIPLOACTION_RESEARCH_AGREEMENT);
    SET_DIPLO_ACTION(DIPLOACTION_REQUEST_ASSISTANCE, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);
    SET_DIPLO_ACTION(DIPLOACTION_DENOUNCE, INDEX_DIPLOACTION_DENOUNCE);
    SET_DIPLO_ACTION(DIPLOACTION_MAKE_PEACE, INDEX_DIPLOACTION_MAKE_PEACE);
    SET_DIPLO_ACTION(DIPLOACTION_DIPLOMATIC_DELEGATION, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE, INDEX_DIPLOACTION_ALLIANCE);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_FRIENDSHIP, INDEX_DIPLOACTION_DECLARE_FRIENDSHIP);
    SET_DIPLO_ACTION(DIPLOACTION_GRANT_INFLUENCE_TOKEN, INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN);
    SET_DIPLO_ACTION(DIPLOACTION_GIFT_UNIT, INDEX_DIPLOACTION_GIFT_UNIT);
    SET_DIPLO_ACTION(DIPLOACTION_MILITARY_REQUEST, INDEX_DIPLOACTION_MILITARY_REQUEST);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_WAR_MINOR_CIV, INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_SURPRISE_WAR, INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_FORMAL_WAR, INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_HOLY_WAR, INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_LIBERATION_WAR, INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_RECONQUEST_WAR, INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_PROTECTORATE_WAR, INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_COLONIAL_WAR, INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_TERRITORIAL_WAR, INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
    SET_DIPLO_ACTION(DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
    SET_DIPLO_ACTION(DIPLOACTION_PROPOSE_TRADE, INDEX_DIPLOACTION_PROPOSE_TRADE);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_RESEARCH, INDEX_DIPLOACTION_ALLIANCE_RESEARCH);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_MILITARY, INDEX_DIPLOACTION_ALLIANCE_MILITARY);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_ECONOMIC, INDEX_DIPLOACTION_ALLIANCE_ECONOMIC);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_CULTURAL, INDEX_DIPLOACTION_ALLIANCE_CULTURAL);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_RELIGIOUS, INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS);
    SET_DIPLO_ACTION(DIPLOACTION_ALLIANCE_TEAMUP, INDEX_DIPLOACTION_ALLIANCE_TEAMUP);
    SET_DIPLO_ACTION(DIPLOACTION_VIEW_TRADE, INDEX_DIPLOACTION_VIEW_TRADE);
    SET_DIPLO_ACTION(DIPLOACTION_VIEW_DEMAND_TRIBUTE, INDEX_DIPLOACTION_VIEW_DEMAND);
    SET_DIPLO_ACTION(DIPLOACTION_USE_NUCLEAR_WEAPON, INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON);
    SET_DIPLO_ACTION(DIPLOACTION_LIBERATE_CITY, INDEX_DIPLOACTION_LIBERATE_CITY);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_SPY, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_CONVERT, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE, INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE);
    SET_DIPLO_ACTION(DIPLOACTION_KEEP_DONT_ATTACK_ALLY, INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY);
    SET_DIPLO_ACTION(DIPLOACTION_PROPOSE_PEACE_DEAL, INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL);

#undef SET_DIPLO_ACTION

#define SET_DIPLO_STATE(Name) \
    INDEX_##Name = GameCore::Types::GetIndex(static_cast<GameCore::AI::DiplomaticStates>( \
        GameCore::Utilities::MakeHash(#Name)))

    SET_DIPLO_STATE(DIPLO_STATE_ALLIED);
    SET_DIPLO_STATE(DIPLO_STATE_DECLARED_FRIEND);
    SET_DIPLO_STATE(DIPLO_STATE_FRIENDLY);
    SET_DIPLO_STATE(DIPLO_STATE_NEUTRAL);
    SET_DIPLO_STATE(DIPLO_STATE_UNFRIENDLY);
    SET_DIPLO_STATE(DIPLO_STATE_DENOUNCED);
    SET_DIPLO_STATE(DIPLO_STATE_WAR);
    SET_DIPLO_STATE(DIPLO_STATE_NO_INFLUENCE);
    SET_DIPLO_STATE(DIPLO_STATE_INFLUENTIAL);
    SET_DIPLO_STATE(DIPLO_STATE_MAX_INFLUENCE);
    SET_DIPLO_STATE(DIPLO_STATE_WAR_WITH_MINOR);
    SET_DIPLO_STATE(DIPLO_STATE_AWARE);
    SET_DIPLO_STATE(DIPLO_STATE_PATRON);
    SET_DIPLO_STATE(DIPLO_STATE_PROTECTOR);
    SET_DIPLO_STATE(DIPLO_STATE_WAR_WITH_MAJOR);
    SET_DIPLO_STATE(DIPLO_STATE_MINOR_MINOR);
    SET_DIPLO_STATE(DIPLO_STATE_MINOR_MINOR_WAR);

#undef SET_DIPLO_STATE
}

// Linux XP2 RVA 0x209b870
bool DiplomaticSupport::AtWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return owner.IsAtWarWith(opponent.GetID());
}

// Linux XP2 RVA 0x209b890
bool DiplomaticSupport::AtPeace(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return !owner.IsAtWarWith(opponent.GetID());
}

// Linux XP2 RVA 0x209be80
bool DiplomaticSupport::HasMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return opponent.GetInfluence().GetSuzerain() == owner.GetID();
}

// Linux XP2 RVA 0x209beb0
bool DiplomaticSupport::NotMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return opponent.GetInfluence().GetSuzerain() != owner.GetID();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Initialize assigns these from the rules database.
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_ALLY;
DiplomaticActions INDEX_DIPLOACTION_KEEP_DONT_ATTACK_CITY_STATE;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
DiplomaticActions INDEX_DIPLOACTION_PROPOSE_PEACE_DEAL;
DiplomaticStates INDEX_DIPLO_STATE_ALLIED;
DiplomaticStates INDEX_DIPLO_STATE_DECLARED_FRIEND;
DiplomaticStates INDEX_DIPLO_STATE_FRIENDLY;
DiplomaticStates INDEX_DIPLO_STATE_NEUTRAL;
DiplomaticStates INDEX_DIPLO_STATE_UNFRIENDLY;
DiplomaticStates INDEX_DIPLO_STATE_DENOUNCED;
DiplomaticStates INDEX_DIPLO_STATE_WAR;
DiplomaticStates INDEX_DIPLO_STATE_NO_INFLUENCE;
DiplomaticStates INDEX_DIPLO_STATE_INFLUENTIAL;
DiplomaticStates INDEX_DIPLO_STATE_MAX_INFLUENCE;
DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MINOR;
DiplomaticStates INDEX_DIPLO_STATE_AWARE;
DiplomaticStates INDEX_DIPLO_STATE_PATRON;
DiplomaticStates INDEX_DIPLO_STATE_PROTECTOR;
DiplomaticStates INDEX_DIPLO_STATE_WAR_WITH_MAJOR;
DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR;
DiplomaticStates INDEX_DIPLO_STATE_MINOR_MINOR_WAR;
DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;

// Linux XP2 RVA 0x209b8b0
bool DiplomaticSupport::CanDenounce(const Player::Instance& owner, const Player::Instance& opponent) {
    return !owner.IsHuman() &&
           owner.GetDiplomaticAI().GetActionDesirability(INDEX_DIPLOACTION_DENOUNCE) !=
               DiplomaticPreference::DISFAVORED &&
           owner.GetDiplomacy().IsDiplomaticActionValid(INDEX_DIPLOACTION_DENOUNCE, opponent.GetID(), false, false,
                                                        false, nullptr, true) &&
           owner.GetDiplomacy().CanDeclareWarOn(opponent.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr);
}

// Linux XP2 RVA 0x209b980
bool DiplomaticSupport::CanGoToWar(const Player::Instance& owner, const Player::Instance& opponent) {
    if (owner.IsHuman() || owner.GetDiplomacy().NumMajorCivWars() > 2 ||
        !owner.GetMilitaryAI().HasActiveOperationAgainst(opponent.GetID(), true, PlotCoord(), 5))
        return false;
    const Diplomatic& diplomaticAI = owner.GetDiplomaticAI();
    return diplomaticAI.GetActionDesirability(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR) !=
               DiplomaticPreference::DISFAVORED &&
           diplomaticAI.DealValue(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent.GetID()) >= FixedPoint(0) &&
           owner.GetDiplomacy().CanDeclareWarOn(opponent.GetID(), WarTypes::FORMAL_WAR, false, false, -1, nullptr);
}

// Linux XP2 RVA 0x209bac0
bool DiplomaticSupport::CanDeclareFriendship(const Player::Instance& owner, const Player::Instance& opponent) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, opponent.GetID(), false,
                                                      false, false, nullptr, true))
        return false;
    if (owner.GetDiplomaticAI().GetPartnerActionClosed(opponent.GetID(), INDEX_DIPLOACTION_DECLARE_FRIENDSHIP))
        return false;
    if (opponent.IsMajor()) {
        const int lastOffer = owner.GetDiplomacy().GetLastTurnOfferedDeal(opponent.GetID());
        if (lastOffer + Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() >
            Context::Globals::GetGame()->GetCurrentGameTurn())
            return false;
    }
    return !(owner.GetDiplomaticAI().GetDiploActionEvaluators()[static_cast<int>(opponent.GetID())].Desirability(
                 INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, nullptr, nullptr, DealDirection::FROM_A_TO_B) < FixedPoint(0));
}

// Linux XP2 RVA 0x209bc10
bool DiplomaticSupport::CanOfferAlliance(const Player::Instance& owner, const Player::Instance& opponent) {
    if (opponent.IsMajor()) {
        const int lastOffer = owner.GetDiplomacy().GetLastTurnOfferedDeal(opponent.GetID());
        if (lastOffer + Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() >
            Context::Globals::GetGame()->GetCurrentGameTurn())
            return false;
    }
    DiplomaticActions action = static_cast<DiplomaticActions>(-1);
    for (const auto& alliance : Definitions::GetAllianceDefinitions()) {
        alliance->GetCollectionIndex();
        const auto& actions = alliance->GetActionCollection();
        const auto first = actions.begin();
        if (first != actions.end()) action = static_cast<DiplomaticActions>((*first)->GetCollectionIndex());
        if (action == static_cast<DiplomaticActions>(-1)) continue;
        if (!owner.GetDiplomacy().IsDiplomaticActionValid(action, opponent.GetID(), false, false, false, nullptr,
                                                          true))
            continue;
        if (opponent.IsHuman()) return true;
        const FixedPoint cost =
            opponent.GetDiplomaticAI().GetDiploActionEvaluators()[static_cast<int>(owner.GetID())].Cost(
                action, nullptr, nullptr, DealDirection::FROM_B_TO_A);
        const FixedPoint goldValue = ValueManager::NormalizeYields(FixedPoint(1), YIELD_GOLD, &owner);
        const FixedPoint gold = cost / goldValue;
        if (owner.GetEconomicAI().CanAfford(gold, Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x209bee0
bool DiplomaticSupport::GoToWar(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (owner.GetMilitaryAI().HasActiveOperationAgainst(other.GetID(), false, PlotCoord(), 5)) return false;
    ::Types::Vector<DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > warActions;
    warActions.reserve(20);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
    warActions.push_back(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
    const DiplomaticActions action = owner.GetDiplomaticAI().GetBestAction(
        warActions, other.GetID(), true, false, nullptr);
    const WarTypes defaultType = owner.GetDiplomacy().CanDeclareWarOn(
        other.GetID(), WarTypes::FORMAL_WAR, false, false, -1, nullptr) ? WarTypes::FORMAL_WAR : WarTypes::SURPRISE_WAR;
    WarTypes warType;
    if (action == INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) warType = WarTypes::SURPRISE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_FORMAL_WAR) warType = WarTypes::FORMAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_HOLY_WAR) warType = WarTypes::HOLY_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR) warType = WarTypes::LIBERATION_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR) warType = WarTypes::RECONQUEST_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR) warType = WarTypes::PROTECTORATE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR) warType = WarTypes::COLONIAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR) warType = WarTypes::TERRITORIAL_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR) warType = WarTypes::GOLDEN_AGE_WAR;
    else if (action == INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION) warType = WarTypes::WAR_OF_RETRIBUTION;
    else if (action == INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR) warType = WarTypes::IDEOLOGICAL_WAR;
    else {
        Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
            owner.GetID(), other.GetID(), defaultType, false));
        return true;
    }
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), warType, false));
    return true;
}

// Linux XP2 RVA 0x209c1e0
bool DiplomaticSupport::MakePeace(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), WarTypes::NO_WAR, false));
    return true;
}

// Linux XP2 RVA 0x209c4a0
bool DiplomaticSupport::OnDeclareFriendship(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, other.GetID(), false, false, false, nullptr, true) &&
        !Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) {
        Diplomacy::Manager::SendAction(
            Diplomacy::Action::SetFriend::Create(owner.GetID(), other.GetID(), true, false));
        owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    }
    return false;
}

// Linux XP2 RVA 0x209c220
bool DiplomaticSupport::OnDenouncePlayer(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DENOUNCE, other.GetID(), false, false, false, nullptr, true)) return false;
    if (Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) return false;
    Diplomacy::AI::AiStateInformation info;
    info.iStatementReasonHash = Diplomacy::AI::AiReasonTypes::Type::MODIFIER;
    // Name the strongest complaint as the reason.
    FixedPoint worst(0);
    for (const auto & entry : owner.GetDiplomacy().GetBlackboard().GetAllDiplomaticModifiersFrom(other.GetID())) {
        if (info.iModifierHash == ~0u || entry.second.Value() < worst) {
            worst = entry.second.Value();
            const auto modifier = Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().GetModifier(entry.first);
            if (!modifier) continue;
            info.iModifierHash = Utilities::MakeHash(modifier->GetDefinition()->GetId().c_str());
        }
    }
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetDenounced::Create(owner.GetID(), other.GetID(), true, &info));
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
    return true;
}

// Linux XP2 RVA 0x209c580
bool DiplomaticSupport::OnOfferAlliance(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_ALLIANCE, other.GetID(), false, false, false, nullptr, true)) return false;
    if (Diplomacy::Manager::HasPendingSessionStatements(
            owner.GetID(), other.GetID(), static_cast<Diplomacy::DiplomacyDirection>(2))) return false;
    FixedPoint bestValue(0);
    DiplomaticActions bestAction = static_cast<DiplomaticActions>(-1);
    for (const auto & alliance : Definitions::GetAllianceDefinitions()) {
        alliance->GetCollectionIndex();
        DiplomaticActions action = static_cast<DiplomaticActions>(-1);
        for (const auto * definition : alliance->GetActionCollection()) {
            action = static_cast<DiplomaticActions>(definition->GetCollectionIndex());
            break;
        }
        if (action == static_cast<DiplomaticActions>(-1)) continue;
        if (!owner.GetDiplomacy().IsDiplomaticActionValid(
                action, other.GetID(), false, false, false, nullptr, true)) continue;
        if (other.IsHuman()) {
            const FixedPoint value = owner.GetDiplomaticAI().GetDiploActionEvaluators()[int(other.GetID())]
                .Desirability(action, nullptr, nullptr, DealDirection(0));
            if (value > bestValue) {
                bestValue = value;
                bestAction = action;
            }
        } else {
            const FixedPoint cost = other.GetDiplomaticAI().GetDiploActionEvaluators()[int(owner.GetID())]
                .Cost(action, nullptr, nullptr, DealDirection(1));
            const FixedPoint goldValue = ValueManager::NormalizeYields(FixedPoint(1), YIELD_GOLD, &owner);
            const FixedPoint gold = cost / goldValue;
            if (owner.GetEconomicAI().CanAfford(gold, Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f))) {
                const FixedPoint value = owner.GetDiplomaticAI().GetDiploActionEvaluators()[int(other.GetID())]
                    .Desirability(action, nullptr, nullptr, DealDirection(0));
                if (value > bestValue) {
                    bestValue = value;
                    bestAction = action;
                }
            }
        }
    }
    if (bestAction != static_cast<DiplomaticActions>(-1))
        owner.GetDiplomaticAI().EditDiploActionEvaluators()[int(other.GetID())].TakeAction(bestAction);
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {
DiplomaticSupport::DiplomaticSupport() = default;
}
