#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#ifndef _MSC_VER
namespace GameCore::Cache::Game {
inline int Eras::GetCurrentEraStartTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraStartTurn;
}
}
namespace GameCore::Cache::Game {
inline int Eras::GetCurrentEraMinimumEndTurn() const {
    return m_kValues.m_kVariants.m_iCurrentEraMinimumEndTurn;
}
}
#endif
