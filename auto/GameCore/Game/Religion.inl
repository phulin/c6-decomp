#pragma once
#include "GameCore/Game/Religion.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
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
