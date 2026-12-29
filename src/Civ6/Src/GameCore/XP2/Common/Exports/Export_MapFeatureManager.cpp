#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeatureManager.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/IVolcano.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeatureManager.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8afb0
MapFeatureManager::MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager)
    : m_pkMapFeatureManager(pkMapFeatureManager), m_pkCacheMapFeatureManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8aff0
MapFeatureManager::MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager)
    : m_pkMapFeatureManager(nullptr), m_pkCacheMapFeatureManager(pkMapFeatureManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8b0a0
void MapFeatureManager::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8af90
void MapFeatureManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8afa0
void * MapFeatureManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8b040
void * MapFeatureManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IMapFeatureManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IMapFeatureManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b2d0
int MapFeatureManager::GetNumActiveVolcanoes() const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetPercentVolcanoesActive();
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetPercentVolcanoesActive();
    return 0;
}

// Linux XP2 RVA 0x2c8b330
int MapFeatureManager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetTotalVolcanoes();
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetTotalVolcanoes();
    return 0;
}

// Linux XP2 RVA 0x2c8b300
int MapFeatureManager::GetTotalVolcanoes() const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetNumActiveVolcanoes();
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetNumActiveVolcanoes();
    return 0;
}

// Linux XP2 RVA 0x2c8b200
Localization::String MapFeatureManager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanoName(eVolcano);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanoName(eVolcano);
    return Localization::String();
}

// Linux XP2 RVA 0x2c8b140
GameCore::NamedVolcanoTypes MapFeatureManager::GetVolcanoType(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanoTypeAtIndex(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanoTypeAtIndex(iPlotIndex);
    return static_cast<GameCore::NamedVolcanoTypes>(-1);
}

// Linux XP2 RVA 0x2c8b3d0
bool MapFeatureManager::IsActive(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->CanSufferEruption(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->CanSufferEruption(iPlotIndex);
    return false;
}

// Linux XP2 RVA 0x2c8b430
bool MapFeatureManager::IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->IsErupting(iPlotIndex, pSeverityOut, piRemainingTurns);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->IsErupting(iPlotIndex, pSeverityOut, piRemainingTurns);
    return false;
}

// Linux XP2 RVA 0x2c8b400
bool MapFeatureManager::IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->IsActive(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->IsActive(iPlotIndex);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b3a0
bool MapFeatureManager::CanSufferEruption(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetNumEruptions();
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetNumEruptions();
    return false;
}

// Linux XP2 RVA 0x2c8b370
int MapFeatureManager::GetNumEruptions() const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetNumNormalVolcanoes(false);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetNumNormalVolcanoes(false);
    return 0;
}

// Linux XP2 RVA 0x2c8b0e0
uint MapFeatureManager::GetNumVolcanoes() const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->IsVolcano(0);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->IsVolcano(0);
    return 0;
}

// Linux XP2 RVA 0x2c8b110
GameCore::NamedVolcanoTypes MapFeatureManager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    if (m_pkMapFeatureManager) return static_cast<GameCore::NamedVolcanoTypes>(m_pkMapFeatureManager->GetNumVolcanoes());
    if (m_pkCacheMapFeatureManager) return static_cast<GameCore::NamedVolcanoTypes>(m_pkCacheMapFeatureManager->GetNumNaturalWonderVolcanoes());
    return static_cast<GameCore::NamedVolcanoTypes>(-1);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

bool MapFeatureManager::IsVolcano(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->IsVolcano(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->IsVolcano(iPlotIndex);
    return false;
}

GameCore::Map::Feature::NamedVolcanoTypesVector MapFeatureManager::GetVolcanosEffecting(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanosEffecting(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanosEffecting(iPlotIndex);
    return GameCore::Map::Feature::NamedVolcanoTypesVector();
}

Localization::String MapFeatureManager::GetVolcanoName(int iPlotIndex) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanoName(iPlotIndex);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanoName(iPlotIndex);
    return Localization::String();
}

GameCore::PlotCoord MapFeatureManager::GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanoLocation(eVolcano);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanoLocation(eVolcano);
    return GameCore::PlotCoord();
}

int MapFeatureManager::GetPercentVolcanoesActive() const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetPercentVolcanoesActive();
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetPercentVolcanoesActive();
    return 0;
}

GameCore::FixedPoint MapFeatureManager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    if (m_pkMapFeatureManager) return m_pkMapFeatureManager->GetVolcanicPeriod(plotIndex, minSeverity);
    if (m_pkCacheMapFeatureManager) return m_pkCacheMapFeatureManager->GetVolcanicPeriod(plotIndex, minSeverity);
    return GameCore::FixedPoint(0);
}

} // namespace GameCore::Exports
