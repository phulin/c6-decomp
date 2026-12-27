#pragma once
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/ReligionData.inl"
namespace GameCore::Game {
inline int ReligionData::GetNumBeliefs() const {
    return static_cast<int>(m_Beliefs.size());
}
}
namespace GameCore::Game {
inline void ReligionData::SetCustomName(String::Basic szName) {
    m_szCustomName = szName;
}
}
namespace GameCore::Game {
inline void ReligionData::SetAutoSpreadsToNewCities(bool bNewValue) {
    m_bAutoSpreadsToNewCities = bNewValue;
}
}
namespace GameCore::Game {
inline bool ReligionData::IsAnyoneCondemns() const {
    return m_iAnyoneCondemnsFavor > 0;
}
}
namespace GameCore::Game {
inline void ReligionData::ChangeAnyoneCondemnsFavor(int iDelta) {
    m_iAnyoneCondemnsFavor = static_cast<int>(static_cast<uint>(m_iAnyoneCondemnsFavor) + iDelta);
}
}
namespace GameCore::Game {
inline bool ReligionData::IsCondemnProhibited() const {
    return m_bCondemnProhibited;
}
}
namespace GameCore::Game {
inline void ReligionData::SetCondemnProhibited(bool bNewValue) {
    m_bCondemnProhibited = bNewValue;
}
}
namespace GameCore::Game {
inline bool ReligionData::IsAwardsEnvoy() const {
    return m_bAwardsEnvoy;
}
}
namespace GameCore::Game {
inline void ReligionData::SetAwardsEnvoy(bool bNewValue) {
    m_bAwardsEnvoy = bNewValue;
}
}
namespace GameCore::Game {
inline int ReligionData::GetAwardsEnvoyReligiousPressure() const {
    return m_iAwardsEnvoyReligiousPressure;
}
}
namespace GameCore::Game {
inline void ReligionData::SetAwardsEnvoyReligiousPressure(int iNewValue) {
    m_iAwardsEnvoyReligiousPressure = static_cast<int>(static_cast<uint>(m_iAwardsEnvoyReligiousPressure) + iNewValue);
}
}
