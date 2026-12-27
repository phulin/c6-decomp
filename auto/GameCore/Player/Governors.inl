#pragma once
#include "GameCore/Player/Governors.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Player {
inline GameCore::Player::Governors::const_iterator Governors::begin() const {
    return m_aPlayerGovernors.begin();
}
}
namespace GameCore::Player {
inline GameCore::Player::Governors::const_iterator Governors::end() const {
    return m_aPlayerGovernors.end();
}
}
namespace GameCore::Player {
inline const GameCore::Player::GovernorList & Governors::GetGovernors() const {
    return m_aPlayerGovernors;
}
}
namespace GameCore::Player {
inline void Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    m_eFavoredGovernor = eGovernor;
}
}
namespace GameCore::Player {
inline void Governors::ChangeDiplomaticFavor(int iDelta) {
    m_iDiplomaticFavor = m_iDiplomaticFavor.get() + iDelta;
}
}
namespace GameCore::Player {
inline const int Governors::GetGovernorPoints() const {
    return m_iGovernorPoints.get();
}
}
namespace GameCore::Player {
inline bool Governors::HasTitleBeenConsidered() const {
    return m_bTitleConsidered.get();
}
}
namespace GameCore::Player {
inline const int Governors::GetNumGovernors() const {
    return m_aPlayerGovernors.Size();
}
}
namespace GameCore::Player {
inline bool Governors::GetNeutralizedIndefinitely() const {
    return m_iNeutralizedIndefinitely.get() > 0;
}
}
