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

namespace GameCore::AI {

// Linux XP2 RVA 0x209bab0
bool DiplomaticSupport::ReadyForWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    return false;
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

// Linux XP2 RVA 0x209ac00
DiplomaticSupport::DiplomaticSupport() = default;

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
