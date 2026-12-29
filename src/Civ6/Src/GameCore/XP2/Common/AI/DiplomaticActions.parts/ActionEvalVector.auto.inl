#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
inline bool GameCore::AI::ActionEvalVector::IsReady() const {
    return m_isUpdated;
}
inline void GameCore::AI::ActionEvalVector::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline GameCore::AI::ActionEvalVector::iterator ActionEvalVector::begin() {
    return m_actions.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ActionEvalVector::iterator ActionEvalVector::end() {
    return m_actions.end();
}
}
namespace GameCore::AI {
inline void ActionEvalVector::Uninitialize() {
    m_actions.clear();
    m_isUpdated = false;
}
}
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString ActionEvalVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Updated=%i, Actions=", m_isUpdated);
    text << m_actions;
    return text;
}
}
