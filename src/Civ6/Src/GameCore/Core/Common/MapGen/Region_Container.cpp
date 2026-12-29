#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.auto.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d09830
OStream& operator<<(OStream& stream, const GameCore::Map::Region::Container& value) {
    stream << CurrentVersion;
    stream << value.m_regions;
    stream << value.m_chokepoints;
    return stream;
}

// Linux XP2 RVA 0x2d09870
IStream& operator>>(IStream& stream, GameCore::Map::Region::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_regions;
    stream >> value.m_chokepoints;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridIndex.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d09b10
const GameCore::Map::Region::Instance * Region::Container::Get(int id) const {
    return m_regions.Find(id);
}

// Linux XP2 RVA 0x2d09b70
const GameCore::Map::Region::Chokepoint * Region::Container::GetChokepoint(int id) const {
    return m_chokepoints.Find(id);
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d098b0
Container::Container(Map::Instance* map) : m_map(map) {
    Initialize();
}

// Linux XP2 RVA 0x2d09940
void Container::Uninitialize() {
    for (auto& region : m_regions) region.Uninitialize();
    for (auto& point : m_chokepoints) point.Uninitialize();
    Clear();
}

// Linux XP2 RVA 0x2d09a30
void Container::Clear() {
    m_regions.Clear();
    m_chokepoints.Clear();
}

// Linux XP2 RVA 0x2d09b30
GameCore::Map::Region::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_regions.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2d09b90
GameCore::Map::Region::Chokepoint * Container::AddChokepoint() {
    Chokepoint* entry = nullptr;
    const auto id = m_chokepoints.Add(&entry);
    entry->SetID(id);
    return entry;
}

Container::~Container() = default;
}

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Map::Feature::ExtraYield&);
IStream& operator>>(IStream&, GameCore::Map::Feature::ExtraYield&);
IStream& operator>>(IStream&, GameCore::Map::Feature::FeatureYields&);
OStream& operator<<(OStream&, const GameCore::Map::Area::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Area::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Continent::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Continent::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Feature::Eruption&);
IStream& operator>>(IStream&, GameCore::Map::Feature::Eruption&);
OStream& operator<<(OStream&, const GameCore::Map::FeatureLayout&);
IStream& operator>>(IStream&, GameCore::Map::FeatureLayout&);
OStream& operator<<(OStream&, const GameCore::Map::Landmass::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Landmass::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Chokepoint&);
IStream& operator>>(IStream&, GameCore::Map::Region::Chokepoint&);
OStream& operator<<(OStream&, const GameCore::Map::Region::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Region::Instance&);
OStream& operator<<(OStream&, const GameCore::Map::River::Flood&);
IStream& operator>>(IStream&, GameCore::Map::River::Flood&);
OStream& operator<<(OStream&, const GameCore::Map::Territory::Instance&);
IStream& operator>>(IStream&, GameCore::Map::Territory::Instance&);
} // namespace Serialization

// Linux XP2 RVA 0x2ced2c0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Area::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2a49600
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Continent::Instance>(Serialization::OStream&, eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator> const&);
// Linux XP2 RVA 0x2dd8780
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Feature::Eruption>(Serialization::OStream&, eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator> const&);
// Linux XP2 RVA 0x2a43300
template Serialization::OStream& Serialization::operator<< <GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u> const&);
// Linux XP2 RVA 0x2cef6c0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Landmass::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2d09d50
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Region::Chokepoint, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u> const&);
// Linux XP2 RVA 0x2d09bd0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Region::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2de97f0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::River::Flood>(Serialization::OStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator> const&);
// Linux XP2 RVA 0x2d1fcf0
template Serialization::OStream& Serialization::operator<< <GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::OStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u> const&);
// Linux XP2 RVA 0x2ced440
template Serialization::IStream& Serialization::operator>><GameCore::Map::Area::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2a49680
template Serialization::IStream& Serialization::operator>><GameCore::Map::Continent::Instance>(Serialization::IStream&, eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>&);
// Linux XP2 RVA 0x2dd87e0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::Eruption>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>&);
// Linux XP2 RVA 0x2a43480
template Serialization::IStream& Serialization::operator>><GameCore::Map::FeatureLayout, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::FeatureLayout, 8u, 16u>&);
// Linux XP2 RVA 0x2cef840
template Serialization::IStream& Serialization::operator>><GameCore::Map::Landmass::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Landmass::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2d0a060
template Serialization::IStream& Serialization::operator>><GameCore::Map::Region::Chokepoint, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u>&);
// Linux XP2 RVA 0x2d09ed0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Region::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2de98b0
template Serialization::IStream& Serialization::operator>><GameCore::Map::River::Flood>(Serialization::IStream&, eastl::vector<GameCore::Map::River::Flood, eastl::allocator>&);
// Linux XP2 RVA 0x2d1fb50
template Serialization::IStream& Serialization::operator>><GameCore::Map::Territory::Instance, 8u, 16u>(Serialization::IStream&, RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>&);
// Linux XP2 RVA 0x2dd8ee0
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::FeatureYields>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>&);
// Linux XP2 RVA 0x2dd8740
template Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::ExtraYield>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>&);
// Linux XP2 RVA 0x2d02f50
template Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2d03010
template Serialization::IStream& Serialization::operator>><GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >&);
// Linux XP2 RVA 0x2d02fb0
template Serialization::OStream& Serialization::operator<< <unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >(Serialization::OStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2d03020
template Serialization::IStream& Serialization::operator>><unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >&);

namespace GameCore::Map {

// Linux XP2 RVA 0x2d09910
void Region::Container::Initialize() {
    m_regions.Reserve(16);
}

} // namespace GameCore::Map

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d09a50
int Container::GetCountOfSize(int iPlotCount, bool bSkipCheckpoints) const {
    int count = 0;
    for (auto region : m_regions)
        if (region.GetPlotCount() >= iPlotCount) ++count;
    return count;
}

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d09b60
void Region::Container::Remove(int id) {
    m_regions.Remove(id);
}

// Linux XP2 RVA 0x2d09bc0
void Region::Container::RemoveChokepoint(int id) {
    m_chokepoints.Remove(id);
}

} // namespace GameCore::Map
