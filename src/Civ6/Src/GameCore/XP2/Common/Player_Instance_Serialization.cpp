#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/FlavorManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

namespace Serialization {

// Linux XP2 RVA 0x2b4ecc0
OStream& operator<<(OStream& stream, const GameCore::Player::ChopFeatureBehavior& value) {
    stream << static_cast<int>(value.m_eFeatureType);
    stream << value.m_bBan;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

static const int CurrentVersion = 47;

// Linux XP2 RVA 0x2b4ee00
OStream& operator<<(OStream& stream, const GameCore::Player::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_kStartingValues.GetLocation();
    stream << value.m_iScore;
    stream << value.m_iModifiedPillageDistrict;
    stream << value.m_iModifiedPillageImprovement;
    stream << value.m_iUnitModifiedDistrictPercent;
    stream << value.m_iUnitModifiedProjectPercent;
    stream << value.m_iUnitModifiedWonderPercent;
    stream << value.m_iModifiedScoringScenario1;
    stream << value.m_iModifiedScoringScenario2;
    stream << value.m_iModifiedScoringScenario3;
    stream << value.m_iModifiedLevyTokens;
    stream << value.m_iGoldenAgeAddTradeRoute;
    stream << value.m_iFoundForeignContinentCityAddTradeRoute;
    stream << value.m_iIgnoreStrategicResourceLevied;
    stream << value.m_iHealingFromDispersal;
    stream << value.m_eEndTurnBlockingType;
    stream << value.m_bIsAlive;
    stream << value.m_bWasEverAlive;
    stream << value.m_bIsTurnActive;
    stream << value.m_bDynamicTurnsSimultaneousMode;
    stream << value.m_bCircumnavigatedWorld;
    stream << value.m_bMilitaryCombatAdjacency;
    stream << value.m_eHandicap;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eMoveCapitalDistrict.get()),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eMoveCapitalProject.get()),
                     GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_iModifiedTiles;
    stream << value.GetFormations();
    stream << value.GetGoodyHut();
    stream << GameCore::Player::Bonuses::Get(value);
    stream << GameCore::Player::Congress::Get(value);
    stream << value.GetCities();
    stream << value.GetDiplomacy();
    stream << value.GetDistricts();
    stream << value.GetNameManager();
    stream << value.GetCulture();
    stream << value.GetEspionage();
    stream << value.GetReligion();
    stream << value.GetResources();
    stream << value.GetStats();
    stream << value.GetTechs();
    stream << value.GetTreasury();
    stream << value.GetUnits();
    stream << value.GetEras();
    stream << value.GetTrade();
    stream << value.GetGreatPeoplePoints();
    stream << value.GetInfluence();
    stream << value.GetQuests();
    stream << value.GetWMDs();
    stream << value.GetImprovements();
    stream << GameCore::Player::Governors::Get(value);
    stream << value.GetCulturalIdentity();
    stream << value.GetHeroes();

    if (value.m_bWasEverAlive.get()) {
        WriteIndexHashArray(stream, &value.m_abUnitsEncountered.get().front(),
                            GameCore::Definitions::GetUnitDefinitions());
        WriteIndexHashArray(stream, &value.m_abRevealedFeatures.get().front(),
                            GameCore::Definitions::GetFeatureDefinitions());
        WriteIndexHashArray(stream, &value.m_abRevealedContinents.get().front(),
                            GameCore::Definitions::GetContinentDefinitions());
        stream << *value.m_pkAiControlManager;
        stream << *value.m_pkInfluenceMap;
        stream << *value.m_pkUnitPlanningManager;
        stream << *value.m_pkCityAIManager;
        stream << *value.m_pkCultureAi;
        stream << *value.m_pkDiplomaticAi;
        stream << *value.m_pkEconomicAI;
        stream << GameCore::AI::Governors::Get(value);
        stream << *value.m_pkGrandStrategicAI;
        stream << *value.m_pkHomelandAI;
        stream << *value.m_pkMilitaryAI;
        stream << *value.m_pkResearchAI;
        stream << *value.m_pkTacticalAI;
        stream << *value.m_pkTargetingAI;
        stream << *value.m_pkBehaviorMonitor;

        stream << value.m_aPlayerAgendas.get().size();
        for (const auto& agenda : value.m_aPlayerAgendas.get()) {
            if (agenda == static_cast<GameCore::AgendaTypes>(-1)) {
                stream << static_cast<unsigned int>(-1);
            } else {
                WriteIndexToHash(stream, static_cast<unsigned int>(agenda),
                                 GameCore::Definitions::GetAgendaDefinitions());
            }
        }
        stream << value.m_aAgendaVisibilities;
        stream << value.m_aFoundForeignContinentCityAddUnitClass;
        stream << value.m_aDistrictAddNavalUnit;
        stream << value.m_aAllowedImprovements;
        stream << value.m_viSpecialAllowedProjects;
        stream << value.m_aChopBehaviors;
        stream << value.m_aPillageAdditionals;
        stream << value.m_aCO2GenerationReductions;
    }

    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNamesIndividually);
    stream << value.m_goodyHutReplacements;
    stream << value.m_aRandomEventsAvoided;
    stream << value.m_aTerrainWorkImpassable;
    stream << value.m_aRandomEventNoUnitDamage;
    stream << value.m_aRandomEventModifiedDamageOpposingPlayer;
    return stream;
}

// Linux XP2 RVA 0x2b4f490
IStream& operator>>(IStream& stream, GameCore::Player::Instance& value) {
    value.m_pkInfluenceMap->Initialize(&value);

    int iVersion;
    stream >> iVersion;
    stream >> value.m_id;
    stream >> value.m_kStartingValues.m_kLocation;
    stream >> value.m_iScore;
    ReadVersioned(stream, value.m_iModifiedPillageDistrict.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iModifiedPillageImprovement.edit(), iVersion, 7, 0);
    if (iVersion <= 43) {
        value.m_iModifiedPillageDistrict.edit() =
            value.m_iModifiedPillageDistrict.edit() * 100 - 100;
        value.m_iModifiedPillageImprovement.edit() =
            value.m_iModifiedPillageImprovement.edit() * 100 - 100;
    }
    ReadVersioned(stream, value.m_iUnitModifiedDistrictPercent.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iUnitModifiedProjectPercent.edit(), iVersion, 17, 0);
    ReadVersioned(stream, value.m_iUnitModifiedWonderPercent.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario1.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario2.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario3.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedLevyTokens.edit(), iVersion, 25, 0);
    if (iVersion >= 26 && iVersion <= 34) {
        int iPlayerFavor;
        stream >> iPlayerFavor;
    }
    ReadVersioned(stream, value.m_iGoldenAgeAddTradeRoute.edit(), iVersion, 27, 0);
    ReadVersioned(stream, value.m_iFoundForeignContinentCityAddTradeRoute.edit(), iVersion, 39, 0);
    if (iVersion == 34) {
        int iExtraFavorPerTurn;
        stream >> iExtraFavorPerTurn;
    }
    if (iVersion >= 28 && iVersion <= 34) {
        int iSuzerainFavorMultiplier;
        stream >> iSuzerainFavorMultiplier;
    }
    ReadVersioned(stream, value.m_iIgnoreStrategicResourceLevied.edit(), iVersion, 30, 0);
    ReadVersioned(stream, value.m_iHealingFromDispersal.edit(), iVersion, 45, 0);
    if (iVersion >= 32 && iVersion <= 34) {
        int iFavorTarget;
        int iFavorMember;
        stream >> iFavorTarget;
        stream >> iFavorMember;
    }
    if (iVersion >= 33 && iVersion <= 34) {
        int iFavorCost;
        stream >> iFavorCost;
    }
    stream >> value.m_eEndTurnBlockingType;
    stream >> value.m_bIsAlive;
    stream >> value.m_bWasEverAlive;
    stream >> value.m_bIsTurnActive;
    stream >> value.m_bDynamicTurnsSimultaneousMode;
    ReadVersioned(stream, value.m_bCircumnavigatedWorld.edit(), iVersion, 21, false);
    if (iVersion <= 19) {
        bool bFoundNewContinent;
        stream >> bFoundNewContinent;
    }
    stream >> value.m_bMilitaryCombatAdjacency;
    ReadVersioned(stream, value.m_eHandicap, iVersion, 4, GameCore::HandicapTypes(-1));
    value.m_eMoveCapitalDistrict = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetDistrictDefinitions(),
                                 iVersion, 24, -1));
    value.m_eMoveCapitalProject = static_cast<GameCore::ProjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetProjectDefinitions(),
                                 iVersion, 31, -1));
    stream >> value.m_iModifiedTiles;

    GameCore::Player::Manager::GetInstance().InitializeLists();
    stream >> value.EditFormations();
    stream >> value.EditGoodyHut();
    ReadVersioned(stream, GameCore::Player::Bonuses::Edit(value), iVersion, 3,
                  GameCore::Player::Bonuses{});
    if (iVersion >= 36) stream >> GameCore::Player::Congress::Edit(value);
    stream >> value.EditCities();
    stream >> value.EditDiplomacy();
    stream >> value.EditDistricts();
    stream >> value.EditNameManager();
    stream >> value.EditCulture();
    ReadVersioned(stream, value.EditEspionage(), iVersion, 6,
                  GameCore::Player::Espionage{});
    stream >> value.EditReligion();
    stream >> value.EditResources();
    stream >> value.EditStats();
    stream >> value.EditTechs();
    stream >> value.EditTreasury();
    stream >> value.EditUnits();
    stream >> value.EditEras();
    stream >> value.EditTrade();
    stream >> value.EditGreatPeoplePoints();
    stream >> value.EditInfluence();
    stream >> value.EditQuests();
    if (iVersion > 4) stream >> value.EditWMDs();
    if (iVersion >= 14) stream >> value.EditImprovements();
    if (iVersion >= 15) stream >> GameCore::Player::Governors::Edit(value);
    if (iVersion >= 19) stream >> value.EditCulturalIdentity();
    if (iVersion >= 47) stream >> value.EditHeroes();

    if (value.m_bWasEverAlive.get()) {
        ReadIndexHashArray(stream, &value.m_abUnitsEncountered.edit().front(),
                           GameCore::Definitions::GetUnitDefinitions());
        if (iVersion >= 13) {
            ReadIndexHashArray(stream, &value.m_abRevealedFeatures.edit().front(),
                               GameCore::Definitions::GetFeatureDefinitions());
        }
        if (iVersion >= 20) {
            ReadIndexHashArray(stream, &value.m_abRevealedContinents.edit().front(),
                               GameCore::Definitions::GetContinentDefinitions());
        }
        stream >> *value.m_pkAiControlManager;
        if (iVersion >= 10) {
            stream >> *value.m_pkInfluenceMap;
        } else {
            value.m_pkInfluenceMap->UpdateInfluenceMap();
        }
        stream >> *value.m_pkUnitPlanningManager;
        if (iVersion <= 17) {
            GameCore::AI::FlavorManager dummyFlavorManager;
            stream >> dummyFlavorManager;
        }
        if (iVersion <= 1) value.m_pkCityAIManager->Initialize(&value);
        stream >> *value.m_pkCityAIManager;
        stream >> *value.m_pkCultureAi;
        stream >> *value.m_pkDiplomaticAi;
        stream >> *value.m_pkEconomicAI;
        if (iVersion >= 16) stream >> GameCore::AI::Governors::Edit(value);
        stream >> *value.m_pkGrandStrategicAI;
        stream >> *value.m_pkHomelandAI;
        stream >> *value.m_pkMilitaryAI;
        stream >> *value.m_pkResearchAI;
        stream >> *value.m_pkTacticalAI;
        stream >> *value.m_pkTargetingAI;
        stream >> *value.m_pkBehaviorMonitor;

        if (iVersion >= 9) {
            int agendaSize;
            stream >> agendaSize;
            value.m_aPlayerAgendas.edit().resize(
                agendaSize, static_cast<GameCore::AgendaTypes>(-1));
            for (int i = 0; i < agendaSize; ++i) {
                int agenda;
                stream >> agenda;
                if (agenda != -1) {
                    value.m_aPlayerAgendas.edit()[i] = static_cast<GameCore::AgendaTypes>(
                        HashToIndex(static_cast<unsigned int>(agenda),
                                    GameCore::Definitions::GetAgendaDefinitions()));
                    value.InitializeAgenda(value.m_aPlayerAgendas.edit()[i]);
                }
            }
        }
        ReadVersioned(stream, value.m_aAgendaVisibilities, iVersion, 22,
                      value.m_aAgendaVisibilities);
        ReadVersioned(stream, value.m_aFoundForeignContinentCityAddUnitClass, iVersion, 40,
                      value.m_aFoundForeignContinentCityAddUnitClass);
        ReadVersioned(stream, value.m_aDistrictAddNavalUnit, iVersion, 40,
                      value.m_aDistrictAddNavalUnit);
        if (iVersion >= 11) stream >> value.m_aAllowedImprovements;
        value.m_viSpecialAllowedProjects.edit().Reset(0);
        ReadVersioned(stream, value.m_viSpecialAllowedProjects.edit(), iVersion, 37,
                      value.m_viSpecialAllowedProjects.get());
        value.m_aChopBehaviors.edit().clear();
        ReadVersioned(stream, value.m_aChopBehaviors.edit(), iVersion, 41,
                      value.m_aChopBehaviors.get());
        value.m_aPillageAdditionals.edit().clear();
        ReadVersioned(stream, value.m_aPillageAdditionals.edit(), iVersion, 42,
                      value.m_aPillageAdditionals.get());
        value.m_aCO2GenerationReductions.edit().clear();
        value.m_aCO2GenerationReductions.edit().resize(4, 0);
        ReadVersioned(stream, value.m_aCO2GenerationReductions, iVersion, 43,
                      value.m_aCO2GenerationReductions);
    }

    value.m_kProperties.edit().Unserialize(stream, nullptr);
    value.m_goodyHutReplacements.edit().Initialize(GameCore::ImprovementTypes(-1));
    ReadVersioned(stream, value.m_goodyHutReplacements, iVersion, 46,
                  value.m_goodyHutReplacements);
    if (iVersion <= 45) {
        Types::Vector<GameCore::ImprovementTypes,
                      Types::LinearAlloc::Default<1, 0> > oldGoodyHutModifier;
        stream >> oldGoodyHutModifier;
        for (const auto& modify : oldGoodyHutModifier) {
            value.m_goodyHutReplacements.edit()[static_cast<int>(modify)] =
                GameCore::Types::GetIndex(static_cast<GameCore::ImprovementTypes>(
                    GameCore::Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")));
        }
    }
    if (iVersion >= 23) stream >> value.m_aRandomEventsAvoided;
    ReadVersioned(stream, value.m_aTerrainWorkImpassable, iVersion, 29,
                  value.m_aTerrainWorkImpassable);
    ReadVersioned(stream, value.m_aRandomEventNoUnitDamage, iVersion, 38,
                  value.m_aRandomEventNoUnitDamage);
    ReadVersioned(stream, value.m_aRandomEventModifiedDamageOpposingPlayer, iVersion, 38,
                  value.m_aRandomEventModifiedDamageOpposingPlayer);
    value.InitializeListeners();
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2b4ed10
IStream& operator>>(IStream& stream, GameCore::Player::ChopFeatureBehavior& value) {
    stream >> value.m_eFeatureType;
    stream >> value.m_bBan;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4ed60
OStream& operator<<(OStream& stream, const GameCore::Player::AdditionalPillaging& value) {
    stream << value.m_ePlunderType;
    stream << value.m_eImprovementType;
    stream << value.m_eDistrictType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4edb0
IStream& operator>>(IStream& stream, GameCore::Player::AdditionalPillaging& value) {
    stream >> value.m_ePlunderType;
    stream >> value.m_eImprovementType;
    stream >> value.m_eDistrictType;
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization
