#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
inline void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
