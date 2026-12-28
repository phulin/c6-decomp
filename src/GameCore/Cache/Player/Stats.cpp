#include "GameCore/FixedPoint.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "auto/GameCore/Player/Stats.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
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

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea750
const TrackedValue & Stats::GetDiplomaticVictoryPoints() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetDiplomaticVictoryPoints();
}

// Linux XP2 RVA 0x27ea720
int Stats::GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetNumBuildingsOfType(eBuilding);
}

// Linux XP2 RVA 0x27ea700
std::string Stats::GetTourismToolTip() const {
    return m_Variants.m_xTourism.GenerateToolTip();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ea670
bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    if (otherPlayer <= static_cast<GameCore::PlayerTypes>(63)) return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetHasRevivedPlayer(otherPlayer);
    return false;
}

// Linux XP2 RVA 0x27ea780
GameCore::FixedPoint Stats::GetScienceVictoryPoints() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetScienceVictoryPoints();
}

// Linux XP2 RVA 0x27ea7b0
GameCore::FixedPoint Stats::GetScienceVictoryPointsPerTurn() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetScienceVictoryPointsPerTurn();
}

// Linux XP2 RVA 0x27ea7e0
GameCore::FixedPoint Stats::GetScienceVictoryPointsTotalNeeded() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetScienceVictoryPointsTotalNeeded();
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Stats::Uninitialize() {
}
