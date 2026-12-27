#pragma once
#include "GameCore/Player/InitializationParameters.hpp"
namespace GameCore::Player {
inline InitializationParameters::InitializationParameters()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eHandicap(GameCore::HandicapTypes::NO_HANDICAP),
      m_bAlive(true), m_bIsScratch(false), m_bIsObserver(false), m_bIsCandidate(false),
      m_bSerialization(false) {}
}
