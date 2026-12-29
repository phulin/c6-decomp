#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "au/GameCore/Cache/Player/WMDs.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f6260
WMDs::WMDs(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27f62f0
void WMDs::Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27f6300
int WMDs::GetWeaponCount(GameCore::WMDTypes eType) const {
    if (eType != GameCore::WMDTypes::NO_WMD) {
        const int index = static_cast<int>(eType);
        return m_kValues.m_aiWMDs[index];
    }
    return -1;
}

// Linux XP2 RVA 0x27f6320
bool WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    if (eWMD != GameCore::WMDTypes::NO_WMD) {
        const int index = static_cast<int>(eWMD);
        return m_kValues.m_aiWMDs[index] > 0;
    }
    return false;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
WMDs::~WMDs() = default;
}

void GameCore::Cache::Player::WMDs::Uninitialize() {
}

#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/WMDsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f6280
void WMDs::Initialize(const GameCore::Player::WMDs* pkSource) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27f6290
void WMDs::Update(const GameCore::Player::WMDs* pkSource, bool, bool) { Fill(pkSource, m_kValues); }

// Linux XP2 RVA 0x27f62b0
void WMDs::Fill(const GameCore::Player::WMDs* pkSource, Values& kValues) {
    const uint uiCount = pkSource->GetWMDListSize();
    kValues.m_aiWMDs.resize(uiCount);
    pkSource->GetWMDCounts(kValues.m_aiWMDs.data(), uiCount);
}

} // namespace GameCore::Cache::Player
