#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include <algorithm>
#include <cmath>
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.inl"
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
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridIndex.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/MapAnalysis.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Reconstruction/auto/Hex/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/CoordRange.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include <EASTL/vector.h>
#include <cstdint>
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include <cstdlib>
#include <EASTL/fixed_string.h>

// Linux XP2 RVA 0x2cf55b0
void GameCore::Map::MapAnalysis::Initialize() {
    this->m_isInitialized = true;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf3900
bool IsInCircle(const GameCore::PlotCoord& aIn, const GameCore::PlotCoord& bIn,
                const GameCore::PlotCoord& cIn, const GameCore::PlotCoord& d) {
    const int a11 = 2 * aIn.x + aIn.y - 2 * d.x - d.y;
    const int a12 = 2 * bIn.x + bIn.y - 2 * d.x - d.y;
    const int a13 = 2 * cIn.x + cIn.y - 2 * d.x - d.y;
    const int a21 = aIn.y - d.y;
    const int a22 = bIn.y - d.y;
    const int a23 = cIn.y - d.y;
    float a31 = HexMagnitudeSq(aIn);
    a31 -= HexMagnitudeSq(d);
    float a32 = HexMagnitudeSq(bIn);
    a32 -= HexMagnitudeSq(d);
    float a33 = HexMagnitudeSq(cIn);
    a33 -= HexMagnitudeSq(d);
    return a11 * a22 * a33 + a12 * a23 * a31 + a13 * a21 * a32 -
           a11 * a32 * a23 - a12 * a33 * a21 - a13 * a31 * a22 > 0;
}

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() : m_isInitialized(false) {}

static CircumCircleFuncPtr CircumCircleFunc;

static bool CircumCircleStd(const GameCore::PlotCoord& a,
                            const GameCore::PlotCoord& b,
                            const GameCore::PlotCoord& c,
                            GameCore::Map::FloatCoord& out,
                            GameCore::FixedPoint& radius) {
    const float SQRT_3 = 1.5f;
    GameCore::FixedPoint a11(GameCore::Map::HexMagnitudeSq(a));
    GameCore::FixedPoint a12(GameCore::Map::HexMagnitudeSq(b));
    GameCore::FixedPoint a13(GameCore::Map::HexMagnitudeSq(c));
    GameCore::FixedPoint a21(a.y * SQRT_3);
    GameCore::FixedPoint a22(b.y * SQRT_3);
    GameCore::FixedPoint a23(c.y * SQRT_3);
    GameCore::FixedPoint PosX =
        (a11 * a22 - a11 * a23 + a12 * a23 - a12 * a21 + a13 * a21 - a13 * a22) * 0.5f;

    GameCore::FixedPoint b11(a.x + a.y * 0.5f);
    GameCore::FixedPoint b12(b.x + b.y * 0.5f);
    GameCore::FixedPoint b13(c.x + c.y * 0.5f);
    GameCore::FixedPoint b21(a11);
    GameCore::FixedPoint b22(a12);
    GameCore::FixedPoint b23(a13);
    GameCore::FixedPoint PosY =
        (b11 * b22 - b11 * b23 + b12 * b23 - b12 * b21 + b13 * b21 - b13 * b22) * 0.5f;

    GameCore::FixedPoint c11(b11);
    GameCore::FixedPoint c12(b12);
    GameCore::FixedPoint c13(b13);
    GameCore::FixedPoint c21(a21);
    GameCore::FixedPoint c22(a22);
    GameCore::FixedPoint c23(a23);
    GameCore::FixedPoint A =
        c11 * c22 - c11 * c23 + c12 * c23 - c12 * c21 + c13 * c21 - c13 * c22;
    if (A == GameCore::FixedPoint(0.0f)) return false;
    PosX /= A;
    PosY /= A;

    GameCore::FixedPoint c31(a11);
    GameCore::FixedPoint c32(a12);
    GameCore::FixedPoint c33(a13);
    GameCore::FixedPoint B(
        c11.AsFloat() * (c22 * c33 - c23 * c32).AsFloat() +
        c12.AsFloat() * (c23 * c31 - c21 * c33).AsFloat() +
        c13.AsFloat() * (c21 * c32 - c22 * c31).AsFloat());
    GameCore::FixedPoint magnitude =
        B / A + (PosX * PosX / 3.0f + PosY * PosY);
    if (magnitude < GameCore::FixedPoint(0.0f)) {
        const GameCore::PlotCoord sideA{b - a};
        const GameCore::PlotCoord sideB{c - b};
        const GameCore::PlotCoord sideC{a - c};
        GameCore::FixedPoint magA(std::sqrt(GameCore::Map::HexMagnitudeSq(sideA)));
        GameCore::FixedPoint magB(std::sqrt(GameCore::Map::HexMagnitudeSq(sideB)));
        GameCore::FixedPoint magC(std::sqrt(GameCore::Map::HexMagnitudeSq(sideC)));
        GameCore::FixedPoint bCrossC(
            ((sideB.x + sideB.y * 0.5f) * sideC.y -
             (sideC.x + sideC.y * 0.5f) * sideB.y) * 2.5980761f);
        GameCore::FixedPoint sinA = bCrossC / (magB * magC);
        if (sinA != GameCore::FixedPoint(0.0f))
            radius = magA / (sinA * GameCore::FixedPoint(2));
        else
            return false;
    } else {
        radius = std::sqrt(magnitude.AsFloat());
    }
    out.y = PosY * 2 / 3;
    out.x = (PosX - PosY) / 3;
    return true;
}

static bool CircumCircleRanged(const GameCore::PlotCoord& inputA,
                               const GameCore::PlotCoord& inputB,
                               const GameCore::PlotCoord& inputC,
                               GameCore::Map::FloatCoord& out,
                               GameCore::FixedPoint& radius) {
    int minX = inputB.x;
    if (inputA.x <= inputB.x) minX = inputA.x;
    if (minX > inputC.x) minX = inputC.x;
    int minY = inputA.y <= inputB.y ? inputA.y : inputB.y;
    if (minY > inputC.y) minY = inputC.y;
    const GameCore::PlotCoord a(inputA.x - minX, inputA.y - minY);
    const GameCore::PlotCoord b(inputB.x - minX, inputB.y - minY);
    const GameCore::PlotCoord c(inputC.x - minX, inputC.y - minY);
    const float SQRT_3 = 1.5f;
    GameCore::FixedPoint a11(GameCore::Map::HexMagnitudeSq(a));
    GameCore::FixedPoint a12(GameCore::Map::HexMagnitudeSq(b));
    GameCore::FixedPoint a13(GameCore::Map::HexMagnitudeSq(c));
    GameCore::FixedPoint a21(a.y * SQRT_3);
    GameCore::FixedPoint a22(b.y * SQRT_3);
    GameCore::FixedPoint a23(c.y * SQRT_3);
    GameCore::FixedPoint PosX =
        (a11 * a22 - a11 * a23 + a12 * a23 - a12 * a21 + a13 * a21 - a13 * a22) * 0.5f;

    GameCore::FixedPoint b11(a.x + a.y * 0.5f);
    GameCore::FixedPoint b12(b.x + b.y * 0.5f);
    GameCore::FixedPoint b13(c.x + c.y * 0.5f);
    GameCore::FixedPoint b21(a11);
    GameCore::FixedPoint b22(a12);
    GameCore::FixedPoint b23(a13);
    GameCore::FixedPoint PosY =
        (b11 * b22 - b11 * b23 + b12 * b23 - b12 * b21 + b13 * b21 - b13 * b22) * 0.5f;

    GameCore::FixedPoint c11(b11);
    GameCore::FixedPoint c12(b12);
    GameCore::FixedPoint c13(b13);
    GameCore::FixedPoint c21(a21);
    GameCore::FixedPoint c22(a22);
    GameCore::FixedPoint c23(a23);
    GameCore::FixedPoint A =
        c11 * c22 - c11 * c23 + c12 * c23 - c12 * c21 + c13 * c21 - c13 * c22;
    if (A == GameCore::FixedPoint(0.0f)) return false;
    PosX /= A;
    PosY /= A;

    GameCore::FixedPoint c31(a11);
    GameCore::FixedPoint c32(a12);
    GameCore::FixedPoint c33(a13);
    GameCore::FixedPoint B(
        c11.AsFloat() * (c22 * c33 - c23 * c32).AsFloat() +
        c12.AsFloat() * (c23 * c31 - c21 * c33).AsFloat() +
        c13.AsFloat() * (c21 * c32 - c22 * c31).AsFloat());
    GameCore::FixedPoint magnitude =
        B / A + (PosX * PosX / 3.0f + PosY * PosY);
    if (magnitude < GameCore::FixedPoint(0.0f)) {
        const GameCore::PlotCoord sideA{b - a};
        const GameCore::PlotCoord sideB{c - b};
        const GameCore::PlotCoord sideC{a - c};
        GameCore::FixedPoint magA(std::sqrt(GameCore::Map::HexMagnitudeSq(sideA)));
        GameCore::FixedPoint magB(std::sqrt(GameCore::Map::HexMagnitudeSq(sideB)));
        GameCore::FixedPoint magC(std::sqrt(GameCore::Map::HexMagnitudeSq(sideC)));
        GameCore::FixedPoint bCrossC(
            ((sideB.x + sideB.y * 0.5f) * sideC.y -
             (sideC.x + sideC.y * 0.5f) * sideB.y) * 2.5980761f);
        GameCore::FixedPoint sinA = bCrossC / (magB * magC);
        if (sinA != GameCore::FixedPoint(0.0f))
            radius = magA / (sinA * GameCore::FixedPoint(2));
        else
            return false;
    } else {
        radius = std::sqrt(magnitude.AsFloat());
    }
    out.y = PosY * 2 / 3;
    out.x = (PosX - PosY) / 3;
    out.x += GameCore::FixedPoint(minX);
    out.y += GameCore::FixedPoint(minY);
    return true;
}
// Linux XP2 RVA 0x2cf0810
int MapAnalysis::orientation(const GameCore::PlotCoord& a,
                             const GameCore::PlotCoord& b,
                             const GameCore::PlotCoord& c) {
    int firstX = b.y + b.x * 2;
    firstX -= a.x * 2;
    firstX -= a.y;
    const int firstY = c.y - b.y;
    int secondX = c.y - (b.y + b.x * 2);
    secondX += c.x * 2;
    const int secondY = b.y - a.y;
    const int cross = firstY * firstX - secondY * secondX;
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

// Linux XP2 RVA 0x2cf1230
bool MapAnalysis::onSegment(const GameCore::PlotCoord& a,
                            const GameCore::PlotCoord& x,
                            const GameCore::PlotCoord& y) {
    if (a == x) return false;
    if (a == y) return false;
    const int projectedX = x.x * 2 + x.y;
    const int projectedY = y.x * 2 + y.y;
    const int projected = a.y + a.x * 2;
    return projected <= (projectedX > projectedY ? projectedX : projectedY) &&
        projected >= (projectedX < projectedY ? projectedX : projectedY) &&
        a.y <= (x.y > y.y ? x.y : y.y) &&
        a.y >= (x.y < y.y ? x.y : y.y) ? true : false;
}

// Linux XP2 RVA 0x2cf1890
bool MapAnalysis::intersects(const GameCore::PlotCoord& p1,
                             const GameCore::PlotCoord& p2,
                             const GameCore::PlotCoord& q1,
                             const GameCore::PlotCoord& q2) {
    const int orient1 = orientation(p1, p2, q1);
    const int orient2 = orientation(p1, p2, q2);
    const int orient3 = orientation(q1, q2, p1);
    const int orient4 = orientation(q1, q2, p2);
    if (orient1 * orient2 * orient3 * orient4 && orient1 != orient2 && orient3 != orient4)
        return true;

    if (orient1 == 0 && onSegment(q1, p1, p2)) return true;
    if (orient2 == 0 && onSegment(q2, p1, p2)) return true;
    if (orient3 == 0 && onSegment(p1, q1, q2)) return true;
    if (orient4 == 0 && onSegment(p2, q1, q2)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf53a0
MapAnalysis::ChokePointLine::ChokePointLine(const GameCore::Map::Plot::Instance& endA,
                                            const GameCore::Map::Plot::Instance& endB,
                                            GameCore::IDType area,
                                            GameCore::IDType landmass)
    : EndPointA(endA.GetLocation()), EndPointB(endB.GetLocation()), AreaId(area),
      LandmassId(landmass), EndPointA_AreaId(endA.GetArea()->GetID()),
      EndPointB_AreaId(endB.GetArea()->GetID()), ChokepointID(GameCore::IDType(-1)),
      IsInChain(false) {}

// Linux XP2 RVA 0x2cf7a30
void MapAnalysis::LogRegions() {
    Context::Globals::GetLogging()->SetLogFileName(0x94ee4ab3u, L"AI_ChokePoint.csv", 0, "Region, Vert, Vert, Vert");
    Context::Globals::GetLogging()->SetTypeEnabled(0x94ee4ab3u, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3u);
    if (!log) return;
    for (uint i = 0; i < m_regions.size(); ++i) {
        log->Message("%d", i);
        m_regions[i].LogRegion();
    }
}

// Linux XP2 RVA 0x2d00690
bool MapAnalysis::ChokePointLine::operator==(const ChokePointLine& rhs) const {
    return rhs.EndPointA == EndPointA && rhs.EndPointB == EndPointB;
}

// Linux XP2 RVA 0x2cf5410
bool MapAnalysis::ChokePointChain::InChain(const ChokePointLine* line) const {
    for (const auto& chain : ChokePointChains) {
        auto it = chain.begin();
        const auto itEnd = chain.end();
        for (; it != itEnd && *it != line; ++it) {}
        if (it != chain.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf5610
void MapAnalysis::AnalyzeWholeMap() {
    m_chokePoints.clear();
    m_verts.clear();
    m_regions.clear();
    m_graph.clear();

    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    if (!map) return;
    if (map->GetGridWidth() > 106 || map->GetGridHeight() > 66)
        CircumCircleFunc = CircumCircleRanged;
    else
        CircumCircleFunc = CircumCircleStd;

    MakeAndSortVerts();
    MakeRegions();
    MergeRegions();
    if (m_regions.size() != 1) return;
    PruneInterior();
    MakeDualGraph();
    IdentifyChokePoints();
}

// Linux XP2 RVA 0x2cf6d00
void MapAnalysis::MakeAndSortVerts() {
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    m_verts.reserve(plotCount);
    for (int i = 0; i < plotCount; ++i) {
        const GameCore::Map::Plot::Instance* plot = map->GetPlotUnchecked(i);
        if (plot->IsImpassable() || plot->IsWater()) m_verts.push_back(plot->GetLocation());
    }
    std::stable_sort(m_verts.begin(), m_verts.end(), GameCore::Map::VertOrderLeft);
    for (auto& vert : m_verts) vert.x = GameCore::Map::Hexspace::PlotXToX(vert);
}

// Linux XP2 RVA 0x2cf78f0
void MapAnalysis::MergeRegionSinglePass(eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>& scratchSpace) {
    scratchSpace.clear();
    auto& regions = m_regions;
    scratchSpace.reserve(regions.size() / 2 + 1);
    for (uint i = 0; i < regions.size(); i += 2) {
        if (i < regions.size() - 1) {
            scratchSpace.push_back(GameCore::Map::MergeRegion(m_verts, regions[i], regions[i + 1]));
        } else {
            scratchSpace.push_back(std::move(regions[i]));
        }
    }
    if (scratchSpace.size() == 1) scratchSpace.set_capacity(1);
    eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> previous(std::move(regions));
    regions = std::move(scratchSpace);
    scratchSpace = std::move(previous);
}

// Linux XP2 RVA 0x2cf6f80
void MapAnalysis::MergeRegions() {
    eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> scratchSpace;
    while (m_regions.size() > 1) MergeRegionSinglePass(scratchSpace);
    LogRegions();
}

// Linux XP2 RVA 0x2cf7020
void MapAnalysis::MakeDualGraph() {
    m_regions[0].CreateDualGraph(m_graph);
    PruneOrphans();
    SetRadii();

    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3);
    if (log) {
        log->Message("Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    while (PruneLeaves()) {}
    while (PruneSmallRegions()) {}
    if (log) {
        log->Message("Pruned Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    MarkRegions();
    FindChokePoints();
    if (log) {
        log->Message("Marked Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    CleanGraph();
    if (log) {
        log->Message("Cleaned Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    // XP2 skips the merge loop when the graph log is unavailable.
    if (log) {
        log->Message("Merging cells");
        while (MergeGraphRegions(log)) {
            for (auto& cell : m_graph) cell.Log(log);
        }
    }
    if (log) {
        log->Message("Final Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
}

// Linux XP2 RVA 0x2cf7b60
void MapAnalysis::SetRadii() {
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    for (auto& cell : m_graph) {
        GameCore::Map::FloatCoord offset;
        const GameCore::PlotCoord center = GameCore::Map::CoordToPlot(cell.Center(), offset, true);
        for (int i = 0; i <= cell.Radius().AsInt(); ++i) {
            for (int j = 0; j <= cell.Radius().AsInt(); ++j) {
                const int range = cell.Radius().Ceil();
                const GameCore::Map::Plot::Instance* plot =
                    map->GetPlotFromDeltaWithRangeCheck(center, i, j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, i, -j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, -i, j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, -i, -j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
            }
        }
    }
}

// Linux XP2 RVA 0x2cf72f0
void MapAnalysis::IdentifyChokePoints() {
    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3);
    if (log) log->Message("Choke Points");
    for (auto& cell : m_graph) {
        if (!cell.IsChokePoint()) continue;
        GameCore::PlotCoord endA;
        GameCore::PlotCoord endB;
        GameCore::PlotCoord endC;
        const uint tri = m_regions[0].FindTriangleContainingPoint(cell.Center(), endA, endB);
        if (!m_regions[0].GetVerts(tri, endA, endB, endC)) continue;

        int smallestSideLength = -1;
        GameCore::PlotCoord endpointA;
        GameCore::PlotCoord endpointB;
        GameCore::Map::FloatCoord zero(0.0f, 0.0f);
        for (uint i = 0; i < cell.m_chokePointCells.size(); i += 2) {
            for (uint j = 0; j < 2; ++j) {
                const GameCore::Map::FloatCoord& connectionCenter =
                    m_graph[cell.m_chokePointCells[i + j]].Center();
                if (GameCore::Map::intersects(cell.Center(), connectionCenter, endA, endB)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endA, endB, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endA;
                        endpointB = endB;
                    }
                } else if (GameCore::Map::intersects(cell.Center(), connectionCenter, endB, endC)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endB, endC, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endB;
                        endpointB = endC;
                    }
                } else if (GameCore::Map::intersects(cell.Center(), connectionCenter, endC, endA)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endC, endA, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endC;
                        endpointB = endA;
                    }
                }
                if (!(cell.IsRegion() && connectionCenter == cell.Center()) && smallestSideLength >= 0) continue;

                GameCore::FixedPoint bestDist(-1);
                GameCore::FixedPoint sideDist = GameCore::Map::DistToLineSq(endA, endB, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endA;
                    endpointB = endB;
                }
                sideDist = GameCore::Map::DistToLineSq(endB, endC, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endB;
                    endpointB = endC;
                }
                sideDist = GameCore::Map::DistToLineSq(endC, endA, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endC;
                    endpointB = endA;
                }
                smallestSideLength = bestDist.AsInt();
            }
            if (smallestSideLength >= 0) MarkMapCells(endpointA, endpointB, log, cell.Center(), tri);
        }
    }
}

// Linux XP2 RVA 0x2cf9850
bool MapAnalysis::MergeCells(int removeRegion, int mergeRegion, int chokePoint) {
    for (const int link : m_graph[removeRegion].m_linkedCells) {
        if (link == chokePoint || link == mergeRegion) continue;
        m_graph[mergeRegion].LinkTo(link);
        m_graph[link].LinkTo(mergeRegion);
    }
    for (auto& cell : m_graph) cell.ChangeChokePoint(removeRegion, mergeRegion);
    RemoveGraphCell(removeRegion);
    if (removeRegion == chokePoint) return true;
    if (removeRegion < chokePoint) --chokePoint;
    if (!m_graph[chokePoint].m_chokePointCells.size()) {
        RemoveGraphCell(chokePoint);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf87b0
bool MapAnalysis::MergeGraphRegions(GameCore::Interfaces::ILogFile1* log) {
    int biggestUnprunedChokePoint = -1;
    GameCore::FixedPoint chokePointRadius(0);
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].IsChokePoint()) continue;
        if (m_graph[i].HasBeenPruned()) continue;
        if (biggestUnprunedChokePoint < 0 || m_graph[i].Radius() > chokePointRadius) {
            biggestUnprunedChokePoint = i;
            chokePointRadius = m_graph[i].Radius();
        }
    }
    if (biggestUnprunedChokePoint < 0) return false;

    m_graph[biggestUnprunedChokePoint].MarkPruned();
    if (log && log->IsEnabled()) log->Message("Choke point %d", biggestUnprunedChokePoint);
    for (uint i = 0; i < m_graph[biggestUnprunedChokePoint].m_chokePointCells.size(); i += 2) {
        const int regionA = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i];
        const int regionB = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i + 1];
        const GameCore::FixedPoint regionARadius = m_graph[regionA].Radius();
        const GameCore::FixedPoint regionBRadius = m_graph[regionB].Radius();
        if (m_graph[regionA].IsChokePoint() && regionARadius > chokePointRadius) {
            continue;
        }
        if (m_graph[regionB].IsChokePoint() && regionBRadius > chokePointRadius) {
            continue;
        }
        if (regionA == biggestUnprunedChokePoint) {
            if (chokePointRadius < regionBRadius *
                    GameCore::FixedPoint(regionBRadius < regionARadius ? 0.9f : 0.85f)) {
                continue;
            }
        } else if (regionB == biggestUnprunedChokePoint) {
            if (chokePointRadius < regionARadius *
                    GameCore::FixedPoint(regionARadius < regionBRadius ? 0.9f : 0.85f)) {
                continue;
            }
        } else if (chokePointRadius < (regionARadius < regionBRadius ? regionARadius : regionBRadius) * GameCore::FixedPoint(0.9f) &&
                   chokePointRadius < (regionARadius > regionBRadius ? regionARadius : regionBRadius) * GameCore::FixedPoint(0.85f)) {
            continue;
        }

        const int regionAOrder = m_graph[regionA].Order();
        const int regionBOrder = m_graph[regionB].Order();
        (void)regionAOrder;
        (void)regionBOrder;
        bool removedChokePoint;
        if (regionARadius < regionBRadius) {
            if (log && log->IsEnabled()) log->Message("Merging %d into %d", regionA, regionB);
            removedChokePoint = MergeCells(regionA, regionB, biggestUnprunedChokePoint);
            if (regionA < biggestUnprunedChokePoint) --biggestUnprunedChokePoint;
        } else {
            if (log && log->IsEnabled()) log->Message("Merging %d into %d", regionB, regionA);
            removedChokePoint = MergeCells(regionB, regionA, biggestUnprunedChokePoint);
            if (regionB < biggestUnprunedChokePoint) --biggestUnprunedChokePoint;
        }
        if (removedChokePoint) break;
        // The next pair moves into this slot when the merged pair is removed.
        i -= 2;
    }
    return true;
}

// Linux XP2 RVA 0x2cf8d40
void MapAnalysis::MarkMapCells(const GameCore::PlotCoord& a,
                               const GameCore::PlotCoord& b,
                               GameCore::Interfaces::ILogFile1* log,
                               const GameCore::Map::FloatCoord& center,
                               uint tri) {
    String::BasicA chokeCells;
    String::BasicA logMessage;
    String::Buffer<128, String::ASCII> temp;
    chokeCells.Empty();

    GameCore::PlotCoord start = a;
    GameCore::PlotCoord end = b;
    if (a.x > b.x || (a.x == b.x && a.y > b.y)) {
        start = b;
        end = a;
    }
    const GameCore::PlotCoord delta = end - start;
    HEXVec curPos(static_cast<float>(start.x), static_cast<float>(start.y));
    HEXVec hexDelta(static_cast<float>(delta.x), static_cast<float>(delta.y));
    // IdentifyChokePoints passes two distinct vertices of a triangle.
    const int dx = std::abs(delta.x);
    const int dy = std::abs(delta.y);
    const int dz = std::abs(delta.x + delta.y);
    const int dyz = dy > dz ? dy : dz;
    const int steps = dx > dyz ? dx : dyz;
    hexDelta /= static_cast<float>(steps);

    GameCore::IDType chokedArea = GameCore::IDType(-1);
    GameCore::IDType chokedLandmass = GameCore::IDType(-1);
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    start.x = GameCore::Map::Hexspace::XToPlotX(start);
    end.x = GameCore::Map::Hexspace::XToPlotX(end);
    bool goodChokePointLine = true;
    for (int i = 0; i < steps; ++i) {
        GameCore::PlotCoord cur = GameCore::Map::HexVecIterate(curPos, hexDelta);
        temp.Format("%d:%d,", GameCore::Map::Hexspace::XToPlotX(cur.x, cur.y), cur.y);
        chokeCells.Append(temp);

        GameCore::PlotCoord chokeCell(GameCore::Map::Hexspace::XToPlotX(cur.x, cur.y), cur.y);
        if (chokeCell != start && chokeCell != end) {
            const GameCore::IDType area = map->GetPlotUnchecked(chokeCell)->GetArea()->GetID();
            if (chokedArea == GameCore::IDType(-1)) {
                chokedArea = area;
                chokedLandmass = map->GetPlotUnchecked(chokeCell)->GetLandmass()->GetID();
            } else if (chokedArea != area) {
                goodChokePointLine = false;
            }
        }
        if (std::find(m_chokePoints.begin(), m_chokePoints.end(), chokeCell) == m_chokePoints.end()) {
            m_chokePoints.push_back(chokeCell);
        }
    }

    if (goodChokePointLine) {
        const GameCore::PlotCoord endpointA(GameCore::Map::Hexspace::XToPlotX(a), a.y);
        const GameCore::PlotCoord endpointB(GameCore::Map::Hexspace::XToPlotX(b), b.y);
        const GameCore::Map::Plot::Instance* pEndA = map->GetPlotUnchecked(endpointA);
        const GameCore::Map::Plot::Instance* pEndB = map->GetPlotUnchecked(endpointB);
        ChokePointLine chokeLine(*pEndA, *pEndB, chokedArea, chokedLandmass);
        if (std::find(m_storedChokePoints.begin(), m_storedChokePoints.end(), chokeLine) == m_storedChokePoints.end()) {
            m_storedChokePoints.push_back(chokeLine);
        }
    }

    if (log && log->IsEnabled()) {
        logMessage.Format(", %3.2f:%3.2f, Tri: %d, %d:%d, %d:%d",
                          center.x.AsFloat(), center.y.AsFloat(), tri,
                          GameCore::Map::Hexspace::XToPlotX(a.x, a.y), a.y,
                          GameCore::Map::Hexspace::XToPlotX(b.x, b.y), b.y);
        log->Message("%s, %s", logMessage.c_str(), chokeCells.c_str());
    }
}

// Linux XP2 RVA 0x2cf55c0
void MapAnalysis::Uninitialize() {
    m_isInitialized = false;
    m_verts.clear();
    m_regions.clear();
    m_chokePoints.clear();
    m_storedChokePoints.clear();
    m_chokePointChains.clear();
    m_graph.clear();
}

// Linux XP2 RVA 0x2cf99a0
void MapAnalysis::RemoveGraphCell(int i) {
    for (auto& cell : m_graph) cell.RemoveLink(i);
    m_graph.erase(m_graph.begin() + i);
}

// Linux XP2 RVA 0x2cf7b00
void MapAnalysis::PruneOrphans() {
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].Order()) {
            RemoveGraphCell(i);
            --i;
        }
    }
}

// Linux XP2 RVA 0x2cf8740
void MapAnalysis::CleanGraph() {
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].IsRegion() && !m_graph[i].IsChokePoint()) {
            RemoveGraphCell(i);
            --i;
        }
    }
}

// Linux XP2 RVA 0x2cf6e50
void MapAnalysis::MakeRegions() {
    const uint extra = m_verts.size() % 3;
    const uint reserveSize = m_verts.size() / 3 + (extra != 0);
    m_regions.reserve(reserveSize);
    for (uint i = 0; i < m_verts.size();) {
        if (extra == 1 && i == 0) goto pair;
        if (i + 3 > m_verts.size() && extra) goto pair;
        m_regions.push_back(MergeRegion(m_verts, i, i + 1, int(i + 2)));
        i += 3;
        goto next;
    pair:
        m_regions.push_back(MergeRegion(m_verts, i, i + 1, -1));
        i += 2;
    next:;
    }
}

// Linux XP2 RVA 0x2cf7ec0
bool MapAnalysis::PruneLeaves() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        if (m_graph[i].Order() == 1 &&
            m_graph[i].Radius() < m_graph[m_graph[i].GetLink(0)].Radius()) {
            RemoveGraphCell(i);
            changed = true;
            --i;
        }
        ++i;
    }
    return changed;
}

// Linux XP2 RVA 0x2cf7fb0
bool MapAnalysis::PruneSmallRegions() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        if (m_graph[i].Order() == 1 && m_graph[i].Radius() < FixedPoint(1.5f)) {
            RemoveGraphCell(i);
            changed = true;
            --i;
        }
        ++i;
    }
    return changed;
}

// Linux XP2 RVA 0x2cf8080
void MapAnalysis::MarkRegions() {
    for (auto& cell : m_graph) {
        if (cell.Order() != 2) {
            cell.MakeRegionNode();
        } else {
            const auto radSq = cell.Radius() * cell.Radius() * FixedPoint(3);
            bool isRegion = radSq > FixedPoint(12.0f);
            if (isRegion) {
                for (const auto& check : m_graph) {
                    FloatCoord delta;
                    delta.x = cell.Center().x - check.Center().x;
                    delta.y = cell.Center().y - check.Center().y;
                    const auto distSq = (delta.x + delta.y / FixedPoint(2)) *
                                        (delta.x + delta.y / FixedPoint(2)) * FixedPoint(3) +
                                        delta.y * delta.y * FixedPoint(2.25f);
                    if (distSq > FixedPoint(0.0f) && distSq <= radSq) {
                        if (check.Radius() >= cell.Radius()) {
                            isRegion = false;
                            break;
                        }
                    }
                }
            }
            if (isRegion) cell.MakeRegionNode();
        }
    }
}

// Linux XP2 RVA 0x2cf83d0
void MapAnalysis::FindChokePoints() {
    const int size = m_graph.size();
    for (int i = 0; i < size; ++i) {
        if (!m_graph[i].IsRegion()) continue;
        const uint order = m_graph[i].Order();
        for (uint j = 0; j < order; ++j) {
            auto radius = m_graph[i].Radius();
            int minimum = i;
            int previous = i;
            int next = m_graph[i].GetLink(j);
            while (!m_graph[next].IsRegion()) {
                if (m_graph[next].Radius() <= radius) {
                    radius = m_graph[next].Radius();
                    minimum = next;
                }
                const bool forward = m_graph[next].GetLink(0) == previous;
                const int outgoing = m_graph[next].GetLink(forward);
                previous = next;
                next = outgoing;
            }
            if (m_graph[next].Radius() < radius) {
                radius = m_graph[next].Radius();
                minimum = next;
            }
            if (next <= i) continue;
            m_graph[minimum].MakeChokePoint(i, next);
            uint k = 0;
            while (k < m_graph[i].Order()) {
                if (m_graph[i].GetLink(k) == minimum) goto nextEndpoint;
                ++k;
            }
            if (minimum != i) {
                m_graph[minimum].LinkTo(i);
                m_graph[i].LinkTo(minimum);
            }
        nextEndpoint:
            k = 0;
            while (k < m_graph[next].Order()) {
                if (m_graph[next].GetLink(k) == minimum) goto nextPair;
                ++k;
            }
            if (minimum != next) {
                m_graph[next].LinkTo(minimum);
                m_graph[minimum].LinkTo(next);
            }
        nextPair:;
        }
    }
}

MapAnalysis::~MapAnalysis() = default;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf0bc0
bool VertOrderLeft(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    if (b.x == a.x) {
        if (a.y % 2 == b.y % 2) return b.y > a.y;
        return !(a.y % 2);
    }
    return a.x < b.x;
}

// Linux XP2 RVA 0x2cf0c00
GameCore::PlotCoord CoordToPlot(const FloatCoord& coord, FloatCoord& delta, bool findCenter) {
    int baseY = coord.y.Floor();
    int baseX = coord.x.Floor();
    GameCore::FixedPoint deltaX = coord.x - GameCore::FixedPoint(baseX);
    GameCore::FixedPoint deltaY = coord.y - GameCore::FixedPoint(baseY);
    baseX += baseY >= 0 ? (baseY >> 1) : (baseY - 1) / 2;
    if (findCenter) {
        if ((deltaY < GameCore::FixedPoint(0.3333f) && deltaX > GameCore::FixedPoint((1.0f - deltaY.AsFloat()) * 0.5f)) ||
            (deltaX >= deltaY && deltaY >= GameCore::FixedPoint(0.3333f) && deltaY < GameCore::FixedPoint(0.6667f) &&
             deltaY < GameCore::FixedPoint((2.0f - deltaX.AsFloat()) * 0.5f))) {
            ++baseX;
            deltaX -= GameCore::FixedPoint(1.0f);
        } else if ((deltaX < GameCore::FixedPoint(0.3333f) && deltaY > GameCore::FixedPoint((1.0f - deltaX.AsFloat()) * 0.5f)) ||
                   (deltaX < deltaY && deltaX >= GameCore::FixedPoint(0.3333f) && deltaY >= GameCore::FixedPoint(0.3333f) && deltaY < GameCore::FixedPoint(0.6667f) &&
                    deltaX < GameCore::FixedPoint((2.0f - deltaY.AsFloat()) * 0.5f))) {
            baseX += baseY % 2;
            ++baseY;
            deltaY -= GameCore::FixedPoint(1.0f);
        } else if (deltaX > GameCore::FixedPoint(0.5f) || deltaY > GameCore::FixedPoint(0.5f)) {
            baseX += baseY % 2 + 1;
            ++baseY;
            deltaX -= GameCore::FixedPoint(1.0f);
            deltaY -= GameCore::FixedPoint(1.0f);
        }
    }
    delta.x = deltaX;
    delta.y = deltaY;
    return {baseX, baseY};
}

// Linux XP2 RVA 0x2cf12b0
bool onSegment(const FloatCoord& a, const GameCore::PlotCoord& x, const GameCore::PlotCoord& y) {
    if ((a.x == GameCore::FixedPoint(x.x) && a.y == GameCore::FixedPoint(x.y)) ||
        (a.x == GameCore::FixedPoint(y.y) && a.y == GameCore::FixedPoint(y.y))) return false;
    if (a.x * GameCore::FixedPoint(2) + a.y <=
            GameCore::FixedPoint(2 * x.x + x.y > 2 * y.x + y.y ? 2 * x.x + x.y : 2 * y.x + y.y) &&
        a.x * GameCore::FixedPoint(2) + a.y >=
            GameCore::FixedPoint(2 * x.x + x.y < 2 * y.x + y.y ? 2 * x.x + x.y : 2 * y.x + y.y) &&
        a.y <= GameCore::FixedPoint(x.y > y.y ? x.y : y.y) &&
        a.y >= GameCore::FixedPoint(x.y < y.y ? x.y : y.y)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf14b0
bool onSegment(const GameCore::PlotCoord& a, const FloatCoord& x, const FloatCoord& y) {
    return static_cast<float>(a.x) == x.x.AsFloat() && static_cast<float>(a.y) == x.y.AsFloat() || static_cast<float>(a.x) == y.y.AsFloat() && static_cast<float>(a.y) == y.y.AsFloat() ? false : static_cast<float>(2 * a.x + a.y) <=
               (x.x * GameCore::FixedPoint(2) + x.y > y.x * GameCore::FixedPoint(2) + y.y
                    ? x.x * GameCore::FixedPoint(2) + x.y : y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           static_cast<float>(2 * a.x + a.y) >=
               (x.x * GameCore::FixedPoint(2) + x.y < y.x * GameCore::FixedPoint(2) + y.y
                    ? x.x * GameCore::FixedPoint(2) + x.y : y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           static_cast<float>(a.y) <= (x.y > y.y ? x.y : y.y).AsFloat() &&
           static_cast<float>(a.y) >= (x.y < y.y ? x.y : y.y).AsFloat();
}

// Linux XP2 RVA 0x2cf9600
GameCore::FixedPoint DistToLineSq(const GameCore::PlotCoord& endA,
                                  const GameCore::PlotCoord& endB,
                                  const FloatCoord& point) {
    const GameCore::FixedPoint deltaX(
        static_cast<float>(endB.x - endA.x) + static_cast<float>(endB.y - endA.y) * 0.5f);
    const GameCore::FixedPoint rawDeltaY(static_cast<float>(endB.y - endA.y));
    const GameCore::FixedPoint pointX = point.x + point.y / GameCore::FixedPoint(2);
    const GameCore::FixedPoint rawPointY = point.y;
    const GameCore::FixedPoint rawNumerator =
        pointX * rawDeltaY - rawPointY * deltaX -
        GameCore::FixedPoint((static_cast<float>(endA.x) +
                              static_cast<float>(endA.y) * 0.5f) * static_cast<float>(endB.y)) +
        GameCore::FixedPoint((static_cast<float>(endB.x) +
                              static_cast<float>(endB.y) * 0.5f) * static_cast<float>(endA.y));
    return rawNumerator * rawNumerator * GameCore::FixedPoint(0.75f) /
        (deltaX * deltaX + rawDeltaY * rawDeltaY * GameCore::FixedPoint(0.75f));
}

extern CircumCircleFuncPtr CircumCircleFunc;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf1030
MergeRegion::MergeRegion(const GameCore::Map::PlotList & verts, int a, int b, int c)
    : m_pVerts(&verts) {
    m_vertIndices.push_back(a);
    if (b > 0) m_vertIndices.push_back(b);
    if (c > 0) m_vertIndices.push_back(c);
    m_edges.reserve(3);
    if (m_vertIndices.size() > 1) {
        m_edges.push_back();
        m_edges.back().verts[0] = 0;
        m_edges.back().verts[1] = 1;
    }
    if (m_vertIndices.size() > 2) {
        if (MapAnalysis::orientation(verts[a], verts[b], verts[c])) {
            m_edges.push_back();
            m_edges.back().verts[0] = 2;
            m_edges.back().verts[1] = 0;
            m_triangles.push_back();
            m_triangles.back().edges[0] = 0;
            m_triangles.back().edges[1] = 1;
            m_triangles.back().edges[2] = 2;
        }
        m_edges.push_back();
        m_edges.back().verts[0] = 1;
        m_edges.back().verts[1] = 2;
    }
}

// Linux XP2 RVA 0x2cf1ab0
MergeRegion::MergeRegion(const GameCore::Map::PlotList & verts, MergeRegion & left,
                         MergeRegion & right)
    : m_pVerts(&verts) {
    eastl::vector<int, eastl::allocator> leftVertsFromBottom(left.m_vertIndices);
    std::stable_sort(leftVertsFromBottom.begin(), leftVertsFromBottom.end(),
                     // Linux XP2 RVA 0x2cf9b60
                     [&verts](const int & a, const int & b) {
                         if (verts[a].y != verts[b].y) return verts[a].y < verts[b].y;
                         return verts[a].x < verts[b].x;
                     });

    eastl::vector<int, eastl::allocator> rightVertsFromBottom(right.m_vertIndices);
    std::stable_sort(rightVertsFromBottom.begin(), rightVertsFromBottom.end(),
                     // Linux XP2 RVA 0x2cfa780
                     [&verts](const int & a, const int & b) {
                         if (verts[a].y != verts[b].y) return verts[a].y < verts[b].y;
                         return verts[a].x < verts[b].x;
                     });

    uint leftVert = 0;
    uint rightVert = 0;
    while (leftVert < leftVertsFromBottom.size() &&
           rightVert < rightVertsFromBottom.size()) {
        bool validEdge = true;
        for (Edge edge : left.m_edges) {
            if (MapAnalysis::intersects(verts[leftVertsFromBottom[leftVert]], verts[rightVertsFromBottom[rightVert]],
                                        verts[left.m_vertIndices[edge.verts[0]]],
                                        verts[left.m_vertIndices[edge.verts[1]]])) {
                validEdge = false;
                break;
            }
        }
        if (validEdge) {
            for (Edge edge : right.m_edges) {
                if (MapAnalysis::intersects(verts[leftVertsFromBottom[leftVert]], verts[rightVertsFromBottom[rightVert]],
                                            verts[right.m_vertIndices[edge.verts[0]]],
                                            verts[right.m_vertIndices[edge.verts[1]]])) {
                    validEdge = false;
                    break;
                }
            }
        }
        if (!validEdge) {
            if (leftVert + 1 == leftVertsFromBottom.size()) {
                ++rightVert;
            } else if (rightVert + 1 == rightVertsFromBottom.size()) {
                ++leftVert;
            } else if (verts[leftVertsFromBottom[leftVert + 1]].y < verts[rightVertsFromBottom[rightVert + 1]].y) {
                ++leftVert;
            } else if (verts[rightVertsFromBottom[rightVert + 1]].y < verts[leftVertsFromBottom[leftVert + 1]].y) {
                ++rightVert;
            } else if (verts[leftVertsFromBottom[leftVert + 1]].x < verts[rightVertsFromBottom[rightVert + 1]].x) {
                ++leftVert;
            } else {
                ++rightVert;
            }
        } else {
            m_lrEdges.push_back();
            for (uint i = 0; i < left.m_vertIndices.size(); ++i) {
                if (leftVertsFromBottom[leftVert] == left.m_vertIndices[i]) {
                    m_lrEdges.back().verts[0] = i;
                    break;
                }
            }
            for (uint i = 0; i < right.m_vertIndices.size(); ++i) {
                if (rightVertsFromBottom[rightVert] == right.m_vertIndices[i]) {
                    m_lrEdges.back().verts[1] = i;
                    break;
                }
            }
            break;
        }
    }

    if (m_lrEdges.size() > 0) {
        eastl::fixed_vector<int, 16, true, eastl::allocator> omitFromConsiderationScratch;
        while (MakeTriangle(left, right, omitFromConsiderationScratch)) {}
    }

    uint numLeftIndices = left.m_vertIndices.size();
    uint numLrEdges = m_lrEdges.size();
    uint numLeftEdges = left.m_edges.size();
    std::swap(m_vertIndices, left.m_vertIndices);
    std::swap(m_edges, left.m_edges);
    std::swap(m_triangles, left.m_triangles);
    m_vertIndices.insert(m_vertIndices.end(), right.m_vertIndices.begin(), right.m_vertIndices.end());
    for (Edge & edge : right.m_edges) {
        edge.verts[0] += numLeftIndices;
        edge.verts[1] += numLeftIndices;
    }
    for (Edge & edge : m_lrEdges) edge.verts[1] += numLeftIndices;
    m_edges.insert(m_edges.end(), m_lrEdges.begin(), m_lrEdges.end());
    m_edges.insert(m_edges.end(), right.m_edges.begin(), right.m_edges.end());

    for (TempTri & temp : m_lrTris) {
        m_triangles.push_back();
        m_triangles.back().edges[0] = temp.edges[0] +
            (temp.right[0] ? numLeftEdges + numLrEdges : (!temp.left[0] ? numLeftEdges : 0));
        m_triangles.back().edges[1] = temp.edges[1] +
            (temp.right[1] ? numLeftEdges + numLrEdges : (!temp.left[1] ? numLeftEdges : 0));
        m_triangles.back().edges[2] = temp.edges[2] +
            (temp.right[2] ? numLeftEdges + numLrEdges : (!temp.left[2] ? numLeftEdges : 0));
    }
    for (Tri & tri : right.m_triangles) {
        tri.edges[0] += numLeftEdges + numLrEdges;
        tri.edges[1] += numLeftEdges + numLrEdges;
        tri.edges[2] += numLeftEdges + numLrEdges;
    }
    m_triangles.insert(m_triangles.end(), right.m_triangles.begin(), right.m_triangles.end());
    m_lrEdges.clear();
    m_lrTris.clear();
}

// Linux XP2 RVA 0x2cf2580
bool MergeRegion::MakeTriangle(MergeRegion & left, MergeRegion & right,
                               eastl::fixed_vector<int, 16, true, eastl::allocator> & omitFromConsiderationScratch) {
    const Edge curEdge = m_lrEdges.back();
    const int leftEnd = curEdge.verts[0];
    const int rightEnd = curEdge.verts[1];
    omitFromConsiderationScratch.clear();
    const GameCore::PlotCoord ab = m_pVerts->at(left.m_vertIndices[leftEnd]) -
                                   m_pVerts->at(right.m_vertIndices[rightEnd]);

    int rightSideCandidate = -1;
    int leftSideCandidate = -1;
    while (rightSideCandidate == -1) {
        float bestCos = 0.0f, nextBestCos = 0.0f;
        float bestSideLength = 0.0f, nextBestSideLength = 0.0f;
        int bestCandidate = -1, nextBestCandidate = -1;
        const int rightIndices = right.m_vertIndices.size();
        auto & redges = right.m_edges;
        const uint rvisize = right.m_vertIndices.size();
        const std::size_t allocSize = static_cast<std::size_t>(rvisize) * rvisize * sizeof(int);
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, 1));
        for (uint i = 0; i < redges.size(); ++i) {
            reverseEdgeLookup[redges[i].verts[0] * rvisize + redges[i].verts[1]] = 1;
        }
        for (int i = 0; rightIndices > i; ++i) {
            if (i == rightEnd || std::find(omitFromConsiderationScratch.begin(), omitFromConsiderationScratch.end(), i)
                                    != omitFromConsiderationScratch.end()) continue;
            bool isConnected = false;
            if (reverseEdgeLookup[i * rvisize + rightEnd] != 0 ||
                reverseEdgeLookup[rightEnd * rvisize + i] != 0) {
                isConnected = true;
            }
            if (!isConnected) continue;
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                      m_pVerts->at(right.m_vertIndices[rightEnd]),
                                         m_pVerts->at(right.m_vertIndices[i])) != 2) continue;
            const GameCore::PlotCoord bc = m_pVerts->at(right.m_vertIndices[i]) - m_pVerts->at(right.m_vertIndices[rightEnd]);
            const float bcLength = std::sqrt(HexMagnitudeSq(bc));
            const float cosine = HexDotProduct(ab, bc) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestSideLength = bestSideLength;
                nextBestCos = bestCos;
                nextBestCandidate = bestCandidate;
                bestSideLength = bcLength;
                bestCos = cosine;
                bestCandidate = i;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestSideLength = bcLength;
                nextBestCos = cosine;
                nextBestCandidate = i;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate == -1) break;
        if (nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(right.m_vertIndices[bestCandidate]),
                       m_pVerts->at(right.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.base_type::push_back(bestCandidate);
            for (uint i = 0; i < redges.size(); ++i) {
                const Edge edge = redges[i];
                if ((edge.verts[0] == bestCandidate || edge.verts[1] == bestCandidate) &&
                    (edge.verts[0] == rightEnd || edge.verts[1] == rightEnd)) {
                    for (auto tri = right.m_triangles.begin(); tri != right.m_triangles.end();) {
                        if (tri->edges[0] == i || tri->edges[1] == i || tri->edges[2] == i)
                            tri = right.m_triangles.erase(tri);
                        else
                            ++tri;
                    }
                    for (auto tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                        if (tri->right[0] && tri->edges[0] == i)
                            tri = m_lrTris.erase(tri);
                        else
                            ++tri;
                    }
                    for (Tri & rightTri : right.m_triangles) {
                        if (rightTri.edges[0] >= i) --rightTri.edges[0];
                        if (rightTri.edges[1] >= i) --rightTri.edges[1];
                        if (rightTri.edges[2] >= i) --rightTri.edges[2];
                    }
                    for (TempTri & lrTri : m_lrTris) {
                        if (lrTri.right[0] && lrTri.edges[0] >= i) --lrTri.edges[0];
                        if (lrTri.right[1] && lrTri.edges[1] >= i) --lrTri.edges[1];
                        if (lrTri.right[2] && lrTri.edges[2] >= i) --lrTri.edges[2];
                    }
                    redges.erase(redges.begin() + i);
                    break;
                }
            }
        } else {
            rightSideCandidate = bestCandidate;
        }
    }

    omitFromConsiderationScratch.clear();
    while (leftSideCandidate == -1) {
        float bestCos = 0.0f, nextBestCos = 0.0f;
        float bestSideLength = 0.0f, nextBestSideLength = 0.0f;
        int bestCandidate = -1, nextBestCandidate = -1;
        const int leftIndices = left.m_vertIndices.size();
        auto & ledges = left.m_edges;
        const uint lvisize = left.m_vertIndices.size();
        const std::size_t allocSize = static_cast<std::size_t>(lvisize) * lvisize * sizeof(int);
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, 1));
        for (uint i = 0; i < ledges.size(); ++i) {
            reverseEdgeLookup[ledges[i].verts[0] * lvisize + ledges[i].verts[1]] = 1;
        }
        for (int i = 0; i < leftIndices; ++i) {
            if (i == leftEnd || std::find(omitFromConsiderationScratch.begin(), omitFromConsiderationScratch.end(), i)
                                    != omitFromConsiderationScratch.end()) continue;
            bool isConnected = false;
            if (reverseEdgeLookup[i * lvisize + leftEnd] != 0 ||
                reverseEdgeLookup[leftEnd * lvisize + i] != 0) {
                isConnected = true;
            }
            if (!isConnected) continue;
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                      m_pVerts->at(right.m_vertIndices[rightEnd]),
                                         m_pVerts->at(left.m_vertIndices[i])) != 2) continue;
            const GameCore::PlotCoord bc = m_pVerts->at(left.m_vertIndices[leftEnd]) - m_pVerts->at(left.m_vertIndices[i]);
            const float bcLength = std::sqrt(HexMagnitudeSq(bc));
            const float cosine = HexDotProduct(ab, bc) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestSideLength = bestSideLength;
                nextBestCos = bestCos;
                nextBestCandidate = bestCandidate;
                bestSideLength = bcLength;
                bestCos = cosine;
                bestCandidate = i;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestSideLength = bcLength;
                nextBestCos = cosine;
                nextBestCandidate = i;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate == -1) break;
        if (nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(left.m_vertIndices[bestCandidate]),
                       m_pVerts->at(left.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.base_type::push_back(bestCandidate);
            for (uint i = 0; i < ledges.size(); ++i) {
                const Edge edge = ledges[i];
                if ((edge.verts[0] == bestCandidate || edge.verts[1] == bestCandidate) &&
                    (edge.verts[0] == leftEnd || edge.verts[1] == leftEnd)) {
                    for (auto tri = left.m_triangles.begin(); tri != left.m_triangles.end();) {
                        if (tri->edges[0] == i || tri->edges[1] == i || tri->edges[2] == i)
                            tri = left.m_triangles.erase(tri);
                        else
                            ++tri;
                    }
                    for (auto tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                        if (tri->left[0] && tri->edges[0] == i)
                            tri = m_lrTris.erase(tri);
                        else
                            ++tri;
                    }
                    for (Tri & leftTri : left.m_triangles) {
                        if (leftTri.edges[0] >= i) --leftTri.edges[0];
                        if (leftTri.edges[1] >= i) --leftTri.edges[1];
                        if (leftTri.edges[2] >= i) --leftTri.edges[2];
                    }
                    for (TempTri & lrTri : m_lrTris) {
                        if (lrTri.left[0] && lrTri.edges[0] >= i) --lrTri.edges[0];
                        if (lrTri.left[1] && lrTri.edges[1] >= i) --lrTri.edges[1];
                        if (lrTri.left[2] && lrTri.edges[2] >= i) --lrTri.edges[2];
                    }
                    ledges.erase(ledges.begin() + i);
                    break;
                }
            }
        } else {
            leftSideCandidate = bestCandidate;
        }
    }

    if (leftSideCandidate == -1) {
        if (rightSideCandidate == -1) return false;
        m_lrEdges.push_back();
        m_lrEdges.back().verts[0] = leftEnd;
        m_lrEdges.back().verts[1] = rightSideCandidate;
        m_lrTris.push_back();
        m_lrTris.back().edges[0] = -1;
        m_lrTris.back().left[0] = false;
        m_lrTris.back().right[0] = true;
        for (uint i = 0; i < right.m_edges.size(); ++i) {
            if ((right.m_edges[i].verts[0] == rightEnd || right.m_edges[i].verts[0] == rightSideCandidate) &&
                (right.m_edges[i].verts[1] == rightEnd || right.m_edges[i].verts[1] == rightSideCandidate)) {
                m_lrTris.back().edges[0] = i;
            }
        }
        m_lrTris.back().edges[1] = m_lrEdges.size() - 1;
        m_lrTris.back().left[1] = false;
        m_lrTris.back().right[1] = false;
        m_lrTris.back().edges[2] = m_lrEdges.size() - 2;
        m_lrTris.back().left[2] = false;
        m_lrTris.back().right[2] = false;
    } else if (rightSideCandidate == -1) {
        m_lrEdges.push_back();
        m_lrEdges.back().verts[0] = leftSideCandidate;
        m_lrEdges.back().verts[1] = rightEnd;
        m_lrTris.push_back();
        m_lrTris.back().edges[0] = -1;
        m_lrTris.back().left[0] = true;
        m_lrTris.back().right[0] = false;
        for (uint i = 0; i < left.m_edges.size(); ++i) {
            if ((left.m_edges[i].verts[0] == leftEnd || left.m_edges[i].verts[0] == leftSideCandidate) &&
                (left.m_edges[i].verts[1] == leftEnd || left.m_edges[i].verts[1] == leftSideCandidate)) {
                m_lrTris.back().edges[0] = i;
            }
        }
        m_lrTris.back().edges[1] = m_lrEdges.size() - 2;
        m_lrTris.back().left[1] = false;
        m_lrTris.back().right[1] = false;
        m_lrTris.back().edges[2] = m_lrEdges.size() - 1;
        m_lrTris.back().left[2] = false;
        m_lrTris.back().right[2] = false;
    } else {
        m_lrEdges.push_back();
        if (IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                          m_pVerts->at(right.m_vertIndices[rightEnd]),
                          m_pVerts->at(right.m_vertIndices[rightSideCandidate]),
                          m_pVerts->at(left.m_vertIndices[leftSideCandidate]))) {
            m_lrEdges.back().verts[0] = leftSideCandidate;
            m_lrEdges.back().verts[1] = rightEnd;
            m_lrTris.push_back();
            m_lrTris.back().edges[0] = -1;
            m_lrTris.back().left[0] = true;
            m_lrTris.back().right[0] = false;
            for (uint i = 0; i < left.m_edges.size(); ++i) {
                if ((left.m_edges[i].verts[0] == leftEnd || left.m_edges[i].verts[0] == leftSideCandidate) &&
                    (left.m_edges[i].verts[1] == leftEnd || left.m_edges[i].verts[1] == leftSideCandidate)) {
                    m_lrTris.back().edges[0] = i;
                }
            }
            m_lrTris.back().edges[1] = m_lrEdges.size() - 2;
            m_lrTris.back().left[1] = false;
            m_lrTris.back().right[1] = false;
            m_lrTris.back().edges[2] = m_lrEdges.size() - 1;
            m_lrTris.back().left[2] = false;
            m_lrTris.back().right[2] = false;
        } else {
            m_lrEdges.back().verts[0] = leftEnd;
            m_lrEdges.back().verts[1] = rightSideCandidate;
            m_lrTris.push_back();
            m_lrTris.back().edges[0] = -1;
            m_lrTris.back().left[0] = false;
            m_lrTris.back().right[0] = true;
            for (uint i = 0; i < right.m_edges.size(); ++i) {
                if ((right.m_edges[i].verts[0] == rightEnd || right.m_edges[i].verts[0] == rightSideCandidate) &&
                    (right.m_edges[i].verts[1] == rightEnd || right.m_edges[i].verts[1] == rightSideCandidate)) {
                    m_lrTris.back().edges[0] = i;
                }
            }
            m_lrTris.back().edges[1] = m_lrEdges.size() - 1;
            m_lrTris.back().left[1] = false;
            m_lrTris.back().right[1] = false;
            m_lrTris.back().edges[2] = m_lrEdges.size() - 2;
            m_lrTris.back().left[2] = false;
            m_lrTris.back().right[2] = false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2cf3a80
void MergeRegion::PruneUnitFaces() {
    Tri * faceIt = m_triangles.begin();
    while (faceIt != m_triangles.end()) {
        bool oneLongFace = false;
        bool isUnitFace = true;
        for (unsigned int edgeIt : faceIt->edges) {
            if (std::fabs(HexMagnitudeSq(
                    m_pVerts->at(m_edges[edgeIt].verts[0]) -
                    m_pVerts->at(m_edges[edgeIt].verts[1])) - 3.0f) > 0.001f) {
                if (oneLongFace || !(std::fabs(HexMagnitudeSq(
                        m_pVerts->at(m_edges[edgeIt].verts[0]) -
                        m_pVerts->at(m_edges[edgeIt].verts[1])) - 9.0f) < 0.001f)) {
                    isUnitFace = false;
                    break;
                }
                oneLongFace = true;
            }
        }
        if (isUnitFace) faceIt = m_triangles.erase(faceIt);
        else ++faceIt;
    }
}

// Linux XP2 RVA 0x2cf3c50
void MergeRegion::LogRegion() {
    if (!Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3u)) return;
    for (uint i = 0; i < m_triangles.size(); ++i) {
        const int a = m_edges[m_triangles[i].edges[0]].verts[0];
        const int b = m_edges[m_triangles[i].edges[0]].verts[1];
        int c = m_edges[m_triangles[i].edges[1]].verts[0];
        const int other = m_edges[m_triangles[i].edges[1]].verts[1];
        if (c == a || c == b) c = other;
        m_edges[m_triangles[i].edges[2]].verts[0];
        m_edges[m_triangles[i].edges[2]].verts[1];
        const PlotCoord& plotA = m_pVerts->at(m_vertIndices[a]);
        const PlotCoord& plotB = m_pVerts->at(m_vertIndices[b]);
        const PlotCoord& plotC = m_pVerts->at(m_vertIndices[c]);
        Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3u)->Message(", %d:%d, %d:%d, %d:%d", Hexspace::XToPlotX(plotA.x, plotA.y), plotA.y,
                     Hexspace::XToPlotX(plotB.x, plotB.y), plotB.y, Hexspace::XToPlotX(plotC.x, plotC.y), plotC.y);
    }
}

// Linux XP2 RVA 0x2cf3e70
void MergeRegion::CreateDualGraph(GameCore::Map::RegionGraph & graph) {
    graph.reserve(m_triangles.size());
    GameCore::FixedPoint radius;
    FloatCoord center;
    for (uint i = 0; i < m_triangles.size(); ++i) {
        int vertA = m_edges[m_triangles[i].edges[0]].verts[0];
        int vertB = m_edges[m_triangles[i].edges[0]].verts[1];
        int vertC = m_edges[m_triangles[i].edges[1]].verts[0];
        if (vertC == vertA || vertC == vertB)
            vertC = m_edges[m_triangles[i].edges[1]].verts[1];
        if (!CircumCircleFunc(m_pVerts->at(m_vertIndices[vertA]),
                              m_pVerts->at(m_vertIndices[vertB]),
                              m_pVerts->at(m_vertIndices[vertC]), center, radius))
            continue;

        int cell = -1;
        for (uint graphCell = 0; graphCell < graph.size(); ++graphCell) {
            if ((graph[graphCell].Center().x - center.x).Abs() < GameCore::FixedPoint(0.001f) &&
                (graph[graphCell].Center().y - center.y).Abs() < GameCore::FixedPoint(0.001f)) {
                cell = graphCell;
                m_triangles[i].dualCell = cell;
                graph[graphCell].AddFace(i);
                break;
            }
        }
        if (cell == -1) {
            cell = graph.size();
            m_triangles[i].dualCell = cell;
            graph.push_back();
            graph.back().Set(center, radius, i);
        }

        const uint edgeA = m_triangles[i].edges[0];
        const uint edgeB = m_triangles[i].edges[1];
        const uint edgeC = m_triangles[i].edges[2];
        for (uint j = 0; j < i; ++j) {
            for (uint edge = 0; edge < 3; ++edge) {
                const Edge & edgeRef = m_edges[m_triangles[j].edges[edge]];
                const GameCore::PlotCoord testEdge =
                    m_pVerts->at(m_vertIndices[edgeRef.verts[0]]) -
                    m_pVerts->at(m_vertIndices[edgeRef.verts[1]]);
                if (std::fabs(HexMagnitudeSq(testEdge) - 3.0f) < 0.001f) continue;
                if (m_triangles[j].edges[edge] == edgeA || m_triangles[j].edges[edge] == edgeB ||
                    m_triangles[j].edges[edge] == edgeC) {
                    int graphCell = m_triangles[j].dualCell;
                    if (cell != graphCell) {
                        graph[cell].LinkTo(graphCell);
                        graph[graphCell].LinkTo(cell);
                    }
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2cf4440
uint MergeRegion::FindTriangleContainingPoint(const FloatCoord & point,
                                              GameCore::PlotCoord & endPointA,
                                              GameCore::PlotCoord & endPointB) {
    for (uint i = 0; i < m_triangles.size(); ++i) {
        const Edge & edge0 = m_edges[m_triangles[i].edges[0]];
        const Edge & edge1 = m_edges[m_triangles[i].edges[1]];
        const GameCore::PlotCoord & vertA = m_pVerts->at(m_vertIndices[edge0.verts[0]]);
        const GameCore::PlotCoord & vertB = m_pVerts->at(m_vertIndices[edge0.verts[1]]);
        const GameCore::PlotCoord & vertC = (edge0.verts[0] == edge1.verts[0] || edge0.verts[1] == edge1.verts[0])
            ? m_pVerts->at(m_vertIndices[edge1.verts[1]])
            : m_pVerts->at(m_vertIndices[edge1.verts[0]]);
        GameCore::PlotCoord vecBA = vertB - vertA;
        GameCore::PlotCoord vecCA = vertC - vertA;
        GameCore::FixedPoint a = (Cross(point, vecCA) - Cross(vertA, vecCA)) /
                                 Cross(vecBA, vecCA);
        GameCore::FixedPoint b = -(Cross(point, vecBA) - Cross(vertA, vecBA)) /
                                 Cross(vecBA, vecCA);
        if (a >= GameCore::FixedPoint(0.0f) && b >= GameCore::FixedPoint(0.0f) &&
            a + b <= GameCore::FixedPoint(1.0f)) {
            GameCore::FixedPoint bestDist(-1);
            GameCore::FixedPoint dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertA.x),
                                 point.y - GameCore::FixedPoint(vertA.y)), vertB - vertA).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertB - vertA)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertA;
                endPointB = vertB;
            }
            dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertB.x),
                                 point.y - GameCore::FixedPoint(vertB.y)), vertC - vertB).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertC - vertB)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertB;
                endPointB = vertC;
            }
            dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertC.x),
                                 point.y - GameCore::FixedPoint(vertC.y)), vertA - vertC).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertA - vertC)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertC;
                endPointB = vertA;
            }
            return i;
        }
    }
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2cf37d0
MergeRegion::MergeRegion(GameCore::Map::MergeRegion && rhs) : m_pVerts(rhs.m_pVerts) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2cf3890
GameCore::Map::MergeRegion & MergeRegion::operator=(GameCore::Map::MergeRegion && rhs) {
    if (this == &rhs) return *this;
    m_pVerts = rhs.m_pVerts;
    m_vertIndices = std::move(rhs.m_vertIndices);
    m_edges = std::move(rhs.m_edges);
    m_triangles = std::move(rhs.m_triangles);
    m_lrEdges = std::move(rhs.m_lrEdges);
    m_lrTris = std::move(rhs.m_lrTris);
    return *this;
}

} // namespace GameCore::Map

// Emitted first, so that the compiler knows it cannot throw.
template FixedPointT<8>::FixedPointT(int);

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4e50
GameCore::Map::RegionCell & RegionCell::operator=(GameCore::Map::RegionCell && rhs) {
    if (this == &rhs) return *this;
    m_hexCoord = rhs.m_hexCoord;
    m_radius = rhs.m_radius;
    m_regionFaces = std::move(rhs.m_regionFaces);
    m_linkedCells = std::move(rhs.m_linkedCells);
    m_chokePointCells = std::move(rhs.m_chokePointCells);
    m_isRegion = rhs.m_isRegion;
    m_isChokePoint = rhs.m_isChokePoint;
    m_hasBeenPruned = rhs.m_hasBeenPruned;
    return *this;
}

// Linux XP2 RVA 0x2cf4ec0
void RegionCell::Log(Interfaces::ILogFile1* log) {
    if (!log || !log->IsEnabled()) return;
    ::String::Buffer<128, ::String::ASCII> text;
    eastl::fixed_string<char, 512, true> links;
    eastl::fixed_string<char, 512, true> chokePoints;
    for (const int cell : m_linkedCells) {
        text.Format("%d: ", cell);
        links.append(text.c_str(), text.GetLength());
    }
    FloatCoord delta;
    PlotCoord plot = CoordToPlot(m_hexCoord, delta, false);
    const FixedPoint y = delta.y + FixedPoint(plot.y);
    const FixedPoint x = delta.x + FixedPoint(plot.x);
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        text.Format("%d-%d: ", m_chokePointCells[i], m_chokePointCells[i + 1]);
        chokePoints.append(text.c_str(), text.GetLength());
    }
    char* region = "";
    if (m_isRegion) region = "REGION";
    char* choke = "";
    if (m_isChokePoint) choke = "CHOKE";
    log->Message(", %3.2f:%3.2f, %3.2f, %s, %s, %s, %s", x.AsFloat(), y.AsFloat(), m_radius.AsFloat(), links.c_str(),
                 region, choke, chokePoints.c_str());
}

// Linux XP2 RVA 0x2cf5270
void RegionCell::RemoveLink(int link) {
    for (auto it = m_linkedCells.begin(); it != m_linkedCells.end();) {
        if (*it == link) {
            it = m_linkedCells.erase(it);
        } else {
            if (*it > link) --*it;
            ++it;
        }
    }
    for (uint i = 0; i < m_chokePointCells.size();) {
        if (m_chokePointCells[i] == link || m_chokePointCells[i + 1] == link) {
            m_chokePointCells.erase(m_chokePointCells.begin() + (i + 1));
            m_chokePointCells.erase(m_chokePointCells.begin() + i);
        } else {
            if (m_chokePointCells[i] > link) --m_chokePointCells[i];
            if (m_chokePointCells[i + 1] > link) --m_chokePointCells[i + 1];
            i += 2;
        }
    }
}

RegionCell::RegionCell(GameCore::Map::RegionCell && other)
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {
    *this = std::move(other);
}

// Linux XP2 RVA 0x2cf19a0
bool intersects(const FloatCoord& p1, const FloatCoord& p2,
                const GameCore::PlotCoord& q1, const GameCore::PlotCoord& q2) {
    const int orient1 = orientation(p1, p2, q1);
    const int orient2 = orientation(p1, p2, q2);
    const int orient3 = orientation(q1, q2, p1);
    const int orient4 = orientation(q1, q2, p2);
    if (orient1 * orient2 * orient3 * orient4 != 0 &&
        orient1 != orient2 && orient3 != orient4) return true;
    if (!orient1 && onSegment(q1, p1, p2)) return true;
    if (!orient2 && onSegment(q2, p1, p2)) return true;
    if (!orient3 && onSegment(p1, q1, q2)) return true;
    if (!orient4 && onSegment(p2, q1, q2)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf4be0
bool MergeRegion::GetVerts(uint tri, GameCore::PlotCoord & endPointA,
                           GameCore::PlotCoord & endPointB, GameCore::PlotCoord & endPointC) {
    if (m_triangles.size() >= tri) {
        const int a = m_edges[m_triangles[tri].edges[0]].verts[0];
        const int b = m_edges[m_triangles[tri].edges[0]].verts[1];
        int c = m_edges[m_triangles[tri].edges[1]].verts[0];
        if (c == a || c == b) c = m_edges[m_triangles[tri].edges[1]].verts[1];
        endPointA = m_pVerts->at(m_vertIndices[a]);
        endPointB = m_pVerts->at(m_vertIndices[b]);
        endPointC = m_pVerts->at(m_vertIndices[c]);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf51c0
void RegionCell::ChangeChokePoint(int from, int to) {
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        if (m_chokePointCells[i] == from && m_chokePointCells[i + 1] != to) {
            m_chokePointCells[i] = to;
        }
        if (m_chokePointCells[i + 1] == from && m_chokePointCells[i] != to) {
            m_chokePointCells[i + 1] = to;
        }
    }
}

// Linux XP2 RVA 0x2cf7000
void MapAnalysis::PruneInterior() {
    m_regions[0].PruneUnitFaces();
    LogRegions();
}

// Linux XP2 RVA 0x2cf8cd0
GameCore::PlotCoord HexVecIterate(HEXVec& curPos, const HEXVec& delta) {
    curPos.x += delta.x;
    curPos.y += delta.y;
    curPos.z = -curPos.x - curPos.y;
    // Math_Hex.h returns the updated vector by value from operator+=.
    {
        const HEXVec updated(curPos);
    }
    const HEXVec temp = Hex::Round(curPos);
    return {static_cast<int>(temp.x), static_cast<int>(temp.y)};
}

// Linux XP2 RVA 0x2cf9310
GameCore::FixedPoint GetDistToCell(const GameCore::PlotCoord& curCell,
                                   const GameCore::PlotCoord& fromCell,
                                   const FloatCoord& fromCellDelta) {
    const int curX = Hexspace::PlotXToX(curCell.x, curCell.y);
    const int fromX = Hexspace::PlotXToX(fromCell.x, fromCell.y);
    const GameCore::FixedPoint deltaX = GameCore::FixedPoint(curX - fromX) - fromCellDelta.x;
    const GameCore::FixedPoint deltaY = GameCore::FixedPoint(curCell.y - fromCell.y) - fromCellDelta.y;
    const GameCore::FixedPoint magSq =
        (deltaX + deltaY / GameCore::FixedPoint(2)) *
            (deltaX + deltaY / GameCore::FixedPoint(2)) +
        deltaY * deltaY * GameCore::FixedPoint(0.75f);
    return GameCore::FixedPoint(std::sqrt(magSq.AsFloat()));
}

// Linux XP2 RVA 0x2cf94b0
GameCore::FixedPoint GetHexDistToCellSq(const GameCore::PlotCoord& curCell,
                                        const GameCore::PlotCoord& fromCell,
                                        const FloatCoord& fromCellDelta) {
    const GameCore::FixedPoint deltaX = GameCore::FixedPoint(curCell.x - fromCell.x) - fromCellDelta.x;
    const GameCore::FixedPoint deltaY = GameCore::FixedPoint(curCell.y - fromCell.y) - fromCellDelta.y;
    const GameCore::FixedPoint magSq =
        (deltaX + deltaY / GameCore::FixedPoint(2)) *
            (deltaX + deltaY / GameCore::FixedPoint(2)) +
        deltaY * deltaY * GameCore::FixedPoint(0.75f);
    return magSq;
}

} // namespace GameCore::Map
