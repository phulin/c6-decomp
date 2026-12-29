#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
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
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.inl"

namespace GameCore::Cache::Map::Feature {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x28149f0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2814a50
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2814ac0
Manager* Manager::CreateComponent(GameCore::Map::IInstance* pkParent) {
    return new (Platform::GetMemBlockType(),
                C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Map_Feature_Manager.cpp"), 20, 51, 0) Manager(pkParent);
}

// Linux XP2 RVA 0x2814b70
void Manager::Initialize(GameCore::Map::IInstance* pkParent) {
    m_pkParent = pkParent;
    InitializeCache(true);
}

// Linux XP2 RVA 0x2814bb0
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    UpdateCache(bInitailizeChildObjects, false);
}

// Linux XP2 RVA 0x2814bd0
bool Manager::IsVolcano(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().IsVolcano(iPlotIndex);
}

// Linux XP2 RVA 0x2814c00
uint Manager::GetNumVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumVolcanoes();
}

// Linux XP2 RVA 0x2814c20
uint Manager::GetNumNaturalWonderVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumNaturalWonderVolcanoes();
}

// Linux XP2 RVA 0x2814c50
NamedVolcanoTypes Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoTypeAtIndex(uiIndex);
}

// Linux XP2 RVA 0x2814c80
NamedVolcanoTypes Manager::GetVolcanoType(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoType(iPlotIndex);
}

// Linux XP2 RVA 0x2814cb0
NamedVolcanoTypesVector Manager::GetVolcanosEffecting(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanosEffecting(iPlotIndex);
}

// Linux XP2 RVA 0x2814cf0
Localization::String Manager::GetVolcanoName(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoName(iPlotIndex);
}

// Linux XP2 RVA 0x2814d30
Localization::String Manager::GetVolcanoName(NamedVolcanoTypes eVolcano) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoName(eVolcano);
}

// Linux XP2 RVA 0x2814d70
PlotCoord Manager::GetVolcanoLocation(NamedVolcanoTypes eVolcano) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoLocation(eVolcano);
}

// Linux XP2 RVA 0x2814db0
const IVolcano* Manager::GetVolcanoAt(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoAt(iPlotIndex);
}

// Linux XP2 RVA 0x2814de0
int Manager::GetPercentVolcanoesActive() const {
    return GameCore::Map::Feature::Manager::Get().GetPercentVolcanoesActive();
}

// Linux XP2 RVA 0x2814e10
int Manager::GetNumActiveVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumActiveVolcanoes();
}

// Linux XP2 RVA 0x2814e40
int Manager::GetTotalVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetTotalVolcanoes();
}

// Linux XP2 RVA 0x2814e70
int Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    return GameCore::Map::Feature::Manager::Get().GetNumNormalVolcanoes(bMustBeNamed);
}

// Linux XP2 RVA 0x2814ea0
int Manager::GetNumEruptions() const {
    return GameCore::Map::Feature::Manager::Get().GetNumEruptions();
}

// Linux XP2 RVA 0x2814ed0
bool Manager::CanSufferEruption(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().CanSufferEruption(iPlotIndex);
}

// Linux XP2 RVA 0x2814f00
bool Manager::IsActive(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().IsActive(iPlotIndex);
}

// Linux XP2 RVA 0x2814f30
bool Manager::IsErupting(int iPlotIndex, RandomEventSeverityTypes* pSeverityOut, int* piRemainingTurns) const {
    return GameCore::Map::Feature::Manager::Get().IsErupting(iPlotIndex, pSeverityOut, piRemainingTurns);
}

// Linux XP2 RVA 0x2814f70
bool Manager::IsAffectedByEruption(int iPlotIndex, RandomEventSeverityTypes* pSeverityOut, int* piRemainingTurns) const {
    return GameCore::Map::Feature::Manager::Get().IsAffectedByEruption(iPlotIndex, pSeverityOut, piRemainingTurns);
}

// Linux XP2 RVA 0x2814fb0
FixedPoint Manager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanicPeriod(plotIndex, minSeverity);
}

// Linux XP2 RVA 0x2814b40
Manager::Manager(ParentType* pkParent) : GameCore::Cache::Map::Component::IInstance(pkParent) {}

// Linux XP2 RVA 0x2814b90
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2814ba0
void Manager::Reset() {}

// Linux XP2 RVA 0x2814bc0
void Manager::UpdateCache(bool, bool) {}

} // namespace GameCore::Cache::Map::Feature
