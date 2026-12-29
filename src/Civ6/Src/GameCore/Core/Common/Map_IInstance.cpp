#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include <cstdlib>
#include <algorithm>
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a44690
int IInstance::GetMaxPlotDistance() const {
    const auto x = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto y = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    if (GetPlotDistance(0, 0, x, y) < 1) return 1;
    const auto maxX = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto maxY = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    return GetPlotDistance(0, 0, maxX, maxY);
}

// Linux XP2 RVA 0x2a459a0
::Data::TypedVariantManager * IInstance::GetPropertyValueManager() const {
    return &Data::TypedVariantManager::GetDefault();
}

// Linux XP2 RVA 0x2a44360
IInstance::IInstance(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kConstants = {0, 0, 0, 90, -90, static_cast<GameCore::MapSizeTypes>(-1), false, false};
}

// Linux XP2 RVA 0x2a44400
uint IInstance::RegisterComponent(const char * pszComponentName, GameCore::Map::CreateComponentFunc kFunc) {
    if (pszComponentName) {
        const uint uiComponentID = GameCore::Utilities::MakeHash(pszComponentName);
        uint uiIndex = 0;
        auto itr = m_kComponentRegistry.begin();
        for (; itr != m_kComponentRegistry.end(); ++itr, ++uiIndex) {
            if (itr->m_uiID == uiComponentID) break;
        }

        if (itr != m_kComponentRegistry.end()) {
            itr->m_uiID = uiComponentID;
            itr->m_szID = pszComponentName;
            itr->m_kCreator = kFunc;
            return uiIndex;
        }

        ComponentEntry kEntry;
        kEntry.m_uiID = uiComponentID;
        kEntry.m_szID = pszComponentName;
        kEntry.m_kCreator = kFunc;
        uiIndex = static_cast<uint>(m_kComponentRegistry.size());
        m_kComponentRegistry.push_back(std::move(kEntry));
        return uiIndex;
    }
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2a44520
void IInstance::CreateComponents() {
    for (const auto & entry : m_kComponentRegistry) {
        AddComponent(entry.m_kCreator(this), entry.m_szID.c_str());
    }
}

// Linux XP2 RVA 0x2a44590
void IInstance::InitializeComponents() {
    uint index = 0;
    while (index < GetComponentCount()) {
        auto * component = EditComponentByIndex(index);
        component->Initialize(this);
        ++index;
    }
}

// Linux XP2 RVA 0x2a445e0
void IInstance::UninitializeComponents() {
    uint count = GetComponentCount();
    while (count != 0) {
        --count;
        auto * component = EditComponentByIndex(count);
        component->Uninitialize();
    }
}

// Linux XP2 RVA 0x2a44630
bool IInstance::ReadComponents(::Serialization::IStream & loadFrom) {
    CoreComponentContainerReader<GameCore::Map::IInstance, 1u, 256u> reader(this);
    return reader.ReadComponents(loadFrom);
}

// Linux XP2 RVA 0x2a44660
bool IInstance::WriteComponents(::Serialization::OStream & saveTo) const {
    CoreComponentContainerWriter<GameCore::Map::IInstance, 1u, 256u> writer(this);
    return writer.WriteComponents(saveTo);
}

// Linux XP2 RVA 0x2a44760
int IInstance::GetPlotLatitude(int iX, int iY) const {
    int latitudePercent;
    if (!IsWrapX() && IsWrapY()) {
        latitudePercent = iX * 100 / GetGridWidth();
    } else {
        latitudePercent = iY * 100 / GetGridHeight();
    }
    return (GetTopLatitude() - GetBottomLatitude()) * latitudePercent / 100 + GetBottomLatitude();
}

// Linux XP2 RVA 0x2a447f0
void IInstance::IterateNeighbors(int iX, int iY, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    // Linux XP2 RVA 0x2a459e0
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateNeighborhood(center, iRange, visit);
}

// Linux XP2 RVA 0x2a449e0
void IInstance::IterateNeighbors(const GameCore::PlotCoord & kLocation, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateNeighbors(kLocation.x, kLocation.y, iRange, FUNC);
}

// Linux XP2 RVA 0x2a44a50
void IInstance::IterateNeighbors(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                                 std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateNeighbors(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

} // namespace GameCore::Map

namespace Hex {

// Linux XP2 RVA 0x2a44b30
template<class Visitor>
void EnumerateRing(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {1, 2, 0, 4, 5, 3};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS[side] * static_cast<int>(radius);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            visit(corner + HEXVec_i::TRANSLATIONS[aIndex[side]] * static_cast<int>(step));
        }
    }
}

// Linux XP2 RVA 0x2a44de0
template<class Visitor>
void EnumerateRingClockwise(const HEXVec_i & center, unsigned radius, Visitor & visit) {
    static const int aIndex[6] = {2, 3, 4, 5, 0, 1};
    if (!radius) {
        visit(center);
        return;
    }
    for (unsigned side = 0; side < 6; ++side) {
        const HEXVec_i corner = center + HEXVec_i::TRANSLATIONS_CLOCKWISE[side] * static_cast<int>(radius);
        visit(corner);
        for (unsigned step = 1; step < radius; ++step) {
            visit(corner + HEXVec_i::TRANSLATIONS_CLOCKWISE[aIndex[side]] * static_cast<int>(step));
        }
    }
}

} // namespace Hex

namespace GameCore::Map {

// Linux XP2 RVA 0x2a44ad0
void IInstance::IterateRing(int iX, int iY, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    // Linux XP2 RVA 0x2a45a40
    // Linux XP2 RVA 0x2a45aa0
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateRing(center, iRange, visit);
}

// Linux XP2 RVA 0x2a44c90
void IInstance::IterateRing(const GameCore::PlotCoord & kLocation, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRing(kLocation.x, kLocation.y, iRange, FUNC);
}

// Linux XP2 RVA 0x2a44d00
void IInstance::IterateRing(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                            std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRing(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

// Linux XP2 RVA 0x2a44d80
void IInstance::IterateRingClockwise(int iX, int iY, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    const HEXVec_i center(GameCore::Map::Hexspace::PlotXToX(iX, iY), iY);
    auto visit = [this, &FUNC](const HEXVec_i & hex) {
        const GameCore::PlotCoord location(GameCore::Map::Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        const auto * plot = GetPlot(location);
        if (plot) FUNC(plot);
    };
    ::Hex::EnumerateRingClockwise(center, iRange, visit);
}

// Linux XP2 RVA 0x2a44fb0
void IInstance::IterateRingClockwise(const GameCore::Map::Plot::Instance * pPlot, uint iRange,
                                     std::function<void (const GameCore::Map::Plot::Instance *)> FUNC) const {
    IterateRingClockwise(pPlot->GetX(), pPlot->GetY(), iRange, FUNC);
}

// Linux XP2 RVA 0x2a45030
void IInstance::IterateEdgeNeighbors(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    const auto * plot = GetPlot(kLocation);
    if (plot) IterateEdgeNeighbors(plot, eEdge, FUNC);
}

// Linux XP2 RVA 0x2a450a0
void IInstance::IterateEdgeNeighbors(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *, GameCore::DirectionTypes,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    const auto location = pPlot->GetLocation();
    switch (eEdge) {
    case GameCore::DirectionTypes::DIRECTION_EAST: {
        const auto * east = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_EAST);
        const auto * northeast = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (northeast) FUNC(northeast, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::NORTHEAST);
        if (east) FUNC(east, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::SOUTHEAST);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::SOUTHWEST);
        if (northeast) FUNC(northeast, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::NORTHWEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHEAST: {
        const auto * east = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_EAST);
        const auto * southwest = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::NORTH);
        if (east) FUNC(east, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::EAST);
        if (southwest) FUNC(southwest, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::SOUTH);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHWEST, GameCore::Map::EdgeNeighborDir::WEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHWEST: {
        const auto * west = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_WEST);
        const auto * southwest = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        if (west) FUNC(west, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::NORTH);
        FUNC(pPlot, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::EAST);
        if (southwest) FUNC(southwest, GameCore::DirectionTypes::DIRECTION_EAST, GameCore::Map::EdgeNeighborDir::SOUTH);
        if (west) FUNC(west, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, GameCore::Map::EdgeNeighborDir::WEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_WEST: {
        const auto * other = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_WEST);
        if (other) IterateEdgeNeighbors(other, GameCore::DirectionTypes::DIRECTION_EAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHWEST: {
        const auto * other = GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHWEST);
        if (other) IterateEdgeNeighbors(other, GameCore::DirectionTypes::DIRECTION_SOUTHEAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHEAST: {
        if (GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHEAST)) IterateEdgeNeighbors(GetAdjacentPlot(location, GameCore::DirectionTypes::DIRECTION_NORTHEAST), GameCore::DirectionTypes::DIRECTION_SOUTHWEST, FUNC);
        return;
    }
    default:
        return;
    }
}

// Linux XP2 RVA 0x2a453a0
void IInstance::IterateEdgeEndpoints(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    switch (eEdge) {
    case GameCore::DirectionTypes::DIRECTION_WEST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_WEST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_EAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHWEST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHWEST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_SOUTHEAST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_NORTHEAST: {
        const auto * other = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (other) IterateEdgeEndpoints(other->GetLocation(), GameCore::DirectionTypes::DIRECTION_SOUTHWEST, FUNC);
        return;
    }
    case GameCore::DirectionTypes::DIRECTION_EAST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_NORTHEAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::NORTH);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHEAST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::SOUTH);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHEAST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_EAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::NORTHEAST);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHWEST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::SOUTHWEST);
        break;
    }
    case GameCore::DirectionTypes::DIRECTION_SOUTHWEST: {
        const auto * firstPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_SOUTHEAST);
        if (firstPlot) FUNC(firstPlot, GameCore::Map::EdgeNeighborDir::SOUTHEAST);
        const auto * secondPlot = GetAdjacentPlot(kLocation, GameCore::DirectionTypes::DIRECTION_WEST);
        if (secondPlot) FUNC(secondPlot, GameCore::Map::EdgeNeighborDir::NORTHWEST);
        break;
    }
    default:
        return;
    }
}

// Linux XP2 RVA 0x2a455f0
void IInstance::IterateEdgeEndpoints(const GameCore::Map::Plot::Instance * pPlot, GameCore::DirectionTypes eEdge,
                                     std::function<void (const GameCore::Map::Plot::Instance *,
                                                         GameCore::Map::EdgeNeighborDir)> FUNC) const {
    if (pPlot) IterateEdgeEndpoints(pPlot->GetLocation(), eEdge, FUNC);
}

// Linux XP2 RVA 0x2a45670
bool IInstance::FindWater(GameCore::Map::Plot::Instance * pPlot, int iRange, bool bFreshWater) const {
    const int first = -iRange;
    if (bFreshWater) {
        if (iRange < first) return false;
        for (int dx = first; dx <= iRange; ++dx) {
            for (int dy = first; dy <= iRange; ++dy) {
                const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
                if (plot && plot->IsFreshWater() && !plot->IsNaturalWonder()) return true;
            }
        }
    } else {
        if (first > iRange) return false;
        for (int dx = first; dx <= iRange; ++dx) {
            for (int dy = first; dy <= iRange; ++dy) {
                const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
                if (plot && plot->IsWater()) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a457a0
bool IInstance::FindSecondContinent(GameCore::Map::Plot::Instance * pPlot, int iRange) const {
    const auto continent = pPlot->GetContinentType();
    if (pPlot->IsWater() || continent == GameCore::ContinentTypes::NO_CONTINENT) return false;
    const int first = -iRange;
    if (first > iRange) return false;
    for (int dx = first; dx <= iRange; ++dx) {
        for (int dy = first; dy <= iRange; ++dy) {
            const auto * plot = GetPlotFromDeltaWithRangeCheck(pPlot->GetLocation(), dx, dy, iRange);
            if (plot && !plot->IsWater() && plot->GetContinentType() != continent) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a458f0
bool IInstance::IsNearContinent(const GameCore::Map::Plot::Instance * pkPlot,
                                GameCore::ContinentTypes eContinent, int iRange) const {
    const int first = -iRange;
    if (first > iRange) return false;
    for (int dx = first; dx <= iRange; ++dx) {
        for (int dy = first; dy <= iRange; ++dy) {
            const auto * plot = GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), dx, dy, iRange);
            if (plot && plot->GetContinentType() == eContinent) return true;
        }
    }
    return false;
}

IInstance::~IInstance() {
}
}

namespace GameCore::Map {

const GameCore::Map::Plot::Instance * IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return nullptr;
    return GetPlotFromDelta(kLoc, iDX, iDY);
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2a44510
void GameCore::Map::IInstance::RegisterComponents() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a45890
bool IInstance::AreSameArea(const GameCore::PlotCoord & coord1, const GameCore::PlotCoord & coord2) const {
    const auto * first = GetPlot(coord1);
    const auto * second = GetPlot(coord2);
    const auto * firstArea = first->GetArea();
    const auto * secondArea = second->GetArea();
    return firstArea->GetID() == secondArea->GetID();
}

} // namespace GameCore::Map
