#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.inl"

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

#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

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
