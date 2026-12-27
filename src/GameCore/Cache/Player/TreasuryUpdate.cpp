#include <cstring>
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/TreasuryUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0c10
void Treasury::Initialize(const GameCore::Player::Treasury* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27f0c20
void Treasury::Update(const GameCore::Player::Treasury* pkTreasury, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        const auto kGoldYield = pkTreasury->CalculateGoldYield(true);
        const auto sOldGold = m_GoldYield.GenerateToolTip();
        const auto sNewGold = kGoldYield.GenerateToolTip();
        const auto kMaintenance = pkTreasury->CalculateTotalMaintenance(true);
        const auto sOldMaintenance = m_TotalMaintenance.GenerateToolTip();
        const auto sNewMaintenance = kMaintenance.GenerateToolTip();
        GameCore::PlayerTreasury::Reflection::Variants1 kVariants;
        std::memset(static_cast<void*>(&kVariants), 0, sizeof(kVariants));
        Fill(pkTreasury, &kVariants);
    }
    Fill(pkTreasury, &m_Variants);
    m_GoldYield = pkTreasury->CalculateGoldYield(true);
    m_TotalMaintenance = pkTreasury->CalculateTotalMaintenance(true);
}

} // namespace GameCore::Cache::Player
