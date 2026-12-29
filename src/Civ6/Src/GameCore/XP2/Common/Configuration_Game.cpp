#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_Game.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/src/GameCore/Configuration/Predicates.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantVector.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEra.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/inc/GameCore/Configuration/Player/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4460
Instance::Instance() : m_pkRootVariants(nullptr), m_bOwnsValues(false) { Initialize(); }

// Linux XP2 RVA 0x28e4d50
bool Instance::IsSynchronousMultiplayer() const {
    return IsHotseat() || IsPlayByCloud();
}

// Linux XP2 RVA 0x28e46d0
Instance::~Instance() {
    if (m_bOwnsValues) delete m_pkRootVariants;
}

// Linux XP2 RVA 0x28e47b0
int Instance::GetStartTurn() const {
    return m_pkGameVariants->GetVariant(Key_StartTurn);
}

// Linux XP2 RVA 0x28e47d0
int Instance::GetStartYear() const {
    return m_pkGameVariants->GetVariant(Key_StartYear);
}

// Linux XP2 RVA 0x28e4810
GameCore::TurnLimitTypes Instance::GetTurnLimitType() const {
    return GameCore::TurnLimitTypes(int(m_pkGameVariants->GetVariant(Key_TurnLimitType)));
}

// Linux XP2 RVA 0x28e4870
GameCore::TurnPhaseTypes Instance::GetTurnPhaseType() const {
    if (!IsNetworkMultiplayer()) return GameCore::TurnPhaseTypes::TURNPHASE_SINGLEPLAYER;
    return GameCore::TurnPhaseTypes(int(m_pkGameVariants->GetVariant(Key_TurnPhaseType)));
}

// Linux XP2 RVA 0x28e4910
GameCore::TurnPhaseTypes Instance::GetLastTurnPhaseType() const {
    const auto* value = m_pkGameVariants->FindVariant(Key_LastTurnPhaseType);
    if (value) return GameCore::TurnPhaseTypes(int(*value));
    return GameCore::TurnPhaseTypes::NO_TURN_PHASE;
}

// Linux XP2 RVA 0x28e4940
void Instance::SetLastTurnPhaseType(GameCore::TurnPhaseTypes newType) {
    m_pkGameVariants->SetVariant(Key_LastTurnPhaseType, int(newType));
}

// Linux XP2 RVA 0x28e4960
GameCore::GameSpeedTypes Instance::GetGameSpeedType() const {
    return GameCore::GameSpeedTypes(int(m_pkGameVariants->GetVariant(Key_GameSpeedType)));
}

// Linux XP2 RVA 0x28e4980
GameCore::CalendarTypes Instance::GetCalendarType() const {
    return GameCore::CalendarTypes(int(m_pkGameVariants->GetVariant(Key_CalendarType)));
}

// Linux XP2 RVA 0x28e49a0
GameCore::EraTypes Instance::GetStartEra() const {
    return GameCore::EraTypes(int(m_pkGameVariants->GetVariant(Key_StartEra)));
}

// Linux XP2 RVA 0x28e49c0
void Instance::SetStartEra(GameCore::EraTypes era) {
    const auto* startEra = GameCore::Definitions::GetStartEraDefinitions().Find(uint(era));
    if (startEra) m_pkGameVariants->SetVariant(Key_StartEra, int(startEra->GetEraTypeHash()));
}

// Linux XP2 RVA 0x28e4a20
uint32 Instance::GetSyncRandomSeed() const {
    char szTmp[0x117];
    uint64 globalTimestampEnable = 1;
    uint64 globalDisplayAssertEnable = 1;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        uint uiLen = Platform::vscprintf_dargs(
            "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiFullLength = uiLen + uiTimestampLength;
        const uint uiMaxBufferSize = 0x118;
        if (uiFullLength >= uiMaxBufferSize) {
            const uint uiTotalLength = uiFullLength + 1;
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                uiTotalLength,
                C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                0xa9, 3, 0));
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                uiTotalLength,
                C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                0xa9, 3, 0));
            Platform::memset(szHeapTmp, 0, uiTotalLength);
            Platform::memset(szHeapTmp2, 0, uiTotalLength);
            Platform::snprintf(
                szHeapTmp, uiFullLength, "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiFullLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(
                szTmp2, sizeof(szTmp2), "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiFullLength);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, sizeof(szTmp), "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        Platform::LogEvent(L"net_message_debug.log", szTmp,
                           static_cast<unsigned int>(uiLen));
    }
    return m_pkGameVariants->GetVariant(Key_SyncRandomSeed);
}

// Linux XP2 RVA 0x28e4cb0
GameCore::HandicapTypes Instance::GetHandicapType() const {
    return GameCore::HandicapTypes(int(m_pkGameVariants->GetVariant(Key_GameHandicap)));
}

// Linux XP2 RVA 0x28e4e30
GameCore::RealismSettingTypes Instance::GetRealism() const {
    const auto* value = m_pkGameVariants->FindVariant(Key_GameRealism);
    if (value) return GameCore::RealismSettingTypes(int(*value));
    return GameCore::RealismSettingTypes(2);
}

// Linux XP2 RVA 0x28e4ea0
const GameCore::Configuration::Player::Instance& Instance::GetPlayerConfiguration(uint playerIndex) const {
    if (playerIndex >= 64) return m_kEmptyPlayerConfiguration;
    return m_aPlayerConfigurations[playerIndex];
}

// Linux XP2 RVA 0x28e4ed0
uint Instance::GetParticipatingPlayerCount(bool fullCivsOnly) const {
    uint count = 0;
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsParticipant() &&
            (!fullCivsOnly || player.GetCivilizationLevelTypeID() ==
                                  GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV)) {
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28e4fa0
GameCore::PlayerTypes Instance::GetFirstAvailablePlayer() const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsAvailable()) return player.GetID();
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x28e5010
GameCore::PlayerTypes Instance::GetFirstNotInUsePlayer() const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (!player.IsInUse()) return player.GetID();
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x28e5170
uint Instance::GetHiddenPlayerCount() const {
    uint count = 0;
    for (const auto& player : m_aPlayerConfigurations) if (player.IsHidden()) ++count;
    return count;
}

// Linux XP2 RVA 0x28e52f0
Localization::String Instance::GetTeamName(GameCore::TeamTypes team) const {
    Localization::String name = team == GameCore::TeamTypes::NO_TEAM
        ? Localization::Lookup("LOC_TEAM_UNKNOWN_NAME")
        : Localization::Lookup("LOC_TEAM_GENERIC_NAME");
    if (team != GameCore::TeamTypes::NO_TEAM) name.PushArgument(int(team));
    return name;
}

// Linux XP2 RVA 0x28e57e0
std::vector<std::pair<const char*, const char*>> Instance::GetEnabledMods() const {
    std::vector<std::pair<const char*, const char*>> mods;
    const auto* enabledMods = m_pkGameVariants->FindVariant(Key_EnabledMods);
    if (enabledMods) {
        const auto* entries = static_cast<const Data::TypedVariantVector*>(*enabledMods);
        if (entries) {
            const uint count = entries->GetSize();
            mods.reserve(count);
            for (uint index = 0; index < count; ++index) {
                const auto* entry = entries->GetVariant(index);
                if (!entry) continue;
                const auto* fields = static_cast<const Data::TypedVariantMap*>(*entry);
                if (!fields) continue;

                const auto* idValue = fields->FindVariant(Key_ModID);
                if (!idValue) continue;
                const char* id = *idValue;
                if (!id) continue;

                const char* title = "";
                const auto* titleValue = fields->FindVariant(Key_ModTitle_Loc);
                if (titleValue && static_cast<const char*>(*titleValue)) title = *titleValue;
                mods.emplace_back(id, title);
            }
        }
    }
    return mods;
}

// Linux XP2 RVA 0x28e4750
const char* Instance::GetRuleSet() const {
    return m_pkGameVariants->GetVariant(Key_RuleSet);
}

// Linux XP2 RVA 0x28e4770
void Instance::SetRuleSet(const char* pszRuleset) {
    if (pszRuleset) m_pkGameVariants->SetVariant(Key_RuleSet, pszRuleset);
    else m_pkGameVariants->RemoveVariant(Key_RuleSet);
}

// Linux XP2 RVA 0x28e47f0
bool Instance::HasStartYear() const {
    return m_pkGameVariants->FindVariant(Key_StartYear) != nullptr;
}

// Linux XP2 RVA 0x28e4830
int Instance::GetMaxTurns() const {
    return m_pkGameVariants->GetVariant(Key_MaxTurns);
}

// Linux XP2 RVA 0x28e4850
TurnTimerTypes Instance::GetTurnTimerType() const {
    return TurnTimerTypes(int(m_pkGameVariants->GetVariant(Key_TurnTimerType)));
}

// Linux XP2 RVA 0x28e4cd0
bool Instance::IsQuickMovement() const {
    return m_pkGameVariants->GetVariant(Key_QuickMovement);
}

// Linux XP2 RVA 0x28e4cf0
bool Instance::IsAnyMultiplayer() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    if (mode != GameModeTypes::SINGLEPLAYER) return true;
    return false;
}

// Linux XP2 RVA 0x28e48b0
bool Instance::IsNetworkMultiplayer() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::CROSSPLAY || mode == GameModeTypes::LAN ||
           mode == GameModeTypes::NETWORKMULTIPLAYER || mode == GameModeTypes::INTERNET;
}

// Linux XP2 RVA 0x28e4d70
bool Instance::IsHotseat() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::HOTSEAT;
}

// Linux XP2 RVA 0x28e4d20
bool Instance::IsLAN() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::LAN;
}

// Linux XP2 RVA 0x28e4da0
bool Instance::IsPlayByCloud() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    if (mode == GameModeTypes::PLAYBYCLOUD) return true;
    return false;
}

// Linux XP2 RVA 0x28e4e60
GameModeTypes Instance::GetGameMode() const {
    return GameModeTypes(int(m_pkGameVariants->GetVariant(Key_GameMode)));
}

// Linux XP2 RVA 0x28e4e80
bool Instance::IsWorldBuilderEditor() const {
    return m_pkGameVariants->GetVariant(Key_WorldBuilder);
}

// Linux XP2 RVA 0x28e5350
Instance& Instance::operator=(const Data::TypedVariantMap& rhs) {
    AllocateMap();
    *m_pkRootVariants = rhs;
    Initialize();
    return *this;
}

// Linux XP2 RVA 0x28e55a0
void Instance::UpdateMissingTeams() {
    int next = 0;
    for (auto& player : m_aPlayerConfigurations) {
        if (!player.IsParticipant()) continue;
        while (player.GetTeam() == TeamTypes::NO_TEAM) {
            if (!IsTeamInUse(TeamTypes(next))) player.SetTeam(TeamTypes(next));
            ++next;
        }
    }
}

// Linux XP2 RVA 0x28e5420
void Instance::UpdatePlayerLists() {
    m_aParticipantIDs.clear();
    m_aParticipants.clear();
    for (const auto& player : m_aPlayerConfigurations) {
        if (!player.IsParticipant()) continue;
        using PlayerIDVector = eastl::vector<
            GameCore::PlayerTypes,
            eastl::fixed_vector_allocator<sizeof(GameCore::PlayerTypes), 64,
                                           alignof(GameCore::PlayerTypes), 0, true, eastl::allocator>>;
        using PlayerVector = eastl::vector<
            const GameCore::Configuration::Player::Instance *,
            eastl::fixed_vector_allocator<sizeof(const GameCore::Configuration::Player::Instance *), 64,
                                           alignof(const GameCore::Configuration::Player::Instance *),
                                           0, true, eastl::allocator>>;
        static_cast<PlayerIDVector &>(m_aParticipantIDs).push_back(player.GetID());
        static_cast<PlayerVector &>(m_aParticipants).push_back(&player);
    }
}

// Linux XP2 RVA 0x28e4540
void Instance::Initialize() {
    AllocateMap();
    m_aPlayerConfigurations.resize(uint(PlayerTypes::MAX_PLAYERS));
    int index = 0;
    for (auto& player : m_aPlayerConfigurations)
        player.Initialize(this, PlayerTypes(index++), *m_pkRootVariants);
    m_kEmptyPlayerConfiguration.Initialize(this, PlayerTypes::NO_PLAYER, m_kEmptyConfigurationMap);
    m_kMapConfiguration.Initialize(*m_pkRootVariants);
    UpdatePlayerLists();
    InitializeGameVariants();
}

// Linux XP2 RVA 0x28e54d0
void Instance::InitializeGameVariants() {
    if (auto* game = m_pkRootVariants->FindVariant(Key_Game)) {
        m_pkGameVariants = *game;
        return;
    }
    m_pkGameVariants = new (Platform::GetMemBlockType(),
                            C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                            483, 51, 0) MapType;
    m_pkRootVariants->SetVariant(Key_Game, m_pkGameVariants);
}

// Linux XP2 RVA 0x28e5390
void Instance::AllocateMap() {
    if (m_pkRootVariants) return;
    m_pkRootVariants = new (Platform::GetMemBlockType(),
                            C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                            448, 51, 0) MapType;
    m_bOwnsValues = true;
}

// Linux XP2 RVA 0x28e45f0
Instance::Instance(GameCore::Configuration::Game::Instance::MapType * pkVariants, bool bOwnsValues) {
    m_pkRootVariants = pkVariants;
    m_bOwnsValues = bOwnsValues;
    Initialize();
}

} // namespace GameCore::Configuration::Game

namespace Data {
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5630
const Instance& GetInstance() {
    return *Context::Globals::GetConfiguration();
}

// Linux XP2 RVA 0x28e5640
Instance& EditInstance() {
    return *Context::Globals::EditConfiguration();
}

// Linux XP2 RVA 0x28e5a10
::Serialization::IStream& operator>>(
    ::Serialization::IStream& loadFrom, Instance& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    writeTo.AllocateMap();
    Data::operator>>(loadFrom, *writeTo.m_pkRootVariants);
    writeTo.Initialize();

    uint uiCount;
    loadFrom >> uiCount;
    if (uiCount > 0) {
        for (auto& kPlayerConfig : writeTo.m_aPlayerConfigurations) {
            loadFrom >> kPlayerConfig;
            if (--uiCount == 0) break;
        }
    }

    writeTo.UpdatePlayerLists();
    writeTo.UpdateMissingTeams();
    return loadFrom;
}

// Linux XP2 RVA 0x28e4dd0
bool Instance::IsTeamInUse(GameCore::TeamTypes team) const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsParticipant() && player.GetTeam() == team) return true;
    }
    return false;
}

} // namespace GameCore::Configuration::Game
