#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 5;

// Linux XP2 RVA 0x28c2810
OStream& operator<<(OStream& stream, const GameCore::City::ReligionInCity& value) {
    stream << CurrentVersion;
    stream << value.m_eReligion;
    stream << value.m_iFollowers;
    stream << value.m_xPressure;
    stream << value.m_bInitiationBonusPaid;
    return stream;
}

// Linux XP2 RVA 0x28c28e0
OStream& operator<<(OStream& stream, const GameCore::City::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_eMajorityReligion;
    stream << value.m_ReligionStatus;
    stream << value.m_eNextReligion;
    stream << value.m_iTurnsToNextReligion;
    stream << value.m_iPressureModifier;
    stream << value.m_iReligiousCombatBonus;
    stream << value.m_iExtraReligiousHeal;
    stream << value.m_bReligionIgnorePressure;
    stream << value.m_bReligionIgnoreCombat;
    stream << value.m_iNumExtraPromotions;
    stream << value.m_ePreviousRealReligion;
    return stream;
}

// Linux XP2 RVA 0x28c29b0
IStream& operator>>(IStream& stream, GameCore::City::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_eMajorityReligion;
    stream >> value.m_ReligionStatus;
    ReadVersioned(stream, value.m_eNextReligion, version, 2, static_cast<GameCore::ReligionTypes>(-1));
    ReadVersioned(stream, value.m_iTurnsToNextReligion, version, 2, 0);
    ReadVersioned(stream, value.m_iPressureModifier, version, 3, 0);
    ReadVersioned(stream, value.m_iReligiousCombatBonus, version, 3, 0);
    ReadVersioned(stream, value.m_iExtraReligiousHeal, version, 3, 0);
    ReadVersioned(stream, value.m_bReligionIgnorePressure, version, 3, false);
    ReadVersioned(stream, value.m_bReligionIgnoreCombat, version, 3, false);
    ReadVersioned(stream, value.m_iNumExtraPromotions, version, 3, 0);
    ReadVersioned(stream, value.m_ePreviousRealReligion, version, 5, static_cast<GameCore::ReligionTypes>(-1));
    return stream;
}

// Linux XP2 RVA 0x28c2870
IStream& operator>>(IStream& stream, GameCore::City::ReligionInCity& value) {
    int version;
    stream >> version;
    stream >> value.m_eReligion;
    stream >> value.m_iFollowers;
    stream >> value.m_xPressure;
    ReadVersioned(stream, value.m_bInitiationBonusPaid, version, 4, false);
    return stream;
}

} // namespace Serialization

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::City {

// Linux XP2 RVA 0x28c4e30
void Religion::SetNextReligionDirty() {
    m_eNextReligion = static_cast<ReligionTypes>(-1);
    m_iTurnsToNextReligion = -1;
}

// Linux XP2 RVA 0x28c2bf0
Religion::Religion() {
    m_eMajorityReligion = ReligionTypes::NO_RELIGION;
    m_ePreviousRealReligion = ReligionTypes::NO_RELIGION;
    m_eNextReligion = ReligionTypes::NO_RELIGION;
    m_iTurnsToNextReligion = 0;
    m_iPressureModifier = 0;
    m_iReligiousCombatBonus = 0;
    m_iExtraReligiousHeal = 0;
    m_bReligionIgnorePressure = false;
    m_bReligionIgnoreCombat = false;
    m_iNumExtraPromotions = 0;
}

// Linux XP2 RVA 0x28c2c70
void Religion::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_ReligionStatus.clear();
}

// Linux XP2 RVA 0x28c3420
GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return GetPlayer().GetReligion().GetPantheon();
}

// Linux XP2 RVA 0x28c38a0
void Religion::RemoveOtherReligions(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::PlayerTypes eResponsiblePlayer) {
    GetMajorityReligion();
    RemoveOtherReligionsFromList(eReligion, iRemovalPercent, m_ReligionStatus);
}

// Linux XP2 RVA 0x28c4770
void Religion::RemoveOtherReligionsFromList(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::City::ReligionInCityList & cityReligions) {
    GameCore::City::ReligionInCityList oldReligions(cityReligions);
    cityReligions.clear();

    for (auto it = oldReligions.begin(); it != oldReligions.end(); ++it) {
        int iPercent = (100 - iRemovalPercent);
        if (it->m_eReligion == eReligion || it->m_eReligion == GameCore::ReligionTypes::NO_RELIGION) iPercent = 100;

        if (iPercent > 0) {
            it->m_xPressure = it->m_xPressure * GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100);
            cityReligions.push_back(*it);
        }
    }
}

// Linux XP2 RVA 0x28c3440
bool Religion::HasHolySite() const {
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto it = districts.begin(); it != districts.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetDistricts().HasDistrict(DistrictTypes((*it)->GetCollectionIndex()), true, false))
            return true;
    }
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetBuildings().HasBuilding(BuildingTypes((*it)->GetCollectionIndex())))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x28c2d50
void Religion::DoConquest(GameCore::ReligionTypes eOldReligion, GameCore::PlayerTypes eNewOwner,
                          GameCore::City::Instance * newCity) {
    m_pCity = newCity;
    RecomputeFollowers(FOLLOWER_CHANGE_CONQUEST, eOldReligion, eNewOwner);
}

// Linux XP2 RVA 0x28c2da0
void Religion::RecomputeFollowers(GameCore::City::ReligiousFollowerChangeReason eReason,
                                  GameCore::ReligionTypes eOldMajorityReligion,
                                  GameCore::PlayerTypes eResponsibleParty) {
    int iOldFollowers = GetNumFollowers(eOldMajorityReligion);
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation < 1)
        return;

    FixedPoint xTotalPressure(0);
    for (const GameCore::City::ReligionInCity & it : m_ReligionStatus)
        xTotalPressure = xTotalPressure + it.m_xPressure;

    if (xTotalPressure <= FixedPoint(0)) {
        m_ReligionStatus.clear();
        GameCore::City::ReligionInCity religion;
        religion.m_eReligion = GameCore::ReligionTypes(-1);
        religion.m_iFollowers = 1;
        FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP());
        religion.m_xPressure = xPressure;
        m_ReligionStatus.push_back(religion);
        xTotalPressure = xPressure;
    }

    FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    int iUnassignedFollowers = iPopulation;
    for (GameCore::City::ReligionInCity & it : m_ReligionStatus) {
        FixedPoint xNumFollowers = it.m_xPressure / xPressurePerFollower;
        it.m_iFollowers = xNumFollowers.AsInt();
        iUnassignedFollowers -= it.m_iFollowers;
        it.m_xRemainder = it.m_xPressure - FixedPoint(it.m_iFollowers) * xPressurePerFollower;
    }

    for (int iI = 0; iI < iUnassignedFollowers; ++iI) {
        FixedPoint xLargestRemainder(0);
        GameCore::City::ReligionInCity * itLargestRemainder = nullptr;
        for (GameCore::City::ReligionInCity * iter = m_ReligionStatus.begin(); iter != m_ReligionStatus.end(); ++iter) {
            if (iter && iter->m_xRemainder >= xLargestRemainder) {
                xLargestRemainder = iter->m_xRemainder;
                itLargestRemainder = iter;
            }
        }
        if (itLargestRemainder && xLargestRemainder > FixedPoint(0)) {
            ++itLargestRemainder->m_iFollowers;
            itLargestRemainder->m_xRemainder = 0;
        }
    }

    GameCore::ReligionTypes eMajority = ComputeReligiousMajority(nullptr);
    SetMajorityReligion(eMajority);
    int iFollowers = GetNumFollowers(eMajority);
    if (eMajority == eOldMajorityReligion && iFollowers == iOldFollowers)
        return;

    GameCore::Player::Instance & kCityOwner = EditPlayer();
    if (!HasBeenInitiated(eMajority)) {
        if (kCityOwner.GetLevel() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
            const GameCore::Game::ReligionData * pReligion = GameCore::Game::Religion::Get().GetReligion(eMajority);
            if (pReligion && pReligion->IsAwardsEnvoy())
                Context::Globals::EditPlayer(pReligion->m_eFounder).EditInfluence().GiveFreeTokenToPlayer(kCityOwner.GetID());
        }
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Dispatch(m_pCity.edit(), eOldMajorityReligion, eMajority);
        SetInitiated(eMajority, true);
    } else {
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Dispatch(m_pCity.edit(), eOldMajorityReligion, eMajority);
    }

    GameCore::Reporting::Event::Send(0x51c84cba, GetCity().GetComponentID(),
                                     static_cast<int>(eMajority));
    GameCore::Player::Instance & pPlayer2 = Context::Globals::GetPlayer(GetCity().GetOwner());
    Context::Globals::GetGame()->GetSignals().OnCityReligionChanged.Dispatch(eResponsibleParty, pPlayer2, eMajority);
    if (eResponsibleParty != GameCore::PlayerTypes(-1) && eResponsibleParty != GetCity().GetOwner() &&
        kCityOwner.GetReligion().HasCreatedReligion() && kCityOwner.GetReligion().GetReligionTypeCreated() != eMajority)
        kCityOwner.EditDiplomacy().SetHasCityConvertedBy(eResponsibleParty, true, *m_pCity.get());
    GameCore::Game::Religion::Edit().MarkNearbyCitiesDirty(GetCity().GetLocation());
    GameCore::Reporting::Event::Send(0x99e85ec6, GetCity().GetComponentID());
}

// Linux XP2 RVA 0x28c32f0
GameCore::ReligionTypes Religion::ComputeReligiousMajority(GameCore::City::ReligionInCityList * pkCityReligions) {
    GameCore::City::ReligionInCityList * pkListToUse = pkCityReligions ? pkCityReligions : &m_ReligionStatus;
    int iTotalFollowers = 0;
    FixedPoint xMostFollowerPressure(0);
    int iMostFollowers = -1;
    GameCore::ReligionTypes eMostFollowers = GameCore::ReligionTypes(-1);
    GameCore::City::ReligionInCityList::iterator religionIt;
    const GameCore::Player::Instance & kPlayer = GetPlayer();
    if (kPlayer.GetReligion().AdoptsAllyFoundedReligions()) {
        const GameCore::PlayerTypes allyPlayerType = kPlayer.GetInfluence().GetSuzerain();
        if (allyPlayerType != GameCore::PlayerTypes(-1)) {
            const GameCore::Player::Instance & kAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
            const GameCore::Player::Religion & allyPlayerReligion = kAllyPlayer.GetReligion();
            if (allyPlayerReligion.HasCreatedReligion())
                return allyPlayerReligion.GetReligionTypeCreated();
        }
    }

    for (religionIt = pkListToUse->begin(); religionIt != pkListToUse->end(); ++religionIt) {
        iTotalFollowers += religionIt->m_iFollowers;
        if (religionIt->m_iFollowers >= iMostFollowers && religionIt->m_xPressure >= xMostFollowerPressure) {
            iMostFollowers = religionIt->m_iFollowers;
            xMostFollowerPressure = religionIt->m_xPressure;
            eMostFollowers = religionIt->m_eReligion;
        }
    }
    if (iMostFollowers * 2 >= iTotalFollowers) return eMostFollowers;
    return GameCore::ReligionTypes(-1);
}

// Linux XP2 RVA 0x28c3530
int Religion::GetNumFollowers(GameCore::ReligionTypes eReligion) const {
    const GameCore::City::ReligionInCity * religionIt = m_ReligionStatus.begin();
    while (religionIt != m_ReligionStatus.end()) {
        if (religionIt->m_eReligion == eReligion)
            return religionIt->m_iFollowers;
        ++religionIt;
    }
    return 0;
}

// Linux XP2 RVA 0x28c3590
void Religion::DoPopulationChange(int iChange) {
    const GameCore::ReligionTypes eMajorityReligion = GetMajorityReligion();
    if (iChange > 0) {
        const int iPressure = iChange * Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP();
        FixedPoint xPressure(iPressure);
        AddReligiousPressure(FOLLOWER_CHANGE_POP_CHANGE, eMajorityReligion, xPressure, GameCore::PlayerTypes(-1));
    } else if (iChange < 0) {
        RecomputeFollowers(FOLLOWER_CHANGE_POP_CHANGE, eMajorityReligion, GameCore::PlayerTypes(-1));
    }
}

// Linux XP2 RVA 0x28c3620
void Religion::AddReligiousPressure(GameCore::City::ReligiousFollowerChangeReason eReason,
                                    GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressure,
                                    GameCore::PlayerTypes eResponsiblePlayer) {
    if (eReason == FOLLOWER_CHANGE_SCRIPT && xPressure > FixedPoint(0)) {
        bool bValid = false;
        if (eResponsiblePlayer != GameCore::PlayerTypes(-1)) {
            auto& kPlayer = Context::Globals::GetPlayer(eResponsiblePlayer);
            bValid = kPlayer.IsHuman();
        }
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(GetCity().GetLocation()) || bValid) {
            const auto* const pReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
            if (pReligion) {
                Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_PLUS");
                szString << xPressure.AsInt();
                szString << pReligion->GetName().c_str();
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH)), GetCity().GetComponentID(),
                    GetCity().GetLocation(), szString);
            }
        }
    }
    GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    AddReligiousPressureToList(eReligion, xPressure, m_ReligionStatus);
    RecomputeFollowers(eReason, eOldMajorityReligion, eResponsiblePlayer);
}

// Linux XP2 RVA 0x28c37f0
void Religion::DoReligionFounded(GameCore::ReligionTypes eReligion) {
    RemoveOtherReligions(eReligion, 100, GameCore::PlayerTypes(-1));
    FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() * GetCity().GetPopulation());
    const FixedPoint xPressureNeeded = PressureNeededForMajority(eReligion);
    xPressure = xPressure > xPressureNeeded ? xPressure : xPressureNeeded;
    AddReligiousPressure(FOLLOWER_CHANGE_RELIGION_FOUNDED, eReligion, xPressure, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c38d0
GameCore::FixedPoint Religion::PressureNeededForMajority(GameCore::ReligionTypes eReligion) const {
    if (m_pCity->GetPopulation() < 1)
        return FixedPoint(0);
    FixedPoint xPressure(0);
    FixedPoint xTotalPressure(0);
    for (const GameCore::City::ReligionInCity & it : m_ReligionStatus) {
        xTotalPressure += it.m_xPressure;
        if (it.m_eReligion == eReligion) {
            xPressure = it.m_xPressure;
        }
    }
    int iMajorityCitizens = ((m_pCity->GetPopulation() + 1) / 2) * 2;
    FixedPoint xPressureNeeded = xTotalPressure * FixedPoint(iMajorityCitizens) /
                                FixedPoint(m_pCity->GetPopulation()) + FixedPoint(1);
    return xPressureNeeded - xPressure;
}

// Linux XP2 RVA 0x28c3a40
GameCore::FixedPoint Religion::GetPressureFromCity() const {
    FixedPoint xPressure(0);
    GameCore::ReligionTypes eReligion = m_pCity->GetReligion().GetMajorityReligion();
    if (eReligion != GameCore::ReligionTypes(-1)) {
        const GameCore::Game::ReligionData * pReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
        if (pReligion) {
            xPressure = Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE();
            const GameCore::Player::Instance & rPlayer = Context::Globals::GetPlayer(m_pCity->GetOwner());
            bool bHolyCity = m_pCity->GetLocation() == pReligion->m_kHolyCityCoord;
            if (!bHolyCity) {
                if (rPlayer.GetInfluence().HasSuzerain() && rPlayer.GetReligion().TreatAllyCapitalAsHolyCity()) {
                    const GameCore::PlayerTypes allyPlayerType = rPlayer.GetInfluence().GetSuzerain();
                    const GameCore::Player::Instance & rAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
                    if (rAllyPlayer.GetReligion().GetReligionTypeCreated() == eReligion)
                        bHolyCity = true;
                }
                if (rPlayer.GetReligion().TreatHolySitesAsHolyCities()) {
                    if (m_pCity->GetReligion().HasHolySite())
                        bHolyCity = true;
                }
            }
            if (bHolyCity)
                xPressure = xPressure * FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER());
            else if (m_pCity->GetReligion().HasHolySite())
                xPressure = xPressure * FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER());

            int iModifier = rPlayer.GetReligion().GetSpreadModifier() + m_iPressureModifier;
            GameCore::ProjectTypes eProductionProject = GetCity().GetBuildQueue().GetCurrentProductionProject();
            if (eProductionProject != GameCore::ProjectTypes(-1)) {
                const GameCore::Definition::Project * const pkProjectInfo =
                    Definitions::GetProjectDefinitions().Find(static_cast<unsigned int>(eProductionProject));
                if (pkProjectInfo) {
                    const GameCore::Definition::Project_XP2 * const pkProjectInfoXP2 =
                        Definitions::GetProject_XP2Definitions().Find(pkProjectInfo->GetProjectTypeHash());
                    if (pkProjectInfoXP2 && pkProjectInfoXP2->GetReligiousPressureModifier())
                        iModifier += pkProjectInfoXP2->GetReligiousPressureModifier();
                }
            }
            iModifier += 100;
            xPressure = xPressure * FixedPoint(iModifier) / FixedPoint(100);
            xPressure = Rules::Economic::Get().AdjustForGameSpeedInverted(xPressure);
            return xPressure;
        }
        return xPressure;
    }
    return xPressure;
}

// Linux XP2 RVA 0x28c3d20
GameCore::FixedPoint Religion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    auto* pkCity = CManager::EditCity(GetCity().GetComponentID());
    FixedPoint xTotalPressure(0);
    for (auto* pkLoopPlayer : GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = pkLoopPlayer->GetCities().Begin(); city != pkLoopPlayer->GetCities().End(); ++city) {
            if (city->GetLocation().x == m_pCity->GetLocation().x &&
                city->GetLocation().y == m_pCity->GetLocation().y)
                continue;
            FixedPoint xPressure = pkLoopPlayer->GetReligion().GetAdjacentCityReligiousPressure(
                eReligion, &*city, pkCity);
            if (xPressure > FixedPoint(0))
                xTotalPressure = xTotalPressure + xPressure;
        }
    }
    return xTotalPressure;
}

// Linux XP2 RVA 0x28c3ef0
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion,
                                                                 const GameCore::Player::ComponentID & kSourceCityID) const {
    const GameCore::Player::Instance & rPlayer = Player::Manager::GetInstance().GetPlayer(kSourceCityID.GetOwner());
    const GameCore::City::Instance * pDestCity = CManager::GetCity(GetCity().GetComponentID());
    return rPlayer.GetReligion().GetAdjacentCityReligiousPressure(eReligion, CManager::GetCity(kSourceCityID), pDestCity) *
        (FixedPoint(1) + rPlayer.GetDiplomacy().GetReligiousPressureIncreaseFromAlliances(
            pDestCity->GetReligion()));
}

// Linux XP2 RVA 0x28c3fe0
void Religion::GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const {
    vBreakdown.clear();
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    const GameCore::PlotCoord kCityLocation = GetCity().GetLocation();
    for (auto* pkLoopPlayer : Player::Manager::GetInstance().GetWasEverAlive()) {
        for (auto pkOtherCity = pkLoopPlayer->GetCities().Begin(); pkOtherCity != pkLoopPlayer->GetCities().End(); ++pkOtherCity) {
            if (pkOtherCity->GetLocation() != m_pCity->GetLocation()) {
                FixedPoint xReligiousPressure = GetAdjacentCityReligiousPressure(
                    pkOtherCity->GetReligion().GetMajorityReligion(), pkOtherCity->GetComponentID());
                if (xReligiousPressure != FixedPoint(0)) {
                    GameCore::City::CityReligiousPressure kPlotCityReligiousPressure;
                    kPlotCityReligiousPressure.kCityID = pkOtherCity->GetComponentID();
                    kPlotCityReligiousPressure.eReligionType = pkOtherCity->GetReligion().GetMajorityReligion();
                    kPlotCityReligiousPressure.xReligiousPressureFromCity = xReligiousPressure;
                    kPlotCityReligiousPressure.xReligiousPressureFromTrade = FixedPoint(0.0f);
                    vBreakdown.push_back(kPlotCityReligiousPressure);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28c4200
bool Religion::HasBeenInitiated(GameCore::ReligionTypes eReligion) const {
    auto it = eastl::find_if(m_ReligionStatus.begin(), m_ReligionStatus.end(), [&eReligion](const GameCore::City::ReligionInCity & religion) {
        return religion.m_eReligion == eReligion;
    });
    if (it != m_ReligionStatus.end()) return it->m_bInitiationBonusPaid;
    return false;
}

// Linux XP2 RVA 0x28c4360
bool Religion::CanConvert() const {
    const GameCore::Player::Instance & kPlayer = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    if (kPlayer.GetReligion().AdoptsAllyFoundedReligions()) {
        const GameCore::PlayerTypes allyPlayerType = kPlayer.GetInfluence().GetSuzerain();
        if (allyPlayerType != GameCore::PlayerTypes(-1)) {
            const GameCore::Player::Instance & kAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
            if (kAllyPlayer.GetReligion().HasCreatedReligion())
                return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x28c43e0
void Religion::AddOneFollower(GameCore::ReligionTypes eReligion) {
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation <= 0)
        return;

    FixedPoint xTotalPressure(0);
    FixedPoint xPressureOtherReligions(0);
    for (const GameCore::City::ReligionInCity & religionIt : m_ReligionStatus) {
        xTotalPressure += religionIt.m_xPressure;
        if (religionIt.m_eReligion != eReligion)
            xPressureOtherReligions += religionIt.m_xPressure;
    }
    if (xPressureOtherReligions <= FixedPoint(0))
        return;
    if (xTotalPressure == FixedPoint(0)) {
        FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP());
        AddReligiousPressure(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion,
                             xPressure, GameCore::PlayerTypes(-1));
        return;
    }

    const FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    for (GameCore::City::ReligionInCity & religionIt : m_ReligionStatus) {
        if (religionIt.m_eReligion == eReligion) {
            religionIt.m_xPressure += xPressurePerFollower;
        } else {
            const FixedPoint xPressureReduction =
                (religionIt.m_xPressure / xPressurePerFollower) * (xTotalPressure / xPressureOtherReligions);
            religionIt.m_xPressure -= xPressureReduction;
        }
    }
    RecomputeFollowers(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c4620
void Religion::SetAllCityToReligion(GameCore::ReligionTypes eReligion) {
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    m_ReligionStatus.clear();
    const FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() * GetCity().GetPopulation());
    GameCore::City::ReligionInCity newReligion(eReligion, 0, xPressure, false);
    m_ReligionStatus.push_back(newReligion);
    RecomputeFollowers(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c46d0
void Religion::AddReligiousPressureToList(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureAdded,
                                           GameCore::City::ReligionInCityList & cityReligions) {
    for (GameCore::City::ReligionInCity & it : cityReligions) {
        if (it.m_eReligion == eReligion) {
            it.m_xPressure += xPressureAdded;
            return;
        }
    }
    GameCore::City::ReligionInCity newReligion(eReligion, 0, xPressureAdded, false);
    cityReligions.push_back(newReligion);
}

// Linux XP2 RVA 0x28c48a0
void Religion::RemovePressureOneReligion(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureRemoved,
                                          GameCore::PlayerTypes eResponsiblePlayer) {
    GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    GameCore::City::ReligionInCityList tempList;
    GameCore::City::ReligionInCityList::iterator it;
    for (it = m_ReligionStatus.begin(); it != m_ReligionStatus.end(); ++it)
        tempList.push_back(*it);
    m_ReligionStatus.clear();
    for (it = tempList.begin(); it != tempList.end(); ++it) {
        GameCore::FixedPoint xPressureRetained = it->m_xPressure;
        if (it->m_eReligion == eReligion)
            xPressureRetained = xPressureRetained - xPressureRemoved;
        if (xPressureRetained > FixedPoint(0)) {
            it->m_xPressure = xPressureRetained;
            m_ReligionStatus.push_back(*it);
        }
    }
    RecomputeFollowers(FOLLOWER_CHANGE_RELIGIOUS_COMBAT, eOldMajorityReligion, eResponsiblePlayer);
}

// Linux XP2 RVA 0x28c4a20
void Religion::SimulateSpreadReligion(GameCore::ReligionTypes eReligion, int iRemovalPercent,
                                      GameCore::FixedPoint xPressureAdded, GameCore::ReligionTypes & eMajorityResult,
                                      int & iNumFollowers) {
    GameCore::City::ReligionInCityList tempReligionStatus(m_ReligionStatus);
    RemoveOtherReligionsFromList(eReligion, iRemovalPercent, tempReligionStatus);
    AddReligiousPressureToList(eReligion, xPressureAdded, tempReligionStatus);
    RecomputeFollowersForList(eReligion, tempReligionStatus, eMajorityResult, iNumFollowers);
    eMajorityResult = ComputeReligiousMajority(&tempReligionStatus);
    for (auto it = tempReligionStatus.begin(); it != tempReligionStatus.end(); ++it) {
        if (it->m_eReligion == eReligion) {
            iNumFollowers = it->m_iFollowers;
            break;
        }
    }
}

// Linux XP2 RVA 0x28c4b20
void Religion::RecomputeFollowersForList(GameCore::ReligionTypes eReligion,
                                         GameCore::City::ReligionInCityList & cityReligions,
                                         GameCore::ReligionTypes & eMajorityResult, int & iNumFollowers) {
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation < 1)
        return;

    FixedPoint xTotalPressure(0);
    for (const GameCore::City::ReligionInCity & it : cityReligions)
        xTotalPressure = xTotalPressure + it.m_xPressure;
    if (xTotalPressure <= FixedPoint(0))
        return;

    FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    int iUnassignedFollowers = iPopulation;
    for (GameCore::City::ReligionInCity & it : cityReligions) {
        FixedPoint xNumFollowers = it.m_xPressure / xPressurePerFollower;
        it.m_iFollowers = xNumFollowers.AsInt();
        iUnassignedFollowers -= it.m_iFollowers;
        it.m_xRemainder = it.m_xPressure - FixedPoint(it.m_iFollowers) * xPressurePerFollower;
    }
    for (int iI = 0; iI < iUnassignedFollowers; ++iI) {
        FixedPoint xLargestRemainder(0);
        GameCore::City::ReligionInCity * itLargestRemainder = nullptr;
        for (auto iter = cityReligions.begin(); iter != cityReligions.end(); ++iter) {
            if (iter && iter->m_xRemainder >= xLargestRemainder) {
                xLargestRemainder = iter->m_xRemainder;
                itLargestRemainder = iter;
            }
        }
        if (itLargestRemainder && xLargestRemainder > FixedPoint(0)) {
            ++itLargestRemainder->m_iFollowers;
            itLargestRemainder->m_xRemainder = 0;
        }
    }
}

// Linux XP2 RVA 0x28c4d70
void Religion::OnPlayerGaveInfluenceToken(GameCore::PlayerTypes eFromPlayer, int iTokensReceived) {
    GameCore::Player::Instance & kPlayer = EditPlayer();
    if (!kPlayer.IsMajor() && kPlayer.GetReligion().AdoptsAllyFoundedReligions())
        RecomputeFollowers(FOLLOWER_CHANGE_NEW_CITY_STATE_ALLY, m_eMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c4e40
void Religion::RecomputeNextReligion() {
    if (m_eNextReligion != GameCore::ReligionTypes(-1) || m_iTurnsToNextReligion != -1)
        return;
    m_eNextReligion = GameCore::ReligionTypes(-1);
    m_iTurnsToNextReligion = 0;

    eastl::vector<FixedPoint, eastl::allocator> aLifetimePressureByReligion;
    FixedPoint xHighestPressure(0);
    const GameCore::Game::ReligionList & religionList = GameCore::Game::Religion::Get().GetReligions();
    if (religionList.size() == 0)
        return;

    for (unsigned int iI = 0; iI <= Definitions::GetReligionDefinitions().GetCount(); ++iI) {
        FixedPoint xPressure(0);
        aLifetimePressureByReligion.push_back(static_cast<FixedPoint &&>(xPressure));
    }

    FixedPoint xTotalPressureThisTurn(0);
    FixedPoint xTotalLifetimePressure(0);
    GameCore::ReligionTypes eReligionHighestPressure = GameCore::ReligionTypes(-1);
    for (const GameCore::Game::ReligionData kReligion : religionList) {
        const FixedPoint xTotalPressure = GetTotalPressureOnCity(kReligion.m_eReligion);
        if (xTotalPressure > xHighestPressure) {
            xHighestPressure = xTotalPressure;
            eReligionHighestPressure = kReligion.m_eReligion;
        }
        xTotalPressureThisTurn += xTotalPressure;
    }
    if (eReligionHighestPressure == GameCore::ReligionTypes(-1) || eReligionHighestPressure == m_eMajorityReligion)
        return;

    const FixedPoint xDiff = xHighestPressure - xTotalPressureThisTurn / FixedPoint(2);
    if (xDiff > FixedPoint(0)) {
        GameCore::City::ReligionInCity * it = m_ReligionStatus.begin();
        const GameCore::City::ReligionInCity * end = m_ReligionStatus.end();
        for (; end != it; ++it) {
            aLifetimePressureByReligion[static_cast<unsigned int>(it->m_eReligion) + 1] = it->m_xPressure;
            xTotalLifetimePressure += it->m_xPressure;
        }
        const FixedPoint xLifetimePressureNeeded =
            xTotalLifetimePressure / FixedPoint(2) -
            aLifetimePressureByReligion[static_cast<unsigned int>(eReligionHighestPressure) + 1];
        m_eNextReligion = eReligionHighestPressure;
        m_iTurnsToNextReligion = (xLifetimePressureNeeded / xDiff).AsInt() + 1;
    }
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c5120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Religion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Religion::~Religion() = default;
}

// Linux XP2 RVA 0x28c2cb0
void GameCore::City::Religion::Uninitialize() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c2cc0
const GameCore::Player::Instance & Religion::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28c2d00
GameCore::Player::Instance & Religion::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c2d40
void GameCore::City::Religion::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c42b0
void Religion::SetInitiated(GameCore::ReligionTypes eReligion, bool bNewValue) {
    auto it = eastl::find_if(m_ReligionStatus.begin(), m_ReligionStatus.end(), [&eReligion](const GameCore::City::ReligionInCity & religion) {
        return religion.m_eReligion == eReligion;
    });
    if (it != m_ReligionStatus.end())
        it->m_bInitiationBonusPaid = bNewValue;
}

// Linux XP2 RVA 0x28c4dc0
AutoVariableString Religion::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_eMajorityReligion=%i", m_eMajorityReligion);
    return text;
}

// Linux XP2 RVA 0x28c4e10
void Religion::SetMajorityReligion(GameCore::ReligionTypes eNewReligion) {
    if (m_eMajorityReligion != ReligionTypes::NO_RELIGION)
        m_ePreviousRealReligion = m_eMajorityReligion;
    m_eMajorityReligion = eNewReligion;
}

} // namespace GameCore::City
