#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Game {
inline bool Religion::CanFoundPantheonThisTurn(PlayerTypes player) const {
    return m_nextPantheonFounder == static_cast<int>(player);
}
}
namespace GameCore::Game {
inline const GameCore::Game::ReligionList & Religion::GetReligions() const {
    return m_kReligions.get();
}
}
inline int GameCore::Game::Religion::GetMinimumFaithNextPantheon() const { return m_iMinimumFaithForNextPantheon.get(); }
