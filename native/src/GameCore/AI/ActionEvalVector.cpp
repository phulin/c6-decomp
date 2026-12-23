#include "Types/VectorLifetime.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x206da20
bool GameCore::AI::ActionEvalVector::IsReady() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x20825a0
void GameCore::AI::ActionEvalVector::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x206d490
GameCore::AI::ActionEvalVector::iterator ActionEvalVector::begin() {
    return m_actions.begin();
}

// Linux XP2 RVA 0x206d4a0
GameCore::AI::ActionEvalVector::iterator ActionEvalVector::end() {
    return m_actions.end();
}

// Linux XP2 RVA 0x206d4d0
void ActionEvalVector::Uninitialize() {
    m_actions.clear();
    m_isUpdated = false;
}

// Linux XP2 RVA 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    m_actions.resize(numPlayers);
}

// Linux XP2 RVA 0x20863e0
void ActionEvalVector::Execute(const uint32 nThreadID) {
    Context::Globals::GetGame()->GetGlobalAi();
    for (auto& handler : m_actions)
        if (handler.IsInitialized()) handler.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x206d980
const GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) const {
    return m_actions[i];
}

// Linux XP2 RVA 0x206da00
GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) {
    return m_actions[i];
}

// Linux XP2 RVA 0x2086380
ActionEvalVector::ActionEvalVector() : m_isUpdated(false) {}

} // namespace GameCore::AI
