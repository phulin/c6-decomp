#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
inline void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
