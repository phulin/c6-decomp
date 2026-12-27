#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Player/Culture.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/CultureUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ca0d0
void Culture::Initialize(const GameCore::Player::Culture* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27ca0e0
void Culture::Update(const GameCore::Player::Culture* pkCulture, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCulture, m_kValues);
    Fill(pkCulture, m_kValues);
    GetTurnsLeftForCivics(pkCulture, m_TurnsLeftForCivic, m_kValues.m_CultureYield.Value());
}

// Linux XP2 RVA 0x27ca150
void Culture::Check(const GameCore::Player::Culture* pkCulture, const Values& kValues) {
    Values kCurrent;
    Fill(pkCulture, kCurrent);
    const auto sOld = kValues.m_CultureYield.GenerateToolTip();
    const auto sNew = kCurrent.m_CultureYield.GenerateToolTip();
}

} // namespace GameCore::Cache::Player
