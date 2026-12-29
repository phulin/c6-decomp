#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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

} // namespace GameCore::AI

// Linux XP2 RVA 0x2084410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ActionEvalVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
