#include <utility>

#include <EASTL/fixed_vector.h>

#include <EASTL/vector.h>

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildQueue.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityBuildings.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include <EASTL/set.h>

namespace Serialization {

static const int CoastalLowland_CurrentVersion = 9;

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

namespace GameCore::Map::Terrain {

static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator> & list, int type);

static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator> & list, int type);

} // namespace GameCore::Map::Terrain

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

namespace Serialization {

// Linux XP2 RVA 0x2ded470
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::CoastalLowland& value) {
    stream << CoastalLowland_CurrentVersion;
    stream << value.m_eLowland;
    stream << value.m_iPlotIndex;
    stream << value.m_eStartingTerrain;
    stream << value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverNWFlowDirection;
    stream << value.m_kStartingRiverInfo.m_eRiverNEFlowDirection;
    stream << value.m_kStartingRiverInfo.m_iRiverCrossingCount;
    stream << value.m_kStartingRiverInfo.m_cRiverCrossing;
    stream << value.m_kStartingRiverInfo.m_bWOfRiver;
    stream << value.m_kStartingRiverInfo.m_bNWOfRiver;
    stream << value.m_kStartingRiverInfo.m_bNEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bSEOfRiver;
    stream << value.m_kStartingRiverInfo.m_bSWOfRiver;
    stream << value.m_bFlooded;
    stream << value.m_bSubmerged;
    stream << value.m_bProtected;
    return stream;
}

// Linux XP2 RVA 0x2ded590
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::CoastalLowland& value) {
    int version;
    stream >> version;
    if (version > 6)
        stream >> value.m_eLowland;
    else
        EnumFromStream(stream, value.m_eLowland);

    stream >> value.m_iPlotIndex;
    ReadVersioned(stream, value.m_eStartingTerrain, version, 6, static_cast<GameCore::TerrainTypes>(-1));

    if (version == 8) {
        stream >> value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
        value.m_kStartingRiverInfo.m_eRiverWFlowDirection = -1;
        value.m_kStartingRiverInfo.m_eRiverNWFlowDirection = -1;
        value.m_kStartingRiverInfo.m_eRiverNEFlowDirection = -1;
        stream >> value.m_kStartingRiverInfo.m_iRiverCrossingCount;
        stream >> value.m_kStartingRiverInfo.m_cRiverCrossing;
        stream >> value.m_kStartingRiverInfo.m_bNEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNWOfRiver;
        value.m_kStartingRiverInfo.m_bEOfRiver = false;
        value.m_kStartingRiverInfo.m_bSEOfRiver = false;
        value.m_kStartingRiverInfo.m_bSWOfRiver = false;
    }
    if (version >= 9) {
        stream >> value.m_kStartingRiverInfo.m_eRiverEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverSWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverNWFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_eRiverNEFlowDirection;
        stream >> value.m_kStartingRiverInfo.m_iRiverCrossingCount;
        stream >> value.m_kStartingRiverInfo.m_cRiverCrossing;
        stream >> value.m_kStartingRiverInfo.m_bWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNWOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bNEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bSEOfRiver;
        stream >> value.m_kStartingRiverInfo.m_bSWOfRiver;
    }

    ReadVersioned(stream, value.m_bFlooded, version, 3, false);
    ReadVersioned(stream, value.m_bSubmerged, version, 3, false);
    ReadVersioned(stream, value.m_bProtected, version, 4, false);
    return stream;
}

static const int Desert_CurrentVersion = 6;

// Linux XP2 RVA 0x2ded7c0
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::Desert& value) {
    stream << Desert_CurrentVersion;
    stream << value.m_eDesert;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded820
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::Desert& value) {
    int version;
    stream >> version;
    if (version > 5)
        stream >> value.m_eDesert;
    else
        EnumFromStream(stream, value.m_eDesert);
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

static const int MountainRange_CurrentVersion = 6;

// Linux XP2 RVA 0x2ded890
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::MountainRange& value) {
    stream << MountainRange_CurrentVersion;
    stream << value.m_eMountainRange;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded8f0
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::MountainRange& value) {
    int version;
    stream >> version;
    if (version > 5)
        stream >> value.m_eMountainRange;
    else
        EnumFromStream(stream, value.m_eMountainRange);
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

static const int NamedTerritory_CurrentVersion = 1;

// Linux XP2 RVA 0x2ded960
OStream& operator<<(OStream& stream, const GameCore::Map::Terrain::NamedTerritory& value) {
    stream << NamedTerritory_CurrentVersion;
    stream << value.m_eNamedTerritory;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTerritory;
    stream << value.m_szCustomName;
    return stream;
}

// Linux XP2 RVA 0x2ded9c0
IStream& operator>>(IStream& stream, GameCore::Map::Terrain::NamedTerritory& value) {
    int version;
    stream >> version;
    stream >> value.m_eNamedTerritory;
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTerritory;
    stream >> value.m_szCustomName;
    return stream;
}

} // namespace Serialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2deda20
const GameCore::Map::Terrain::Manager & Terrain::Manager::Get() {
    return *static_cast<const Terrain::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2deda80
GameCore::Map::Terrain::Manager & Terrain::Manager::Edit() {
    return *static_cast<Terrain::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dedae0
void Terrain::Manager::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * parent) {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\XP2\XP2_Map_Terrain_Manager.cpp)", "Shared/XP2/XP2_Map_Terrain_Manager.cpp"),
        280, 0x33, 0) Manager(parent);
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x2dedbd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent)
    : m_pkParent(parent) {
    Initialize();
}

// Linux XP2 RVA 0x2dedcd0
CoastalLowlandDataModel::CoastalLowlandDataModel(ParentType* parent, FAutoArchive& archive)
    : m_pkParent(parent),
      m_aCoastalLowlands(AutoVariableString("m_aCoastalLowlands"), archive) {
    Initialize();
}

// Linux XP2 RVA 0x2dedd70
const CoastalLowland * CoastalLowlandDataModel::GetCoastalLowLand(int iPlotIndex) const {
    for (auto& plot : m_aCoastalLowlands.get())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2deddc0
CoastalLowlandTypes CoastalLowlandDataModel::GetCoastalLowlandType(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    return plot ? plot->m_eLowland : static_cast<CoastalLowlandTypes>(-1);
}

// Linux XP2 RVA 0x2dedde0
bool CoastalLowlandDataModel::IsFlooded(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bFlooded;
    return false;
}

// Linux XP2 RVA 0x2dede00
bool CoastalLowlandDataModel::IsSubmerged(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bSubmerged;
    return false;
}

// Linux XP2 RVA 0x2dede20
bool CoastalLowlandDataModel::IsProtected(int iPlotIndex) const {
    const auto* plot = GetCoastalLowLand(iPlotIndex);
    if (plot) return plot->m_bProtected;
    return false;
}

// Linux XP2 RVA 0x2dede40
void CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>& plots,
                                                 const GameCore::Player::CityID& cityID,
                                                 GameCore::CoastalLowlandTypes lowlandType) const {
    plots.clear();
    if (!HasFloodProtection(cityID, nullptr, nullptr)) return;

    const auto& parent = GetParent();
    for (const auto& lowland : m_aCoastalLowlands.get()) {
        if (static_cast<int>(lowlandType) != -1 && lowland.m_eLowland != lowlandType) continue;
        const auto* plot = parent.GetPlotUnchecked(lowland.m_iPlotIndex);
        if (plot->GetCityAttributes().GetOwningCity() == cityID)
            plots.push_back(lowland.m_iPlotIndex);
    }
}

// Linux XP2 RVA 0x2dedf30
bool CoastalLowlandDataModel::HasFloodProtection(const GameCore::Player::CityID& cityID,
                                                  GameCore::BuildingTypes* protectingBuilding,
                                                  int* progress) const {
    auto city = GameCore::City::CManager::GetCity(GetParent(), cityID);
    if (city) {
        std::unique_ptr<const GameCore::Interfaces::ICityBuildings1> buildings(city->GetBuildings());
        std::unique_ptr<const GameCore::Interfaces::ICityBuildQueue1> queue(city->GetBuildQueue());
        GameCore::BuildingTypes bestBuilding = GameCore::BuildingTypes(-1);
        int bestProgress = 0;

        for (const auto building : m_aFloodProtectionBuildingTypes) {
            if (buildings->HasBuilding(building)) {
                if (protectingBuilding) *protectingBuilding = building;
                if (progress) *progress = 100;
                return true;
            }

            if (!queue->HasBeenPlaced(building)) continue;
            const int currentProgress = queue->GetProgress(building);
            if (bestBuilding == GameCore::BuildingTypes(-1) || currentProgress > bestProgress) {
                bestBuilding = building;
                bestProgress = currentProgress;
            }
        }

        if (progress) {
            if (protectingBuilding) *protectingBuilding = bestBuilding;
            *progress = bestProgress;
            return bestBuilding != GameCore::BuildingTypes(-1);
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2dee130
bool CoastalLowlandDataModel::HasFloodProtectionAt(const GameCore::Player::CityID& cityID,
                                                    const GameCore::PlotCoord& location,
                                                    GameCore::BuildingTypes* protectingBuilding,
                                                    int* progress) const {
    const auto * const pkLowland = GetCoastalLowLand(GameCore::Map::GetInstance().GetPlotIndex(location));
    if (pkLowland && !pkLowland->m_bSubmerged && HasFloodProtection(cityID, protectingBuilding, progress)) {
        const auto * pkPlot = GetParent().GetPlot(location);
        if (pkPlot) {
            return pkPlot->GetCityAttributes().GetOwningCity() == cityID;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dee1e0
void CoastalLowlandDataModel::EnumerateCityCoastalLowlands(
    const GameCore::Player::CityID& cityID, CityLowlandsEnumerator enumerator) const {
    if (GameCore::City::CManager::GetCity(cityID)) {
        const auto& parent = GetParent();
        for (const auto& lowland : m_aCoastalLowlands.get()) {
            const auto* plot = parent.GetPlotUnchecked(lowland.m_iPlotIndex);
            if (plot->GetCityAttributes().GetOwningCity() == cityID)
                enumerator(parent.GetPlotXY(lowland.m_iPlotIndex));
        }
    }
}

// Linux XP2 RVA 0x2dedc20
void CoastalLowlandDataModel::Initialize() {
    const auto& definitions = GameCore::Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i) {
        const auto* building = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint32_t>(i));
        if (!building) continue;

        const auto* xp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(building->GetBuildingTypeHash());
        if (xp2 && xp2->IsBlocksCoastalFlooding()) {
            BuildingTypes buildingType = static_cast<BuildingTypes>(i);
            m_aFloodProtectionBuildingTypes.push_back(std::move(buildingType));
        }
    }
}

// Linux XP2 RVA 0x2dee2b0
void CoastalLowlandDataHandler::AddCoastalLowland(int iPlotIndex, GameCore::CoastalLowlandTypes eLowlandType) {
    const auto iLowlandIndex = GameCore::Types::GetIndex(eLowlandType);
    if (iLowlandIndex == GameCore::CoastalLowlandTypes(-1)) {
        auto& aCoastalLowlands = m_aCoastalLowlands.edit();
        auto* itr = aCoastalLowlands.begin();
        for (; itr != aCoastalLowlands.end(); ++itr) {
            if (itr->m_iPlotIndex == iPlotIndex) {
                aCoastalLowlands.erase(itr);
                if (!GameCore::Context::Globals::IsGenerating()) {
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0xb3269430, 0xd1bb3ea),
                        GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
                        GameCore::Reporting::Value(0xb7da8da, static_cast<int>(iLowlandIndex)),
                        GameCore::Reporting::Value(0xbcf3a3cb, true));
                }
                return;
            }
        }
        return;
    } else {
        bool bAdded = false;
        CoastalLowland* pkEntry = EditCoastalLowLand(iPlotIndex);
        if (pkEntry) {
            if (pkEntry->m_eLowland == iLowlandIndex) return;
            pkEntry->m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
        } else {
            const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
            CoastalLowland kLowlandTile;
            kLowlandTile.m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
            kLowlandTile.m_iPlotIndex = iPlotIndex;
            kLowlandTile.m_eStartingTerrain = pkPlot ? pkPlot->GetTerrainType() : GameCore::TerrainTypes(-1);
            if (pkPlot) {
                pkPlot->GetRiverInfo(&kLowlandTile.m_kStartingRiverInfo);
#ifdef _MSC_VER
            }
            {
#endif
                const GameCore::PlotCoord kCoord = pkPlot->GetLocation();
                const GameCore::Map::Plot::Instance* pkWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(4));
                const GameCore::Map::Plot::Instance* pkNWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(5));
                const GameCore::Map::Plot::Instance* pkNEPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(0));
                if (pkWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bEOfRiver = pkWPlot->IsWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bEOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverWFlowDirection = static_cast<char>(pkWPlot->GetRiverEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x10;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bSEOfRiver = pkNWPlot->IsNWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bSEOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverNWFlowDirection = static_cast<char>(pkNWPlot->GetRiverSEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x20;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNEPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bSWOfRiver = pkNEPlot->IsNEOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bSWOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverNEFlowDirection = static_cast<char>(pkNEPlot->GetRiverSWFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x1;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
            }
            kLowlandTile.m_bFlooded = false;
            kLowlandTile.m_bSubmerged = false;
            kLowlandTile.m_bProtected = false;
            m_aCoastalLowlands.edit().push_back(kLowlandTile);
            bAdded = true;
        }
        if (!GameCore::Context::Globals::IsGenerating()) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xb3269430, 0xd1bb3ea),
                GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
                GameCore::Reporting::Value(0xb7da8da, static_cast<int>(iLowlandIndex)),
                GameCore::Reporting::Value(0x6e05ff7, bAdded));
        }
    }
}

// Linux XP2 RVA 0x2dee610
CoastalLowland * CoastalLowlandDataHandler::EditCoastalLowLand(int iPlotIndex) {
    for (auto& plot : m_aCoastalLowlands.edit())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2dee660
void CoastalLowlandDataHandler::SetFlooded(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bFlooded == bNewValue) return;
    pkTile->m_bFlooded = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0x1c8fa8d7),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesFlooded(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee7f0
void CoastalLowlandDataHandler::SetSubmerged(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bSubmerged == bNewValue) return;
    pkTile->m_bSubmerged = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0x9fa0d089),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesSubmerged(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee980
void CoastalLowlandDataHandler::SetProtected(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bProtected == bNewValue) return;
    pkTile->m_bProtected = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc5eac6e, 0xc86a06f6),
            GameCore::Reporting::Value(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex)),
            GameCore::Reporting::Value(0x15808e44, bNewValue),
            GameCore::Reporting::Value(0xf36f4928, static_cast<int>(GetParent().GetPlayerVisibility()
                .GetVisibility(GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2deead0
void CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    struct BestPlotEntry {
        enum class ScoreValues : uint { NONE, REVEALED, VISIBLE, OWNED, BEST = OWNED };
        bool bIsOwnedByPlayer;
        int iIndex;
        ScoreValues eScore;
        // Linux XP2 RVA 0x2df1630
        BestPlotEntry() : iIndex(-1), eScore(ScoreValues::NONE) {}
    };

    const GameCore::Map::Instance& kMap = GetParent();
    using CityIDSet = eastl::set<GameCore::Player::CityID>;
    CityIDSet kMitigatingCities;
    eastl::vector<BestPlotEntry> aBestTargetPlots;
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    aBestTargetPlots.resize(kPlayerManager.GetAliveMajorsCount());
    bool bSomethingFlooded = false;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland == eLowlandType && !GetParent().GetPlot(kTile.m_iPlotIndex)->IsCity()) {
            bool bMitigated = false;
            GameCore::Player::CityID kCityID =
                kMap.GetPlotUnchecked(kTile.m_iPlotIndex)->GetCityAttributes().GetOwningCity();
            if (kCityID.IsValid()) {
                if (kMitigatingCities.find(kCityID) == kMitigatingCities.end()) {
                    if (HasFloodProtection(kCityID, nullptr, nullptr)) {
                        kMitigatingCities.insert(
                            static_cast<const GameCore::Player::CityID&>(kCityID));
                        bMitigated = true;
                    }
                } else {
                    bMitigated = true;
                }
            }
            if (bMitigated) continue;
            FloodTile(kTile.m_iPlotIndex);
            bSomethingFlooded = true;
            uint uiPlayerIndex = 0;
            for (const GameCore::PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
                BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
                if (kEntry.eScore != BestPlotEntry::ScoreValues::BEST) {
                    GameCore::RevealedState ePlotRevealedState = kMap.GetPlayerVisibility(ePlayer).GetRevealedState(kTile.m_iPlotIndex);
                    BestPlotEntry::ScoreValues eScore = BestPlotEntry::ScoreValues::NONE;
                    switch (ePlotRevealedState) {
                    case GameCore::RevealedState::REVEALED_VISIBLE: {
                        const auto* const pkPlot = kMap.GetPlot(kTile.m_iPlotIndex);
                        if (pkPlot && pkPlot->GetOwner() == ePlayer) eScore = BestPlotEntry::ScoreValues::OWNED;
                        break;
                    }
                    case GameCore::RevealedState::REVEALED_INVISIBLE:
                        eScore = BestPlotEntry::ScoreValues::REVEALED;
                        break;
                    default:
                        break;
                    }
                    if (eScore > kEntry.eScore) {
                        kEntry.eScore = eScore;
                        kEntry.iIndex = kTile.m_iPlotIndex;
                    }
                }
            }
        }
    }

    GameCore::Game::Instance& kGame = GameCore::Game::GetInstance();
    if (kMitigatingCities.size() > 0) {
        for (GameCore::Player::CityID kCityID : kMitigatingCities) {
            kGame.GetSignals().OnCoastalFloodMitigated.Dispatch(kCityID, eLowlandType);
            GameCore::Reporting::Event::Send(0xe55646ce, kCityID);
        }
    }
    if (bSomethingFlooded) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>& pCoastalLowlands =
            GameCore::Definitions::GetCoastalLowlandDefinitions();
        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_FLOODED_MESSAGE"));
        szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_FLOODED_SUMMARY"));
        const GameCore::Definition::CoastalLowland* pkLowland = pCoastalLowlands.Find(static_cast<unsigned int>(eLowlandType));
        szSummary << pkLowland->GetName();
        if (eEvent != GameCore::RandomEventTypes(-1)) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>& pRandomEvents =
                GameCore::Definitions::GetRandomEventDefinitions();
            const GameCore::Definition::RandomEvent* const pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
            if (pkEvent && pkEvent->GetLongDescription()) {
                Localization::String szTemp(szSummary);
                szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
                szSummary << szTemp.toUTF8();
                szSummary << pkEvent->GetLongDescription();
            }
        }
        uint uiPlayerIndex = 0;
        for (const GameCore::PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
            BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
            if (kEntry.eScore != BestPlotEntry::ScoreValues::NONE) {
                GameCore::PlotCoord kLocation = kMap.GetPlotXY(kEntry.iIndex);
                const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
                if (!playerVisibility.IsVisible(kLocation)) kLocation.SetInvalid();
                GameCore::Reporting::Notification::Send(ePlayer, 0x604d1396,
                                                        kLocation, szMessage, szSummary);
                GameCore::Reporting::Event::Send(0xb67b6b53, static_cast<int>(ePlayer));
            }
        }
        int gameTurn = kGame.GetCurrentGameTurn();
        GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
        if (log) {
            String::Basic logMessage;
            logMessage.Reserve(0x80);
            logMessage.Format("%d, COASTAL LOWLAND, FLOODED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
            log->Message(logMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x2def3f0
void CoastalLowlandDataHandler::SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    int iSubmergedIndex = -1;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland != eLowlandType) continue;
        if (GetParent().GetPlot(kTile.m_iPlotIndex)->IsCity()) continue;
        const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(kTile.m_iPlotIndex);
        if (pkPlot->GetOwner() != GameCore::PlayerTypes(-1)) {
            GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            if (HasFloodProtection(kCityID, nullptr, nullptr)) continue;
        }
        SubmergeTile(kTile.m_iPlotIndex);
        if (iSubmergedIndex == -1) iSubmergedIndex = kTile.m_iPlotIndex;
    }
    if (iSubmergedIndex > -1) {
        GameCore::PlotCoord kLocation = GetParent().GetPlot(iSubmergedIndex)->GetLocation();
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>& pCoastalLowlands =
            GameCore::Definitions::GetCoastalLowlandDefinitions();
        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_MESSAGE"));
        szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_SUMMARY"));
        const GameCore::Definition::CoastalLowland* pkLowland = pCoastalLowlands.Find(static_cast<unsigned int>(eLowlandType));
        szSummary << pkLowland->GetName();
        if (eEvent != GameCore::RandomEventTypes(-1)) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>& pRandomEvents =
                GameCore::Definitions::GetRandomEventDefinitions();
            const GameCore::Definition::RandomEvent* const pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
            if (pkEvent && pkEvent->GetLongDescription()) {
                Localization::String szTemp(szSummary);
                szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
                szSummary << szTemp.toUTF8();
                szSummary << pkEvent->GetLongDescription();
            }
        }
        const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
        for (GameCore::Player::Instance* const & pkPlayer : kPlayerManager.GetAliveMajors()) {
            const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(pkPlayer->GetID());
            if (!playerVisibility.IsVisible(kLocation)) kLocation.SetInvalid();
            GameCore::Reporting::Notification::Send(pkPlayer->GetID(), 0x44e27fc,
                                                    kLocation, szMessage, szSummary);
        }
        int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
        if (log) {
            String::Basic logMessage;
            logMessage.Reserve(0x80);
            logMessage.Format("%d, COASTAL LOWLAND, SUBMERGED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
            log->Message(logMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x2defd80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::City::Instance * pkCity) {
    if (!pkCity) return;

    auto cityID = pkCity->GetComponentID();
    auto& lowlands = Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2df1d10
    auto visit = [&lowlands, cityID](GameCore::PlotCoord location) {
        const auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
        if (!plot || !(plot->GetCityAttributes().GetOwningCity() == cityID)) return;

        if (lowlands.IsFlooded(plot->GetIndex())) lowlands.SetFlooded(plot->GetIndex(), false);
    };
    lowlands.EnumerateCityCoastalLowlands(cityID, visit);
}

// Linux XP2 RVA 0x2defe80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    ClearCoastalFlooding(City::CManager::GetCity(kCityID));
}

// Linux XP2 RVA 0x2def300
void CoastalLowlandDataHandler::FloodTile(int iPlotIndex) {
    const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
    SetFlooded(iPlotIndex, true);
    GameCore::Game::RandomEvents& kRandEvts = GameCore::Game::RandomEvents::Edit();
    if (pkPlot->IsOwned()) {
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
            kRandEvts.PillageImprovement(iPlotIndex);
        } else if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes(-1)) {
            kRandEvts.PillageDistrict(iPlotIndex);
        }
    }
    if (pkPlot->GetRouteType() != GameCore::RouteTypes(-1)) {
        GameCore::Map::Route::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetRouteBuilder();
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        kBuilder.SetRoutePillaged(kLocation, true);
    }
}

// Linux XP2 RVA 0x2def840
void CoastalLowlandDataHandler::SubmergeTile(int iPlotIndex) {
    GameCore::Map::IInstance& kMap = EditParent();
    GameCore::Map::Plot::Instance* pkPlot = kMap.EditPlot(iPlotIndex);
    GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
    GameCore::Game::GetInstance().GetSignals().OnPlotPreSubmergedStateChanged.Dispatch(kPlotLocation, true);
    SetSubmerged(iPlotIndex, true);
    SetFlooded(iPlotIndex, false);
    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        auto& kImprovementBuilder = GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
        kImprovementBuilder.SetImprovementType(
            pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
    } else {
        GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict != GameCore::DistrictTypes(-1)) {
            eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
            GameCore::City::Instance* pkCity = GameCore::City::CManager::EditCity(
                pkPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                GameCore::District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(kPlotLocation);
                if (pkDistrict) pkCity->EditDistricts().RemoveDistrict(pkDistrict);
            }
        }
    }
    GameCore::Map::EditInstance().GetRouteBuilder().SetRouteType(pkPlot, GameCore::RouteTypes(-1), GameCore::PlayerTypes(-1));
    GameCore::Map::Route::Manager::Edit().RemoveAllPortalsAtPlot(pkPlot->GetLocation());
    for (uint uiLayer = 0; uiLayer <= 3; ++uiLayer) {
        GameCore::Map::ComponentIDFixedVector aPlotUnits = kMap.GetUnits().GetUnits(kPlotLocation, uiLayer);
        for (GameCore::Player::ComponentID kUnitID : aPlotUnits) {
            GameCore::PlayerTypes ePlayer = kUnitID.GetPlayer();
            GameCore::Player::Units& kPlayerUnits = GameCore::Context::Globals::EditPlayer(ePlayer).EditUnits();
            GameCore::Unit::Instance* pkUnit = kPlayerUnits.Find(kUnitID.GetID());
            if (!pkUnit) continue;
            if (pkUnit->GetDefinition()->IsSpy()) {
                GameCore::UnitOperationTypes operation = pkUnit->GetEspionage().GetOperation();
                if (operation != GameCore::UnitOperationTypes(-1)) {
                    GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                    GameCore::Rules::Espionage::Get().AbortMission(operation, pkUnit);
                }
            } else if (pkUnit->GetDefinition()->IsMakeTradeRoute()) {
                if (pkUnit->GetTrade().IsOnActiveRoute()) {
                    GameCore::Trade::Manager::Edit().CancelRoute(
                        pkUnit->GetTrade().GetLastOriginTradeCity(),
                        pkUnit->GetTrade().GetLastDestinationTradeCity());
                } else {
                    GameCore::PlotCoord alternateLocation;
                    alternateLocation.SetInvalid();
                    GameCore::Trade::Manager::Edit().RelocateTrader(pkUnit, alternateLocation);
                }
            } else {
                GameCore::PlotCoord kPreferredLocation;
                if (GameCore::Unit::Placement::IsValidLocation(
                    pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &kPreferredLocation, 0x7fffffff,
                    std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*, const GameCore::Definition::Unit*)>()) == 2)
                    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), kPreferredLocation, 1, 0);
            }
        }
    }
    GameCore::Map::Terrain::Builder& kTerrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    kTerrainBuilder.SetFeatureType(pkPlot, GameCore::FeatureTypes(-1), GameCore::DirectionTypes(-1));
    kTerrainBuilder.SetTerrainType(pkPlot, GameCore::TerrainTypes(15));
    GameCore::Map::Resource::Builder& kResourceBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    GameCore::ResourceTypes eOldResource = pkPlot->GetResourceType();
    kResourceBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes(-1), 0);
    if (eOldResource != GameCore::ResourceTypes(-1)) {
        const auto& kResources = GameCore::Definitions::GetResourceDefinitions();
        const GameCore::Definition::Resource* pkOldResource = kResources.Find(static_cast<unsigned int>(eOldResource));
        if (pkOldResource && pkOldResource->GetSeaFrequency() > 0)
            kResourceBuilder.SetResourceType(pkPlot, eOldResource, 1);
    }
    GameCore::Game::GetInstance().GetSignals().OnPlotSubmergedStateChanged.Dispatch(kPlotLocation, true);
}

// Linux XP2 RVA 0x2defea0
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Terrain::Manager"),
                    AutoVariable::GetSyncManager()),
      m_kCoastalLowlandData(pkParent, m_syncArchive),
      m_aDeserts("m_aDeserts", m_syncArchive),
      m_aMountainRanges("m_aMountainRanges", m_syncArchive),
      m_aNamedLakes("m_aNamedLakes", m_syncArchive),
      m_aNamedOceans("m_aNamedOceans", m_syncArchive),
      m_aNamedSeas("m_aNamedSeas", m_syncArchive) {}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map {

// Linux XP2 RVA 0x2df0100
void Terrain::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2df0110
void GameCore::Map::Terrain::Manager::Uninitialize() {
}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    m_aDeserts.edit().clear();
    m_aMountainRanges.edit().clear();
    m_aNamedLakes.edit().clear();
    m_aNamedOceans.edit().clear();
    m_aNamedSeas.edit().clear();
}

// Linux XP2 RVA 0x2df0190
bool Manager::Read(::Serialization::IStream & loadFrom, uint uiBlockSize) {
    bool bSuccess = true;
    int iVersion;
    loadFrom >> iVersion;
    Serialization::ReadVersioned(loadFrom, m_kCoastalLowlandData.EditList(), iVersion, 2,
                                  m_kCoastalLowlandData.EditList());
    Serialization::ReadVersioned(loadFrom, m_aDeserts, iVersion, 5, m_aDeserts);
    Serialization::ReadVersioned(loadFrom, m_aMountainRanges, iVersion, 5, m_aMountainRanges);
    Serialization::ReadVersioned(loadFrom, m_aNamedLakes, iVersion, 6, m_aNamedLakes);
    Serialization::ReadVersioned(loadFrom, m_aNamedOceans, iVersion, 6, m_aNamedOceans);
    Serialization::ReadVersioned(loadFrom, m_aNamedSeas, iVersion, 6, m_aNamedSeas);
    return bSuccess;
}

const int Manager_CurrentVersion = 6;

// Linux XP2 RVA 0x2df02b0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_kCoastalLowlandData.GetList();
    out << m_aDeserts;
    out << m_aMountainRanges;
    out << m_aNamedLakes;
    out << m_aNamedOceans;
    out << m_aNamedSeas;
    return true;
}

// Linux XP2 RVA 0x2df0340
void Manager::DiscoverTerritory(GameCore::Map::Territory::Instance * pkTerritory,
                                int iPlotIndex,
                                GameCore::CivilizationTypes eDiscoveringCiv) {
    const GameCore::Definition::Map * pMapSizeInfo =
        GameCore::Definitions::GetMapDefinitions().At(
            static_cast<unsigned int>(GetParent().GetMapSize()));
    if (!pMapSizeInfo) return;
    const GameCore::Definition::Map_XP2 * const pMapDefXP2 =
        GameCore::Definitions::GetMap_XP2Definitions().Find(pMapSizeInfo->GetMapSizeTypeHash());
    if (!pMapDefXP2) return;

    const GameCore::TerrainClassTypes eClass = pkTerritory->GetPrimaryTerrainClass();
    if (eClass == GameCore::Types::GetIndex(
                      GameCore::TerrainClassTypes::TERRAIN_CLASS_MOUNTAIN)) {
        const int iMinPlotCount = pMapDefXP2->GetMountainPlotCountToLabel();
        if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
        GameCore::Map::Terrain::MountainRange kMountainRange;
        kMountainRange.m_eMountainRange = ChooseMountainName(eDiscoveringCiv);
        if (kMountainRange.m_eMountainRange == static_cast<GameCore::NamedMountainTypes>(-1))
            return;
        kMountainRange.m_uiDiscoveringCivHash =
            static_cast<uint>(eDiscoveringCiv);
        kMountainRange.m_iTerritory = pkTerritory->GetID();
        m_aMountainRanges.edit().push_back(kMountainRange);
        const GameCore::Definition::NamedMountain * pkMountain =
            GameCore::Definitions::GetNamedMountainDefinitions().Find(
                static_cast<uint>(kMountainRange.m_eMountainRange));
        if (pkMountain)
            pkTerritory->SetName(Localization::String(pkMountain->GetName()));
    } else if (eClass == GameCore::Types::GetIndex(
                             GameCore::TerrainClassTypes::TERRAIN_CLASS_DESERT)) {
        const int iMinPlotCount = pMapDefXP2->GetDesertPlotCountToLabel();
        if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
        GameCore::Map::Terrain::Desert kDesert;
        kDesert.m_eDesert = ChooseDesertName(eDiscoveringCiv);
        if (kDesert.m_eDesert == static_cast<GameCore::NamedDesertTypes>(-1)) return;
        kDesert.m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        kDesert.m_iTerritory = pkTerritory->GetID();
        m_aDeserts.edit().push_back(kDesert);
        const GameCore::Definition::NamedDesert * pkDesert =
            GameCore::Definitions::GetNamedDesertDefinitions().Find(
                static_cast<uint>(kDesert.m_eDesert));
        if (pkDesert)
            pkTerritory->SetName(Localization::String(pkDesert->GetName()));
    } else if (eClass == GameCore::Types::GetIndex(
                             GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER)) {
        if (pkTerritory->IsLake()) {
            const int iMinPlotCount = pMapDefXP2->GetLakePlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedLakeTypes eNamedLake = ChooseLakeName(eDiscoveringCiv);
            if (eNamedLake == static_cast<GameCore::NamedLakeTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedLake);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedLakes.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedLake * pkNamedLake =
                GameCore::Definitions::GetNamedLakeDefinitions().Find(
                    static_cast<uint>(eNamedLake));
            if (pkNamedLake)
                pkTerritory->SetName(Localization::String(pkNamedLake->GetName()));
        } else if (pkTerritory->IsSea()) {
            const int iMinPlotCount = pMapDefXP2->GetSeaPlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedSeaTypes eNamedSea = ChooseSeaName(eDiscoveringCiv);
            if (eNamedSea == static_cast<GameCore::NamedSeaTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedSea);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedSeas.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedSea * pkNamedSea =
                GameCore::Definitions::GetNamedSeaDefinitions().Find(
                    static_cast<uint>(eNamedSea));
            if (pkNamedSea)
                pkTerritory->SetName(Localization::String(pkNamedSea->GetName()));
        } else {
            const int iMinPlotCount = pMapDefXP2->GetOceanPlotCountToLabel();
            if (pkTerritory->GetPlotCount() < iMinPlotCount) return;
            const GameCore::NamedOceanTypes eNamedOcean = ChooseOceanName(eDiscoveringCiv);
            if (eNamedOcean == static_cast<GameCore::NamedOceanTypes>(-1)) return;
            GameCore::Map::Terrain::NamedTerritory kNamedTerritory;
            kNamedTerritory.m_eNamedTerritory = static_cast<int>(eNamedOcean);
            kNamedTerritory.m_uiDiscoveringCivHash =
                static_cast<uint>(eDiscoveringCiv);
            kNamedTerritory.m_iTerritory = pkTerritory->GetID();
            m_aNamedOceans.edit().push_back(kNamedTerritory);
            const GameCore::Definition::NamedOcean * pkNamedOcean =
                GameCore::Definitions::GetNamedOceanDefinitions().Find(
                    static_cast<uint>(eNamedOcean));
            if (pkNamedOcean)
                pkTerritory->SetName(Localization::String(pkNamedOcean->GetName()));
        }
    }
}

// Linux XP2 RVA 0x2df1280
static bool IsNameUsable(
    const GameCore::Definition::DefinitionReferenceCollection<
        GameCore::Definition::Civilization> & kCivs,
    const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                               eastl::allocator> & wasEverAliveCivilizations,
    GameCore::CivilizationTypes eDiscoveringCiv) {
    for (const GameCore::Definition::Civilization * pkReferencedCivilization : kCivs) {
        const GameCore::Definition::Civilization * pkCivilization =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                pkReferencedCivilization->GetCivilizationType());
        if (pkCivilization &&
            pkCivilization->GetCivilizationTypeHash() !=
                static_cast<uint32>(eDiscoveringCiv)) {
            for (GameCore::Player::Instance * pkPlayer : wasEverAliveCivilizations) {
                if (static_cast<uint32>(pkPlayer->GetCivilizationType()) ==
                    pkCivilization->GetCivilizationTypeHash())
                    return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2df0a20
GameCore::NamedDesertTypes Manager::ChooseDesertName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedDesertTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>
        aDesertCandidates;
    const GameCore::Definition::NamedDesertCollection & kDeserts =
        GameCore::Definitions::GetNamedDesertDefinitions();
    const GameCore::Definition::NamedDesertCivilizationCollection & kDesertCivs =
        GameCore::Definitions::GetNamedDesertCivilizationDefinitions();
    for (auto * const & kRecord : kDesertCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedDesertReference()) {
                const GameCore::NamedDesertTypes eCandidate =
                    static_cast<GameCore::NamedDesertTypes>(
                        kRecord->GetNamedDesertReference()->GetCollectionIndex());
                if (!IsDesertInGame(eCandidate))
                    aDesertCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aDesertCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kDeserts) {
            const GameCore::NamedDesertTypes eCandidate =
                static_cast<GameCore::NamedDesertTypes>(
                    kRecord->GetCollectionIndex());
            if (!IsDesertInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetDesertCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aDesertCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aDesertCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aDesertCandidates.ChooseAtRandom(&fcn, "Random Desert");
    } else {
        eReturnValue = static_cast<GameCore::NamedDesertTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0820
GameCore::NamedMountainTypes Manager::ChooseMountainName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedMountainTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>
        aMountainCandidates;
    const GameCore::Definition::NamedMountainCollection & kMountains =
        GameCore::Definitions::GetNamedMountainDefinitions();
    const GameCore::Definition::NamedMountainCivilizationCollection & kMountainCivs =
        GameCore::Definitions::GetNamedMountainCivilizationDefinitions();
    for (auto * const & kRecord : kMountainCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedMountainReference()) {
                const GameCore::NamedMountainTypes eCandidate =
                    static_cast<GameCore::NamedMountainTypes>(
                        kRecord->GetNamedMountainReference()->GetCollectionIndex());
                if (!IsMountainInGame(eCandidate))
                    aMountainCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aMountainCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kMountains) {
            const GameCore::NamedMountainTypes eCandidate =
                static_cast<GameCore::NamedMountainTypes>(
                    kRecord->GetCollectionIndex());
            if (!IsMountainInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetMountainCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aMountainCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aMountainCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aMountainCandidates.ChooseAtRandom(
            &fcn, "Random Mountain Range");
    } else {
        eReturnValue = static_cast<GameCore::NamedMountainTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0c20
GameCore::NamedLakeTypes Manager::ChooseLakeName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedLakeTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>
        aLakeCandidates;
    const GameCore::Definition::NamedLakeCollection & kLakes =
        GameCore::Definitions::GetNamedLakeDefinitions();
    const GameCore::Definition::NamedLakeCivilizationCollection & kLakeCivs =
        GameCore::Definitions::GetNamedLakeCivilizationDefinitions();
    for (auto * const & kRecord : kLakeCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedLakeReference()) {
                const GameCore::NamedLakeTypes eCandidate =
                    static_cast<GameCore::NamedLakeTypes>(
                        kRecord->GetNamedLakeReference()->GetCollectionIndex());
                if (!IsLakeInGame(eCandidate)) aLakeCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aLakeCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kLakes) {
            const GameCore::NamedLakeTypes eCandidate =
                static_cast<GameCore::NamedLakeTypes>(kRecord->GetCollectionIndex());
            if (!IsLakeInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetLakeCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aLakeCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aLakeCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aLakeCandidates.ChooseAtRandom(&fcn, "Random Lake Range");
    } else {
        eReturnValue = static_cast<GameCore::NamedLakeTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df1020
GameCore::NamedOceanTypes Manager::ChooseOceanName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedOceanTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>
        aOceanCandidates;
    const GameCore::Definition::NamedOceanCollection & kOceans =
        GameCore::Definitions::GetNamedOceanDefinitions();
    const GameCore::Definition::NamedOceanCivilizationCollection & kOceanCivs =
        GameCore::Definitions::GetNamedOceanCivilizationDefinitions();
    for (auto * const & kRecord : kOceanCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedOceanReference()) {
                const GameCore::NamedOceanTypes eCandidate =
                    static_cast<GameCore::NamedOceanTypes>(
                        kRecord->GetNamedOceanReference()->GetCollectionIndex());
                if (!IsOceanInGame(eCandidate)) aOceanCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aOceanCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kOceans) {
            const GameCore::NamedOceanTypes eCandidate =
                static_cast<GameCore::NamedOceanTypes>(kRecord->GetCollectionIndex());
            if (!IsOceanInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetOceanCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aOceanCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aOceanCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aOceanCandidates.ChooseAtRandom(&fcn, "Random Ocean");
    } else {
        eReturnValue = static_cast<GameCore::NamedOceanTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df0e20
GameCore::NamedSeaTypes Manager::ChooseSeaName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedSeaTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>
        aSeaCandidates;
    const GameCore::Definition::NamedSeaCollection & kSeas =
        GameCore::Definitions::GetNamedSeaDefinitions();
    const GameCore::Definition::NamedSeaCivilizationCollection & kSeaCivs =
        GameCore::Definitions::GetNamedSeaCivilizationDefinitions();
    for (auto * const & kRecord : kSeaCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(
                kRecord->GetCivilizationType());
        if (civDefinition &&
            civDefinition->GetCivilizationTypeHash() ==
                static_cast<uint32>(eDiscoveringCiv)) {
            if (kRecord->GetNamedSeaReference()) {
                const GameCore::NamedSeaTypes eCandidate =
                    static_cast<GameCore::NamedSeaTypes>(
                        kRecord->GetNamedSeaReference()->GetCollectionIndex());
                if (!IsSeaInGame(eCandidate)) aSeaCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aSeaCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kSeas) {
            const GameCore::NamedSeaTypes eCandidate =
                static_cast<GameCore::NamedSeaTypes>(kRecord->GetCollectionIndex());
            if (!IsSeaInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs =
                    kRecord->GetSeaCivilizations();
                if (IsNameUsable(kCivs, wasEverAliveCivilizations, eDiscoveringCiv))
                    aSeaCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aSeaCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aSeaCandidates.ChooseAtRandom(&fcn, "Random Sea");
    } else {
        eReturnValue = static_cast<GameCore::NamedSeaTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2df1220
bool Manager::IsDesertInGame(NamedDesertTypes eDesert) const {
    auto current = m_aDeserts.get().begin();
    for (; current != m_aDeserts.get().end(); ++current)
        if (current->m_eDesert == eDesert) return true;
    return false;
}

// Linux XP2 RVA 0x2df1380
bool Manager::IsMountainInGame(NamedMountainTypes eMountain) const {
    auto current = m_aMountainRanges.get().begin();
    for (; current != m_aMountainRanges.get().end(); ++current)
        if (current->m_eMountainRange == eMountain) return true;
    return false;
}

// Linux XP2 RVA 0x2df1410
static bool IsNamedTerritoryInList(
    const eastl::vector<NamedTerritory, eastl::allocator> & list, int type) {
    const auto* current = list.begin();
    const auto* end = list.end();
    while (current != end) {
        if (current->m_eNamedTerritory == type) return true;
        ++current;
    }
    return false;
}

// Linux XP2 RVA 0x2df13e0
bool Manager::IsLakeInGame(NamedLakeTypes eLake) const {
    return IsNamedTerritoryInList(m_aNamedLakes.get(), static_cast<int>(eLake));
}

// Linux XP2 RVA 0x2df13f0
bool Manager::IsOceanInGame(NamedOceanTypes eOcean) const {
    return IsNamedTerritoryInList(m_aNamedOceans.get(), static_cast<int>(eOcean));
}

// Linux XP2 RVA 0x2df1400
bool Manager::IsSeaInGame(NamedSeaTypes eSea) const {
    return IsNamedTerritoryInList(m_aNamedSeas.get(), static_cast<int>(eSea));
}

// Linux XP2 RVA 0x2df1450
bool Manager::FillCache(int plot, Reflection::CoastalLowLand1* out) const {
    if (out) {
        const auto* lowland = GetCoastalLowlands().GetCoastalLowLand(plot);
        if (!lowland) return false;
        *out = *lowland;
        return true;
    }
    return false;
}

} // namespace GameCore::Map::Terrain

// Linux XP2 RVA 0x2df1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::CoastalLowland & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::Desert & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::MountainRange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2df1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::NamedTerritory & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Map {

const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Terrain::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

const GameCore::Map::Terrain::Manager & Terrain::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Terrain::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Terrain::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Terrain::Manager & Terrain::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Terrain::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x1fcda00
template GameCore::TPlotCoord2<int>::TPlotCoord2(int, int);

// Linux XP2 RVA 0x1fcd9f0

namespace Platform {

template void StaticHeapAllocator<1, 0>::StaticFree(void*);

} // namespace Platform

// Linux XP2 RVA 0x241c9a0
template Localization::String& operator<<(Localization::String&, const char*);
