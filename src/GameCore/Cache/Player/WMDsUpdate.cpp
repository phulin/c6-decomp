#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "Localization/String.hpp"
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
