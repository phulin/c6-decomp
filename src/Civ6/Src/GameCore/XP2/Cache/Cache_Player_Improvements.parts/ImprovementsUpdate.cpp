#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/ImprovementsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dc9f0
void Improvements::Initialize(const GameCore::Player::Improvements* pkSource) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27dca00
void Improvements::Update(const GameCore::Player::Improvements* pkSource, bool, bool) { Fill(pkSource, m_kValues); }

// Linux XP2 RVA 0x27dca20
void Improvements::Fill(const GameCore::Player::Improvements* pkSource, Values& kValues) {
    const uint uiCount = pkSource->GetImprovementPlotListSize();
    kValues.m_aiImprovements.resize(uiCount);
    pkSource->GetImprovementPlots(kValues.m_aiImprovements.data(), uiCount);
}

} // namespace GameCore::Cache::Player
