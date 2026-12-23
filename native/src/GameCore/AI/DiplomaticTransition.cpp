#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Game/Instance.hpp"

// Linux XP2 RVA 0x2096ee0
bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    return m_mustTransition;
}

// Linux XP2 RVA 0x2096ef0
int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    return m_nextStateIndex;
}

// Linux XP2 RVA 0x2096f60
int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    return m_transitionIndex;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2095910
void DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    m_playerDiplomacy = ownerDiplomacy;
    m_opponentPlayer = opponent;
    m_currentScore = diploScore;
}

// Linux XP2 RVA 0x2096f00
bool DiplomaticTransition::WantsTransition() const {
    return FixedPoint{0} < m_transitionScore;
}

// Linux XP2 RVA 0x2096f70
GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    return m_transitionScore;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2095400
DiplomaticTransition::DiplomaticTransition() = default;

// Linux XP2 RVA 0x20954f0
DiplomaticTransition::~DiplomaticTransition() = default;

} // namespace GameCore::AI
