#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15870
ReligionData::ReligionData() : m_eReligion(static_cast<ReligionTypes>(-1)), m_eFounder(PlayerTypes::NO_PLAYER), m_iTurnFounded(-1),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {}

// Linux XP2 RVA 0x2a15920
ReligionData::ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon) : m_eReligion(eReligion), m_eFounder(eFounder),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2645840
int ReligionData::GetNumBeliefs() const {
    return static_cast<int>(m_Beliefs.size());
}

// Linux XP2 RVA 0x2a15aa0
int ReligionData::HasBelief(GameCore::BeliefTypes eBelief) const {
    const auto index = Types::GetIndex(eBelief);
    for (auto belief : m_Beliefs)
        if (belief == index) return 1;
    return 0;
}

// Linux XP2 RVA 0x2a15a90
void ReligionData::SetCustomName(String::Basic szName) {
    m_szCustomName = szName;
}

// Linux XP2 RVA 0x2d9e7b0
bool ReligionData::IsAutoSpreadsToNewCities() const {
    return m_bAutoSpreadsToNewCities;
}

// Linux XP2 RVA 0x2422250
void ReligionData::SetAutoSpreadsToNewCities(bool bNewValue) {
    m_bAutoSpreadsToNewCities = bNewValue;
}

// Linux XP2 RVA 0x2d930b0
bool ReligionData::IsAnyoneCondemns() const {
    return m_iAnyoneCondemnsFavor > 0;
}

// Linux XP2 RVA 0x2d930d0
int ReligionData::GetAnyoneCondemnsFavor() const {
    return m_iAnyoneCondemnsFavor;
}

// Linux XP2 RVA 0x242afd0
void ReligionData::ChangeAnyoneCondemnsFavor(int iDelta) {
    m_iAnyoneCondemnsFavor = static_cast<int>(static_cast<uint>(m_iAnyoneCondemnsFavor) + iDelta);
}

// Linux XP2 RVA 0x2d930c0
bool ReligionData::IsCondemnProhibited() const {
    return m_bCondemnProhibited;
}

// Linux XP2 RVA 0x242b5e0
void ReligionData::SetCondemnProhibited(bool bNewValue) {
    m_bCondemnProhibited = bNewValue;
}

// Linux XP2 RVA 0x28c5460
bool ReligionData::IsAwardsEnvoy() const {
    return m_bAwardsEnvoy;
}

// Linux XP2 RVA 0x2422200
void ReligionData::SetAwardsEnvoy(bool bNewValue) {
    m_bAwardsEnvoy = bNewValue;
}

// Linux XP2 RVA 0x2b25b20
int ReligionData::GetAwardsEnvoyReligiousPressure() const {
    return m_iAwardsEnvoyReligiousPressure;
}

// Linux XP2 RVA 0x2428e70
void ReligionData::SetAwardsEnvoyReligiousPressure(int iNewValue) {
    m_iAwardsEnvoyReligiousPressure = static_cast<int>(static_cast<uint>(m_iAwardsEnvoyReligiousPressure) + iNewValue);
}

} // namespace GameCore::Game
