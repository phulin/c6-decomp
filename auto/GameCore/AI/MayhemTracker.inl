#pragma once
#include "GameCore/AI/MayhemTracker.hpp"
inline float GameCore::AI::MayhemTracker::GetMayhem() const {
    return m_currentMayhem;
}
namespace GameCore::AI {
inline MayhemTracker::MayhemTracker()
    : m_currentMayhem(0.0f) {}
}
namespace GameCore::AI {
inline MayhemTracker::~MayhemTracker() = default;
}
