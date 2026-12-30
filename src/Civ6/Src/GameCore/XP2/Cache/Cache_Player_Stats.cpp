#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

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

// Linux XP2 RVA 0x27ea6e0
GameCore::FixedPoint Stats::GetTourism() const {
    return m_Variants.m_xTourism.Value();
}

// Linux XP2 RVA 0x27ea470
Stats::Stats(GameCore::Cache::Player::Instance* pkPlayer) : m_pkPlayer(pkPlayer) {}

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

// Linux XP2 RVA 0x27ea670
bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    if (static_cast<uint>(otherPlayer) <= static_cast<uint>(GameCore::PlayerTypes::BARBARIAN_PLAYER))
        return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetStats().GetHasRevivedPlayer(otherPlayer);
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

#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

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
