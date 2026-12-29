#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
namespace GameCore::Cache::Player {
inline int Governors::GetGovernorPoints() const {
    return m_kValues.m_iGovernorPoints;
}
}
namespace GameCore::Cache::Player {
inline bool Governors::CanAppoint() const {
    return m_kValues.m_bCanAppoint;
}
}
namespace GameCore::Cache::Player {
inline bool Governors::CanPromote() const {
    return m_kValues.m_bCanPromote;
}
}
namespace GameCore::Cache::Player {
inline int Governors::GetGovernorPointsSpent() const {
    return m_kValues.m_iGovernorPointsSpent;
}
}
namespace GameCore::Cache::Player {
inline const int Governors::GetBaseTurnsUntilEstablished() const {
    return m_kValues.m_iBaseTurnsToEstablish;
}
}
namespace GameCore::Cache::Player {
inline void Governors::Check(const GameCore::Player::Governors*, const Values&) {}
}
