#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/StatsUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea490
void Stats::Initialize(const GameCore::Player::Stats* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27ea4a0
void Stats::Update(const GameCore::Player::Stats* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerStats::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x27ea520
void Stats::Fill(const GameCore::Player::Stats* pkStats, GameCore::PlayerStats::Reflection::Variants1* pkBuffer) {
    const int iCount = pkStats->m_aiNumProjectsAdvanced.get().size();
    pkBuffer->m_viNumProjectsAdvanced.resize(iCount, 0);
    for (int i = 0; i < iCount; ++i)
        pkBuffer->m_viNumProjectsAdvanced[i] = pkStats->GetNumProjectsAdvanced(static_cast<ProjectTypes>(i));
    pkBuffer->m_iNumTechsResearched = pkStats->GetNumTechsResearched();
    pkBuffer->m_iNumCivicsCompleted = pkStats->GetNumCivicsCompleted();
    pkBuffer->m_iMilitaryStrength = pkStats->GetMilitaryStrength(static_cast<DomainTypes>(-1), true);
    pkBuffer->m_iMilitaryStrengthWithoutTreasury = pkStats->GetMilitaryStrength(static_cast<DomainTypes>(-1), false);
    pkBuffer->m_iNumCitiesFollowingReligion = pkStats->GetNumCitiesFollowingReligion(true);
    pkBuffer->m_xTourism = pkStats->CalculateTourism(true);
}

} // namespace GameCore::Cache::Player
