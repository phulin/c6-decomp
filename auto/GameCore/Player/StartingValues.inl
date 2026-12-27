#pragma once
#include "GameCore/Player/StartingValues.hpp"
inline const GameCore::PlotCoord & GameCore::Player::StartingValues::GetLocation() const { return m_kLocation; }
inline void GameCore::Player::StartingValues::Initialize() { Uninitialize(); }
inline void GameCore::Player::StartingValues::Uninitialize() { m_kLocation.SetInvalid(); }
