#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace Serialization {

// Linux XP2 RVA 0x2183b10
OStream& operator<<(OStream& stream, const GameCore::AI::TechTreeAnalysis& value) {
    const int version = 3;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_tech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_nextTech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_turnsToResearch;
    stream << value.m_value;
    stream << value.m_fullValue;
    stream << value.m_hasTech;
    stream << value.m_isRepeatable;
    stream << value.m_hasBoost;
    stream << value.m_isLeaf;
    return stream;
}

// Linux XP2 RVA 0x2183be0
IStream& operator>>(IStream& stream, GameCore::AI::TechTreeAnalysis& value) {
    int version;
    stream >> version;
    value.m_tech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    value.m_nextTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    stream >> value.m_turnsToResearch;
    stream >> value.m_value;
    stream >> value.m_fullValue;
    stream >> value.m_hasTech;
    ReadVersioned(stream, value.m_isRepeatable, version, 3,
                  value.m_tech != GameCore::TechTypes(-1) &&
                      GameCore::Definitions::GetTechnologyDefinitions().At(
                          static_cast<unsigned int>(value.m_tech))->IsRepeatable());
    stream >> value.m_hasBoost;
    ReadVersioned(stream, value.m_isLeaf, version, 2, false);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    return stream;
}

} // namespace Serialization

#include <algorithm>

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x2184190
void TechTreeAnalysis::Initialize(GameCore::TechTypes tech,
                                  const GameCore::Player::Instance& player) {
    m_tech = tech;
    m_nextTech = tech;
    m_hasTech = false;
    m_hasBoost = false;
    const unsigned index = static_cast<unsigned>(tech);
    m_isRepeatable =
        GameCore::Definitions::GetTechnologyDefinitions().At(index)->IsRepeatable();
    m_player = &player;
    m_value = 0;
    m_fullValue = 0;

    const auto& units = GameCore::Definitions::GetUnitDefinitions();
    for (const auto& unit : units) {
        if (unit->GetPrereqTechReference() != nullptr) {
            if (unit->GetPrereqTechReference()->GetCollectionIndex() ==
                static_cast<unsigned>(m_tech)) {
                m_units.push_back(static_cast<GameCore::UnitTypes>(static_cast<int>(unit->GetCollectionIndex())));
            }
        }
    }

    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (const auto& building : buildings) {
        if (building->GetPrereqTechReference() != nullptr) {
            if (building->GetPrereqTechReference()->GetCollectionIndex() ==
                static_cast<unsigned>(m_tech)) {
                m_buildings.push_back(static_cast<GameCore::BuildingTypes>(static_cast<int>(building->GetPrereqTechReference()
                                         ->GetCollectionIndex())));
            }
        }
    }

    m_isLeaf = true;
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();
    for (const GameCore::TechTypes checkTech : gameTechs) {
        const auto& prerequisites = gameTechs.GetTechPrerequisites(checkTech);
        for (const GameCore::TechTypes checkTechPrereq : prerequisites) {
            if (checkTechPrereq == tech) {
                m_isLeaf = false;
                break;
            }
        }
        if (!m_isLeaf) break;
    }
}

// Linux XP2 RVA 0x2184770
void TechTreeAnalysis::CalculateFullValue(
    const ::Types::Vector<GameCore::AI::TechTreeAnalysis,
                          ::Types::LinearAlloc::Default<1, 0> >& techAnalysis,
    bool isFavored) {
    if (m_turnsToResearch < 0) return;

    ::Types::Vector<GameCore::TechTypes,
                    ::Types::LinearAlloc::Default<1, 0> > neededTechs;
    neededTechs.push_back(m_tech);
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();

    int currentDepth = 0;
    while (currentDepth < ALLOWED_DEPTH && neededTechs.size() > 0) {
        ++currentDepth;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > depthTechs;
        for (const GameCore::TechTypes tech : neededTechs) {
            if (tech != m_tech) {
                m_fullValue += std::max(
                    techAnalysis[static_cast<int>(tech)].m_value, FixedPoint{0});
            }

            for (const GameCore::TechTypes prereq :
                 gameTechs.GetTechPrerequisites(tech)) {
                if (!m_player->GetTechs().HasTech(prereq) &&
                    std::find(depthTechs.begin(), depthTechs.end(), prereq) == depthTechs.end()) {
                    depthTechs.push_back(prereq);
                }
            }
        }
        neededTechs = depthTechs;
    }

    if (isFavored) m_fullValue *= GameCore::FixedPoint(1.5f);
}

// Linux XP2 RVA 0x21843d0
void TechTreeAnalysis::Evaluate() {
    m_nextTech = m_tech;
    const GameCore::Player::Techs& playerTechs = m_player->GetTechs();
    const GameCore::Game::Techs& gameTechs = GameCore::Game::Techs::Get();
    m_turnsToResearch = -1;

    const GameCore::TechTypes* currentResearch =
        playerTechs.GetResearchQueue().Front();
    const GameCore::TechTypes researchType =
        currentResearch ? *currentResearch : static_cast<GameCore::TechTypes>(-1);

    if (!m_hasBoost)
        m_hasBoost = playerTechs.HasBoostBeenTriggered(m_tech);

    if (m_isRepeatable || (!m_hasTech && !playerTechs.HasTech(m_tech))) {
        int estimatedTurns = 0;
        ::Types::Vector<GameCore::TechTypes,
                        ::Types::LinearAlloc::Default<1, 0> > neededTechs;
        neededTechs.push_back(m_tech);

        int currentDepth = 0;
        while (currentDepth < ALLOWED_DEPTH && neededTechs.size() > 0) {
            ++currentDepth;
            ::Types::Vector<GameCore::TechTypes,
                            ::Types::LinearAlloc::Default<1, 0> > depthTechs;

            for (const GameCore::TechTypes tech : neededTechs) {
                int numTurnsLeft = m_player->GetTechs().GetTurnsLeft(tech);
                if (numTurnsLeft <= 0)
                    numTurnsLeft = gameTechs.GetTechCost(tech, false);
                estimatedTurns += numTurnsLeft;

                if (!m_player->GetTechs().CanResearch(tech)) {
                    for (GameCore::TechTypes prereq : gameTechs.GetTechPrerequisites(tech)) {
                        if (!playerTechs.HasTech(prereq) &&
                            std::find(depthTechs.begin(), depthTechs.end(), prereq) == depthTechs.end()) {
                            depthTechs.push_back(prereq);
                            if (prereq != researchType) m_nextTech = prereq;
                        }
                    }
                }
            }

            neededTechs = depthTechs;
        }

        if (neededTechs.size() == 0) {
            m_turnsToResearch = std::max(0, estimatedTurns);
            const GameCore::FixedPoint discountRate =
                m_player->GetGrandStrategicAI().GetPlayerDiscount();
            m_value = ValueManager::Value(
                m_tech, discountRate, m_turnsToResearch,
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    ValueHorizon::STANDARD),
                *m_player,
                &m_player->GetResearchAI().GetTechModifierAnalyzers()[
                    static_cast<int>(m_tech)]);
        }
    } else {
        m_hasTech = true;
        m_value = 0;
    }

    m_fullValue = m_value;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2184020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TechTreeAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2186dd0
TechTypes Research::GetBestResearchAgreementTech(PlayerTypes partner) const {
    FixedPoint bestValue = 0;
    TechTypes bestTech = static_cast<TechTypes>(-1);
    if (partner != static_cast<PlayerTypes>(-1)) {
        const auto& partnerTechs = GameCore::Player::Manager::GetInstance().GetPlayer(partner).GetTechs();
        for (const TechTreeAnalysis& analysis : m_treeAnalysis.get()) {
            if (!analysis.HasBoost() && !analysis.HasTech() && analysis.Value() > bestValue &&
                !partnerTechs.HasTech(analysis.GoalTech()) && !partnerTechs.HasBoostBeenTriggered(analysis.GoalTech())) {
                bestValue = analysis.Value();
                bestTech = analysis.GoalTech();
            }
        }
    }
    return bestTech;
}

// Linux XP2 RVA 0x2186410
void Research::LogTechScores() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xa461f845u);
    if (!log || !log->IsEnabled()) return;
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    const TechTypes current = m_pPlayer->GetTechs().GetResearchingTech();
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const TechTreeAnalysis& analysis : m_treeAnalysis.get()) {
        if (analysis.GetNumTurns() < 0 && !analysis.HasTech()) continue;
        log->Message("%d, %d, Tech, %s, %3.1f, %s, %d", gameTurn, m_pPlayer->GetID(),
                     definitions.At(static_cast<uint>(analysis.GoalTech()))->GetTechnologyType(),
                     analysis.HasTech() ? 0.0f : analysis.Value().AsFloat(),
                     analysis.HasTech() ? "OWNED"
                     : analysis.GoalTech() == current ? "RESEARCHING"
                     : analysis.GoalTech() == m_researchTarget.get() ? "GOAL"
                     : analysis.HasBoost() ? "BOOSTED" : "",
                     analysis.GetNumTurns());
    }
    for (const auto& contract : m_managedContracts.get()) contract->LogContract(log, *this);
}

// Linux XP2 RVA 0x21867e0
void Research::GetBestTechsToResearch(
    uint numTechs, GameCore::FixedPoint minScore,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& techs,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    techs.clear();
    scores.clear();
    FixedPoint lowestScore = minScore;
    Context::Globals::GetMap();
    for (const TechTreeAnalysis& analysis : m_treeAnalysis.get()) {
        if (analysis.GoalTech() == TechTypes(-1)
            || !m_pPlayer->GetTechs().CanResearch(analysis.GoalTech())) continue;
        const uint techHash =
            Definitions::GetTechnologyDefinitions().At(static_cast<uint>(analysis.GoalTech()))->GetTypeHash();
        const FixedPoint score = analysis.Value();
        if (score <= minScore) break;
        if (scores.size() >= numTechs && score < lowestScore) break;
        if (scores.size() < numTechs) {
            lowestScore = scores.size() ? std::min(lowestScore, score) : score;
            techs.push_back(techHash);
            scores.push_back(score.AsInt());
        } else {
            const int index = std::min_element(scores.begin(), scores.end()) - scores.begin();
            techs[index] = techHash;
            scores[index] = score.AsInt();
            lowestScore = *std::min_element(scores.begin(), scores.end());
        }
    }
}

// Linux XP2 RVA 0x2187060
void Research::IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount) {
    const auto& kTechAnalysis = m_treeAnalysis.get()[static_cast<int>(tech)];
    if (kTechAnalysis.Value() >= GameCore::FixedPoint{0}) {
        m_treeAnalysis.edit()[static_cast<int>(tech)].Increase(amount);
    }
}

// Linux XP2 RVA 0x2186f60
int Research::EstimatedTurnsToResearch(GameCore::TechTypes tech) const {
    if (tech != static_cast<GameCore::TechTypes>(-1)) {
        const auto& kTechAnalysis = m_treeAnalysis.get()[static_cast<int>(tech)];
        if (kTechAnalysis.HasTech()) return 0;
        int numTurns = kTechAnalysis.GetNumTurns();
        if (numTurns > 0) {
            numTurns = kTechAnalysis.GetNumTurns();
        } else {
            numTurns = 500;
        }
        GameCore::TechTypes currentResearch = m_pPlayer->GetTechs().GetResearchingTech();
        if (numTurns < 500 && kTechAnalysis.NextTech() != currentResearch &&
            kTechAnalysis.GoalTech() != currentResearch) {
            numTurns += m_turnsRemainingOnCurrentResearch.get();
        }
        return numTurns;
    }
    return 0;
}

// Linux XP2 RVA 0x2186b50
void Research::OnResearchCompleted(GameCore::TechTypes completedTech) {
    m_turnsRemainingOnCurrentResearch = 0;
    auto& rows = m_treeAnalysis.edit();
    for (auto& techAnalysis : rows) {
        techAnalysis.CalculateFullValue(
            m_treeAnalysis.get(), m_favoredTechs.get()[static_cast<int>(techAnalysis.GoalTech())]);
    }
    const auto& controlManager = m_pPlayer->GetAiControlManager();
    (void)controlManager;
    for (auto& handle : m_managedContracts.edit()) {
        if (handle.get() &&
            (handle->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS ||
             handle->GetProgress() == Control::Contract::ContractProgress::CP_ACCEPTED)) {
            handle->Update(*this);
            handle->Execute(*this);
        } else {
            handle.Release();
        }
    }
    for (const auto* const roadDef : Definitions::GetRoute_XP2Definitions()) {
        if (!roadDef) continue;
        if (!roadDef->GetPrereqTechReference()) continue;
        const GameCore::RouteTypes road =
            static_cast<GameCore::RouteTypes>(roadDef->GetCollectionIndex());
        const GameCore::TechTypes roadUnlock = static_cast<GameCore::TechTypes>(
            roadDef->GetPrereqTechReference()->GetCollectionIndex());
        if (roadUnlock != static_cast<GameCore::TechTypes>(-1) && road != static_cast<GameCore::RouteTypes>(-1) &&
            roadUnlock == completedTech) {
            m_pPlayer->GetEconomicAI().UnlockNewTradeRoute(road);
        }
    }
    QueueNextTech(completedTech);
}

// Linux XP2 RVA 0x2185a70
void Research::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                              bool firstActivation) {
    const auto& controlManager = m_pPlayer->GetAiControlManager();
    (void)controlManager;
    if (!(m_priority == priority) || !firstActivation) return;

    m_turnsRemainingOnCurrentResearch = m_pPlayer->GetTechs().GetTurnsLeft();
    for (auto& contract : m_managedContracts.edit()) {
        if (contract.get() &&
            (contract->GetProgress() == Control::Contract::ContractProgress::CP_IN_PROGRESS ||
             contract->GetProgress() == Control::Contract::ContractProgress::CP_ACCEPTED) &&
            contract->Validate(*this)) {
            if (contract->Update(*this)) contract->Execute(*this);
        } else {
            if (contract.get()) contract->Update(*this);
            contract.Release();
        }
    }

    for (auto& analysis : m_treeAnalysis.edit()) {
        analysis.CalculateFullValue(m_treeAnalysis.get(),
                                    m_favoredTechs.get()[static_cast<int>(analysis.GoalTech())]);
    }
    m_managedContracts.edit().erase(
        std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
        m_managedContracts.edit().end());

    GameCore::TechTypes currentResearch = m_pPlayer->GetTechs().GetResearchingTech();
    if (currentResearch != static_cast<GameCore::TechTypes>(-1)) {
        GameCore::FixedPoint currentScore = m_researchTarget != static_cast<GameCore::TechTypes>(-1)
            ? m_treeAnalysis.get()[static_cast<int>(m_researchTarget.get())].Value()
            : m_treeAnalysis.get()[static_cast<int>(currentResearch)].Value();
        auto bestScoringTech = std::max_element(
            m_treeAnalysis.get().begin(), m_treeAnalysis.get().end(),
            // Linux XP2 RVA 0x2187280
            [](const TechTreeAnalysis& best, const TechTreeAnalysis& challenger) {
                return best.Value() < challenger.Value() && !challenger.HasTech();
            });
        if (bestScoringTech != m_treeAnalysis.get().end() &&
            bestScoringTech->NextTech() != currentResearch &&
            bestScoringTech->Value() >
                currentScore + GameCore::FixedPoint{static_cast<int>(
            static_cast<unsigned>(Context::Globals::GetParameters()->AI_CURRENT_TASK_BIAS()) * 10u)} &&
            m_pPlayer->GetTechs().CanResearch(bestScoringTech->NextTech()) &&
            bestScoringTech->NextTech() == bestScoringTech->GoalTech()) {
            for (auto& contract : m_managedContracts.edit()) contract->Update(*this);
            currentResearch = static_cast<GameCore::TechTypes>(-1);
        }
    }
    if (currentResearch == static_cast<GameCore::TechTypes>(-1) && !m_pPlayer->IsHuman())
        QueueNextTech(static_cast<GameCore::TechTypes>(-1));

    Reporting::Event::Send(Reporting::Event::Type{0x48062f97u},
                           static_cast<int>(m_pPlayer->GetID()), -1);
    if (!m_pPlayer->IsHuman()) {
        std::stable_sort(
            m_treeAnalysis.edit().begin(), m_treeAnalysis.edit().end(),
            // Linux XP2 RVA 0x2187620
            [](const TechTreeAnalysis& first, const TechTreeAnalysis& second) {
                return first.SoloValue() > second.SoloValue();
            });

        ::Types::Vector<GameCore::TechTypes, ::Types::LinearAlloc::Default<1, 0>> desiredTechs;
        desiredTechs.reserve(m_treeAnalysis.edit().size());
        for (auto& analysis : m_treeAnalysis.edit()) {
            if (analysis.GetNumTurns() >= 0 && !analysis.HasBoost())
                desiredTechs.push_back(analysis.GoalTech());
        }
        m_boostManager.edit().ManageBoosts(desiredTechs, "Seek Tech Boost");
        std::stable_sort(
            m_treeAnalysis.edit().begin(), m_treeAnalysis.edit().end(),
            // Linux XP2 RVA 0x2188460
            [](const TechTreeAnalysis& first, const TechTreeAnalysis& second) {
                return first.GoalTech() < second.GoalTech();
            });
    }
    if (firstActivation) LogTechScores();
}

// Linux XP2 RVA 0x2186110
void Research::QueueNextTech(GameCore::TechTypes completedTech) {
    if (m_pPlayer->IsHuman()) return;

    GameCore::Player::Techs& tech = m_pPlayer->EditTechs();
    auto bestTech = std::max_element(
        m_treeAnalysis.get().begin(), m_treeAnalysis.get().end(),
        // Linux XP2 RVA 0x21872e0
        [completedTech](const TechTreeAnalysis& first, const TechTreeAnalysis& second) {
            if (first.NextTech() == second.NextTech()) {
                if (first.GetNumTurns() * second.GetNumTurns() > 0) {
                    // Compare the remaining criteria below.
                } else {
                    return first.GetNumTurns() < second.GetNumTurns();
                }
            } else {
                if (first.NextTech() == completedTech) return true;
                if (second.NextTech() == completedTech) return false;
            }

            if (first.HasTech() != second.HasTech()) return first.HasTech();
            if (first.IsLeaf()) {
                if (!second.IsLeaf() && first.NextTech() == first.GoalTech()) {
                    if (second.NextTech() != second.GoalTech()) return false;
                    goto compare_values;
                }
            }
            if (second.IsLeaf()) {
                if (!first.IsLeaf()) {
                    if (second.NextTech() == second.GoalTech()) {
                        if (first.NextTech() != first.GoalTech()) return true;
                    } else {
                        goto compare_values;
                    }
                }
            }
        compare_values:
            return first.Value() < second.Value();
        });

    if (bestTech != m_treeAnalysis.get().end() && bestTech->GetNumTurns() > 0 &&
        tech.CanResearch(bestTech->NextTech())) {
        m_researchTarget = bestTech->GoalTech();
        tech.SetResearchingTech(bestTech->NextTech(), GameCore::Player::Techs::EXCLUSIVE);
        m_turnsRemainingOnCurrentResearch = tech.GetTurnsLeft();
        return;
    }

    size_t iTechCount = Definitions::GetTechnologyDefinitions().GetCount();
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    if (m_researchTarget == static_cast<GameCore::TechTypes>(-1) ||
        m_pPlayer->GetTechs().HasTech(m_researchTarget.get())) {
        GameCore::Utilities::WeightedVector<GameCore::TechTypes, 10> possibleTechs;
        possibleTechs.clear();
        for (unsigned int iI = 0; iI < iTechCount; ++iI) {
            GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(iI);
            if (!m_pPlayer->GetTechs().HasTech(eTech) && tech.CanResearch(eTech)) {
                possibleTechs.push_back(eTech, 1);
            }
        }
        if (possibleTechs.size() > 0) {
            m_researchTarget = possibleTechs.ChooseAtRandom(&fcn, "BT Research Choice");
            m_pPlayer->EditTechs().SetResearchingTech(
                m_researchTarget.get(), GameCore::Player::Techs::EXCLUSIVE);
            m_turnsRemainingOnCurrentResearch = m_pPlayer->GetTechs().GetTurnsLeft();
            m_researchTarget = static_cast<GameCore::TechTypes>(-1);
        }
    }
}

// Linux XP2 RVA 0x2185090
bool Research::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        InitializeLists(m_pPlayer);
        m_researchTarget = static_cast<TechTypes>(-1);
        m_turnsRemainingOnCurrentResearch = 0;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21851b0
void Research::InitializeLists(const GameCore::Player::Instance * player) {
    m_doneOffTurn = false;
    const uint numTechs = Definitions::GetTechnologyDefinitions().GetCount();
    m_treeAnalysis.edit().resize(numTechs);
    for (uint i = 0; i < numTechs; ++i) {
        m_treeAnalysis.edit()[i].Initialize(static_cast<GameCore::TechTypes>(i), *player);
    }
    m_treeAnalyzer.Initialize(m_treeAnalysis.edit());
    m_boostManager.edit().Initialize(m_pPlayer, 3);

    const uint numUnits = Definitions::GetUnitDefinitions().GetCount();
    m_turnsToResearchUnit.edit().assign(numUnits, 0);

    if (GlobalAi::HasAiPersonality(player)) {
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(player);
        GameCore::AI::Lists::Handler<bool>& techHandler =
            Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
        if (type != static_cast<GameCore::LeaderTypes>(-1)) {
            const GameCore::Definition::Leader* leader =
                Definitions::GetLeaderDefinitions().At(static_cast<uint>(type));
            const char* leaderName = leader->GetLeaderType();
            techHandler.ExecuteLeaderQuery(
                m_favoredTechs.edit().edit(), leaderName, player->GetCivilizationType(),
                player->GetHandicap());
        } else {
            m_favoredTechs.edit().Initialize(false);
        }
    }

    m_techAddedSignal = m_pPlayer->GetSignals().OnTechAdded.Subscribe(
        Message::Slot(this, &Research::OnResearchCompleted));
    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Research::DoTurnActivate));
    m_turnDeactivatedSignal = m_pPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &Research::DoTurnDeactivate));
    m_startNewTurnSignal = m_pPlayer->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x21891a0
        [this](const GameCore::AI::Control::ControlPriority&) {
            m_treeAnalyzer.ResetTurn();
            m_doneOffTurn = false;
            return true;
        });
    m_receivedContractSignal = m_pPlayer->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &Research::ReceiveContract));
    m_getEfficiencySignal = m_pPlayer->GetSignals().NeedsUnitEfficiency.Subscribe(
        // Linux XP2 RVA 0x21892b0
        [this](GameCore::UnitTypes unitType) {
            return m_turnsToResearchUnit.get().at(static_cast<int>(unitType)) != 0;
        });

    GameCore::AI::GameEffectAnalyzer& effectAnalyzer =
        Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    GameEffects::DatabaseUtility& databaseUtility =
        Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    m_techModifiers.reserve(Definitions::GetTechnologyDefinitions().GetCount());
    const char* policyModQuery = GameEffects::DatabaseUtility::GetTechModifiersSql();
    for (GameCore::Definition::Technology* const& tech :
         Definitions::GetTechnologyDefinitions()) {
        const GameCore::PolicyTypes techType =
            static_cast<GameCore::PolicyTypes>(tech->GetCollectionIndex());
        (void)techType;
        auto modifiers = databaseUtility.GetModifierDefinitions(policyModQuery,
                                                                 tech->GetTechnologyType());
        m_techModifiers.push_back();
        m_techModifiers.back().reserve(static_cast<uint>(modifiers.size()));
        for (auto& mod : modifiers) {
            m_techModifiers.back().push_back();
            effectAnalyzer.InitializeModifierAnalysis(mod, m_techModifiers.back().back());
        }
    }

    if (!player->IsBarbarian()) {
        m_offTurnProcessingSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
            Message::Slot(this, &Research::DoOffTurn));
    } else {
        m_offTurnProcessingSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
            // Linux XP2 RVA 0x21893e0
            [this](std::function<GameCore::AI::OffTurnProcessingStatus()> shouldContinue) {
                if (m_doneOffTurn.get()) {
                    return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
                }
                m_doneOffTurn = true;
                return shouldContinue();
            });
    }
}

// Linux XP2 RVA 0x2184a60
Research::Research()
    : m_syncArchive(*this, AutoVariableString("AI::Research"), AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(3), false),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_boostManager("m_boostManager", m_syncArchive),
      m_treeAnalysis("m_treeAnalysis", m_syncArchive),
      m_turnsToResearchUnit("m_turnsToResearchUnit", m_syncArchive),
      m_researchTarget("m_researchTarget", m_syncArchive, static_cast<GameCore::TechTypes>(-1), false),
      m_favoredTechs("m_favoredTechs", m_syncArchive),
      m_turnsRemainingOnCurrentResearch("m_turnsRemainingOnCurrentResearch", m_syncArchive) {
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x2187000
GameCore::FixedPoint Research::TechValue(GameCore::TechTypes tech) const {
    if (tech == static_cast<GameCore::TechTypes>(-1)) return ValueManager::INVALID_PV;
    return m_treeAnalysis.get()[static_cast<int>(tech)].Value();
}

// Linux XP2 RVA 0x2186670
void Research::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    UpdateTreeSearchInfo();
    if (m_pPlayer->GetTechs().GetResearchingTech() == static_cast<GameCore::TechTypes>(-1) &&
        !m_pPlayer->IsHuman()) {
        QueueNextTech(static_cast<GameCore::TechTypes>(-1));
    }
}

// Linux XP2 RVA 0x2186aa0
GameCore::AI::OffTurnProcessingStatus Research::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (!m_doneOffTurn.get()) {
        m_doneOffTurn = true;
        AnalyzeMilitaryTech();
        return shouldContinue();
    }
    return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x2186f00
bool Research::ReceiveContract(GameCore::AI::Control::Handle& contract) {
    if (contract != nullptr && contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2183d20
void Research::Write(Serialization::OStream& stream) const {
    const int version = 4;
    stream << version;
    GameCore::PlayerTypes owner = m_pPlayer->GetID();
    stream << owner;
    Serialization::WriteIndexToHash(
        stream, static_cast<uint>(m_researchTarget.get()), Definitions::GetTechnologyDefinitions());
    Serialization::WriteIndexHashArray(
        stream, m_turnsToResearchUnit.get().data(), Definitions::GetUnitDefinitions());
    stream << m_favoredTechs;
    Serialization::WriteIndexHashArray(
        stream, m_treeAnalysis.get().data(), Definitions::GetTechnologyDefinitions());
    stream << m_doneOffTurn;
    stream << m_managedContracts;
    stream << m_boostManager;
    stream << m_turnsRemainingOnCurrentResearch;
}

// Linux XP2 RVA 0x21866c0
void Research::UpdateTreeSearchInfo() {
    const int numTechs = Definitions::GetTechnologyDefinitions().GetCount();
    const int numUnits = Definitions::GetUnitDefinitions().GetCount();
    m_turnsToResearchUnit.edit().assign(numUnits, 0);
    for (int i = 0; i < numTechs; ++i) {
        const int turns = m_treeAnalysis.get()[i].GetNumTurns();
        if (turns < 0) continue;
        for (int j = 0; j < m_treeAnalysis.get()[i].GetNumUnits(); ++j) {
            m_turnsToResearchUnit.edit()[static_cast<int>(m_treeAnalysis.get()[i].GetUnit(j))] = turns;
        }
    }
}

// Linux XP2 RVA 0x2183e40
void Research::Read(Serialization::IStream& stream) {
    uint version;
    stream >> version;
    int owner;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    InitializeLists(m_pPlayer);
    m_researchTarget = static_cast<GameCore::TechTypes>(
        Serialization::ReadHashToIndex(stream, Definitions::GetTechnologyDefinitions()));

    if (version < 2) {
        stream >> m_turnsToResearchUnit;
        stream >> m_favoredTechs;
        m_turnsToResearchUnit.edit().resize(Definitions::GetUnitDefinitions().GetCount());
        m_favoredTechs.edit().Reset();
    } else {
        Serialization::ReadIndexHashArray(
            stream, m_turnsToResearchUnit.edit().data(), Definitions::GetUnitDefinitions());
        stream >> m_favoredTechs;
    }

    Serialization::ReadIndexHashArray(
        stream, m_treeAnalysis.edit().data(), Definitions::GetTechnologyDefinitions());
    m_treeAnalyzer.SetUpdated();
    auto& controller = m_pPlayer->GetAiControlManager();
    (void)controller;
    Serialization::ReadVersioned(stream, m_doneOffTurn.edit(), version, 3, false);
    stream >> m_managedContracts;
    stream >> m_boostManager;
    Serialization::ReadVersioned(stream, m_turnsRemainingOnCurrentResearch, version, 4, 0);
    InitArchive();
    m_Initialized = true;
}

// Linux XP2 RVA 0x2185930
void Research::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    m_boostManager.edit().Uninitialize();
    if (!m_pPlayer) return;
    m_pPlayer->GetSignals().OnTechAdded.Unsubscribe(m_techAddedSignal);
    m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
    m_pPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    m_pPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startNewTurnSignal);
    m_pPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnProcessingSignal);
    m_pPlayer->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
    m_pPlayer->GetSignals().NeedsUnitEfficiency.Unsubscribe(m_getEfficiencySignal);
}

// Linux XP2 RVA 0x21871b0
void Research::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x2187200
void Research::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechsHandler();
    handler.ExecuteAgendaQuery(m_favoredTechs.edit().edit(), agenda, m_pPlayer->GetHandicap());
    m_boostManager.edit().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2186b40
GameCore::PlayerTypes Research::GetOwner() const {
    return m_pPlayer->GetID();
}

// Linux XP2 RVA 0x2186d70
GameCore::TechTypes Research::GetCurrentResearch() const {
    return m_pPlayer->GetTechs().GetResearchingTech();
}

// Linux XP2 RVA 0x2186db0
bool Research::HasTech(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasTech(tech);
}

// Linux XP2 RVA 0x2185100
void Research::InitArchive() {
    if (m_pPlayer->IsParticipant()) {
        m_syncArchive.SetID(
            Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_RESEARCH}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Context::Globals::GetLogging()->SetLogFileName(
        AI_TECH_RESEARCH,
        L"AI_Research.csv",
        0,
        "Game Turn, Player, Action, Tech, Score, Boost, Turns");
    GameCore::Interfaces::ILoggingManager1* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        AI_TECH_RESEARCH,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Research::~Research() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2184a10
void TechAnalyzer::Execute(const uint32) {
    if (m_analyzers) {
        for (GameCore::AI::TechTreeAnalysis &analyzer : *m_analyzers) {
            analyzer.Evaluate();
        }
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2183d00
OStream& operator<<(OStream& stream, const GameCore::AI::Research& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2183e20
IStream& operator>>(IStream& stream, GameCore::AI::Research& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2184070
AutoVariableString TechTreeAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Goal: %d, Next: %d, Value: %3.1f, Full Value: %3.1f, Turns: %d",
        m_tech, m_nextTech, m_value.AsFloat(), m_fullValue.AsFloat(), m_turnsToResearch);
    return text;
}

// Linux XP2 RVA 0x21843a0
void TechTreeAnalysis::Reset() {
    m_turnsToResearch = -1;
    m_units.clear();
    m_buildings.clear();
}

// Linux XP2 RVA 0x21849d0
TechAnalyzer::TechAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x2184a00
void TechAnalyzer::Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }

} // namespace GameCore::AI

// Linux XP2 RVA 0x2185920
bool GameCore::AI::Research::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2186af0
void Research::AnalyzeMilitaryTech() {
    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    (void)Definitions::GetTechnologyDefinitions().GetCount();
    global.SubmitJob(m_treeAnalyzer, "Tech Tree Analysis");
    global.RunJobs();
}

// Linux XP2 RVA 0x2186d90
void Research::SetResearchTarget(GameCore::TechTypes tech) {
    m_researchTarget = tech;
}

// Linux XP2 RVA 0x2187040
bool Research::HasTechBoostFor(GameCore::TechTypes tech) const {
    return m_pPlayer->GetTechs().HasBoostBeenTriggered(tech);
}

// Linux XP2 RVA 0x2187100
void Research::AddFavoredTech(GameCore::TechTypes tech, bool favored) {
    if (m_favoredTechs.get()[static_cast<int>(tech)] != favored) {
        m_favoredTechs.edit()[static_cast<int>(tech)] = favored;
    }
}

} // namespace GameCore::AI
