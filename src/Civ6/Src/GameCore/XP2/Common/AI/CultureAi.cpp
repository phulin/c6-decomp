#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <algorithm>
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.parts/Policy_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/GameCore/AI/ResolutionChoice.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"

namespace Serialization {

// Linux XP2 RVA 0x20280d0
OStream& operator<<(OStream& stream, const GameCore::AI::CivicAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_civic),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_nextCivicNeeded),
                     GameCore::Definitions::GetCivicDefinitions());
    stream << value.m_isOwned;
    stream << value.m_isFavored;
    stream << value.m_hasBoost;
    stream << value.m_isRepeatable;
    stream << value.m_soloValue;
    stream << value.m_fullValue;
    stream << value.m_turnsToUnlock;
    return stream;
}

// Linux XP2 RVA 0x20281a0
IStream& operator>>(IStream& stream, GameCore::AI::CivicAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_civic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    value.m_nextCivicNeeded = static_cast<GameCore::CivicTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetCivicDefinitions()));
    stream >> value.m_isOwned;
    stream >> value.m_isFavored;
    stream >> value.m_hasBoost;
    ReadVersioned(stream, value.m_isRepeatable, version, 2,
                  value.m_civic != GameCore::CivicTypes(-1) &&
                      GameCore::Definitions::GetCivicDefinitions().At(
                          static_cast<unsigned int>(value.m_civic))->IsRepeatable());
    stream >> value.m_soloValue;
    stream >> value.m_fullValue;
    stream >> value.m_turnsToUnlock;
    if (value.m_civic != GameCore::CivicTypes(-1)) {
        value.Initialize(value.m_civic, value.m_player);
    }
    return stream;
}

} // namespace Serialization

// (conversion instantiation removed)

namespace GameCore::AI {

// Linux XP2 RVA 0x20282c0
void CivicAnalysis::Initialize(GameCore::CivicTypes civic,
    const GameCore::Player::Instance * player) {
    m_player = player;
    m_civic = civic;
    m_unlockedGovts.clear();
    m_unlockedPolicies.clear();

    m_isRepeatable = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<uint>(civic))->IsRepeatable();
    const auto * civicDef = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<uint>(civic));

    m_unlockedGovts.reserve(civicDef->GetGovernmentCollection().GetCount());
    for (const auto & govt : civicDef->GetGovernmentCollection()) {
        GameCore::GovernmentTypes govtType =
            static_cast<GameCore::GovernmentTypes>(govt->GetCollectionIndex());
        m_unlockedGovts.push_back(govtType);
    }

    m_unlockedPolicies.reserve(civicDef->GetPolicyCollection().GetCount());
    for (const auto & policy : civicDef->GetPolicyCollection()) {
        GameCore::PolicyTypes policyType =
            static_cast<GameCore::PolicyTypes>(policy->GetCollectionIndex());
        m_unlockedPolicies.push_back(policyType);
    }
}

// Linux XP2 RVA 0x202acd0
void CivicAnalysis::CalculateFullValue(
    const ::Types::Vector<GameCore::AI::CivicAnalysis,
        ::Types::LinearAlloc::Default<1, 0> > & civicAnalysis,
    bool isFavored) {
    if (m_turnsToUnlock < 0)
        return;

    m_fullValue = 0;
    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > neededCivics;
    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > depthCivics;
    neededCivics.push_back(m_civic);
    const auto & gameCivics = GameCore::Game::Culture::Get();

    int currentDepth = 0;
    while (currentDepth < ALLOWED_DEPTH && neededCivics.size() > 0) {
        ++currentDepth;
        for (GameCore::CivicTypes civic : neededCivics) {
            if (civic != static_cast<GameCore::CivicTypes>(-1)
                && static_cast<int>(civic) < static_cast<int>(civicAnalysis.size())) {
                m_fullValue += std::max(
                    civicAnalysis[static_cast<int>(civic)].m_soloValue, FixedPoint{0});
                const auto & prereqs = gameCivics.GetCivicPrerequisites(civic);
                depthCivics.reserve(prereqs.size());
                for (GameCore::CivicTypes prereq : prereqs) {
                    if (std::find(depthCivics.begin(), depthCivics.end(), prereq)
                        == depthCivics.end()) {
                        depthCivics.push_back(prereq);
                    }
                }
            }
        }

        neededCivics = std::move(depthCivics);
        depthCivics.clear();
    }

    if (isFavored)
        m_fullValue *= FixedPoint{1.5f};
}

// Linux XP2 RVA 0x202a870
void CivicAnalysis::Execute(const uint32) {
    if (m_civic == static_cast<GameCore::CivicTypes>(-1) || !m_player)
        return;

    m_turnsToUnlock = -1;
    m_isFavored = false;
    m_soloValue = 0;
    m_nextCivicNeeded = m_civic;

    const auto & playerCivics = m_player->GetCulture();
    const auto & gameCivics = GameCore::Game::Culture::Get();
    const GameCore::CivicTypes * currentResearch =
        playerCivics.GetCivicQueue().Front();
    GameCore::CivicTypes researchType = currentResearch
        ? *currentResearch : static_cast<GameCore::CivicTypes>(-1);

    if (m_isRepeatable || (!m_isOwned && !playerCivics.HasCivic(m_civic))) {
        int estimatedTurns = 0;

        if (!m_hasBoost && playerCivics.HasBoostBeenTriggered(m_civic))
            m_hasBoost = true;

        ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > neededCivics;
        ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1, 0> > depthCivics;
        neededCivics.push_back(m_civic);

        int currentDepth = 0;
        while (currentDepth < ALLOWED_DEPTH && neededCivics.size() > 0) {
            ++currentDepth;
            for (const GameCore::CivicTypes civic : neededCivics) {
                int numTurnsLeft = m_player->GetCulture().GetTurnsLeft(civic);
                estimatedTurns += numTurnsLeft > 0 ? numTurnsLeft : gameCivics.GetCivicCost(civic, false);
                if (!m_player->GetCulture().CanProgress(civic)) {
                    const auto & prereqs = gameCivics.GetCivicPrerequisites(civic);
                    depthCivics.reserve(static_cast<unsigned int>(prereqs.size()));
                    for (GameCore::CivicTypes prereq : prereqs) {
                        if (!playerCivics.HasCivic(prereq) &&
                            std::find(depthCivics.begin(), depthCivics.end(), prereq) == depthCivics.end()) {
                            depthCivics.push_back(prereq);
                            if (prereq != researchType)
                                m_nextCivicNeeded = prereq;
                        }
                    }
                }
            }

            neededCivics = std::move(depthCivics);
            depthCivics.clear();
        }

        if (neededCivics.size() == 0) {
            m_turnsToUnlock = std::max(0, estimatedTurns);
            const FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
            m_soloValue = ValueManager::Value(m_civic, discountRate, m_turnsToUnlock,
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    ValueHorizon::STANDARD), *m_player, m_unlockedPolicies, m_unlockedGovts,
                m_player->GetCultureAI().GetPolicyAnalyzers(),
                m_player->GetCultureAI().GetGovernmentAnalyzers(),
                &m_player->GetCultureAI().GetCivicAnalyzers()[static_cast<int>(m_civic)]);
        }
    } else {
        m_isOwned = true;
        m_soloValue = 0;
    }

    m_fullValue = m_soloValue;
}

// Linux XP2 RVA 0x202b4d0
void CivicAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (GameCore::AI::CivicAnalysis & analyzer : *m_analyzers) analyzer.Execute(nThreadID);
    m_isUpdated = true;
}

// Linux XP2 RVA 0x202a400
AutoVariableString CivicAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Civic %d, %s / %s / %s, %d turns, %3.1f solo, %3.1f full",
        m_civic, (m_isOwned ? "Owned" : "Unowned"), (m_isFavored ? "Favored" : "Normal"),
        (m_hasBoost ? "Boosted" : "Unboosted"), m_turnsToUnlock, m_soloValue.AsFloat(),
        m_fullValue.AsFloat());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a3b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivicAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

// Linux XP2 RVA 0x2028400
OStream& operator<<(OStream& stream, const GameCore::AI::GreatWorkCollectionAnalysis& value) {
    const unsigned int version = 4;
    stream << version;
    stream << value.m_homeCity;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_building),
                     GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_collectionType),
                     GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    stream << value.m_collectionComplete;
    stream << value.m_moveToCity;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_moveToBuilding),
                     GameCore::Definitions::GetBuildingDefinitions());
    stream << value.m_moveFromCity;
    stream << value.m_neededGreatWork;
    stream << value.m_destinationSlot;
    WriteIndexHashArray(stream, value.m_ownedGreatWorks.data(),
                        GameCore::Definitions::GetGreatWorkObjectTypeDefinitions());
    stream << value.m_greatWorksInBuilding;
    stream << value.m_isInvalid;
    return stream;
}

// Linux XP2 RVA 0x20284f0
IStream& operator>>(IStream& stream, GameCore::AI::GreatWorkCollectionAnalysis& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_homeCity;
    value.m_building = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    value.m_collectionType = static_cast<GameCore::GreatWorkObjectTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()));
    ReadVersioned(stream, value.m_collectionComplete, version, 3, false);
    stream >> value.m_moveToCity;
    value.m_moveToBuilding = static_cast<GameCore::BuildingTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetBuildingDefinitions()));
    stream >> value.m_moveFromCity;
    stream >> value.m_neededGreatWork;
    ReadVersioned(stream, value.m_destinationSlot, version, 4, -1);
    value.m_ownedGreatWorks.assign(
        GameCore::Definitions::GetGreatWorkObjectTypeDefinitions().GetCount(), 0u);
    ReadIndexHashArrayVersioned(stream, value.m_ownedGreatWorks.data(),
                                GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), version, 2, 0);
    ReadVersioned(stream, value.m_greatWorksInBuilding, version, 3, value.m_greatWorksInBuilding);
    ReadVersioned(stream, value.m_isInvalid, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x2028680
OStream& operator<<(OStream& stream, const GameCore::AI::PolicyAnalysis& value) {
    const unsigned int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_policy),
                     GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_slotType),
                     GameCore::Definitions::GetGovernmentSlotDefinitions());
    stream << value.m_darkAgePolicy;
    stream << value.m_goldenAgePolicy;
    stream << value.m_minEraChronology;
    stream << value.m_maxEraChronology;
    stream << value.m_value;
    return stream;
}

// Linux XP2 RVA 0x2028730
IStream& operator>>(IStream& stream, GameCore::AI::PolicyAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_policy = static_cast<GameCore::PolicyTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetPolicyDefinitions()));
    value.m_slotType = static_cast<GameCore::GovernmentSlotTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 2, -1));
    ReadVersioned(stream, value.m_darkAgePolicy, version, 3, false);
    ReadVersioned(stream, value.m_goldenAgePolicy, version, 4, false);
    ReadVersioned(stream, value.m_minEraChronology, version, 3, -1);
    ReadVersioned(stream, value.m_maxEraChronology, version, 3, -1);
    stream >> value.m_value;
    value.Initialize(value.m_policy, value.m_player);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2028880
void PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    const Definition::Policy_XP1* extension = nullptr;
    if (policy != static_cast<PolicyTypes>(-1)) {
        m_policy = policy;
        m_slotType = static_cast<GovernmentSlotTypes>(static_cast<int>(Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))->GetSlotReference()->GetCollectionIndex()));
        if (Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))) extension = Definitions::GetPolicy_XP1Definitions().Find(Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(policy))->GetTypeHash());
    } else {
        m_policy = policy;
        m_slotType = static_cast<GovernmentSlotTypes>(-1);
    }
    m_darkAgePolicy = extension && extension->IsRequiresDarkAge();
    m_goldenAgePolicy = extension && extension->IsRequiresGoldenAge();
    m_minEraChronology = extension ? extension->GetMinimumGameEraReference()->GetChronologyIndex() : -1;
    m_maxEraChronology = extension ? extension->GetMaximumGameEraReference()->GetChronologyIndex() : -1;
    m_player = player;
}

// Linux XP2 RVA 0x202b010
void PolicyAnalysis::Execute(const uint32) {
    if (!m_player || m_policy == static_cast<GameCore::PolicyTypes>(-1)) return;

    m_value = -1;
    const auto * const & policyForPrereq =
        GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(m_policy));
    const GameCore::CivicTypes prereqCivic = policyForPrereq->GetPrereqCivicReference()
        ? static_cast<GameCore::CivicTypes>(static_cast<int>(
              GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned>(m_policy))
                  ->GetPrereqCivicReference()->GetCollectionIndex()))
        : static_cast<GameCore::CivicTypes>(-1);

    if (!m_darkAgePolicy) {
        if (prereqCivic == static_cast<GameCore::CivicTypes>(-1)) return;
        if (!m_player->GetCulture().HasCivic(prereqCivic)
            && m_player->GetCultureAI().CivicValue(prereqCivic) <= GameCore::FixedPoint{0}) {
            return;
        }
    }

    const auto * const & policyDef = GameCore::Definitions::GetPolicyDefinitions()
        .At(static_cast<unsigned>(m_policy));
    (void)policyDef;
    const GameCore::FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int eraChronology = GameCore::Definitions::GetEraDefinitions()
        .At(static_cast<unsigned>(m_player->GetEras().GetGameEra()))->GetChronologyIndex();
    if (m_darkAgePolicy && !m_player->GetEras().HasDarkAge()) return;
    if (m_goldenAgePolicy && !m_player->GetEras().HasGoldenAge()) return;
    if (m_minEraChronology >= 0 && eraChronology < m_minEraChronology) return;
    if (m_maxEraChronology >= 0 && eraChronology > m_maxEraChronology) return;

    m_value = GameCore::AI::ValueManager::Value(
        m_policy, discountRate, 0,
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::SHORT),
        *m_player,
        &m_player->GetCultureAI().GetPolicyAnalyzers()[static_cast<std::int64_t>(m_policy)]);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a5a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PolicyAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

// Linux XP2 RVA 0x2028950
OStream& operator<<(OStream& stream, const GameCore::AI::ResolutionAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_resolution),
                     GameCore::Definitions::GetResolutionDefinitions());
    stream << value.m_value;
    stream << value.m_optionOneValue;
    stream << value.m_optionTwoValue;
    stream << value.m_bestOption;
    return stream;
}

// Linux XP2 RVA 0x20289e0
IStream& operator>>(IStream& stream, GameCore::AI::ResolutionAnalysis& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    value.m_resolution = static_cast<GameCore::ResolutionTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetResolutionDefinitions()));
    stream >> value.m_value;
    ReadVersioned(stream, value.m_optionOneValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_optionTwoValue, version, 2, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_bestOption, version, 2, 0);
    value.Initialize(value.m_resolution, value.m_player);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2028be0
IStream& operator>>(IStream& stream, GameCore::AI::RockBandAnalysis& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_baseValue;
    stream >> value.m_location;
    value.m_district = static_cast<GameCore::DistrictTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    value.m_improvement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    stream >> value.m_nationalPark;
    return stream;
}

// Linux XP2 RVA 0x2028b50
OStream& operator<<(OStream& stream, const GameCore::AI::RockBandAnalysis& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_baseValue;
    stream << value.m_location;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_district),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_improvement),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_nationalPark;
    return stream;
}

// Linux XP2 RVA 0x2028c60
OStream& operator<<(OStream& stream, const GameCore::AI::CultureAi& value) {
    const unsigned int version = 15;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_managedContracts;
    stream << value.m_boostManager;
    stream << value.m_doneOffTurn;
    WriteIndexHashArray(stream, value.m_congressPseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPreferences.get().data(),
                        GameCore::Definitions::GetPseudoYieldDefinitions());
    WriteIndexHashArray(stream, value.m_bestSlotPolicyValues.get().data(),
                        GameCore::Definitions::GetGovernmentSlotDefinitions());
    WriteIndexHashArray(stream, value.m_civicAnalyzers.get().data(),
                        GameCore::Definitions::GetCivicDefinitions());
    WriteIndexHashArray(stream, value.m_policyAnalyzers.get().data(),
                        GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexHashArray(stream, value.m_resolutionAnalyzers.get().data(),
                        GameCore::Definitions::GetResolutionDefinitions());
    WriteIndexHashArray(stream, value.m_govtValues.get().data(),
                        GameCore::Definitions::GetGovernmentDefinitions());
    stream << value.m_rockbandAnalyzers;
    stream << value.m_greatWorkManager;
    stream << value.m_nationalParkSpots;
    stream << value.m_numNaturalists;
    stream << value.m_mustChangePolicies;
    return stream;
}

// Linux XP2 RVA 0x2028e20
IStream& operator>>(IStream& stream, GameCore::AI::CultureAi& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_managedContracts;
    stream >> value.m_boostManager;
    ReadVersioned(stream, value.m_doneOffTurn, version, 4, false);
    value.InitArchive();
    value.InitializeLists();
    ReadIndexHashArrayVersioned(stream, value.m_congressPseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 15,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPreferences.edit().data(),
                                GameCore::Definitions::GetPseudoYieldDefinitions(), version, 3,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_bestSlotPolicyValues.edit().data(),
                                GameCore::Definitions::GetGovernmentSlotDefinitions(), version, 9,
                                GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_civicAnalyzers.edit().data(),
                                GameCore::Definitions::GetCivicDefinitions(), version, 2,
                                GameCore::AI::CivicAnalysis());
    if (version >= 5) {
        ReadIndexHashArrayVersioned(stream, value.m_policyAnalyzers.edit().data(),
                                    GameCore::Definitions::GetPolicyDefinitions(), version, 5,
                                    GameCore::AI::PolicyAnalysis());
    }
    if (version < 10) {
        Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1, 0>> temp;
        ReadVersioned(stream, temp, version, 6, temp);
    }
    if (version >= 13) {
        ReadIndexHashArrayVersioned(stream, value.m_resolutionAnalyzers.edit().data(),
                                    GameCore::Definitions::GetResolutionDefinitions(), version, 13,
                                    GameCore::AI::ResolutionAnalysis());
    }
    ReadIndexHashArrayVersioned(stream, value.m_govtValues.edit().data(),
                                GameCore::Definitions::GetGovernmentDefinitions(), version, 12,
                                GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_rockbandAnalyzers, version, 14, value.m_rockbandAnalyzers);
    value.m_greatWorkManager.edit().Initialize(value.m_player.edit());
    ReadVersioned(stream, value.m_greatWorkManager, version, 11, value.m_greatWorkManager);
    ReadVersioned(stream, value.m_nationalParkSpots, version, 7, value.m_nationalParkSpots);
    ReadVersioned(stream, value.m_numNaturalists, version, 7, value.m_numNaturalists);
    ReadVersioned(stream, value.m_mustChangePolicies, version, 8, false);
    value.m_threadedCivicAnalyzer.ResetTurn();
    value.m_threadedPolicyAnalyzer.ResetTurn();
    value.m_threadedResolutionAnalyzer.ResetTurn();
    value.m_threadedRockbandAnalyzer.ResetTurn();
    return stream;
}

} // namespace Serialization

// XP2 sees the vector subscript definitions before the civic and government At methods.
template GameCore::Definition::Civic* const& std::vector<GameCore::Definition::Civic*>::operator[](size_type) const;
template GameCore::Definition::Government* const& std::vector<GameCore::Definition::Government*>::operator[](size_type) const;

namespace GameCore::AI {
extern AiEvent AI_EVENT_MANAGE_ARCHAEOLOGIST;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202bd40
CultureAi::CultureAi()
    : m_syncArchive(*this, AutoVariableString("AI::CultureAi"),
                    AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_turnActivatedSignal(),
      m_startTurnSignal(),
      m_offTurnSignal(),
      m_civicCompletedSignal(),
      m_policySlotsChangedSignal(),
      m_receivedContractSignal(),
      m_worldCongressResolutionVote(),
      m_worldCongressResolutionBid(),
      m_worldCongressChooseOption(),
      m_emergencyStarted(),
      m_emergencyEnded(),
      m_doneOffTurn(AutoVariableString("m_doneOffTurn"), m_syncArchive, false, false),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 Control::ControlPriority::CP_MEDIUM_PRIORITY, false),
      m_favoredCivics(AutoVariableString("m_favoredCivics"), m_syncArchive),
      m_favoredPolicies(AutoVariableString("m_favoredPolicies"), m_syncArchive),
      m_favoredResolutions(AutoVariableString("m_favoredResolutions"), m_syncArchive),
      m_favoredDiscussions(AutoVariableString("m_favoredDiscussions"), m_syncArchive),
      m_managedContracts(AutoVariableString("m_managedContracts"), m_syncArchive),
      m_boostManager(AutoVariableString("m_boostManager"), m_syncArchive),
      m_congressPseudoYieldPreferences(
          AutoVariableString("m_congressPseudoYieldPreferences"), m_syncArchive),
      m_pseudoYieldPreferences(AutoVariableString("m_pseudoYieldPreferences"), m_syncArchive),
      m_bestSlotPolicyValues(AutoVariableString("m_bestSlotPolicyValues"), m_syncArchive),
      m_nationalParkSpots(AutoVariableString("m_nationalParkSpots"), m_syncArchive),
      m_numNaturalists(AutoVariableString("m_numNaturalists"), m_syncArchive, 0, false),
      m_mustChangePolicies(AutoVariableString("m_mustChangePolicies"), m_syncArchive,
                           false, false),
      m_greatWorkManager(AutoVariableString("m_greatWorkManager"), m_syncArchive),
      m_threadedCivicAnalyzer(),
      m_threadedPolicyAnalyzer(),
      m_threadedResolutionAnalyzer(),
      m_threadedRockbandAnalyzer(),
      m_changingGovernment(false),
      m_civicAnalyzers(AutoVariableString("m_civicAnalyzers"), m_syncArchive),
      m_policyAnalyzers(AutoVariableString("m_policyAnalyzers"), m_syncArchive),
      m_resolutionAnalyzers(AutoVariableString("m_resolutionAnalyzers"), m_syncArchive),
      m_rockbandAnalyzers(AutoVariableString("m_rockbandAnalyzers"), m_syncArchive),
      m_govtValues(AutoVariableString("m_govtValues"), m_syncArchive),
      m_civicModifiers(),
      m_governmentModifiers(),
      m_policyModifiers() {}

// Linux XP2 RVA 0x202c820
CultureAi::~CultureAi() {
    Uninitialize();
}

// Linux XP2 RVA 0x202cc00
void CultureAi::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    if (m_player != nullptr) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_player->GetSignals().OnCivicCompleted.Unsubscribe(m_civicCompletedSignal);
        m_player->GetSignals().OnCivicCompleted.Unsubscribe(m_policySlotsChangedSignal);
        m_player->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
    }
    m_worldCongressResolutionVote.Unsubscribe();
    m_worldCongressResolutionBid.Unsubscribe();
    m_worldCongressChooseOption.Unsubscribe();
    m_emergencyStarted.Unsubscribe();
    m_emergencyEnded.Unsubscribe();
    m_boostManager.edit().Uninitialize();
    m_congressPseudoYieldPreferences.edit().clear();
    m_pseudoYieldPreferences.edit().clear();
    m_bestSlotPolicyValues.edit().clear();
    m_nationalParkSpots.edit().clear();
    m_civicAnalyzers.edit().clear();
    m_policyAnalyzers.edit().clear();
    m_resolutionAnalyzers.edit().clear();
    m_rockbandAnalyzers.edit().clear();
    m_govtValues.edit().clear();
    m_greatWorkManager.edit().Initialize(nullptr);
    m_player = nullptr;
    m_managedContracts.edit().clear();
}

// Linux XP2 RVA 0x202ce70
void CultureAi::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_managedContracts.edit().clear();
    m_nationalParkSpots.edit().clear();
    m_numNaturalists = 0;
    m_mustChangePolicies = false;
    m_changingGovernment = false;
    m_greatWorkManager.edit().Initialize(player);
    InitArchive();
    InitializeLists();
}

// Linux XP2 RVA 0x20293b0
void CultureAi::InitializeLists() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &CultureAi::DoTurnActivate));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x2032cc0
        [this](Control::ControlPriority const&) -> bool {
            m_threadedCivicAnalyzer.ResetTurn();
            m_threadedPolicyAnalyzer.ResetTurn();
            m_threadedResolutionAnalyzer.ResetTurn();
            m_threadedRockbandAnalyzer.ResetTurn();
            m_greatWorkManager.edit().ResetTurn();
            m_doneOffTurn = false;
            return true;
        });
    m_civicCompletedSignal = m_player->GetSignals().OnCivicCompleted.Subscribe(
        // Linux XP2 RVA 0x2032e00
        [this](GameCore::CivicTypes civic) {
            PurchaseAndSlotPolicies(civic);
            QueueNextCivic(civic);
        });
    m_policySlotsChangedSignal = m_player->GetSignals().OnGovernmentPolicySlotsChanged.Subscribe(
        Message::Slot(this, &CultureAi::PurchaseAndSlotPolicies));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &CultureAi::ReceiveContract));

    if (!m_player->IsBarbarian()) {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            Message::Slot(this, &CultureAi::DoOffTurn));
    } else {
        m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
            // Linux XP2 RVA 0x2032f30
            [this](ShouldContinueFunction shouldContinue) {
                if (m_doneOffTurn.get()) return OffTurnProcessingStatus::NOT_PROCESSED;
                m_doneOffTurn = true;
                return shouldContinue();
            });
    }

    m_worldCongressResolutionVote = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage1.Subscribe(
        Message::Slot(this, &CultureAi::VoteForWorldCongressResolution));
    m_worldCongressResolutionBid = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage2.Subscribe(
        Message::Slot(this, &CultureAi::BidOnWorldCongressResolution));
    m_worldCongressChooseOption = Game::GetInstance().GetSignals().OnWorldCongressReadyForStage3.Subscribe(
        Message::Slot(this, &CultureAi::ChooseWorldCongressResolutionOptions));
    m_emergencyStarted = Game::GetInstance().GetSignals().OnEmergencyStarted.Subscribe(
        Message::Slot(this, &CultureAi::OnEmergencyStarts));
    m_emergencyEnded = Game::GetInstance().GetSignals().OnEmergencyEnded.Subscribe(
        Message::Slot(this, &CultureAi::OnEmergencyEnds));

    m_boostManager.edit().Initialize(m_player.edit(), 3);

    m_congressPseudoYieldPreferences.edit().assign(
        Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
    m_pseudoYieldPreferences.edit().assign(
        Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
    m_bestSlotPolicyValues.edit().assign(
        Definitions::GetGovernmentSlotDefinitions().GetCount(), FixedPoint{0});

    m_civicAnalyzers.edit().assign(
        Definitions::GetCivicDefinitions().GetCount(), CivicAnalysis{});
    m_policyAnalyzers.edit().assign(
        Definitions::GetPolicyDefinitions().GetCount(), PolicyAnalysis{});
    m_resolutionAnalyzers.edit().assign(
        Definitions::GetResolutionDefinitions().GetCount(), ResolutionAnalysis{});
    m_govtValues.edit().assign(Definitions::GetGovernmentDefinitions().GetCount(), FixedPoint{0});

    if (GlobalAi::HasAiPersonality(m_player.get())) {
        LeaderTypes type = GlobalAi::GetLeaderType(m_player.get());
        auto& civicListReader = Context::Globals::GetGame()->GetGlobalAi().GetCivicsHandler();
        auto& policyListReader = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
        auto& resolutionListReader = Context::Globals::GetGame()->GetGlobalAi().GetResolutionHandler();
        auto& discussionListReader = Context::Globals::GetGame()->GetGlobalAi().GetDiscussionHandler();
        if (type != static_cast<LeaderTypes>(-1)) {
            const auto* leader = Definitions::GetLeaderDefinitions().At(
                static_cast<uint>(type));
            const char* leaderName = leader->GetLeaderType();
            civicListReader.ExecuteLeaderQuery(m_favoredCivics.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            policyListReader.ExecuteLeaderQuery(m_favoredPolicies.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            resolutionListReader.ExecuteLeaderQuery(m_favoredResolutions.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
            discussionListReader.ExecuteLeaderQuery(m_favoredDiscussions.edit(), leaderName,
                m_player->GetCivilizationType(), m_player->GetHandicap());
        }

        for (uint i = 0; i < Definitions::GetCivicDefinitions().GetCount(); ++i) {
            m_civicAnalyzers.edit()[i].Initialize(static_cast<CivicTypes>(static_cast<int>(i)), m_player.get());
        }
        for (uint i = 0; i < Definitions::GetPolicyDefinitions().GetCount(); ++i) {
            m_policyAnalyzers.edit()[i].Initialize(static_cast<PolicyTypes>(static_cast<int>(i)), m_player.get());
        }
        for (uint i = 0; i < Definitions::GetResolutionDefinitions().GetCount(); ++i) {
            m_resolutionAnalyzers.edit()[i].Initialize(static_cast<ResolutionTypes>(static_cast<int>(i)), m_player.get());
        }

        auto& effectAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
        auto& databaseUtility = Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();

        m_governmentModifiers.reserve(Definitions::GetGovernmentDefinitions().GetCount());
        const char* govtModQuery = GameEffects::DatabaseUtility::GetGovernmentModifiersSql();
        for (GameCore::Definition::Government *const& government : Definitions::GetGovernmentDefinitions()) {
            GameCore::GovernmentTypes govtType = GameCore::GovernmentTypes(government->GetCollectionIndex());
            auto modifiers = databaseUtility.GetModifierDefinitions(govtModQuery, government->GetGovernmentType());
            m_governmentModifiers.push_back();
            m_governmentModifiers.back().reserve(static_cast<uint>(modifiers.size()));
            for (auto& modifier : modifiers) {
                m_governmentModifiers.back().push_back();
                effectAnalyzer.InitializeModifierAnalysis(modifier, m_governmentModifiers.back().back());
            }
        }

        m_policyModifiers.reserve(Definitions::GetPolicyDefinitions().GetCount());
        const char* policyModQuery = GameEffects::DatabaseUtility::GetPolicyModifiersSql();
        for (GameCore::Definition::Policy *const& policy : Definitions::GetPolicyDefinitions()) {
            GameCore::PolicyTypes policyType = GameCore::PolicyTypes(policy->GetCollectionIndex());
            auto modifiers = databaseUtility.GetModifierDefinitions(policyModQuery, policy->GetPolicyType());
            m_policyModifiers.push_back();
            m_policyModifiers.back().reserve(static_cast<uint>(modifiers.size()));
            for (auto& modifier : modifiers) {
                m_policyModifiers.back().push_back();
                effectAnalyzer.InitializeModifierAnalysis(modifier, m_policyModifiers.back().back());
            }
        }

        m_civicModifiers.reserve(Definitions::GetCivicDefinitions().GetCount());
        const char* civicModQuery = GameEffects::DatabaseUtility::GetCivicModifiersSql();
        for (GameCore::Definition::Civic *const& civic : Definitions::GetCivicDefinitions()) {
            GameCore::CivicTypes civicType = GameCore::CivicTypes(civic->GetCollectionIndex());
            auto modifiers = databaseUtility.GetModifierDefinitions(civicModQuery, civic->GetCivicType());
            m_civicModifiers.push_back();
            m_civicModifiers.back().reserve(static_cast<uint>(modifiers.size()));
            for (auto& modifier : modifiers) {
                m_civicModifiers.back().push_back();
                effectAnalyzer.InitializeModifierAnalysis(modifier, m_civicModifiers.back().back());
            }
        }
    }

    m_threadedCivicAnalyzer.Initialize(m_civicAnalyzers.edit());
    m_threadedPolicyAnalyzer.Initialize(m_policyAnalyzers.edit());
    m_threadedResolutionAnalyzer.Initialize(m_resolutionAnalyzers.edit());
    m_threadedRockbandAnalyzer.Initialize(m_rockbandAnalyzers.edit(), m_player->GetID());
}

// Linux XP2 RVA 0x202d250
void CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> resolutions;
    congress.GetResolutionsToVoteOn(resolutions, m_player->GetID());
    const auto compareResolutions = [this](const ResolutionTypes& lhs, const ResolutionTypes& rhs) {
        const auto& favored = m_favoredResolutions.get();
        if (favored.at(static_cast<int>(lhs)) != 0 && favored.at(static_cast<int>(rhs)) == 0) {
            return true;
        }
        if (favored.at(static_cast<int>(lhs)) == 0 && favored.at(static_cast<int>(rhs)) != 0) {
            return false;
        }
        const auto& analyzers = m_resolutionAnalyzers.get();
        return analyzers.at(static_cast<int>(lhs)).Value() > analyzers.at(static_cast<int>(rhs)).Value();
    };
    ASL::StdLib::Sort::sort(resolutions.begin(), resolutions.end(), compareResolutions);

    const int iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
    int iTotalCost = 0;
    GameCore::FixedPoint xTotalValue(0);
    for (const ResolutionTypes eResolution : resolutions) {
        const int iVotes = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value().AsInt() / 2;
        iTotalCost += GameCore::Rules::Economic::Get().GetFavorCostOfVotes(iVotes);
        xTotalValue += std::max(m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value(),
                                GameCore::FixedPoint(0));
    }
    {
        const GameCore::FixedPoint xOne(1);
        iTotalCost = std::max(1, iTotalCost);
        xTotalValue = std::max(xTotalValue, xOne);
    }
    int iRemainingFavor = iFavor;
    const GameCore::FixedPoint xFavorPercent = GameCore::FixedPoint(iFavor * 100) / xTotalValue;
    for (const ResolutionTypes eResolution : resolutions) {
        const GameCore::FixedPoint xValue = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).Value();
        {
            const int iMaxVotes =
                std::max(GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(std::max(iRemainingFavor, 0)), 0);
            GameCore::FixedPoint xVotes = xValue / 2;
            if (iTotalCost > iFavor) {
                const GameCore::FixedPoint xScaledFavor = xValue.ScaleByPercentage(xFavorPercent, nullptr);
                xVotes = GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(xScaledFavor.AsInt());
            }
            const int iVotes = std::max(std::min(iMaxVotes, xVotes.AsInt()), 1);
            congress.SubmitResolutionVotes(m_player->GetID(), eResolution, iVotes);
            iRemainingFavor -= GameCore::Rules::Economic::Get().GetFavorCostOfVotes(iVotes);

            const int iOption = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
            if (iOption == 1 || iOption == 2) {
                const auto& support = Game::GetInstance().GetGlobalAi().GetCongressSupport();
                GameModifierAnalysis analysis;
                support.FindTarget(
                    Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetAITargetChooserHash(),
                    *m_player, iOption, analysis);
                if (analysis.District != static_cast<DistrictTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.District);
                    continue;
                } else if (analysis.Feature != static_cast<FeatureTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Feature);
                    continue;
                } else if (analysis.Government != static_cast<GovernmentTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Government);
                    continue;
                } else if (analysis.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatPersonClass);
                    continue;
                } else if (analysis.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatWorkObject);
                    continue;
                } else if (analysis.MinorCivType != static_cast<MinorCivBonusTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.MinorCivType);
                    continue;
                } else if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Opponent);
                    continue;
                } else if (analysis.Policy != static_cast<PolicyTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Policy);
                    continue;
                } else if (analysis.Project != static_cast<ProjectTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Project);
                    continue;
                } else if (analysis.Religion != static_cast<ReligionTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Religion);
                    continue;
                } else if (analysis.Resource != static_cast<ResourceTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Resource);
                    continue;
                } else if (analysis.Yield != static_cast<YieldTypes>(-1)) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Yield);
                    continue;
                } else if (analysis.UnitPromotionClass != UnitPromotionClassTypes::NO_PROMOTION_CLASS) {
                    TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.UnitPromotionClass);
                    continue;
                }
            }
            m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
            const auto* pDefinition = Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
            const uint uiTargetKind = pDefinition->GetTargetKindHash();
            switch (uiTargetKind) {
            case 0x971e421cu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<PlayerTypes>(-1));
                break;
            case 0x855d97a5u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ResourceTypes>(-1));
                break;
            case 0xdf6d7483u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<FeatureTypes>(-1));
                break;
            case 0xa0ac91ecu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GreatPersonClassTypes>(-1));
                break;
            case 0x12739664u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<MinorCivBonusTypes>(-1));
                break;
            case 0xa886d6d0u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GovernorTypes>(-1));
                break;
            case 0x2999974au:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ReligionTypes>(-1));
                break;
            case 0x9ecbb9d8u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GreatWorkObjectTypes>(-1));
                break;
            case 0x080d3734u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<DistrictTypes>(-1));
                break;
            case 0xd8a30267u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<BuildingTypes>(-1));
                break;
            case 0x5f149060u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<GovernmentTypes>(-1));
                break;
            case 0xef09d10bu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<ProjectTypes>(-1));
                break;
            case 0x9bccf485u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<UnitOperationTypes>(-1));
                break;
            case 0xff7a3d6fu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<PolicyTypes>(-1));
                break;
            case 0xb1ee7844u:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, static_cast<YieldTypes>(-1));
                break;
            case 0x3fb57bdbu:
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, UnitPromotionClassTypes::NO_PROMOTION_CLASS);
                break;
            }
        }
        const int iFavorLeft = std::max(iRemainingFavor, 0); // unused, as is the second BestOption call above
    }
    BidOnWorldCongressResolution(congress);
}

// Linux XP2 RVA 0x202de80
void CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<const Congress::Discussion*, ::Types::LinearAlloc::Default<1, 0>> discussions;
    ::Types::Vector<VotingRestrictionReasons, ::Types::LinearAlloc::Default<1, 0>> restrictions;
    congress.GetDiscussionsToVoteOn(discussions, restrictions, m_player->GetID());
    int iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
    const GameCore::FixedPoint xDiscount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    int iDiscussion = 0;
    for (const auto& pDiscussion : discussions) {
        const auto* pDefinition =
            Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(pDiscussion->GetDiscussionType()));
        GameCore::FixedPoint xValue(0);
        bool bIgnoreFavored = false;
        if (pDefinition) {
            if (const auto* pEmergency = pDefinition->GetEmergencyReference()) {
                const EmergencyTypes eEmergency = static_cast<EmergencyTypes>(pEmergency->GetCollectionIndex());
                xValue = ValueManager::Value(eEmergency, xDiscount, 0, 30,
                                             *m_player, static_cast<PlayerTypes>(pDiscussion->GetTarget()), bIgnoreFavored);
            }
        }
        const int iMaxVotes = std::max(0, GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(std::max(0, iFavor)));
        int iVotes = std::max(
            1, std::min(iMaxVotes, GameCore::Rules::Economic::Get().GetMaxVoteswithFavor(xValue.Abs().AsInt() / 2)));
        int iSide = xValue > 0;
        if (xValue < 0 && static_cast<int>(m_player->GetID()) != pDiscussion->GetTarget()) {
            iVotes = std::min(iVotes, 1);
        }
        if (xValue == 0) {
            iSide = Game::GetInstance().GetRandNum(2, "Random World Congress Discussion Side");
            iVotes = Game::GetInstance().GetRandNum(3, "Random World Congress Discussion Votes") + 1;
            iVotes = std::min(iVotes, iMaxVotes);
        }
        const auto* pFavoredDefinition =
            Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(pDiscussion->GetDiscussionType()));
        if (!pFavoredDefinition) {
            continue;
        }
        const DiscussionTypes eDiscussion = static_cast<DiscussionTypes>(pFavoredDefinition->GetCollectionIndex());
        if (!bIgnoreFavored) {
            if (IsDiscussionFavored(eDiscussion)) {
                iSide = 1;
            } else if (IsDiscussionDisfavored(eDiscussion)) {
                iSide = 0;
            }
        }
        const int iSignedVotes = (iSide ? 1 : -1) * iVotes;
        if (iSignedVotes != 0) {
            const auto* pBlocker =
                Definitions::GetVotingBlockerDefinitions().Find(static_cast<uint>(restrictions[iDiscussion]));
            const bool bUpvote = iSide != 0;
            if (!pBlocker) {
                congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
            } else if (!bUpvote) {
                if (!pBlocker->IsNoDownvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                } else if (!pBlocker->IsNoUpvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, 1);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                }
            } else {
                if (!pBlocker->IsNoUpvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, iSignedVotes);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                } else if (!pBlocker->IsNoDownvote()) {
                    congress.SubmitVotes(m_player->GetID(), *pDiscussion, -1);
                    iFavor = Player::Congress::Get(m_player->GetID()).GetDiplomaticFavor();
                }
            }
        }
        ++iDiscussion;
    }
}

// Linux XP2 RVA 0x202e530
void CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager& congress) {
    if (m_player->IsHuman() || !m_player->IsMajor() || !m_player->IsAlive()) {
        return;
    }
    ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> resolutions;
    congress.GetResolutionsToDecideOn(resolutions, m_player->GetID());
    for (const auto& eResolution : resolutions) {
        const int iOption = m_resolutionAnalyzers.get().at(static_cast<int>(eResolution)).BestOption();
        if (iOption == 1 || iOption == 2) {
            const auto& support = Game::GetInstance().GetGlobalAi().GetCongressSupport();
            GameModifierAnalysis analysis;
            support.FindTarget(
                Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetAITargetChooserHash(),
                *m_player, iOption, analysis);
            if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Opponent);
                continue;
            } else if (analysis.Resource != static_cast<ResourceTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Resource);
                continue;
            } else if (analysis.Religion != static_cast<ReligionTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Religion);
                continue;
            } else if (analysis.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.GreatWorkObject);
                continue;
            } else if (analysis.Policy != static_cast<PolicyTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Policy);
                continue;
            } else if (analysis.Government != static_cast<GovernmentTypes>(-1)) {
                TryToSubmitChoiceAndOption(congress, m_player->GetID(), eResolution, iOption, analysis.Government);
                continue;
            }
        }
        const auto* pDefinition = Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        const uint uiTargetKind = pDefinition->GetTargetKindHash();
        switch (uiTargetKind) {
        case 0x971e421cu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<PlayerTypes>(0), 1);
            break;
        case 0x855d97a5u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ResourceTypes>(0), 1);
            break;
        case 0xdf6d7483u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<FeatureTypes>(0), 1);
            break;
        case 0xa0ac91ecu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GreatPersonClassTypes>(0), 1);
            break;
        case 0x12739664u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<MinorCivBonusTypes>(0), 1);
            break;
        case 0xa886d6d0u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GovernorTypes>(0), 1);
            break;
        case 0x2999974au:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ReligionTypes>(0), 1);
            break;
        case 0x9ecbb9d8u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GreatWorkObjectTypes>(0), 1);
            break;
        case 0x080d3734u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<DistrictTypes>(0), 1);
            break;
        case 0xd8a30267u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<BuildingTypes>(0), 1);
            break;
        case 0x5f149060u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<GovernmentTypes>(0), 1);
            break;
        case 0xef09d10bu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<ProjectTypes>(0), 1);
            break;
        case 0xff7a3d6fu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<PolicyTypes>(0), 1);
            break;
        case 0xb1ee7844u:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<YieldTypes>(0), 1);
            break;
        case 0x3fb57bdbu:
            Congress::Manager::Edit().SubmitResolutionDecisionFromUi(m_player->GetID(), eResolution, static_cast<UnitPromotionClassTypes>(0), 1);
            break;
        }
    }
}

// Linux XP2 RVA 0x202ecb0
void CultureAi::GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore,
                                        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& civics,
                                        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    civics.clear();
    scores.clear();
    GameCore::FixedPoint xLowest(minScore);
    Context::Globals::GetMap();
    for (const auto& analysis : m_civicAnalyzers.get()) {
        if (analysis.GoalCivic() == static_cast<CivicTypes>(-1) || !m_player->GetCulture().CanProgress(analysis.GoalCivic())) {
            continue;
        }
        const uint uiCivic =
            Definitions::GetCivicDefinitions().At(static_cast<uint>(analysis.GoalCivic()))->GetTypeHash();
        const GameCore::FixedPoint xValue = analysis.Value();
        if (xValue <= minScore || (scores.size() >= numCivics && xValue < xLowest)) {
            break;
        }
        if (scores.size() < numCivics) {
            xLowest = scores.size() == 0 ? xValue : std::min(xLowest, xValue);
            civics.push_back(uiCivic);
            scores.push_back(xValue.AsInt());
        } else {
            const int iLowest = static_cast<uint>(std::min_element(scores.begin(), scores.end()) - scores.begin());
            civics[iLowest] = uiCivic;
            scores[iLowest] = xValue.AsInt();
            xLowest = *std::min_element(scores.begin(), scores.end());
        }
    }
}

// Linux XP2 RVA 0x20310b0
void CultureAi::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2031270
void CultureAi::LogPolicyScores() {
    auto* pLog = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
    if (!pLog || !pLog->IsEnabled()) {
        return;
    }
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& civics = Definitions::GetCivicDefinitions();
    policies.GetCount();
    const int iTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const auto& analysis : m_civicAnalyzers.get()) {
        if (analysis.TurnsNeeded() >= 0) {
            pLog->Message("%d, %d, Civic, %s, %3.1f, %d", iTurn, m_player->GetID(),
                          civics.At(static_cast<uint>(analysis.GoalCivic()))->GetCivicType(),
                          analysis.Value().AsFloat(), analysis.TurnsNeeded());
        }
    }
    for (const auto& analysis : m_policyAnalyzers.get()) {
        if (analysis.Value() > 0) {
            pLog->Message("%d, %d, Policies, %s, %3.1f", iTurn, m_player->GetID(),
                          policies.At(static_cast<uint>(analysis.Policy()))->GetPolicyType(),
                          analysis.Value().AsFloat());
        }
    }
}

// Linux XP2 RVA 0x202cf80
int CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    int numTurns = 0;
    if (civic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto& analyzers = m_civicAnalyzers.get();
        const auto index = static_cast<std::size_t>(civic);
        if (!analyzers[index].IsOwned()) {
            if (analyzers[index].TurnsNeeded() > 0) {
                numTurns = analyzers[index].TurnsNeeded();
            } else {
                numTurns = 500;
            }

    auto&& r_ = m_player.get()->GetCulture();
            const GameCore::CivicTypes currentResearch = static_cast<GameCore::CivicTypes>(r_.GetProgressingCivic());
            if (numTurns <= 499
                && analyzers[index].NextCivicNeeded() != currentResearch
                && analyzers[index].GoalCivic() != currentResearch) {
                numTurns += r_.GetTurnsLeftOnCurrentCivic();
            }
        }
    }
    return numTurns;
}

// Linux XP2 RVA 0x202d150
int CultureAi::GetBestParkSpot() const {
    const auto& spots = m_nationalParkSpots.get();
    if (spots.size() != 0) return spots.at(0);
    return -1;
}

// Linux XP2 RVA 0x202d180
int CultureAi::GetBestParkTourism() const {
    if (m_nationalParkSpots.get().size() == 0) return 0;
    return Game::NationalParks::Get().GetTourismFromParkAt(m_nationalParkSpots.get().at(0));
}

// Linux XP2 RVA 0x202d1d0
GameCore::FixedPoint CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    const GameCore::FixedPoint gwValue = m_greatWorkManager.get().GetGreatWorkValue(gw);
    if (gwValue > GameCore::FixedPoint{5000} && !fromMe) return GameCore::FixedPoint{0};
    return gwValue;
}

// Linux XP2 RVA 0x2031100
void CultureAi::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& civics = Context::Globals::GetGame()->GetGlobalAi().GetCivicsHandler();
    auto& policies = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    auto& resolutions = Context::Globals::GetGame()->GetGlobalAi().GetResolutionHandler();
    auto& discussions = Context::Globals::GetGame()->GetGlobalAi().GetDiscussionHandler();
    civics.ExecuteAgendaQuery(m_favoredCivics.edit(), agenda, m_player->GetHandicap());
    policies.ExecuteAgendaQuery(m_favoredPolicies.edit(), agenda, m_player->GetHandicap());
    resolutions.ExecuteAgendaQuery(m_favoredResolutions.edit(), agenda, m_player->GetHandicap());
    discussions.ExecuteAgendaQuery(m_favoredDiscussions.edit(), agenda, m_player->GetHandicap());
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x20292f0
void CultureAi::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_CULTURE}.GetBits()
        : UINT32_MAX);

    Context::Globals::GetLogging()->SetLogFileName(
        0xbbf4c665u,
        L"AI_GovtPolicies.csv",
        0,
        "Game Turn, Player, Action, Policy, Score, Turns");
    auto* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        0xbbf4c665u,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x202cf60
const GameCore::Player::Culture & CultureAi::GetCulture() const {
    return m_player->GetCulture();
}

// Linux XP2 RVA 0x202d110
GameCore::FixedPoint CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    if (policy != static_cast<GameCore::PolicyTypes>(-1)) {
        return m_policyAnalyzers.get()[static_cast<int>(policy)].Value();
    }
    return GameCore::FixedPoint{0};
}

// Linux XP2 RVA 0x202b230
GameCore::FixedPoint CultureAi::CivicValue(GameCore::CivicTypes civic) const {
    if (civic == static_cast<GameCore::CivicTypes>(-1)) return ValueManager::INVALID_PV;
    return m_civicAnalyzers.get()[static_cast<int>(civic)].Value();
}

// Linux XP2 RVA 0x20307c0
bool CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x202d070
void CultureAi::IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount) {
    if (m_civicAnalyzers.get()[static_cast<int>(civic)].Value() >= GameCore::FixedPoint{0}) {
        m_civicAnalyzers.edit()[static_cast<int>(civic)].Increase(amount);
    }
}

// Linux XP2 RVA 0x2030df0
void CultureAi::OnEmergencyStarts(GameCore::PlayerTypes target,
                                  GameCore::EmergencyTypes emergency,
                                  int startingTurn) {
    const auto & emergencyDefn = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergency));
    const auto * emergency_Xp2Defn = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        emergencyDefn->GetEmergencyTypeHash());
    if (emergency_Xp2Defn != nullptr) {
        for (const auto *const & discussionDef : emergency_Xp2Defn->GetDiscussionCollectionReference()) {
            GameCore::DiscussionTypes discussion = static_cast<GameCore::DiscussionTypes>(static_cast<int>(discussionDef->GetCollectionIndex()));
            if (IsDiscussionFavored(discussion)) {
                for (const auto *const & aiChange : discussionDef->GetAiChangeCollectionReference()) {
                    if (aiChange->GetPseudoYieldReference() != nullptr) {
                        GameCore::FixedPoint value{aiChange->GetValue()};
                        m_congressPseudoYieldPreferences.edit()[static_cast<std::size_t>(
                            aiChange->GetPseudoYieldReference()->GetCollectionIndex())] += value;
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2030f50
void CultureAi::OnEmergencyEnds(GameCore::PlayerTypes target,
                                GameCore::EmergencyTypes emergency,
                                int startingTurn) {
    const auto & emergencyDefn = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergency));
    const auto * emergency_Xp2Defn = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        emergencyDefn->GetEmergencyTypeHash());
    if (emergency_Xp2Defn != nullptr) {
        for (const auto *const & discussionDef : emergency_Xp2Defn->GetDiscussionCollectionReference()) {
            GameCore::DiscussionTypes discussion = static_cast<GameCore::DiscussionTypes>(static_cast<int>(discussionDef->GetCollectionIndex()));
            if (IsDiscussionFavored(discussion)) {
                for (const auto *const & aiChange : discussionDef->GetAiChangeCollectionReference()) {
                    if (aiChange->GetPseudoYieldReference() != nullptr) {
                        GameCore::FixedPoint value{aiChange->GetValue()};
                        m_congressPseudoYieldPreferences.edit()[static_cast<std::size_t>(
                            aiChange->GetPseudoYieldReference()->GetCollectionIndex())] -= value;
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2031500
void CultureAi::QueueNextCivic(GameCore::CivicTypes completedCivic) {
    if (m_player->IsHuman() || m_player->IsBarbarian()) return;

    GameCore::Player::Culture & culture = m_player->EditCulture();
    {
        const auto bestCivic = std::max_element(
            m_civicAnalyzers.get().begin(), m_civicAnalyzers.get().end(),
            // Linux XP2 RVA 0x2031880
            [completedCivic](const CivicAnalysis & left, const CivicAnalysis & right) {
                if (left.IsOwned() != right.IsOwned()) return left.IsOwned();
                if (left.NextCivicNeeded() == completedCivic) {
                    if (left.NextCivicNeeded() != right.NextCivicNeeded()) return true;
                }
                if (right.NextCivicNeeded() == completedCivic) {
                    if (left.NextCivicNeeded() != right.NextCivicNeeded()) return false;
                }
                const int turnsProduct = left.TurnsNeeded() * right.TurnsNeeded();
                if (turnsProduct > 0) return left.Value() < right.Value();
                return left.TurnsNeeded() < right.TurnsNeeded();
            });

        if (bestCivic != m_civicAnalyzers.get().end() && culture.CanProgress(bestCivic->NextCivicNeeded())) {
            culture.EditCivicQueue().PushBack(bestCivic->NextCivicNeeded());
            return;
        }
    }

    const int civicsCount = Definitions::GetCivicDefinitions().GetCount();
    GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10> possibleCivics;
    possibleCivics.reserve(static_cast<unsigned int>(civicsCount));
    for (int i = 0; i < civicsCount; ++i) {
        const GameCore::CivicTypes civic = static_cast<GameCore::CivicTypes>(i);
        if (!culture.HasCivic(civic) && culture.CanProgress(civic))
            possibleCivics.push_back(civic, 1);
    }
    if (possibleCivics.size() > 0) {
        const GameCore::CivicTypes nextCivic =
            possibleCivics.ChooseAtRandom(&random, "Random Civic Choice");
        auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
        if (log != nullptr && log->IsEnabled() && completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
            const auto & civicDefinitions = Definitions::GetCivicDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, RANDOMLY CHOSEN CIVIC, %s", turn, m_player->GetID(),
                         civicDefinitions.At(static_cast<unsigned int>(completedCivic))->GetCivicType());
        }
        culture.EditCivicQueue().PushBack(nextCivic);
    }
}

// Linux XP2 RVA 0x2030810
GameCore::AI::OffTurnProcessingStatus CultureAi::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if ((!m_doneOffTurn.get() || !HasAnalyzedCivicTree() || !HasAnalyzedPolicyTree()) && m_player->GetGrandStrategicAI().GetUnitProduction().IsReady()) {
        GameCore::AI::GlobalAi & globalAi = Context::Globals::GetGame()->GetGlobalAi();
        if (!HasAnalyzedCivicTree() && !HasAnalyzedPolicyTree()) {
            std::fill(m_pseudoYieldPreferences.edit().begin(),
                      m_pseudoYieldPreferences.edit().end(), GameCore::FixedPoint{0});

            for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
                if (!unit.GetGreatPerson().IsGreatPerson()) continue;
                if (unit.GetGreatPerson().GetIndividualDefinition()
                        ->GetGreatWorkCollection().GetCount() == 0)
                    continue;
                for (const auto * const & greatWork :
                     unit.GetGreatPerson().GetIndividualDefinition()->GetGreatWorkCollection()) {
                    if (greatWork == nullptr) continue;
                    const auto * objectType = greatWork->GetGreatWorkObjectReference();
                    const auto * pseudoYield = objectType->GetPseudoYieldReference();
                    const int index = static_cast<int>(pseudoYield->GetCollectionIndex());
                    if (m_pseudoYieldPreferences.get().at(static_cast<std::size_t>(index)) ==
                        GameCore::FixedPoint{0})
                        m_pseudoYieldPreferences.edit()[static_cast<std::size_t>(index)] = 0.5f;
                }
            }

            for (const GameCore::City::Instance & city : m_player->GetCities()) {
                const auto & greatWorkBuildings = city.GetBuildings().GetGreatWorkBuildings();
                for (const GameCore::City::GreatWorkBuilding & building : greatWorkBuildings) {
                    bool hasEmptySlot = false;
                    for (const GameCore::City::GreatWorkSlot & slot : building.m_kSlots) {
                        if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                            hasEmptySlot = true;
                            break;
                        }
                    }
                    if (!hasEmptySlot) continue;
                    for (const GameCore::City::GreatWorkSlot & slot : building.m_kSlots) {
                        if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                            continue;
                        const GameCore::GreatWorkTypes greatWork = GameCore::Game::Culture::Get().GetGreatWorks().at(
                            static_cast<unsigned int>(slot.m_eGreatWorkIndex)).m_eType;
                        const auto * definition = Definitions::GetGreatWorkDefinitions().At(
                            static_cast<unsigned int>(greatWork));
                        const auto index = static_cast<std::size_t>(
                            definition->GetGreatWorkObjectReference()->GetCollectionIndex());
                        if (m_pseudoYieldPreferences.get().at(index) == GameCore::FixedPoint{0})
                            m_pseudoYieldPreferences.edit()[index] -= GameCore::FixedPoint{0.5f};
                    }
                }
            }
        }

        if (HasAnalyzedCivicTree()) {
            if (m_player->GetResearchAI().HasAnalyzedTechTree()) {
                m_doneOffTurn = true;
                globalAi.SubmitJob(m_threadedPolicyAnalyzer, "Policy Tree Analysis");
            }
        } else {
            globalAi.SubmitJob(m_threadedCivicAnalyzer, "Civic Tree Analysis");
            globalAi.SubmitJob(m_greatWorkManager.edit(), "Great Work Collection Analysis");
            globalAi.SubmitJob(m_threadedRockbandAnalyzer, "Rock band Analysis");
            m_threadedResolutionAnalyzer.Execute(0);
        }
        globalAi.RunJobs();
        return shouldContinue();
    }
    return OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x20300c0
void CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    if (m_player->IsHuman() || !m_player->IsMajor()) return;

    auto * log = Context::Globals::GetLogging()->GetLogFile(0xbbf4c665u);
    if (log != nullptr && log->IsEnabled() &&
        completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto & civicDefinitions = Definitions::GetCivicDefinitions();
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        log->Message("%d, %d, Completed Civic, %s", turn, m_player->GetID(),
                         civicDefinitions.At(static_cast<unsigned int>(completedCivic))->GetCivicType());
    }

    if (completedCivic != static_cast<GameCore::CivicTypes>(-1)) {
        const auto & policies = m_policyAnalyzers.get();
        const auto bestPolicy = std::max_element(
            policies.begin(), policies.end(),
            // Linux XP2 RVA 0x2031980
            [](const PolicyAnalysis & left, const PolicyAnalysis & right) {
                return right.Value() > left.Value();
            });
        if (bestPolicy == policies.end() || bestPolicy->Value() < GameCore::FixedPoint{0}) {
            m_mustChangePolicies = true;
            return;
        }
    }

    if (m_changingGovernment) return;
    const auto & allGovts = Definitions::GetGovernmentDefinitions();
    const int numGovernments = allGovts.GetCount();
    GameCore::GovernmentTypes bestGovernment = static_cast<GameCore::GovernmentTypes>(-1);
    GameCore::FixedPoint bestValue{0};
    const GameCore::FixedPoint discountRate = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_changingGovernment = true;
    for (int i = 0; i < numGovernments; ++i) {
        const GameCore::GovernmentTypes govtType = static_cast<GameCore::GovernmentTypes>(i);
        if (!GetCulture().CanChangeGovernment(govtType) &&
            GetCulture().GetCurrentGovernment() != govtType)
            continue;
        const auto * const & government = allGovts.At(static_cast<unsigned int>(i));
        const GameCore::FixedPoint govtValue = ValueManager::Value(
            govtType, discountRate, 0,
            Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT),
            *m_player,
            &m_governmentModifiers[static_cast<std::size_t>(i)]);
        if (bestGovernment == static_cast<GameCore::GovernmentTypes>(-1) || govtValue > bestValue) {
            bestGovernment = govtType;
            bestValue = govtValue;
        }
    }

    if (bestGovernment != GetCulture().GetCurrentGovernment()) {
        GameCore::Messages::CivicsCommand message(
            m_player->GetID(), GameCore::Messages::CivicsCommand::CHANGE_GOVERNMENT,
            static_cast<int>(bestGovernment), 0);
        message.Execute();
        if (log != nullptr && log->IsEnabled()) {
            const auto & governments = Definitions::GetGovernmentDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, Government Change, %s", turn, m_player->GetID(),
                         governments.At(static_cast<unsigned int>(bestGovernment))->GetGovernmentType());
        }
    }

    const int numSlots = GetCulture().GetNumPolicySlots();
    const int numPolicies = Definitions::GetPolicyDefinitions().GetCount();
    for (int slot = 0; slot < numSlots; ++slot) {
        GameCore::PolicyTypes bestPolicy = static_cast<GameCore::PolicyTypes>(-1);
        const GameCore::PolicyTypes originalPolicy = GetCulture().GetSlotPolicy(slot);
        GameCore::FixedPoint bestPolicyScore = originalPolicy == static_cast<GameCore::PolicyTypes>(-1)
            ? GameCore::FixedPoint{-1}
            : m_policyAnalyzers.get()[static_cast<std::size_t>(originalPolicy)].Value();
        if (originalPolicy != static_cast<GameCore::PolicyTypes>(-1)) {
            if (!GetCulture().IsPolicyObsolete(originalPolicy)) {
                bestPolicy = originalPolicy;
            } else {
                bestPolicyScore = -1;
            }
        }

        for (int i = 0; i < numPolicies; ++i) {
            const GameCore::PolicyTypes policy = static_cast<GameCore::PolicyTypes>(i);
            if (m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value() > bestPolicyScore &&
                GetCulture().CanSlotPolicy(policy, slot) &&
                !GetCulture().IsPolicyObsolete(policy)) {
                bestPolicy = policy;
                bestPolicyScore = m_policyAnalyzers.get()[static_cast<std::size_t>(i)].Value();
            }
        }

        if (bestPolicy == static_cast<GameCore::PolicyTypes>(-1)) continue;
        if (bestPolicy != originalPolicy) {
            GameCore::Messages::CivicsCommand message(
                m_player->GetID(), GameCore::Messages::CivicsCommand::ENACT_POLICY,
                static_cast<int>(bestPolicy), slot);
            message.Execute();
        }
        if (log != nullptr && log->IsEnabled()) {
            const auto & policies = Definitions::GetPolicyDefinitions();
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, Slot Policy, %s, %d", turn, m_player->GetID(),
                         policies.At(static_cast<unsigned int>(bestPolicy))->GetPolicyType(), bestPolicyScore.AsInt());
        }
    }
    m_changingGovernment = false;
}

// Linux XP2 RVA 0x202ef80
void CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (priority != m_priority.get() || !firstActivation) return;

    for (CivicAnalysis & civic : m_civicAnalyzers.edit()) {
        civic.CalculateFullValue(m_civicAnalyzers.get(),
            m_favoredCivics.get()[static_cast<std::size_t>(civic.GoalCivic())]);
    }

    GameCore::AI::GlobalAi & globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const auto & government : Definitions::GetGovernmentDefinitions()) {
        m_govtValues.edit()[government->GetCollectionIndex()] = ValueManager::Value(
            static_cast<GameCore::GovernmentTypes>(static_cast<int>(government->GetCollectionIndex())),
            m_player->GetGrandStrategicAI().GetPlayerDiscount(), 0,
            globalAi.GetHorizon(ValueHorizon::STANDARD), *m_player,
            &GetGovernmentAnalyzers().at(government->GetCollectionIndex()));
    }

    for (unsigned int slotIndex = 0;
         slotIndex < Definitions::GetGovernmentSlotDefinitions().GetCount(); ++slotIndex) {
        const auto * slot = Definitions::GetGovernmentSlotDefinitions().At(slotIndex);
        const GameCore::GovernmentSlotTypes slotType = static_cast<GameCore::GovernmentSlotTypes>(static_cast<int>(slotIndex));
        const bool allowsAnyPolicy = slot->IsAllowsAnyPolicy();
        const auto & policies = m_policyAnalyzers.get();
        const auto bestPolicy = std::max_element(
            policies.begin(), policies.end(),
            // Linux XP2 RVA 0x20317d0
            [slotType, allowsAnyPolicy](const PolicyAnalysis & left,
                                        const PolicyAnalysis & right) {
                if (allowsAnyPolicy) return left.Value() < right.Value();
                const bool leftMatches = left.SlotType() == slotType;
                const bool rightMatches = right.SlotType() == slotType;
                if (leftMatches) {
                    if (rightMatches) return left.Value() < right.Value();
                    return false;
                }
                if (rightMatches) return true;
                return left.Value() < right.Value();
            });
        if (bestPolicy == policies.end()) {
            m_bestSlotPolicyValues.edit()[slotIndex] = 0;
        } else {
            m_bestSlotPolicyValues.edit()[slotIndex] = bestPolicy->Value();
        }
    }

    m_greatWorkManager.edit().DoTurnActivate();
    if (!m_player->IsHuman()) m_greatWorkManager.edit().ExecuteRequests();

    for (GameCore::AI::Control::Handle & contract : m_managedContracts.edit()) {
        if (contract.get() != nullptr &&
            (contract->GetProgress() ==
                 GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS ||
             contract->GetProgress() ==
                 GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED) &&
            contract->Validate(*this)) {
            contract->Update(*this);
            contract->Execute(*this);
        } else {
            if (contract.get() != nullptr) contract->Update(*this);
            contract.Release();
        }
    }
    m_managedContracts.edit().erase(
        std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
        m_managedContracts.edit().end());

    if (m_mustChangePolicies.get()) {
        m_mustChangePolicies = false;
        if (!m_player->IsHuman()) PurchaseAndSlotPolicies(static_cast<GameCore::CivicTypes>(-1));
    }
    (void)Context::Globals::GetGame()->GetCurrentGameTurn();
    LogPolicyScores();

    if (!m_player->IsHuman()) {
        GameCore::Emergency::Manager::Get();
        GameCore::Congress::Manager & congressManager = GameCore::Congress::Manager::Edit();
        const GameCore::Player::Congress & playerCongress =
            GameCore::Player::Congress::Get(m_player->GetID());
        ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1u, 0u>> discussions;
        ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1u, 0u>> targets;
        ::Types::Vector<GameCore::ProposalRestrictionReasons,
                      ::Types::LinearAlloc::Default<1u, 0u>> restrictions;
        congressManager.GetDiscussionsToDecideOn(
            discussions, targets, restrictions, m_player->GetID());
        if (discussions.size() != targets.size() || discussions.size() != restrictions.size())
            return;
        const GameCore::FixedPoint favorDiscount =
            m_player->GetGrandStrategicAI().GetPlayerDiscount();
        for (std::size_t i = 0; i < discussions.size(); ++i) {
            const auto * discussion = Definitions::GetDiscussionDefinitions().Find(
                static_cast<unsigned int>(discussions[i]));
            GameCore::FixedPoint emergencyValue{0};
            bool ignoreFavored = false;
            const auto* emergency = discussion ? discussion->GetEmergencyReference() : nullptr;
            if (emergency) {
                emergencyValue = ValueManager::Value(
                    static_cast<GameCore::EmergencyTypes>(static_cast<int>(
                        emergency->GetCollectionIndex())),
                    favorDiscount, 0, 30, *m_player, targets[i], ignoreFavored);
            }
            if (restrictions[i] !=
                    GameCore::ProposalRestrictionReasons::NO_RESTRICTION)
                continue;
            if (playerCongress.GetDiplomaticFavor() <
                Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY())
                continue;
            if (!ignoreFavored && !(emergencyValue > GameCore::FixedPoint{
                    Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY() * 5}))
                continue;

            GameCore::Player::Operations::Request request;
            GameCore::Player::Operations::ParameterMap parameters;
            parameters.SetVariant(0xba2f6c9fu, static_cast<int>(targets[i]));
            parameters.SetVariant(0xfb44138cu, static_cast<int>(discussions[i]));
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(),
                static_cast<GameCore::Player::Operations::Types::TypeHash>(0xe4d75de3u),
                parameters, &request);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), request, false, nullptr)) {
                GameCore::Messages::PlayerOperation discussionOp(m_player->GetID(), request);
                discussionOp.Execute();
            }
        }
    }

    auto & nationalParks = GameCore::Game::NationalParks::Get();
    m_nationalParkSpots = nationalParks.GetPossibleParks(m_player->GetID());
    ASL::StdLib::Sort::sort(m_nationalParkSpots.edit().begin(), m_nationalParkSpots.edit().end(),
        // Linux XP2 RVA 0x20334b0
        [&nationalParks](int left, int right) {
            return nationalParks.GetTourismFromParkAt(left) <
                   nationalParks.GetTourismFromParkAt(right);
        });

    m_numNaturalists = 0;
    for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
        if (unit.GetDefinition()->GetParkCharges() > 0) ++m_numNaturalists;
    }

    if (m_player->GetCulture().GetProgressingCivic() == static_cast<GameCore::CivicTypes>(-1))
        QueueNextCivic(static_cast<GameCore::CivicTypes>(-1));

    std::stable_sort(m_civicAnalyzers.edit().begin(), m_civicAnalyzers.edit().end(),
        // Linux XP2 RVA 0x20339d0
        [](const CivicAnalysis & left, const CivicAnalysis & right) {
            return left.SoloValue() > right.SoloValue();
        });

    ::Types::Vector<GameCore::CivicTypes, ::Types::LinearAlloc::Default<1u, 0u>> desiredCivics;
    desiredCivics.reserve(m_civicAnalyzers.get().size());
    for (const CivicAnalysis & civic : m_civicAnalyzers.get()) {
        if (civic.TurnsNeeded() >= 0 && !civic.HasBoost())
            desiredCivics.push_back(civic.GoalCivic());
    }
    m_boostManager.edit().ManageBoosts(desiredCivics, "Seek Civic Boost");

    std::stable_sort(m_civicAnalyzers.edit().begin(), m_civicAnalyzers.edit().end(),
        // Linux XP2 RVA 0x2034810
        [](const CivicAnalysis & left, const CivicAnalysis & right) {
            return left.GoalCivic() < right.GoalCivic();
        });

    for (const GameCore::Unit::Instance & unit : m_player->GetUnits()) {
        if (unit.GetAiController() != -1 ||
            unit.GetArchaeology().GetHomeCityID() == static_cast<GameCore::IDType>(-1))
            continue;
        const auto* homeCity = m_player->GetCities().Find(unit.GetArchaeology().GetHomeCityID());
        if (!homeCity) continue;

        const GameCore::PlotCoord& unitLocation = unit.GetLocation();
        const GameCore::Map::IInstance * map = Context::Globals::GetMap();
        int bestDistance = 0;
        GameCore::PlotCoord bestRelicLocation;
        const GameCore::Game::Archaeology & archaeology = GameCore::Game::Archaeology::Get();
        const GameCore::Map::Player::Visibility::Instance & visibility =
            Context::Globals::GetPlayerVisibility(m_player->GetID());
        for (const GameCore::Game::ArchaeologicalRecord & record :
             archaeology.GetArchaeologyList()) {
            const GameCore::PlotCoord & relicLocation = record.m_kActionPlot;
            if (!visibility.IsRevealed(relicLocation) ||
                map->GetPlot(relicLocation)->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1))
                continue;
            const auto * plot = map->GetPlot(relicLocation);
            if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != m_player->GetID() &&
                m_player->GetDiplomacy().IsPromiseMade(
                    plot->GetOwner(), GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS,
                    nullptr, nullptr, nullptr))
                continue;
            if (plot->IsWater() && !unit.GetArchaeology().IsCanExtractSeaArtifacts())
                continue;

            const int distance = map->GetPlotDistance(unitLocation, relicLocation);
            if (!bestRelicLocation.IsValid() || distance < bestDistance) {
                bestRelicLocation = relicLocation;
                bestDistance = distance;
            }
        }
        if (!bestRelicLocation.IsValid()) continue;

        GameCore::AI::GameModifierAnalysis trigger;
        trigger.UnitList.push_back(unit.GetID());
        trigger.Plot = map->GetPlot(bestRelicLocation);
        m_player->GetSignals().OnAiUnitEvent.Dispatch(
            GameCore::AI::AI_EVENT_MANAGE_ARCHAEOLOGIST, &trigger);
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2037b10
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, DistrictTypes);
// Linux XP2 RVA 0x2037c20
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, FeatureTypes);
// Linux XP2 RVA 0x2037d30
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GovernmentTypes);
// Linux XP2 RVA 0x2037e40
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GreatPersonClassTypes);
// Linux XP2 RVA 0x2037f50
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GreatWorkObjectTypes);
// Linux XP2 RVA 0x2038060
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, MinorCivBonusTypes);
// Linux XP2 RVA 0x2038170
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, PlayerTypes);
// Linux XP2 RVA 0x2038280
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, PolicyTypes);
// Linux XP2 RVA 0x2038390
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ProjectTypes);
// Linux XP2 RVA 0x20384a0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ReligionTypes);
// Linux XP2 RVA 0x20385b0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ResourceTypes);
// Linux XP2 RVA 0x20386c0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, YieldTypes);
// Linux XP2 RVA 0x20387d0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, UnitPromotionClassTypes);
// Linux XP2 RVA 0x2038960
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, BuildingTypes);
// Linux XP2 RVA 0x2038a70
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GovernorTypes);
// Linux XP2 RVA 0x2038b80
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, UnitOperationTypes);

// Linux XP2 RVA 0x202b590
void PolicyAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyzers)
        for (auto& analysis : *m_analyzers) analysis.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x202a650
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202b640
void ResolutionAnalyzer::Execute(const uint32) {
    if (m_analyzers)
        for (auto& row : *m_analyzers) row.Execute();
    m_isUpdated = true;
}

// Linux XP2 RVA 0x202b6d0
void RockBandAnalyzer::Execute(const uint32 nThreadID) {
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (m_analyzers) {
        m_analyzers->clear();
        const GameCore::Map::Player::Visibility::Instance & playerVis = map->GetPlayerVisibility(m_owner);
        for (int i = 0; i < map->GetPlotCount(); ++i) {
            if (playerVis.IsRevealed(i)) {
                const GameCore::Map::Plot::Instance * const plot = map->GetPlot(i);
                if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER && plot->GetOwner() != m_owner) {
                    if (GameCore::Player::Manager::GetInstance().IsMajor(plot->GetOwner())) {
                        GameCore::FixedPoint baseValue{0};
                        GameCore::DistrictTypes toursimDistrict = GameCore::DistrictTypes::NO_DISTRICT;
                        GameCore::ImprovementTypes tourismImprovement = GameCore::ImprovementTypes::NO_IMPROVEMENT;
                        bool isNationalPark = false;
                        GameCore::City::BuildingTypeArray buildingList;
                        const GameCore::City::Instance * city =
                            GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
                        if (city) {
                            city->GetBuildings().GetBuildingsAtLocation(i, buildingList);
                            for (GameCore::BuildingTypes buildingType : buildingList) {
                                baseValue += GameCore::FixedPoint{
                                    GameCore::Rules::Tourism::GetTourismBombValueBuilding(buildingType)};
                            }
                            if (!plot->GetCityAttributes().IsDistrictPillaged() &&
                                plot->GetCityAttributes().IsWonderComplete()) {
                                baseValue += GameCore::FixedPoint{
                                    GameCore::Rules::Tourism::GetTourismBombValueWonders()};
                            }

                            const GameCore::District::Instance * district = city->GetDistricts().GetDistrictAt(i);
                            if (district)
                                toursimDistrict = district->GetType();
                            tourismImprovement = plot->GetImprovementType();
                            isNationalPark = GameCore::Game::NationalParks::Get().IsNationalPark(plot->GetLocation());
                            if (baseValue > GameCore::FixedPoint{0} ||
                                toursimDistrict != GameCore::DistrictTypes::NO_DISTRICT ||
                                tourismImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT ||
                                isNationalPark) {
                                m_analyzers->emplace_back().Initialize(
                                    plot->GetOwner(), plot->GetLocation(), baseValue, toursimDistrict,
                                    tourismImprovement, isNationalPark);
                            }
                        }
                    }
                }
            }
        }

        m_analyzers->resize(m_analyzers->size());
        ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > rockBandUnits;
        const GameCore::Player::Instance & player = GameCore::Player::Manager::GetInstance().GetPlayer(m_owner);
        rockBandUnits.reserve(player.GetUnits().GetCount());
        for (const GameCore::Unit::Instance & unit : player.GetUnits()) {
            if (GameCore::Rules::Tourism::CanEverTourismBomb(&unit)) {
                rockBandUnits.push_back(&unit);
            }
        }

        if (rockBandUnits.size() > 0) {
            const auto setup = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector &) {};
            // Linux XP2 RVA 0x2031b40
            const auto profit = [&rockBandUnits, this, map](unsigned int unitIndex, unsigned int analyzerIndex, int) {
                const GameCore::Unit::Instance * const & unit = rockBandUnits[unitIndex];
                const GameCore::AI::RockBandAnalysis & analyzerInfo = m_analyzers->at(analyzerIndex);
                GameCore::Requirements::Results res;
                if (analyzerInfo.Location().IsValid() &&
                    GameCore::Rules::Tourism::CanTourismBomb(
                        map->GetPlot(analyzerInfo.Location()), unit, res)) {
                    GameCore::FixedPoint score = analyzerInfo.BaseValue();
                    if (analyzerInfo.District() != GameCore::DistrictTypes::NO_DISTRICT) {
                        score += GameCore::FixedPoint{
                            unit->GetRockBand().GetModifiedTourismBombValueDistrict(analyzerInfo.District())};
                    }
                    if (analyzerInfo.Improvement() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                        score += GameCore::FixedPoint{
                            unit->GetRockBand().GetModifiedRockbandLevelImprovement(analyzerInfo.Improvement())};
                    }
                    if (analyzerInfo.IsNationalPark()) {
                        score += GameCore::FixedPoint{
                            unit->GetRockBand().GetModifiedRockbandLevelNationaPark()};
                    }
                    if (map->GetPlot(analyzerInfo.Location())->IsNaturalWonder()) {
                        score += GameCore::FixedPoint{
                            unit->GetRockBand().GetModifiedRockbandLevelNaturalWonder()};
                    }

                    const GameCore::Player::Instance & opponent =
                        GameCore::Player::Manager::GetInstance().GetPlayer(analyzerInfo.Opponent());
                    score += GameCore::FixedPoint{opponent.GetCulture().GetStaycationers()};
                    score -= GameCore::FixedPoint{
                        map->GetPlotDistance(unit->GetLocation(), analyzerInfo.Location()) * 2};
                    return score.AsInt();
                }
                return 0;
            };
            const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
            const auto plotCapacity = [](unsigned int) { return 1u; };
            // Linux XP2 RVA 0x2031fe0
            const auto assign = [&rockBandUnits, this](unsigned int unitIndex, int analyzerIndex,
                                                       int oldAnalyzerIndex, int) {
                const GameCore::Unit::Instance * const & unit = rockBandUnits[unitIndex];
                if (oldAnalyzerIndex >= 0) {
                    GameCore::AI::RockBandAnalysis & analyzerInfo =
                        m_analyzers->at(static_cast<std::uint64_t>(oldAnalyzerIndex));
                    analyzerInfo.BestUnit() = 0xffffffff;
                }
                GameCore::AI::RockBandAnalysis & analyzerInfo =
                    m_analyzers->at(static_cast<std::uint64_t>(analyzerIndex));
                analyzerInfo.BestUnit() = unit->GetID();
                return -1;
            };
            // Linux XP2 RVA 0x2032180
            const auto singleKnapsack = [](GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector weights,
                                           GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector profits,
                                           unsigned int capacity) {
                GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector selected;
                selected.assign(static_cast<unsigned int>(weights.size()), 0);
                if (capacity) {
                    const auto best = std::max_element(profits.begin(), profits.end());
                    if (best != profits.end() && *best > 0) {
                        selected[static_cast<unsigned int>(best - profits.begin())] = 1;
                    }
                }
                return selected;
            };
            GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector assignments =
                GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
                    static_cast<unsigned int>(rockBandUnits.size()), static_cast<unsigned int>(m_analyzers->size()),
                    setup, profit, unitWeight, plotCapacity, assign, singleKnapsack, 1);
        }
    }
    m_isUpdated = true;
}
} // namespace GameCore::AI

// Linux XP2 RVA 0x202a700
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::RockBandAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2028af0
void ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    if (resolution != static_cast<ResolutionTypes>(-1))
        (void)Definitions::GetResolutionDefinitions().At(unsigned(resolution));
    m_resolution = resolution;
    m_player = player;
    m_value = 0;
    m_bestOption = -1;
    m_optionOneValue = 0;
    m_optionTwoValue = 0;
}

// Linux XP2 RVA 0x202a5f0
AutoVariableString PolicyAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Policy %d, %3.1f value", m_policy, m_value.AsFloat());
    return text;
}

// Linux XP2 RVA 0x202a6a0
AutoVariableString ResolutionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Resolution %d, %3.1f value", m_resolution, m_value.AsFloat());
    return text;
}

// Linux XP2 RVA 0x202a750
AutoVariableString RockBandAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Rockband %d, %d:%d, %3.1f value, district %d, improve %d",
        m_player, m_location.x, m_location.y, m_baseValue.AsFloat(), m_district, m_improvement);
    return text;
}

// Linux XP2 RVA 0x202b2c0
void ResolutionAnalysis::Execute() {
    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_optionOneValue = ValueManager::Value(m_resolution, 1, discount, 0, 30, *m_player);
    m_optionTwoValue = ValueManager::Value(m_resolution, 2, discount, 0, 30, *m_player);
    if (m_player->GetCultureAI().IsResolutionFavored(m_resolution)) {
        m_bestOption = 1;
        m_value = m_optionOneValue;
    } else if (m_player->GetCultureAI().IsResolutionDisfavored(m_resolution)) {
        m_bestOption = 2;
        m_value = m_optionTwoValue;
    } else {
        m_bestOption = m_optionOneValue >= m_optionTwoValue ? 1 : 2;
        m_value = std::max(m_optionOneValue, m_optionTwoValue);
    }
}

// Linux XP2 RVA 0x202b440
void RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    m_player = player;
    m_location = plot;
    m_baseValue = baseValue;
    m_district = district;
    m_improvement = improvement;
    m_nationalPark = isPark;
    m_bestUnit = UINT32_MAX;
}

// Linux XP2 RVA 0x202b490
CivicAnalyzer::CivicAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b4c0
void CivicAnalyzer::Initialize(::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }

// Linux XP2 RVA 0x202b550
PolicyAnalyzer::PolicyAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b580
void PolicyAnalyzer::Initialize(::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b600
ResolutionAnalyzer::ResolutionAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b630
void ResolutionAnalyzer::Initialize(::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}

// Linux XP2 RVA 0x202b690
RockBandAnalyzer::RockBandAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b6c0
void RockBandAnalyzer::Initialize(::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner) {
    m_analyzers = &analyzers;
    m_owner = owner;
}

} // namespace GameCore::AI
