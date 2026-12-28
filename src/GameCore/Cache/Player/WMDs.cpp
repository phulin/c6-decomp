#include "Types/Vector.inl"
#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "au/GameCore/Cache/Player/WMDs.cpp.h"

// Linux XP2 RVA 0x27f62a0
void GameCore::Cache::Player::WMDs::Uninitialize() {
}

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


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
WMDs::~WMDs() = default;
}
