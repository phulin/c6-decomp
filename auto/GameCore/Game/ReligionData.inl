#pragma once
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/ReligionData.inl"
#include "Types/Vector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
namespace GameCore::Game {
inline int ReligionData::GetNumBeliefs() const {
    return static_cast<int>(m_Beliefs.size());
}
}
namespace GameCore::Game {
inline int ReligionData::HasBelief(GameCore::BeliefTypes eBelief) const {
    const auto index = Types::GetIndex(eBelief);
    for (auto belief : m_Beliefs)
        if (belief == index) return 1;
    return 0;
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
namespace GameCore::Game {
inline ReligionData::ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon) : m_eReligion(eReligion), m_eFounder(eFounder),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}
}
