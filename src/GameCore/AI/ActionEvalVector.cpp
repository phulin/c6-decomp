#include "AutoVariable/ToString.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/AI/ActionEvalVector.cpp.h"





namespace GameCore::AI {







// Linux XP2 RVA 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    m_actions.resize(numPlayers);
}

// Linux XP2 RVA 0x20863e0
void ActionEvalVector::Execute(const uint32 nThreadID) {
    [[maybe_unused]] auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (auto& actionEval : m_actions) {
        if (actionEval.m_owner != PlayerTypes::NO_PLAYER && actionEval.m_opponent != PlayerTypes::NO_PLAYER)
            actionEval.Execute(nThreadID);
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2086380
ActionEvalVector::ActionEvalVector() : m_isUpdated(false) {}

// Linux XP2 RVA 0x2084460
AutoVariableString ActionEvalVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Updated=%i, Actions=", m_isUpdated);
    text << m_actions;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2084410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ActionEvalVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
