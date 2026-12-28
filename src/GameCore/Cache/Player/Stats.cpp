#include "FixedPointT.inl"
#include "GameCore/Optional.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Entry.hpp"
#include "GameCore/Player/Stats.hpp"
#include "TrackedValue.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/Stats.cpp.h"

// Linux XP2 RVA 0x27ea510
void GameCore::Cache::Player::Stats::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea620
void Stats::Update(const GameCore::Cache::PlayerStats::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x27ea630
int Stats::GetNumTechsResearched() const {
    return m_Variants.m_iNumTechsResearched;
}

// Linux XP2 RVA 0x27ea640
int Stats::GetNumCivicsCompleted() const {
    return m_Variants.m_iNumCivicsCompleted;
}

// Linux XP2 RVA 0x27ea650
int Stats::GetMilitaryStrength() const {
    return m_Variants.m_iMilitaryStrength;
}

// Linux XP2 RVA 0x27ea660
int Stats::GetMilitaryStrengthWithoutTreasury() const {
    return m_Variants.m_iMilitaryStrengthWithoutTreasury;
}

// Linux XP2 RVA 0x27ea6a0
int Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes eProject) const {
    const auto index = static_cast<int>(eProject);
    const auto& projects = m_Variants.m_viNumProjectsAdvanced;
    return index < projects.size() ? projects[index] : 0;
}

// Linux XP2 RVA 0x27ea6d0
int Stats::GetNumCitiesFollowingReligion() const {
    return m_Variants.m_iNumCitiesFollowingReligion;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea6e0
GameCore::FixedPoint Stats::GetTourism() const {
    return m_Variants.m_xTourism.Value();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea470
Stats::Stats(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Stats::~Stats() = default;
}
