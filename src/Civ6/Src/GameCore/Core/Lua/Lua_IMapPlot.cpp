#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/lua_impl.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.inl"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapArea.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"

namespace GameCore::Lua {

// XP2 emits these specializations in a caller without the local type-name definition.

// Linux XP2 RVA 0x2cc9090
void IMapPlot::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc90a0
const char * IMapPlot::GetTypeName() { return "Plot"; }

// Linux XP2 RVA 0x2cc6bf0
void IMapPlot::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsNone, 0, "lIsNone", 0);
    lua_setfield(L, t, "IsNone");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lIsAt, 0, "lIsAt", 0);
    lua_setfield(L, t, "IsAt");
    hks_pushnamedcclosure(L, lGetIndex, 0, "lGetIndex", 0);
    lua_setfield(L, t, "GetIndex");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetArea, 0, "lGetArea", 0);
    lua_setfield(L, t, "GetArea");
    hks_pushnamedcclosure(L, lGetAreaID, 0, "lGetAreaID", 0);
    lua_setfield(L, t, "GetAreaID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lIsOwned, 0, "lIsOwned", 0);
    lua_setfield(L, t, "IsOwned");
    hks_pushnamedcclosure(L, lIsFlatlands, 0, "lIsFlatlands", 0);
    lua_setfield(L, t, "IsFlatlands");
    hks_pushnamedcclosure(L, lIsHills, 0, "lIsHills", 0);
    lua_setfield(L, t, "IsHills");
    hks_pushnamedcclosure(L, lIsOpenGround, 0, "lIsOpenGround", 0);
    lua_setfield(L, t, "IsOpenGround");
    hks_pushnamedcclosure(L, lIsRoughGround, 0, "lIsRoughGround", 0);
    lua_setfield(L, t, "IsRoughGround");
    hks_pushnamedcclosure(L, lIsMountain, 0, "lIsMountain", 0);
    lua_setfield(L, t, "IsMountain");
    hks_pushnamedcclosure(L, lIsCanyon, 0, "lIsCanyon", 0);
    lua_setfield(L, t, "IsCanyon");
    hks_pushnamedcclosure(L, lIsRiver, 0, "lIsRiver", 0);
    lua_setfield(L, t, "IsRiver");
    hks_pushnamedcclosure(L, lIsWater, 0, "lIsWater", 0);
    lua_setfield(L, t, "IsWater");
    hks_pushnamedcclosure(L, lIsShallowWater, 0, "lIsShallowWater", 0);
    lua_setfield(L, t, "IsShallowWater");
    hks_pushnamedcclosure(L, lIsLake, 0, "lIsLake", 0);
    lua_setfield(L, t, "IsLake");
    hks_pushnamedcclosure(L, lIsFreshWater, 0, "lIsFreshWater", 0);
    lua_setfield(L, t, "IsFreshWater");
    hks_pushnamedcclosure(L, lIsImpassable, 0, "lIsImpassable", 0);
    lua_setfield(L, t, "IsImpassable");
    hks_pushnamedcclosure(L, lIsNaturalWonder, 0, "lIsNaturalWonder", 0);
    lua_setfield(L, t, "IsNaturalWonder");
    hks_pushnamedcclosure(L, lIsStartingPlot, 0, "lIsStartingPlot", 0);
    lua_setfield(L, t, "IsStartingPlot");
    hks_pushnamedcclosure(L, lGetWorkerCount, 0, "lGetWorkerCount", 0);
    lua_setfield(L, t, "GetWorkerCount");
    hks_pushnamedcclosure(L, lIsCity, 0, "lIsCity", 0);
    lua_setfield(L, t, "IsCity");
    hks_pushnamedcclosure(L, lIsUnit, 0, "lIsUnit", 0);
    lua_setfield(L, t, "IsUnit");
    hks_pushnamedcclosure(L, lGetUnitCount, 0, "lGetUnitCount", 0);
    lua_setfield(L, t, "GetUnitCount");
    hks_pushnamedcclosure(L, lIsRiverAdjacent, 0, "lIsRiverAdjacent", 0);
    lua_setfield(L, t, "IsRiverAdjacent");
    hks_pushnamedcclosure(L, lIsRiverSide, 0, "lIsRiverSide", 0);
    lua_setfield(L, t, "IsRiverSide");
    hks_pushnamedcclosure(L, lIsRiverConnection, 0, "lIsRiverConnection", 0);
    lua_setfield(L, t, "IsRiverConnection");
    hks_pushnamedcclosure(L, lIsNEOfRiver, 0, "lIsNEOfRiver", 0);
    lua_setfield(L, t, "IsNEOfRiver");
    hks_pushnamedcclosure(L, lIsWOfRiver, 0, "lIsWOfRiver", 0);
    lua_setfield(L, t, "IsWOfRiver");
    hks_pushnamedcclosure(L, lIsNWOfRiver, 0, "lIsNWOfRiver", 0);
    lua_setfield(L, t, "IsNWOfRiver");
    hks_pushnamedcclosure(L, lGetRiverEFlowDirection, 0, "lGetRiverEFlowDirection", 0);
    lua_setfield(L, t, "GetRiverEFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverSEFlowDirection, 0, "lGetRiverSEFlowDirection", 0);
    lua_setfield(L, t, "GetRiverSEFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverSWFlowDirection, 0, "lGetRiverSWFlowDirection", 0);
    lua_setfield(L, t, "GetRiverSWFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverCrossingCount, 0, "lGetRiverCrossingCount", 0);
    lua_setfield(L, t, "GetRiverCrossingCount");
    hks_pushnamedcclosure(L, lIsRiverCrossing, 0, "lIsRiverCrossing", 0);
    lua_setfield(L, t, "IsRiverCrossing");
    hks_pushnamedcclosure(L, lIsRiverCrossingToPlot, 0, "lIsRiverCrossingToPlot", 0);
    lua_setfield(L, t, "IsRiverCrossingToPlot");
    hks_pushnamedcclosure(L, lIsRiverCrossingFlowClockwise, 0, "lIsRiverCrossingFlowClockwise", 0);
    lua_setfield(L, t, "IsRiverCrossingFlowClockwise");
    hks_pushnamedcclosure(L, lIsNEOfCliff, 0, "lIsNEOfCliff", 0);
    lua_setfield(L, t, "IsNEOfCliff");
    hks_pushnamedcclosure(L, lIsWOfCliff, 0, "lIsWOfCliff", 0);
    lua_setfield(L, t, "IsWOfCliff");
    hks_pushnamedcclosure(L, lIsNWOfCliff, 0, "lIsNWOfCliff", 0);
    lua_setfield(L, t, "IsNWOfCliff");
    hks_pushnamedcclosure(L, lIsCoastalLand, 0, "lIsCoastalLand", 0);
    lua_setfield(L, t, "IsCoastalLand");
    hks_pushnamedcclosure(L, lGetResourceType, 0, "lGetResourceType", 0);
    lua_setfield(L, t, "GetResourceType");
    hks_pushnamedcclosure(L, lGetResourceTypeHash, 0, "lGetResourceTypeHash", 0);
    lua_setfield(L, t, "GetResourceTypeHash");
    hks_pushnamedcclosure(L, lGetResourceCount, 0, "lGetResourceCount", 0);
    lua_setfield(L, t, "GetResourceCount");
    hks_pushnamedcclosure(L, lGetRouteType, 0, "lGetRouteType", 0);
    lua_setfield(L, t, "GetRouteType");
    hks_pushnamedcclosure(L, lIsRoute, 0, "lIsRoute", 0);
    lua_setfield(L, t, "IsRoute");
    hks_pushnamedcclosure(L, lIsRoutePillaged, 0, "lIsRoutePillaged", 0);
    lua_setfield(L, t, "IsRoutePillaged");
    hks_pushnamedcclosure(L, lGetFeatureType, 0, "lGetFeatureType", 0);
    lua_setfield(L, t, "GetFeatureType");
    hks_pushnamedcclosure(L, lHasFeatureBeenAdded, 0, "lHasFeatureBeenAdded", 0);
    lua_setfield(L, t, "HasFeatureBeenAdded");
    hks_pushnamedcclosure(L, lGetFeature, 0, "lGetFeature", 0);
    lua_setfield(L, t, "GetFeature");
    hks_pushnamedcclosure(L, lGetTerrainType, 0, "lGetTerrainType", 0);
    lua_setfield(L, t, "GetTerrainType");
    hks_pushnamedcclosure(L, lGetTerrainClassType, 0, "lGetTerrainClassType", 0);
    lua_setfield(L, t, "GetTerrainClassType");
    hks_pushnamedcclosure(L, lGetImprovementType, 0, "lGetImprovementType", 0);
    lua_setfield(L, t, "GetImprovementType");
    hks_pushnamedcclosure(L, lIsImprovementPillaged, 0, "lIsImprovementPillaged", 0);
    lua_setfield(L, t, "IsImprovementPillaged");
    hks_pushnamedcclosure(L, lGetImprovementOwner, 0, "lGetImprovementOwner", 0);
    lua_setfield(L, t, "GetImprovementOwner");
    hks_pushnamedcclosure(L, lGetDistrictType, 0, "lGetDistrictType", 0);
    lua_setfield(L, t, "GetDistrictType");
    hks_pushnamedcclosure(L, lGetDistrictID, 0, "lGetDistrictID", 0);
    lua_setfield(L, t, "GetDistrictID");
    hks_pushnamedcclosure(L, lIsInternalOnlyDistrict, 0, "lIsInternalOnlyDistrict", 0);
    lua_setfield(L, t, "IsInternalOnlyDistrict");
    hks_pushnamedcclosure(L, lGetWonderType, 0, "lGetWonderType", 0);
    lua_setfield(L, t, "GetWonderType");
    hks_pushnamedcclosure(L, lIsWonderComplete, 0, "lIsWonderComplete", 0);
    lua_setfield(L, t, "IsWonderComplete");
    hks_pushnamedcclosure(L, lGetAirUnits, 0, "lGetAirUnits", 0);
    lua_setfield(L, t, "GetAirUnits");
    hks_pushnamedcclosure(L, lIsAdjacentToArea, 0, "lIsAdjacentToArea", 0);
    lua_setfield(L, t, "IsAdjacentToArea");
    hks_pushnamedcclosure(L, lSharesAdjacentArea, 0, "lSharesAdjacentArea", 0);
    lua_setfield(L, t, "SharesAdjacentArea");
    hks_pushnamedcclosure(L, lIsAdjacentToLand, 0, "lIsAdjacentToLand", 0);
    lua_setfield(L, t, "IsAdjacentToLand");
    hks_pushnamedcclosure(L, lIsAdjacentToShallowWater, 0, "lIsAdjacentToShallowWater", 0);
    lua_setfield(L, t, "IsAdjacentToShallowWater");
    hks_pushnamedcclosure(L, lIsCoastalLand, 0, "lIsCoastalLand", 0);
    lua_setfield(L, t, "IsCoastalLand");
    hks_pushnamedcclosure(L, lGetNearestLandArea, 0, "lGetNearestLandArea", 0);
    lua_setfield(L, t, "GetNearestLandArea");
    hks_pushnamedcclosure(L, lGetNearestLandPlot, 0, "lGetNearestLandPlot", 0);
    lua_setfield(L, t, "GetNearestLandPlot");
    hks_pushnamedcclosure(L, lIsAdjacentOwned, 0, "lIsAdjacentOwned", 0);
    lua_setfield(L, t, "IsAdjacentOwned");
    hks_pushnamedcclosure(L, lIsAdjacentPlayer, 0, "lIsAdjacentPlayer", 0);
    lua_setfield(L, t, "IsAdjacentPlayer");
    hks_pushnamedcclosure(L, lGetContinentType, 0, "lGetContinentType", 0);
    lua_setfield(L, t, "GetContinentType");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lIsChokepoint, 0, "lIsChokepoint", 0);
    lua_setfield(L, t, "IsChokepoint");
    hks_pushnamedcclosure(L, lIsValidFoundLocation, 0, "lIsValidFoundLocation", 0);
    lua_setfield(L, t, "IsValidFoundLocation");
    hks_pushnamedcclosure(L, lGetMovementCost, 0, "lGetMovementCost", 0);
    lua_setfield(L, t, "GetMovementCost");
    hks_pushnamedcclosure(L, lGetDefenseModifier, 0, "lGetDefenseModifier", 0);
    lua_setfield(L, t, "GetDefenseModifier");
    hks_pushnamedcclosure(L, lGetAppeal, 0, "lGetAppeal", 0);
    lua_setfield(L, t, "GetAppeal");
    hks_pushnamedcclosure(L, lGetAdjacencyYield, 0, "lGetAdjacencyYield", 0);
    lua_setfield(L, t, "GetAdjacencyYield");
    hks_pushnamedcclosure(L, lCanHaveDistrict, 0, "lCanHaveDistrict", 0);
    lua_setfield(L, t, "CanHaveDistrict");
    hks_pushnamedcclosure(L, lCanHaveWonder, 0, "lCanHaveWonder", 0);
    lua_setfield(L, t, "CanHaveWonder");
    hks_pushnamedcclosure(L, lGetAdjacencyBonusType, 0, "lGetAdjacencyBonusType", 0);
    lua_setfield(L, t, "GetAdjacencyBonusType");
    hks_pushnamedcclosure(L, lGetAdjacencyBonusTooltip, 0, "lGetAdjacencyBonusTooltip", 0);
    lua_setfield(L, t, "GetAdjacencyBonusTooltip");
    hks_pushnamedcclosure(L, lIsNationalPark, 0, "lIsNationalPark", 0);
    lua_setfield(L, t, "IsNationalPark");
    hks_pushnamedcclosure(L, lGetNationalParkName, 0, "lGetNationalParkName", 0);
    lua_setfield(L, t, "GetNationalParkName");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        hks_pushnamedcclosure(L, lSetOwner, 0, "lSetOwner", 0);
        lua_setfield(L, t, "SetOwner");
        hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
        lua_setfield(L, t, "SetProperty");
    }
}

// Linux XP2 RVA 0x2cc7bf0
int32 IMapPlot::lGetComponentID(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, view->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cc7d60
int32 IMapPlot::lIsRiverCrossingFlowClockwise(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    const auto direction = DirectionTypes(lua_tointeger(L, 2));
    const bool result = view->IsRiverCrossingFlowClockwise(direction);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc7e90
int32 IMapPlot::lGetFeature(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    if (view) {
        IMapFeature::Push(L, view);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc8360
int32 IMapPlot::lSharesAdjacentArea(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    const auto* other = GetInstance(L, 2, true);
    const bool result = view->SharesAdjacentArea(other);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc83e0
int32 IMapPlot::lGetNearestLandPlot(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    Push(L, const_cast<Map::Plot::Instance*>(view->GetNearestLandPlot()));
    return 1;
}

// Linux XP2 RVA 0x2cc8fc0
int32 IMapPlot::lSetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::SetOwner);
}

// Linux XP2 RVA 0x2cc7db0
int32 IMapPlot::lGetResourceType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetResourceType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7e50
int32 IMapPlot::lGetFeatureType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetFeatureType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7ed0
int32 IMapPlot::lGetTerrainType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetTerrainType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7f10
int32 IMapPlot::lGetTerrainClassType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetTerrainClassType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7f50
int32 IMapPlot::lGetDistrictType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetCityAttributes().GetDistrictType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc8080
int32 IMapPlot::lGetWonderType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetCityAttributes().GetWonderType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc80d0
int32 IMapPlot::lIsWonderComplete(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    lua_pushboolean(L, plot ? plot->GetCityAttributes().IsWonderComplete() : false);
    return 1;
}

// Linux XP2 RVA 0x2cc8410
int32 IMapPlot::lGetContinentType(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    if (plot) {
        lua_pushinteger(L, int(plot->GetContinentType()));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc8450
int32 IMapPlot::lGetYield(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    const GameCore::YieldTypes yield = static_cast<GameCore::YieldTypes>(lua_tointeger(L, 2));
    const bool isCache = plot->IsKindOf(0x49ec56a8);
    bool natureOnly;
    GameCore::PlayerTypes player;
    if (isCache) {
        natureOnly = false;
        player = GameCore::Cache::Context::GetLocalObserver();
    } else {
        natureOnly = true;
        player = static_cast<GameCore::PlayerTypes>(-1);
    }
    if (lua_gettop(L) >= 3) natureOnly = lua_toboolean(L, 3);
    if (lua_gettop(L) >= 4) {
        const GameCore::PlayerTypes requestedPlayer =
            static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4));
        if (requestedPlayer == static_cast<GameCore::PlayerTypes>(-1) ||
            GameCore::Player::Manager::GetInstance().IsValid(requestedPlayer)) {
            player = requestedPlayer;
        }
    }
    if (plot) lua_pushinteger(L, plot->GetYield(yield, player, natureOnly));
    else lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2cc8f90
int32 IMapPlot::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cc8fd0
int32 IMapPlot::lSetProperty(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, plot->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated ||
        result == Utility::PropertyResult::Removed) {
        const auto location = plot->GetLocation();
        const int eventKey = int(key);
        Reporting::Event::Send(0x6195d70f, location, eventKey);
        GameCore::Game::GetInstance().GetSignals().OnPlotPropertyChanged.Dispatch(
            plot->GetLocation(), key, int(result));
    }
    return 0;
}

// Linux XP2 RVA 0x2cc7c30
int32 IMapPlot::lGetArea(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    IMapArea::Push(L, const_cast<Map::Area::Instance*>(plot->GetArea()));
    return 1;
}

// Linux XP2 RVA 0x2cc7c60
int32 IMapPlot::lGetAreaID(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    const auto* area = plot->GetArea();
    if (area) {
        lua_pushinteger(L, int(area->GetID()));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc83b0
int32 IMapPlot::lGetNearestLandArea(lua_State* L) {
    const auto* area = GetInstance(L, 1, true)->GetNearestLandArea();
    IMapArea::Push(L, const_cast<Map::Area::Instance*>(area));
    return 1;
}

// Linux XP2 RVA 0x2cc8300
int32 IMapPlot::lIsAdjacentToArea(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    const auto* area = IMapArea::GetInstance(L, 2, true);
    const bool result = plot->IsAdjacentToArea(area->GetID());
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8680
int32 IMapPlot::lGetAdjacencyYield(lua_State* L) {
    int result = 0;
    auto* plot = GetInstance(L, 1, true);
    if (plot && lua_gettop(L) >= 5) {
        const auto player = PlayerTypes(lua_tointeger(L, 2));
        const uint city = lua_tointeger(L, 3);
        const auto district = DistrictTypes(lua_tointeger(L, 4));
        const auto yield = YieldTypes(lua_tointeger(L, 5));
        result = plot->GetAdjacencyYield(player, city, district, yield);
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8020
int32 IMapPlot::lIsInternalOnlyDistrict(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    lua_pushboolean(L, plot && int(plot->GetDistrictType()) != -1 &&
                       plot->GetCityAttributes().IsInternalOnlyDistrict());
    return 1;
}

// Linux XP2 RVA 0x2cc7fa0
int32 IMapPlot::lGetDistrictID(lua_State* L) {
    Player::ComponentID id;
    if (auto* plot = GetInstance(L, 1, true)) id = plot->GetCityAttributes().GetDistrict();
    lua_pushinteger(L, id.GetID());
    return 1;
}

// Linux XP2 RVA 0x2cc7cb0
int32 IMapPlot::lIsRiverCrossingToPlot(lua_State* L) {
    const auto* from = GetInstance(L, 1, true);
    const auto* to = GetInstance(L, 2, true);
    bool crossing = false;
    if (from && to) {
        const auto origin = from->GetLocation();
        const auto destination = to->GetLocation();
        crossing = from->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(origin, destination));
    }
    lua_pushboolean(L, crossing);
    return 1;
}

// Linux XP2 RVA 0x2cc7df0
int32 IMapPlot::lGetResourceTypeHash(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    int hash = -1;
    if (plot) {
        const auto type = plot->GetResourceType();
        if (int(type) != -1)
            hash = int(Definitions::GetResourceDefinitions().Find(uint(type))->GetTypeHash());
    }
    lua_pushinteger(L, hash);
    return 1;
}

// Linux XP2 RVA 0x2cc90b0
bool IMapPlot::GetPlotIndex(lua_State* L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count < 1) {
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return false;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        auto* view = GetInstance(L, iParamIndex, true);
        if (view) *piPlotIndex = view->GetIndex();
        else *piPlotIndex = -1;
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return true;
    }
    if (count != 1) {
        if (count != 2) {
            if (piNextParamIndex) *piNextParamIndex = iParamIndex;
            return false;
        }
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *piPlotIndex = Context::Globals::GetMap()->GetPlotIndex(x, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    *piPlotIndex = int(lua_tointeger(L, iParamIndex));
    if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
    return true;
}

// Linux XP2 RVA 0x2cc91b0
bool IMapPlot::GetPlotLocation(lua_State* L, GameCore::PlotCoord * pPlotLocation,
                               int iParamIndex, int iExtraParameters,
                               int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count < 1) {
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return false;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        auto* plot = GetInstance(L, iParamIndex, true);
        if (plot) *pPlotLocation = plot->GetLocation();
        else {
            pPlotLocation->x = -1;
            pPlotLocation->y = -1;
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (count == 2) {
        pPlotLocation->x = int(lua_tointeger(L, iParamIndex));
        pPlotLocation->y = int(lua_tointeger(L, iParamIndex + 1));
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        const int index = int(lua_tointeger(L, iParamIndex));
        *pPlotLocation = Context::Globals::GetMap()->GetPlotXY(index);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

// Linux XP2 RVA 0x2cc92b0
bool IMapPlot::GetPlotInstance(lua_State* L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count != 1) {
        if (count != 2) {
            if (piNextParamIndex) *piNextParamIndex = iParamIndex;
            return false;
        }
        const int first = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *ppkPlot = Context::Globals::GetMap()->GetPlot(first, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        *ppkPlot = GetInstance(L, iParamIndex, true);
    } else {
        const int first = int(lua_tointeger(L, iParamIndex));
        *ppkPlot = Context::Globals::GetMap()->GetPlot(first);
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
    return true;
}

// Linux XP2 RVA 0x2cc9390
bool IMapPlot::EditPlotInstance(lua_State* L, GameCore::Map::Plot::Instance ** ppkPlot,
                                int iParamIndex, int iExtraParameters,
                                int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count == 2) {
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *ppkPlot = Context::Globals::EditMap()->EditPlot(x, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
            *ppkPlot = GetInstance(L, iParamIndex, true);
        } else {
            const int index = int(lua_tointeger(L, iParamIndex));
            *ppkPlot = Context::Globals::EditMap()->EditPlot(index);
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

// Linux XP2 RVA 0x2cc9470
bool IMapPlot::EditPlotInstance(lua_State* L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex) {
    const int top = lua_gettop(L);
    if (top >= iParamIndex) {
        if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
            *ppkPlot = GetInstance(L, iParamIndex, true);
            if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        } else {
            if (top <= iParamIndex) return false;
            const int next = iParamIndex + 1;
            const int x = int(lua_tointeger(L, iParamIndex));
            const int y = int(lua_tointeger(L, next));
            *ppkPlot = Context::Globals::EditMap()->EditPlot(x, y);
            if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        }
        return true;
    }
    return false;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc8860
int32 IMapPlot::lGetAdjacencyBonusType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto& instance2 = GameCore::Map::GetInstance();
    const auto finalKindOf = instance->IsFinalKindOf(0);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    const auto value5 = lua_tointeger(L, 5);
    auto& improvementYields = instance2.GetImprovementYields();
    int value6 = -1;
    lua_pushinteger(L, static_cast<int>(improvementYields.GetAdjacencyBonusType(static_cast<GameCore::PlayerTypes>(value2), value3, static_cast<GameCore::DistrictTypes>(value4), (!finalKindOf ? instance2.GetPlot(instance->GetIndex()) : instance), static_cast<GameCore::DirectionTypes>(value5), value6)));
    lua_pushinteger(L, value6);
    return 2;
}

// Linux XP2 RVA 0x2cc8640
int32 IMapPlot::lGetDefenseModifier(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetDefenseModifier() : 0));
    return 1;
}

// Linux XP2 RVA 0x2cc8600
int32 IMapPlot::lGetMovementCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetMovementCost() : 0));
    return 1;
}

// Linux XP2 RVA 0x2cc8e60
int32 IMapPlot::lGetNationalParkName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    Localization::String string;
    if (instance) {
        if (instance->IsFinalKindOf(0x49ec56a8)) {
            auto& nationalParks = GameCore::Cache::Game::GetInstance().GetNationalParks();
            string = nationalParks.GetNationalParkName(instance->GetLocation());
        } else {
            auto& value = GameCore::Game::NationalParks::Get();
            string = value.GetNationalParkName(instance->GetLocation());
        }
    }
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x2cc8540
int32 IMapPlot::lIsChokepoint(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = instance->IsFinalKindOf(0x49ec56a8) && static_cast<const GameCore::Cache::Map::Plot::Instance *>(instance)->IsChokepoint();
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8db0
int32 IMapPlot::lIsNationalPark(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = (instance->IsFinalKindOf(0x49ec56a8) ? GameCore::Cache::Game::GetInstance().GetNationalParks().IsNationalPark(instance->GetLocation()) : GameCore::Game::NationalParks::Get().IsNationalPark(instance->GetLocation()));
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc7bc0
int32 IMapPlot::lIsNone(lua_State * L) {
    lua_pushboolean(L, !GetInstance(L, 0, true));
    return 1;
}

// Linux XP2 RVA 0x2cc85a0
int32 IMapPlot::lIsValidFoundLocation(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = instance->IsFinalKindOf(0x49ec56a8) && static_cast<const GameCore::Cache::Map::Plot::Instance *>(instance)->IsValidFoundLocation();
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8110
int32 IMapPlot::lGetAirUnits(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    if (!plot || !plot->IsFinalKindOf(0x49ec56a8) ||
        plot->GetImprovementType() == ImprovementTypes::NO_IMPROVEMENT) return 0;
    const auto owner = plot->GetImprovementOwner();
    if (owner == PlayerTypes::NO_PLAYER) return 0;
    const auto plotIndex = plot->GetIndex();
    eastl::vector<const Cache::Unit::Instance*> aircraft;
    const auto& children = ObjectPairing::Manager::GetInstance().GetChildren(
        Player::ComponentID(owner, plotIndex, Player::ComponentID::IMPROVEMENT));
    for (auto it = children.begin(); it != children.end(); ++it) {
        if (it->GetType() == Player::ComponentID::UNIT) {
            auto* unit = Cache::Context::GetPlayer(owner).GetUnits().Find(it->GetID());
            if (unit && unit->GetDomain() == DomainTypes::DOMAIN_AIR) aircraft.push_back(unit);
        }
    }
    lua_createtable(L, aircraft.size(), 0);
    int index = 1;
    for (auto it = aircraft.begin(); it != aircraft.end(); ++it) {
        Cache::Lua::IUnit::Push(L, const_cast<Cache::Unit::Instance*>(*it));
        lua_rawseti(L, -2, index);
        ++index;
    }
    return 1;
}

// Linux XP2 RVA 0x2cc8720
int32 IMapPlot::lCanHaveDistrict(lua_State* L) {
    bool result = false;
    if (auto* plot = GetInstance(L, 1, true)) {
        const auto district = static_cast<DistrictTypes>(lua_tointeger(L, 2));
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 3));
        const auto city = static_cast<IDType>(lua_tointeger(L, 4));
        result = Rules::Cities::Get().CanHaveDistrict(plot, district, player, city);
    }
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER

namespace GameCore::Lua {

int32 IMapPlot::lCanHaveWonder(lua_State* L) {
    bool result = false;
    if (auto* plot = GetInstance(L, 1, true)) {
        const auto wonder = static_cast<BuildingTypes>(lua_tointeger(L, 2));
        const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 3));
        const auto city = static_cast<IDType>(lua_tointeger(L, 4));
        result = Rules::Cities::Get().CanHaveWonder(plot, wonder, player, city);
    }
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Lua
#endif
