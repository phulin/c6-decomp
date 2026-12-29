#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x295ea00
OStream& operator<<(OStream& stream, const GameCore::Game::ArchaeologicalRecord& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_eType);
    stream << value.m_kActionPlot;
    stream << value.m_eActingPlayerID;
    stream << value.m_eActingPlayerEra;
    stream << value.m_eTargetPlayerID;
    stream << value.m_eTargetPlayerEra;
    return stream;
}

// Linux XP2 RVA 0x295ea70
IStream& operator>>(IStream& stream, GameCore::Game::ArchaeologicalRecord& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_eType);
    stream >> value.m_kActionPlot;
    stream >> value.m_eActingPlayerID;
    stream >> value.m_eActingPlayerEra;
    stream >> value.m_eTargetPlayerID;
    stream >> value.m_eTargetPlayerEra;
    return stream;
}

// Linux XP2 RVA 0x295eae0
OStream& operator<<(OStream& stream, const GameCore::Game::Archaeology& value) {
    stream << CurrentVersion;
    stream << value.m_vkArchaeologyList;
    stream << value.m_bLandSitesGenerated;
    stream << value.m_bSeaSitesGenerated;
    return stream;
}

// Linux XP2 RVA 0x295eb40
IStream& operator>>(IStream& stream, GameCore::Game::Archaeology& value) {
    int version;
    stream >> version;
    stream >> value.m_vkArchaeologyList;
    ReadVersioned(stream, value.m_bLandSitesGenerated, version, 2, false);
    ReadVersioned(stream, value.m_bSeaSitesGenerated, version, 2, false);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/Archaeology.auto.inl"

#include <EASTL/sort.h>

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
}

namespace GameCore::Game {

uint Archaeology::ms_uiComponentIndex = ~0u;
uint Archaeology::ms_uiComponentID = 0;

// Linux XP2 RVA 0x295efa0
void Archaeology::Reset() {
    m_vkArchaeologyList.edit().clear();
    m_bLandSitesGenerated = false;
    m_bSeaSitesGenerated = false;
}

// Linux XP2 RVA 0x295f000
void Archaeology::Uninitialize() { Archaeology::Reset(); }

// Linux XP2 RVA 0x295ecb0
const GameCore::Game::Archaeology & Archaeology::Get() {
    return *static_cast<const Archaeology*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x295ecd0
GameCore::Game::Archaeology & Archaeology::Edit() {
    return *static_cast<Archaeology*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x295ecf0
void Archaeology::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x295ed70
GameCore::Game::Archaeology * Archaeology::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Archaeology.cpp"),
        127, 51, 0) Archaeology();
}

// Linux XP2 RVA 0x295ede0
Archaeology::Archaeology()
    : m_syncArchive(*this, AutoVariableString("GameArchaeology"), AutoVariable::GetSyncManager()),
      m_vkArchaeologyList(AutoVariableString("m_vkArchaeologyList"), m_syncArchive),
      m_bLandSitesGenerated(AutoVariableString("m_bLandSitesGenerated"), m_syncArchive),
      m_bSeaSitesGenerated(AutoVariableString("m_bSeaSitesGenerated"), m_syncArchive),
      m_kTempMap(eastl::allocator("EASTL map")),
      m_aPlayerCounts() {}

// Linux XP2 RVA 0x295ef90
void Archaeology::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Archaeology::Reset();
}

// Linux XP2 RVA 0x295fc80
const GameCore::Game::Archaeology::ArchaeologyList & Archaeology::GetArchaeologyList() const {
    return m_vkArchaeologyList.get();
}

// Linux XP2 RVA 0x2960470
void Archaeology::WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra, GameCore::PlayerTypes eTargetPlayerID, GameCore::EraTypes eTargetPlayerEra) {
    const ArchaeologicalRecord record(eType, kActionPlot, eActingPlayerID, eActingPlayerEra, eTargetPlayerID, eTargetPlayerEra);
    m_vkArchaeologyList.edit().push_back(record);
}

// Linux XP2 RVA 0x295fe40
bool Archaeology::ClearWithinOneHex(int iPlotIndex) const {
    if (HavePlot(iPlotIndex)) return false;
    return !HaveAdjacentPlot(iPlotIndex);
}

// Linux XP2 RVA 0x295fe70
bool Archaeology::HavePlot(int iPlotIndex) const {
    return m_kTempMap.find(iPlotIndex) != m_kTempMap.end();
}

// Linux XP2 RVA 0x295f020
void Archaeology::GenerateLandSites() {
    const uint majors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int perCiv = Context::Globals::GetParameters()->ARCHAEOLOGY_SITES_PER_CIV_LAND();
    GenerateAntiquitySites(false, int(majors * perCiv));
}

// Linux XP2 RVA 0x295f640
void Archaeology::GenerateNavalSites() {
    const uint majors = Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int perCiv = Context::Globals::GetParameters()->ARCHAEOLOGY_SITES_PER_CIV_SEA();
    GenerateAntiquitySites(true, int(majors * perCiv));
}

// Linux XP2 RVA 0x295f060
void Archaeology::GenerateAntiquitySites(bool bWater, int iTargetNumber) {
    GameCore::ResourceTypes eAntiquitySite = GameCore::Types::GetIndex(
        static_cast<GameCore::ResourceTypes>(GameCore::Utilities::MakeHash("RESOURCE_ANTIQUITY_SITE")));
    GameCore::ResourceTypes eShipwreck = GameCore::Types::GetIndex(
        static_cast<GameCore::ResourceTypes>(GameCore::Utilities::MakeHash("RESOURCE_SHIPWRECK")));
    if (!bWater) {
        if (m_bLandSitesGenerated.get()) return;
        m_bLandSitesGenerated = true;
        if (eAntiquitySite == GameCore::ResourceTypes::NO_RESOURCE) return;
    } else {
        if (m_bSeaSitesGenerated.get()) return;
        m_bSeaSitesGenerated = true;
        if (eShipwreck == GameCore::ResourceTypes::NO_RESOURCE) return;
    }

    const GameCore::Game::History::Manager & kHistoryManager = GameCore::Game::History::Manager::Get();
    const GameCore::Game::History::MomentList & kMoments = kHistoryManager.GetMomentList();
    m_kTempMap.clear();
    for (int iMomentIndex = 0; iMomentIndex < static_cast<int>(kMoments.size()); ++iMomentIndex) {
        GameCore::Game::History::Moment kMoment(kMoments[iMomentIndex]);
        if (!(kMoment.GetType() != static_cast<GameCore::MomentTypes>(0xe1a9060b) &&
            kMoment.GetType() != static_cast<GameCore::MomentTypes>(0xcc33031a) &&
            kMoment.GetType() != static_cast<GameCore::MomentTypes>(0xba979044) &&
            kMoment.GetType() != static_cast<GameCore::MomentTypes>(0x9c51164c) &&
            kMoment.GetType() != static_cast<GameCore::MomentTypes>(0x4f0a785e))) {
            const GameCore::MomentTypes eMomentType = kMoment.GetType();
            if (bWater) {
                if (eMomentType != static_cast<GameCore::MomentTypes>(0x4f0a785e)) continue;
            } else if (eMomentType == static_cast<GameCore::MomentTypes>(0x4f0a785e) || !kMoment.GetActionPlot().IsValid()) continue;
            const GameCore::Map::Plot::Instance * pkPlot = Context::Globals::GetGame()->GetMap().GetPlot(kMoment.GetActionPlot());
            if (!pkPlot) continue;

            const int iPlotIndex = pkPlot->GetIndex();
            if (CanHaveAntiquitySite(iPlotIndex, !bWater, bWater) && ClearWithinOneHex(iPlotIndex)) {
                const int iScore = GetAntiquitySitePriority(iPlotIndex) * 100;
                const GameCore::Game::TempArchaeologicalRecord kRec(iScore, iMomentIndex);
                m_kTempMap[iPlotIndex] = kRec;
                continue;
            }
            const auto* const pSourcePlot = Context::Globals::GetGame()->GetMap().GetPlot(iPlotIndex);
            for (int i = 0; i < 6; ++i) {
                const GameCore::Map::Plot::Instance * neighbor = Context::Globals::GetGame()->GetMap().GetAdjacentPlot(
                    pSourcePlot->GetLocation(), static_cast<GameCore::DirectionTypes>(i));
                if (!neighbor || HavePlot(neighbor->GetIndex())) continue;
                if (CanHaveAntiquitySite(neighbor->GetIndex(), !bWater, bWater) &&
                    ClearWithinOneHex(neighbor->GetIndex())) {
                    const int iScore = GetAntiquitySitePriority(neighbor->GetIndex()) * 50;
                    const GameCore::Game::TempArchaeologicalRecord kRec(iScore, iMomentIndex);
                    const int iMapIndex = neighbor->GetIndex();
                    m_kTempMap[iMapIndex] = kRec;
                }
            }
        }
    }

    if (static_cast<int>(m_kTempMap.size()) < iTargetNumber) {
        int numPlots = Context::Globals::GetGame()->GetMap().GetPlotCount();
        for (int iPlotIndex = 0; iPlotIndex < numPlots; ++iPlotIndex) {
            if (CanHaveAntiquitySite(iPlotIndex, !bWater, bWater) && ClearWithinOneHex(iPlotIndex)) {
                const GameCore::Game::TempArchaeologicalRecord kRec(
                    GetAntiquitySitePriority(iPlotIndex), -1);
                m_kTempMap[iPlotIndex] = kRec;
            }
        }
    }

    GameCore::Game::ArchaeologySiteList aPossibleSites;
    for (GameCore::Game::TempArchaeologicalMap::const_iterator it = m_kTempMap.begin();
         it != m_kTempMap.end(); ++it) {
        GameCore::Game::TempVectorRecord kVectorRecord(it->first,
            it->second.m_iPriority, it->second.m_iMomentIndex);
        aPossibleSites.push_back(kVectorRecord);
    }
    eastl::sort(aPossibleSites.begin(), aPossibleSites.end(), [](const GameCore::Game::TempVectorRecord & first,
                                                                 const GameCore::Game::TempVectorRecord & second) {
        return first.m_iPriority > second.m_iPriority;
    });
    TrackPlayerUsage(aPossibleSites, iTargetNumber);
    int iSitesGenerated = 0;
    for (GameCore::Game::TempVectorRecord & kSite : aPossibleSites) {
        RecordSite(kSite, eAntiquitySite, eShipwreck);
        ++iSitesGenerated;
        if (iSitesGenerated >= iTargetNumber) break;
    }
}

// Linux XP2 RVA 0x295f7d0
int Archaeology::GetObjectAtPlot(int iPlotIndex) const {
    const auto plot = Context::Globals::GetMap()->GetPlotXY(iPlotIndex);
    for (int i = 0; i < int(m_vkArchaeologyList.get().size()); ++i) {
        const ArchaeologicalRecord record(m_vkArchaeologyList.get()[i]);
        if (record.m_kActionPlot == plot) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x295f870
GameCore::GreatWorkTypes Archaeology::AssignArtifactType(
    const GameCore::Map::Plot::Instance * pkPlot) const {
    const GameCore::Definition::EraCollection & kEras = GameCore::Definitions::GetEraDefinitions();
    const GameCore::Definition::GreatWorkCollection & kGreatWorks = GameCore::Definitions::GetGreatWorkDefinitions();
    int iItemIndex = GetObjectAtPlot(pkPlot->GetIndex());
    if (iItemIndex == -1) return static_cast<GameCore::GreatWorkTypes>(-1);
    const Data::TypedVariant *const pRelicProp = pkPlot->GetDynamicProperties().FindVariant(0x311d2410);
    if (pRelicProp) {
        int iGreatWorkTypeHash = static_cast<int>(*pRelicProp);
        const GameCore::Definition::GreatWork *const pkGreatWorkInfo =
            GameCore::Definitions::GetGreatWorkDefinitions().Find(static_cast<uint32>(iGreatWorkTypeHash));
        if (pkGreatWorkInfo) return static_cast<GameCore::GreatWorkTypes>(pkGreatWorkInfo->GetCollectionIndex());
    }

    int iEra1Chronology = static_cast<int>(kEras.GetCount()) - 1;
    GameCore::EraTypes eEra1 = m_vkArchaeologyList.get()[iItemIndex].m_eActingPlayerEra;
    int iEra2Chronology = static_cast<int>(kEras.GetCount()) - 1;
    GameCore::EraTypes eEra2 = m_vkArchaeologyList.get()[iItemIndex].m_eTargetPlayerEra;
    GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().At(static_cast<uint32>(eEra1));
    if (eraRef) iEra1Chronology = eraRef->GetChronologyIndex();
    eraRef = GameCore::Definitions::GetEraDefinitions().At(static_cast<uint32>(eEra2));
    if (eraRef) iEra2Chronology = eraRef->GetChronologyIndex();
    GameCore::EraTypes eOldestEra = iEra1Chronology < iEra2Chronology ? eEra1 : eEra2;

    eastl::vector<int, eastl::allocator> aArtifactsUsed;
    aArtifactsUsed.resize(kGreatWorks.GetCount(), 0);
    const GameCore::Game::GreatWorkList & kGWList = GameCore::Game::Culture::Get().GetGreatWorks();
    for (const GameCore::Game::GreatWork & kItem : kGWList) {
        const GameCore::GreatWorkTypes eType = kItem.m_eType;
        const GameCore::Definition::GreatWork *const greatWorkReference =
            kGreatWorks.At(static_cast<uint32>(eType));
        if (greatWorkReference && GameCore::Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(greatWorkReference->GetGreatWorkObjectTypeHash())) ==
                GameCore::GREATWORKOBJECT_ARTIFACT) {
            const GameCore::Definition::Era *const eraReference = greatWorkReference->GetEraReference();
            if (eraReference && eraReference->GetCollectionIndex() == static_cast<uint32>(eOldestEra)) {
                ++aArtifactsUsed[static_cast<uint32>(eType)];
            }
        }
    }

    int iLowestCount = 0x7fffffff;
    for (int iI = 0; iI < static_cast<int>(aArtifactsUsed.size()); ++iI) {
        const GameCore::Definition::GreatWork *const greatWorkReference =
            kGreatWorks.At(static_cast<uint32>(iI));
        if (greatWorkReference && GameCore::Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(greatWorkReference->GetGreatWorkObjectTypeHash())) ==
                GameCore::GREATWORKOBJECT_ARTIFACT) {
            const GameCore::Definition::Era *const eraReference = greatWorkReference->GetEraReference();
            if (eraReference && eraReference->GetCollectionIndex() == static_cast<uint32>(eOldestEra) &&
                aArtifactsUsed[static_cast<uint32>(iI)] < iLowestCount) {
                iLowestCount = aArtifactsUsed[static_cast<uint32>(iI)];
            }
        }
    }

    GameCore::Utilities::WeightedVector<int, 1> aPossibleArtifacts;
    for (int iI = 0; iI < static_cast<int>(aArtifactsUsed.size()); ++iI) {
        const GameCore::Definition::GreatWork *const greatWorkReference =
            kGreatWorks.At(static_cast<uint32>(iI));
        if (greatWorkReference && GameCore::Definition::Utility::NameToGreatWorkObjectType(
                static_cast<int>(greatWorkReference->GetGreatWorkObjectTypeHash())) ==
                GameCore::GREATWORKOBJECT_ARTIFACT) {
            const GameCore::Definition::Era *const eraReference = greatWorkReference->GetEraReference();
            if (eraReference && eraReference->GetCollectionIndex() == static_cast<uint32>(eOldestEra) &&
                aArtifactsUsed[static_cast<uint32>(iI)] == iLowestCount) {
                aPossibleArtifacts.push_back(iI, 1);
            }
        }
    }
    if (aPossibleArtifacts.size() != 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        return static_cast<GameCore::GreatWorkTypes>(
            aPossibleArtifacts.ChooseAtRandom(&fcn, "Choosing Artifact"));
    }
    return static_cast<GameCore::GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x295fc90
bool Archaeology::CanHaveAntiquitySite(int iPlotIndex, bool bLandOnly, bool bWaterOnly) const {
    const GameCore::Map::Plot::Instance * plot = Context::Globals::GetGame()->GetMap().GetPlot(iPlotIndex);
    if (plot->GetResourceType() != GameCore::ResourceTypes::NO_RESOURCE ||
        plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT ||
        plot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT ||
        plot->IsImpassable()) return false;
    if (bLandOnly && plot->IsWater()) return false;
    if (bWaterOnly && (!plot->IsWater() || plot->IsLake())) return false;
    return !plot->IsNaturalWonder();
}

// Linux XP2 RVA 0x295fd40
int Archaeology::GetAntiquitySitePriority(int iPlotIndex) const {
    int iReturnValue = 0;
    const GameCore::Map::Instance & kMap = Context::Globals::GetGame()->GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    const GameCore::TerrainTypes eTerrain = pkPlot->GetTerrainType();
    if (eTerrain == GameCore::TerrainTypes::NO_TERRAIN) return iReturnValue;
    const GameCore::Definition::Terrain * pTerrainDefinition =
        GameCore::Definitions::GetTerrainDefinitions().At(static_cast<uint32>(eTerrain));
    iReturnValue = pTerrainDefinition->GetAntiquityPriority();
    const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
    if (eFeature != GameCore::FeatureTypes::NO_FEATURE) {
        const GameCore::Definition::Feature * pFeatureDefinition =
            GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint32>(eFeature));
        iReturnValue += pFeatureDefinition->GetAntiquityPriority();
    }
    iReturnValue += iPlotIndex % 10;
    const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
    if (eRoute == GameCore::RouteTypes::NO_ROUTE) iReturnValue *= 2;
    if (pkPlot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) {
        iReturnValue *= 3;
    } else if (Context::Globals::GetPlayer(pkPlot->GetOwner()).IsMajor()) {
        iReturnValue *= 2;
    }
    if (pkPlot->GetUnitCount() == 0) iReturnValue *= 2;
    return iReturnValue;
}

// Linux XP2 RVA 0x295fed0
void Archaeology::TrackPlayerUsage(GameCore::Game::ArchaeologySiteList & kList, int iTargetNumber) {
    const GameCore::Game::History::Manager & kHistoryManager = GameCore::Game::History::Manager::Get();
    const GameCore::Game::History::MomentList & kMoments = kHistoryManager.GetMomentList();
    m_aPlayerCounts.clear();
    const int zero = 0;
    m_aPlayerCounts.resize(64, zero);
    const GameCore::Game::ArchaeologySiteList::iterator end = kList.end();
    GameCore::Game::ArchaeologySiteList::iterator it = kList.begin();
    if (it == end) return;
    ++it;
    int iSitesExamined = 1;
    for (;;) {
        GameCore::Game::TempVectorRecord & kSite = *(it - 1);
        if (kSite.m_iMomentIndex >= 0) {
            const GameCore::PlayerTypes eActingPlayer =
                kMoments[kSite.m_iMomentIndex].GetActingPlayerID();
            if (eActingPlayer != GameCore::PlayerTypes::NO_PLAYER)
                ++m_aPlayerCounts[static_cast<uint32>(eActingPlayer)];
            const GameCore::PlayerTypes eTargetPlayer = static_cast<GameCore::PlayerTypes>(
                kMoments[kSite.m_iMomentIndex].GetExtraData(
                    static_cast<GameCore::MomentDataTypes>(0xa6fe45c4)));
            if (eTargetPlayer != GameCore::PlayerTypes::NO_PLAYER)
                ++m_aPlayerCounts[static_cast<uint32>(eTargetPlayer)];
        }
        if (iSitesExamined >= iTargetNumber) return;
        ++iSitesExamined;
        ++it;
        if (!(it != end)) return;
    }
}

// Linux XP2 RVA 0x295ffd0
void Archaeology::RecordSite(GameCore::Game::TempVectorRecord & kRec,
                             GameCore::ResourceTypes eAntiquitySite,
                             GameCore::ResourceTypes eShipwreck) {
    const GameCore::Game::History::Manager & kHistoryManager = GameCore::Game::History::Manager::Get();
    const GameCore::Game::History::MomentList & kMoments = kHistoryManager.GetMomentList();
    GameCore::Map::Instance * pkMap = Context::Globals::EditMap();
    GameCore::Map::Resource::Builder & kBuilder = pkMap->GetResourceBuilder();
    GameCore::Game::ArtifactType eArtifactType = GameCore::Game::ArtifactType::NO_TYPE;
    GameCore::PlotCoord kLocation = pkMap->GetPlot(kRec.m_iMapIndex)->GetLocation();
    GameCore::PlayerTypes eActingPlayerID = GameCore::PlayerTypes::NO_PLAYER;
    GameCore::PlayerTypes eTargetPlayerID = GameCore::PlayerTypes::NO_PLAYER;
    GameCore::EraTypes eActingPlayerEra = GameCore::EraTypes::NO_ERA;
    GameCore::EraTypes eTargetPlayerEra = GameCore::EraTypes::NO_ERA;
    GameCore::ResourceTypes eResource = eAntiquitySite;
    if (kRec.m_iMomentIndex >= 0) {
        GameCore::Game::History::Moment kMoment(kMoments[kRec.m_iMomentIndex]);
        switch (kMoment.GetType()) {
        case static_cast<GameCore::MomentTypes>(0x9c51164c): eArtifactType = static_cast<GameCore::Game::ArtifactType>(1); break;
        case static_cast<GameCore::MomentTypes>(0xcc33031a):
        case static_cast<GameCore::MomentTypes>(0xe1a9060b): eArtifactType = static_cast<GameCore::Game::ArtifactType>(2); break;
        case static_cast<GameCore::MomentTypes>(0xba979044): eArtifactType = static_cast<GameCore::Game::ArtifactType>(3); break;
        case static_cast<GameCore::MomentTypes>(0x4f0a785e): eArtifactType = static_cast<GameCore::Game::ArtifactType>(4); break;
        }
        eActingPlayerID = kMoment.GetActingPlayerID();
        eActingPlayerEra = static_cast<GameCore::EraTypes>(kMoment.GetExtraData(
            static_cast<GameCore::MomentDataTypes>(0x4de4292b)));
        eTargetPlayerID = static_cast<GameCore::PlayerTypes>(kMoment.GetExtraData(
            static_cast<GameCore::MomentDataTypes>(0xa6fe45c4)));
        eTargetPlayerEra = static_cast<GameCore::EraTypes>(kMoment.GetExtraData(
            static_cast<GameCore::MomentDataTypes>(0x569de29b)));
    } else {
        const bool bWater = pkMap->GetPlot(kRec.m_iMapIndex)->IsWater();
        eActingPlayerID = GetBestFakePlayer(kRec.m_iMapIndex, GameCore::PlayerTypes::NO_PLAYER);
        eActingPlayerEra = GetRandomEra(
            Context::Globals::GetPlayer(eActingPlayerID).GetEras().GetEra());
        eTargetPlayerEra = eActingPlayerEra;
        eTargetPlayerID = GetBestFakePlayer(kRec.m_iMapIndex, eActingPlayerID);
        ++m_aPlayerCounts[static_cast<uint32>(eActingPlayerID)];
        ++m_aPlayerCounts[static_cast<uint32>(eTargetPlayerID)];
        eArtifactType = bWater ? static_cast<GameCore::Game::ArtifactType>(4)
                               : static_cast<GameCore::Game::ArtifactType>(3);
    }
    if (static_cast<int>(eActingPlayerEra) > Context::Globals::GetParameters()->ARCHAEOLOGY_MAX_ERA())
        eActingPlayerEra = static_cast<GameCore::EraTypes>(
            Context::Globals::GetParameters()->ARCHAEOLOGY_MAX_ERA());
    if (static_cast<int>(eTargetPlayerEra) > Context::Globals::GetParameters()->ARCHAEOLOGY_MAX_ERA())
        eTargetPlayerEra = static_cast<GameCore::EraTypes>(
            Context::Globals::GetParameters()->ARCHAEOLOGY_MAX_ERA());
    if (eArtifactType == static_cast<GameCore::Game::ArtifactType>(4))
        eResource = eShipwreck;
    if (eResource != GameCore::ResourceTypes::NO_RESOURCE) {
        WriteRecord(eArtifactType, kLocation, eActingPlayerID, eActingPlayerEra,
                    eTargetPlayerID, eTargetPlayerEra);
        kBuilder.SetResourceType(pkMap->EditPlot(kRec.m_iMapIndex), eResource, 1);
    }
}

// Linux XP2 RVA 0x2960280
GameCore::PlayerTypes Archaeology::GetBestFakePlayer(int iPlotIndex,
                                                      GameCore::PlayerTypes eExcludePlayer) {
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    const GameCore::PlotCoord kCoord = pkMap->GetPlot(iPlotIndex)->GetLocation();
    int iLowestScore = 0x7fffffff;
    GameCore::PlayerTypes eReturnValue = GameCore::PlayerTypes::NO_PLAYER;
    for (GameCore::Player::Instance * pkLoopPlayer :
         GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        if (pkLoopPlayer->GetID() == eExcludePlayer) continue;
        const int iDistance = pkMap->GetPlotDistance(
            kCoord, pkLoopPlayer->GetStartingValues().GetLocation());
        const int iScore = iDistance + GetPlayerCount(pkLoopPlayer->GetID()) * 2;
        if (iScore < iLowestScore) {
            eReturnValue = pkLoopPlayer->GetID();
            iLowestScore = iScore;
        }
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2960390
GameCore::EraTypes Archaeology::GetRandomEra(GameCore::EraTypes eCurrentEra) const {
    const GameCore::Definition::EraCollection & kEras = GameCore::Definitions::GetEraDefinitions();
    const GameCore::Definition::EraReference eraRef =
        GameCore::Definitions::GetEraDefinitions().At(static_cast<uint32>(eCurrentEra));
    const int iCurrentEraIndex = eraRef->GetChronologyIndex();
    GameCore::Utilities::WeightedVector<int, 1> aCandidates;
    for (int iEra = 0; iEra < iCurrentEraIndex; ++iEra) {
        for (int iI = iEra - 1; iI < iCurrentEraIndex; ++iI) aCandidates.push_back(iEra, 1);
    }
    auto random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    return static_cast<GameCore::EraTypes>(aCandidates.ChooseAtRandom(&random, "Random Era for Antiquity Site"));
}

// Linux XP2 RVA 0x29604f0
bool Archaeology::HaveAdjacentPlot(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = Context::Globals::GetGame()->GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Plot::Instance * neighbor = kMap.GetAdjacentPlot(
            pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        if (neighbor) {
            const int iNeighborIndex = neighbor->GetIndex();
            const GameCore::Game::TempArchaeologicalMap::const_iterator it = m_kTempMap.find(iNeighborIndex);
            if (it != m_kTempMap.end()) return true;
        }
    }
    return false;
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

void Archaeology::WriteRecord(GameCore::Game::ArtifactType eType, GameCore::PlotCoord kActionPlot, GameCore::PlayerTypes eActingPlayerID, GameCore::EraTypes eActingPlayerEra) {
    WriteRecord(eType, kActionPlot, eActingPlayerID, eActingPlayerEra, PlayerTypes::NO_PLAYER, EraTypes::NO_ERA);
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29605c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ArchaeologicalRecord & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x295ec30
AutoVariableString ArchaeologicalRecord::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_kActionPlot.x = %i, m_kActionPlot.y = %i, m_eActingPlayerID = %i, m_eActingPlayerEra = %i, m_eTargetPlayerID = %i, m_eTargetPlayerEra = %i",
        m_eType, m_kActionPlot.x, m_kActionPlot.y, m_eActingPlayerID, m_eActingPlayerEra,
        m_eTargetPlayerID, m_eTargetPlayerEra);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x295f010
void GameCore::Game::Archaeology::DoTurn() {
}

namespace GameCore::Game {

// Linux XP2 RVA 0x295f680
bool Archaeology::CreateCustomAntiquitySite(GameCore::Game::ArtifactType eArtifactType,
                                            GameCore::PlayerTypes eActingPlayer,
                                            const GameCore::PlotCoord & kLocation) {
    if (eArtifactType == GameCore::Game::ArtifactType::NO_TYPE ||
        eActingPlayer == GameCore::PlayerTypes::NO_PLAYER) return false;
    GameCore::Map::Instance * map = Context::Globals::EditMap();
    GameCore::Map::Plot::Instance * plot = map->EditPlot(kLocation);
    if (!plot) return false;
    const GameCore::ResourceTypes resource = GameCore::Types::GetIndex(static_cast<GameCore::ResourceTypes>(
        GameCore::Utilities::MakeHash(plot->IsWater() ? "RESOURCE_SHIPWRECK" : "RESOURCE_ANTIQUITY_SITE")));
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const GameCore::EraTypes era = Context::Globals::GetPlayer(eActingPlayer).GetEras().GetEra();
    WriteRecord(eArtifactType, kLocation, eActingPlayer, era);
    map->GetResourceBuilder().SetResourceType(plot, resource, 1);
    return true;
}

} // namespace GameCore::Game
