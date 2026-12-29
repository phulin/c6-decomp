#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Map::Territory {

const int CurrentVersion = 2;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d042f0
void Territory::Instance::ChangeCoastalPlotCount(int iChange) {
    m_iCoastalPlotCount += iChange;
}

// Linux XP2 RVA 0x2d04300
void Territory::Instance::ChangeCoastalHillMountainCount(int iChange) {
    m_iCoastalHillMtnCount += iChange;
}

// Linux XP2 RVA 0x2d04310
void Territory::Instance::ChangeRiverEdgeCount(int iChange) {
    m_iRiverEdgeCount += iChange;
}

// Linux XP2 RVA 0x2d04320
void Territory::Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount += iChange;
}

// Linux XP2 RVA 0x2d04400
void Territory::Instance::SetBoundaries(const GameCore::Map::Territory::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

// Linux XP2 RVA 0x2d04530
void Territory::Instance::SetName(const Localization::String & szName) {
    m_szName = szName;
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d03e90
bool Instance::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
    out << m_iID;
    out << m_ePrimaryTerrainClass;
    out << m_iPlotCount;
    out << m_iCoastalPlotCount;
    out << m_iCoastalHillMtnCount;
    out << m_iRiverEdgeCount;
    out << m_iNaturalWonderCount;
    out << m_iFeatureCount;
    out << m_bIsLake;
    out << m_bIsSea;
    out << m_Boundaries.m_iEastEdge;
    out << m_Boundaries.m_iNorthEdge;
    out << m_Boundaries.m_iSouthEdge;
    out << m_Boundaries.m_iWestEdge;
    out << m_kCentroidDelta;
    const auto* counts = &m_aFeatureCounts.front();
    Serialization::WriteIndexHashArray(out, counts, Definitions::GetFeatureDefinitions());
    out << m_szName;
    return true;
}

// Linux XP2 RVA 0x2d03fc0
bool Instance::Read(Serialization::IStream& in) {
    Reset();
    int version;
    in >> version;
    in >> m_iID;
    in >> m_ePrimaryTerrainClass;
    in >> m_iPlotCount;
    in >> m_iCoastalPlotCount;
    in >> m_iCoastalHillMtnCount;
    in >> m_iRiverEdgeCount;
    in >> m_iNaturalWonderCount;
    in >> m_iFeatureCount;
    Serialization::ReadVersioned(in, m_bIsLake, version, 2, false);
    Serialization::ReadVersioned(in, m_bIsSea, version, 2, false);
    in >> m_Boundaries.m_iEastEdge;
    in >> m_Boundaries.m_iNorthEdge;
    in >> m_Boundaries.m_iSouthEdge;
    in >> m_Boundaries.m_iWestEdge;
    in >> m_kCentroidDelta;
    auto* counts = &m_aFeatureCounts.front();
    Serialization::ReadIndexHashArray(in, counts, Definitions::GetFeatureDefinitions());
    in >> m_szName;
    m_kCentroid.x = m_iPlotCount ? m_kCentroidDelta.x / m_iPlotCount : -1;
    m_kCentroid.y = m_iPlotCount ? m_kCentroidDelta.y / m_iPlotCount : -1;
    return true;
}

// Linux XP2 RVA 0x2d041b0
void Instance::Initialize(uint iID, GameCore::TerrainClassTypes eType) {
    Reset();
    m_iID = iID;
    m_ePrimaryTerrainClass = eType;
    m_kCentroidDelta.x = 0;
    m_kCentroidDelta.y = 0;
    m_kCentroid.x = -1;
    m_kCentroid.y = -1;
    m_aFeatureCounts.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2d04210
void Instance::Reset() {
    m_ePrimaryTerrainClass = static_cast<GameCore::TerrainClassTypes>(-1);
    m_iPlotCount = 0;
    m_iCoastalPlotCount = 0;
    m_iCoastalHillMtnCount = 0;
    m_iRiverEdgeCount = 0;
    m_iNaturalWonderCount = 0;
    m_iFeatureCount = 0;
    m_bIsLake = false;
    m_bIsSea = false;
    m_Boundaries.m_iNorthEdge = 0;
    m_Boundaries.m_iSouthEdge = 0;
    m_Boundaries.m_iEastEdge = 0;
    m_Boundaries.m_iWestEdge = 0;
    m_szName = Localization::String::Empty;
    m_aFeatureCounts.clear();
    m_aFeatureCounts.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2d04290
void Instance::ChangeCentroid(const GameCore::PlotCoord & kDelta) {
    m_kCentroidDelta += kDelta;
    if (m_iPlotCount > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iPlotCount;
        m_kCentroid.y = m_kCentroidDelta.y / m_iPlotCount;
    }
}

// Linux XP2 RVA 0x2d042c0
void Instance::ChangePlotCount(int iChange) {
    m_iPlotCount += iChange;
    if (m_iPlotCount > 0) {
        m_kCentroid.x = m_kCentroidDelta.x / m_iPlotCount;
        m_kCentroid.y = m_kCentroidDelta.y / m_iPlotCount;
    } else {
        m_kCentroid.x = -1;
        m_kCentroid.y = -1;
    }
}

// Linux XP2 RVA 0x2d04330
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
        const uint iIndex = static_cast<uint>(GameCore::Types::GetIndex(eFeature));
        if (iIndex < m_aFeatureCounts.size()) return m_aFeatureCounts[iIndex];
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d04370
void Instance::ChangeFeatureCount(GameCore::FeatureTypes eFeature, int iChange) {
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const uint iIndex = static_cast<uint>(GameCore::Types::GetIndex(eFeature));
    if (iIndex >= m_aFeatureCounts.size()) return;
    m_aFeatureCounts[iIndex] += iChange;
    m_iFeatureCount += iChange;
}

// Linux XP2 RVA 0x2d043c0
void Instance::SetIsLake(bool bIsLake) {
    GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    m_bIsLake = bIsLake;
}

// Linux XP2 RVA 0x2d043e0
void Instance::SetIsSea(bool bIsSea) {
    GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    m_bIsSea = bIsSea;
}

Instance::Instance() = default;
}

namespace GameCore::Map::Territory {
Instance::~Instance() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2d03e70
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::Territory::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2d03fa0
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::Territory::Instance & row) {
    row.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04280
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d04410
void Instance::GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const {
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const int iGridHeight = map.GetGridHeight();
    const bool bVertical = !map.IsWrapX() && map.IsWrapY();
    const int iTopEdge = bVertical ? m_Boundaries.m_iEastEdge : m_Boundaries.m_iNorthEdge;
    const int iBottomEdge = bVertical ? m_Boundaries.m_iWestEdge : m_Boundaries.m_iSouthEdge;
    int iTopPercent = iTopEdge * 100;
    int iBottomPercent = iBottomEdge * 100;
    iTopPercent /= iGridHeight;
    iBottomPercent /= iGridHeight;
    const int iTopMapLatitude = map.GetTopLatitude();
    const int iBottomMapLatitude = map.GetBottomLatitude();
    const int iLatitudeRange = iTopMapLatitude - iBottomMapLatitude;
    const int iTopValue = iBottomMapLatitude + iTopPercent * iLatitudeRange / 100;
    const int iBottomValue = iBottomMapLatitude + iBottomPercent * iLatitudeRange / 100;
    const int iTopAbsLatitude = iTopValue < 0 ? -iTopValue : iTopValue;
    const int iBottomAbsLatitude = iBottomValue < 0 ? -iBottomValue : iBottomValue;
    if (piTopLatitude) *piTopLatitude = iTopAbsLatitude;
    if (piBottomLatitude) *piBottomLatitude = iBottomAbsLatitude;
}

// Linux XP2 RVA 0x2d044f0
int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return top <= bottom ? bottom : top;
}

// Linux XP2 RVA 0x2d04510
int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(bottom, top);
}

} // namespace GameCore::Map::Territory
