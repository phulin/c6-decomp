#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/GetPolicyDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.parts/ResolutionEffect.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.auto.inl"
#include <algorithm>
#include "Reconstruction/src/GameCore/Congress/ResolutionTargets.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVectorAccess.inl"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include <EASTL/algorithm.h>
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"

namespace Serialization {

static const int CongressManagerCurrentVersion = 11;

// Linux XP2 RVA 0x2c496e0
OStream& operator<<(OStream& stream, const GameCore::Congress::Manager& value) {
    stream << CongressManagerCurrentVersion;
    stream << value.m_iAccumulateStartVotes.get();
    stream << value.m_iLastNormalSession.get();
    stream << value.m_iLastSpecialSession.get();
    stream << value.m_iEstablishedTurns.get();
    stream << value.m_Resolutions.get();
    stream << value.m_Discussions.get();
    stream << value.m_ResolutionsForInjection.get();
    stream << value.m_LastResolutionsOfTypes.get();
    return stream;
}

// Linux XP2 RVA 0x2c49780
IStream& operator>>(IStream& stream, GameCore::Congress::Manager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_iAccumulateStartVotes.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iLastNormalSession.edit(), version, 8, -1);
    ReadVersioned(stream, value.m_iLastSpecialSession.edit(), version, 10, -1);
    ReadVersioned(stream, value.m_iEstablishedTurns.edit(), version, 9, 0);
    if (version >= 3 && version <= 4) {
        {
            int m_bResolutionsUnlocked;
            stream >> m_bResolutionsUnlocked;
        }
        if (version == 4) {
            GameCore::IndexList<int,
                GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>,
                &GameCore::Definitions::GetPolicyDefinitions, void> tempFella;
            stream >> tempFella;
        }
    }
    value.m_Resolutions.edit().clear();
    ReadVersioned(stream, value.m_Resolutions.edit(), version, 5, value.m_Resolutions.get());
    value.m_Discussions.edit().clear();
    ReadVersioned(stream, value.m_Discussions.edit(), version, 5, value.m_Discussions.get());
    if (version == 5) {
        using IntVector = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
        using IntVectorVector = ::Types::Vector<IntVector, ::Types::LinearAlloc::Default<1, 0>>;
        ::Types::Vector<IntVectorVector, ::Types::LinearAlloc::Default<1, 0>> resOptions;
        stream >> resOptions;
    }
    value.m_ResolutionsForInjection.edit().clear();
    ReadVersioned(stream, value.m_ResolutionsForInjection.edit(), version, 7,
                  value.m_ResolutionsForInjection.get());
    ReadVersioned(stream, value.m_LastResolutionsOfTypes.edit(), version, 11,
                  value.m_LastResolutionsOfTypes.get());
    return stream;
}

static const int CongressDiscussionCurrentVersion = 6;

// Linux XP2 RVA 0x2c49a10
OStream& operator<<(OStream& stream, const GameCore::Congress::Discussion& value) {
    stream << CongressDiscussionCurrentVersion;
    stream << value.eTargetItem;
    stream << value.iPlayerVotes;
    stream << value.eProposingPlayer;
    stream << value.eDiscussionPoint;
    stream << value.vPossibleDiscussions;
    stream << value.ePassed;
    stream << value.iActivatedTurn;
    return stream;
}

// Linux XP2 RVA 0x2c49aa0
IStream& operator>>(IStream& stream, GameCore::Congress::Discussion& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.eTargetItem, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    if (version <= 2) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> oldDiscussions;
        stream >> oldDiscussions;
    }
    ReadVersioned(stream, value.iPlayerVotes, version, 3, value.iPlayerVotes);
    ReadVersioned(stream, value.eProposingPlayer, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.eDiscussionPoint, version, 1, static_cast<GameCore::DiscussionTypes>(-1));
    value.vPossibleDiscussions.clear();
    ReadVersioned(stream, value.vPossibleDiscussions, version, 1, value.vPossibleDiscussions);
    if ((version | 1) == 5) {
        bool passed;
        stream >> passed;
        value.ePassed = passed ? 1 : -1;
    }
    ReadVersioned(stream, value.ePassed, version, 6, true);
    ReadVersioned(stream, value.iActivatedTurn, version, 5, -1);
    return stream;
}

} // namespace Serialization

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e3c0
Discussion::Discussion() {
    eProposingPlayer = PlayerTypes::NO_PLAYER;
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

// Linux XP2 RVA 0x2c4e410
Discussion::Discussion(PlayerTypes target, PlayerTypes proposer) {
    iActivatedTurn = -1;
    eProposingPlayer = proposer;
    eTargetItem = static_cast<int>(target);
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c4e4d0
void Discussion::LogVotes(Interfaces::ILogFile1* log, PlayerTypes player, int numVotes) {
    if (log && log->IsEnabled())
        log->Message("%d, DISCUSSION VOTES, %s, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetDiscussionDefinitions().Find(uint(eDiscussionPoint))->GetDiscussionType(), player,
                     numVotes);
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c49c90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Discussion & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Congress Discussion");
    return saveTo;
}

#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2Scores.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/CustomBlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_EASTLAllocators.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableView.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable_Base.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_SparseVector.inl"
#include "Reconstruction/auto/Data/TypedVariantVector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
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
#include "Reconstruction/auto/GameEffects/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.auto.inl"
#endif

// The argument allocator is instantiated with ArgumentDefinition in GameEffects (0x2440250).

// The favor read at 0x2c4dad2 needs no cleanup in SubmitDiscussionDecision.
template const int& FAutoVariable<int, GameCore::Player::Congress>::get() const;

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x2c49cc0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49ce0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49d00
void Manager::RegisterComponent(const char* name, Game::CreateComponentFunc factory) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(name, factory);
    ms_uiComponentID = Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2c49d80
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("World_Congress.cpp"),
        0xcd, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x2c4a330
void Manager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    if (!parent) return;
    m_OnPlayerTurnStart = EditParent()->GetSignals().OnPlayerNewTurnPhaseStarted.Subscribe(
        [this](Player::Instance* player) { OnPlayerTurnStarted(player->GetID()); });
    m_OnNewPhaseStarted = EditParent()->GetSignals().OnTurnPhaseStarted.Subscribe(
        [this](int previous, int) { OnNewPhaseStarted(previous); });
    m_OnPhaseEnded = EditParent()->GetSignals().OnTurnPhaseEnded.Subscribe(
        [this](int) { OnPhaseEnded(); });
    m_Resolutions.edit().clear();
    m_Discussions.edit().clear();
    m_ResolutionsForInjection.edit().clear();
    m_LastResolutionsOfTypes.edit().Reset();
}

// Linux XP2 RVA 0x2c4a590
void Manager::Uninitialize() {
    m_OnPlayerTurnStart.Unsubscribe();
    m_OnNewPhaseStarted.Unsubscribe();
    m_OnPhaseEnded.Unsubscribe();
}

// Linux XP2 RVA 0x2c4a5c0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c4b460
void Manager::OnNewPhaseStarted(int iPreviousPhase) {
    Player::Manager::GetInstance();
    if (!Player::Manager::HasInstance()) return;
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        m_iLastNormalSession.edit() = GetParent()->GetCurrentGameTurn();
        EditParent()->GetSignals().OnWorldCongressNormalStageThisPhase.Dispatch(*this);

        const auto& pResDefs = Definitions::GetResolutionDefinitions();
        ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> v_OldResolutions;
        for (const auto& oldRes : m_Resolutions.get()) {
            v_OldResolutions.push_back(oldRes.GetResolutionType());
            m_LastResolutionsOfTypes.edit()[static_cast<int>(oldRes.GetResolutionType())].Copy(oldRes);
        }
        m_Resolutions.edit().clear();

        Context::Globals::GetScriptSystem();
        std::vector<bool> allowed_resolutions;
        allowed_resolutions.resize(pResDefs.size(), true);
#ifdef C6_NATIVE_SCRIPTS
        // The C++ WorldCongress.lua in place of CallProcessor. A loaded
        // script always replaces the mask, with the era-eligible list itself
        // when its handler leaves the list unchanged.
        {
            Host::Scripting::WorldCongress::Hashes values;
            for (const auto& resolution : pResDefs) {
                EraTypes currentEra = Game::Eras::Get().GetCurrentEra();
                const auto* const& currentEraDef = Definitions::GetEraDefinitions().Find(static_cast<uint>(currentEra));
                if (resolution->GetEarliestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetEarliestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() > currentEraDef->GetChronologyIndex()) continue;
                }
                if (resolution->GetLatestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetLatestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() < currentEraDef->GetChronologyIndex()) continue;
                }
                values.push_back(resolution->GetTypeHash());
            }
            if (auto* script = Host::Scripting::WorldCongress::Get()) {
                const auto result = script->CanUseResolutions(values);
                allowed_resolutions.assign(pResDefs.size(), false);
                for (unsigned int hash : result ? *result : values) {
                    const auto* def = pResDefs.Find(hash);
                    if (def) allowed_resolutions[def->GetCollectionIndex()] = true;
                }
            }
        }
#else
        {
            Data::TypedVariantMap map;
            unsigned int key = map.GetManager()->RegisterKey("Resolutions");
            Data::TypedVariant kVariant;
            Data::TypedVariantVector* values = map.GetManager()->CreateVariantVector(kVariant);
            map.SetVariant(key, std::move(kVariant));
            values->BeginChanges();
            for (const auto& resolution : pResDefs) {
                EraTypes currentEra = Game::Eras::Get().GetCurrentEra();
                const auto* const& currentEraDef = Definitions::GetEraDefinitions().Find(static_cast<uint>(currentEra));
                if (resolution->GetEarliestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetEarliestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() > currentEraDef->GetChronologyIndex()) continue;
                }
                if (resolution->GetLatestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetLatestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() < currentEraDef->GetChronologyIndex()) continue;
                }
                values->AddVariant(resolution->GetTypeHash());
            }
            values->EndChanges();
            auto* scriptSystem = Context::Globals::GetScriptSystem();
            GameCore::Lua::Args::Handle args;
            const char* szLua = "CanUseResolutions";
            if (GameCore::Lua::Utility::CallProcessor(scriptSystem, szLua, args.get(), map)) {
                allowed_resolutions.assign(pResDefs.size(), false);
                const Data::TypedVariant* pValuesVariant = map.FindVariant(key);
                if (pValuesVariant) {
                    const Data::TypedVariantMap* pValuesVector = *pValuesVariant;
                    if (pValuesVector) {
                        for (const auto& value : *pValuesVector) {
                            uint32_t hash = value.second;
                            const auto* def = pResDefs.Find(hash);
                            if (def) allowed_resolutions[def->GetCollectionIndex()] = true;
                        }
                    }
                }
            }
        }
#endif

        Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        Utilities::WeightedVector<ResolutionTypes, 1> resolutions;
        Utilities::WeightedVector<ResolutionTypes, 1> resolutionsForInjection;
        for (const auto& singleDef : pResDefs) {
            if (!allowed_resolutions[singleDef->GetCollectionIndex()]) continue;
            if (singleDef->IsInjectionOnly())
                resolutionsForInjection.push_back(static_cast<ResolutionTypes>(singleDef->GetCollectionIndex()), 1);
            else
                resolutions.push_back(static_cast<ResolutionTypes>(singleDef->GetCollectionIndex()), 1);
        }

        int count = resolutions.size() > 2 ? 2 : resolutions.size();
        int bigCount = count + 1 < resolutions.size() ? count + 1 : resolutions.size();
        ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> newPossibleResolutions;
        for (int i = 0; i < bigCount; ++i)
            newPossibleResolutions.push_back(resolutions.RemoveAtRandom(&fcn, "World Congress Resolutions"));

        if (static_cast<int>(newPossibleResolutions.size()) > count) {
            int ji = 0;
            for (ResolutionTypes outputRes : newPossibleResolutions) {
                if (ji == 0) {
                    bool isRepeat = false;
                    for (ResolutionTypes repeatRes : v_OldResolutions) {
                        if (repeatRes == outputRes) {
                            isRepeat = true;
                            break;
                        }
                    }
                    if (isRepeat) {
                        ++ji;
                        continue;
                    }
                }
                if (static_cast<int>(m_Resolutions.get().size()) < count) {
                    Resolution newRes(outputRes);
                    newRes.Reset(false);
                    m_Resolutions.edit().push_back(newRes);
                }
                ++ji;
            }
        } else {
            for (ResolutionTypes outputRes : newPossibleResolutions) {
                Resolution newRes(outputRes);
                newRes.Reset(false);
                m_Resolutions.edit().push_back(newRes);
            }
        }

        if (resolutionsForInjection.size() > 0) {
            const auto eDiscussion = resolutionsForInjection.RemoveAtRandom(&fcn, "World Congress Resolutions");
            Resolution newRes(eDiscussion);
            newRes.Reset(false);
            m_Resolutions.edit().push_back(newRes);
        }

        TargetVector<Discussion> vDiscussionCopy(m_Discussions.get());
        m_Discussions.edit().clear();
        for (auto hDiscussion : vDiscussionCopy) {
            const auto* pEmergency = DiscussionToEmergency(hDiscussion);
            if (pEmergency && !pEmergency->IsExpired() && !pEmergency->IsComplete() &&
                pEmergency->GetTarget() != PlayerTypes::NO_PLAYER && hDiscussion.ePassed != 0)
                m_Discussions.edit().push_back(hDiscussion);
        }
        FindDiscussionInjections();
        FindResolutionOptions();
        StoreFavorEnteringCongress();
        EditParent()->GetSignals().OnWorldCongressReadyForStage1.Dispatch(*this);
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        m_iLastSpecialSession.edit() = GetParent()->GetCurrentGameTurn();
        EditParent()->GetSignals().OnWorldCongressSpecialStageThisPhase.Dispatch(*this);
        Reporting::Event::Send(0x3b75bad7);
        {
            TargetVector<Discussion> vDiscussionCopy;
            vDiscussionCopy = m_Discussions.get();
            m_Discussions.edit().clear();
            m_Discussions.edit().reserve(vDiscussionCopy.size());
            for (auto& nDiscussion : vDiscussionCopy) {
                bool duplicated = false;
                for (auto item : m_Discussions.get()) {
                    if (item.GetTarget() == nDiscussion.GetTarget() &&
                        item.eDiscussionPoint == nDiscussion.eDiscussionPoint) {
                        duplicated = true;
                        break;
                    }
                }
                if (!duplicated) m_Discussions.edit().push_back(nDiscussion);
            }
            m_Discussions.edit() = TargetVector<Discussion>(m_Discussions.edit());
        }
        for (const auto& hDiscussion : m_Discussions.get()) {
            const auto* pEmergency = DiscussionToEmergency(hDiscussion);
            if (pEmergency && pEmergency->GetEndingTurn() == -1 && !pEmergency->IsExpired())
                Emergency::Manager::Edit().PrepareEmergencyForCongress(pEmergency->GetTarget(), pEmergency->GetType());
        }
        StoreFavorEnteringCongress();
        EditParent()->GetSignals().OnWorldCongressReadyForStage2.Dispatch(*this);
    } else if (iPreviousPhase == static_cast<int>(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
               iPreviousPhase == static_cast<int>(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        Reporting::Event::Send(0x6ed99ee8);
        for (auto ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs())
            Reporting::Notification::Send(ePlayer, 0x5c859e1);
    }
}

// Linux XP2 RVA 0x204b880
template void Manager::GetPossibleResolutionTargets<DistrictTypes>(PlayerTypes, ResolutionTypes, TargetVector<DistrictTypes>&) const;

// Linux XP2 RVA 0x204bf20
template void Manager::GetPossibleResolutionTargets<FeatureTypes>(PlayerTypes, ResolutionTypes, TargetVector<FeatureTypes>&) const;

// Linux XP2 RVA 0x204c4b0
template void Manager::GetPossibleResolutionTargets<GovernmentTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernmentTypes>&) const;

// Linux XP2 RVA 0x204c760
template void Manager::GetPossibleResolutionTargets<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatPersonClassTypes>&) const;

// Linux XP2 RVA 0x204cd20
template void Manager::GetPossibleResolutionTargets<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatWorkObjectTypes>&) const;

// Linux XP2 RVA 0x204d2e0
template void Manager::GetPossibleResolutionTargets<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, TargetVector<MinorCivBonusTypes>&) const;

// Linux XP2 RVA 0x204d870
template void Manager::GetPossibleResolutionTargets<PlayerTypes>(PlayerTypes, ResolutionTypes, TargetVector<PlayerTypes>&) const;

// Linux XP2 RVA 0x204ddc0
template void Manager::GetPossibleResolutionTargets<PolicyTypes>(PlayerTypes, ResolutionTypes, TargetVector<PolicyTypes>&) const;

// Linux XP2 RVA 0x204e070
template void Manager::GetPossibleResolutionTargets<ProjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<ProjectTypes>&) const;

// Linux XP2 RVA 0x204e630
template void Manager::GetPossibleResolutionTargets<ReligionTypes>(PlayerTypes, ResolutionTypes, TargetVector<ReligionTypes>&) const;

// Linux XP2 RVA 0x204ebf0
template void Manager::GetPossibleResolutionTargets<ResourceTypes>(PlayerTypes, ResolutionTypes, TargetVector<ResourceTypes>&) const;

// Linux XP2 RVA 0x204f1b0
template void Manager::GetPossibleResolutionTargets<YieldTypes>(PlayerTypes, ResolutionTypes, TargetVector<YieldTypes>&) const;

// Linux XP2 RVA 0x204f770
template void Manager::GetPossibleResolutionTargets<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitPromotionClassTypes>&) const;

// Linux XP2 RVA 0x204fe50
template void Manager::GetPossibleResolutionTargets<BuildingTypes>(PlayerTypes, ResolutionTypes, TargetVector<BuildingTypes>&) const;

// Linux XP2 RVA 0x2050310
template void Manager::GetPossibleResolutionTargets<GovernorTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernorTypes>&) const;

// Linux XP2 RVA 0x20508d0
template void Manager::GetPossibleResolutionTargets<UnitOperationTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitOperationTypes>&) const;

// Linux XP2 RVA 0x204b950
template bool Manager::SubmitResolutionDecision<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x204bff0
template bool Manager::SubmitResolutionDecision<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x204c580
template bool Manager::SubmitResolutionDecision<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x204c830
template bool Manager::SubmitResolutionDecision<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x204cdf0
template bool Manager::SubmitResolutionDecision<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x204d3b0
template bool Manager::SubmitResolutionDecision<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x204d940
template bool Manager::SubmitResolutionDecision<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x204de90
template bool Manager::SubmitResolutionDecision<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x204e140
template bool Manager::SubmitResolutionDecision<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x204e700
template bool Manager::SubmitResolutionDecision<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x204ecc0
template bool Manager::SubmitResolutionDecision<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x204f280
template bool Manager::SubmitResolutionDecision<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x204f840
template bool Manager::SubmitResolutionDecision<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x204fef0
template bool Manager::SubmitResolutionDecision<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x20503e0
template bool Manager::SubmitResolutionDecision<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x20509a0
template bool Manager::SubmitResolutionDecision<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2038f50
template bool Manager::SubmitResolutionDecisionFromUi<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x20390c0
template bool Manager::SubmitResolutionDecisionFromUi<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x2039230
template bool Manager::SubmitResolutionDecisionFromUi<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x20393a0
template bool Manager::SubmitResolutionDecisionFromUi<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x2039510
template bool Manager::SubmitResolutionDecisionFromUi<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x2039670
template bool Manager::SubmitResolutionDecisionFromUi<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x20397e0
template bool Manager::SubmitResolutionDecisionFromUi<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x2039950
template bool Manager::SubmitResolutionDecisionFromUi<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x2039ac0
template bool Manager::SubmitResolutionDecisionFromUi<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x2039c30
template bool Manager::SubmitResolutionDecisionFromUi<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x2039da0
template bool Manager::SubmitResolutionDecisionFromUi<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x2039f10
template bool Manager::SubmitResolutionDecisionFromUi<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x203a080
template bool Manager::SubmitResolutionDecisionFromUi<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x203a1f0
template bool Manager::SubmitResolutionDecisionFromUi<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x203a360
template bool Manager::SubmitResolutionDecisionFromUi<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x2050a90
template bool Manager::SubmitResolutionDecisionFromUi<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2c4db40
bool Manager::CanCallSpecialSession() const {
    (void)Game::Eras::Get().GetCurrentEra();
    const auto elapsed = static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - m_iLastSpecialSession.get();
    if (static_cast<int>(elapsed) <= Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS()
        && Game::GetInstance().GetCurrentGameTurn() != m_iLastSpecialSession.get()) return false;
    const int era = static_cast<int>(Game::Eras::Get().GetCurrentEra());
    return era >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA();
}

// Linux XP2 RVA 0x2c4e060
int Manager::GetTurnsUntilNextNormalSession() const {
    const int turnsBetweenSessions = Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions();
    const int lastSessionTurn = GetLastCongressTurn();
    if (lastSessionTurn == -1) {
        if (m_iEstablishedTurns.get() < turnsBetweenSessions)
            return turnsBetweenSessions - m_iEstablishedTurns.get();
        return 0;
    }
    int currentTurnsProgressed = Game::GetInstance().GetCurrentGameTurn() - lastSessionTurn;
    if (lastSessionTurn == Game::GetInstance().GetCurrentGameTurn())
        currentTurnsProgressed = turnsBetweenSessions;
    return std::max(0, turnsBetweenSessions - currentTurnsProgressed);
}

// Linux XP2 RVA 0x2c4e240
const bool Manager::IsInSession() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c4d370
bool Manager::GetResolutionsToDecideOn(ResolutionVector& output, PlayerTypes player) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION)) {
        for (const auto& entry : m_Resolutions.get())
            if (entry.GetWinningPlayer() == player) output.push_back(entry.GetResolutionType());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4d420
bool Manager::GetResolutionsToVoteOn(ResolutionVector& output, PlayerTypes) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4d4c0
bool Manager::GetActiveResolutions(ResolutionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4dec0
bool Manager::GetActiveDiscussions(DiscussionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Discussions.get()) {
        const auto* emergency = DiscussionToEmergency(entry);
        if (emergency && emergency->IsActive()) output.push_back(&entry);
    }
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(PlayerTypes sender, PlayerTypes receiver) const {
    for (const auto& entry : m_Discussions.get())
        if (entry.eProposingPlayer == sender && static_cast<int>(receiver) == entry.eTargetItem)
            return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4df90
const Resolution* Manager::FindResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    for (const auto& entry : m_Resolutions.get())
        if (entry.GetResolutionType() == id) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4e260
const Resolution* Manager::FindOldResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    if (id == ResolutionTypes::NO_RESOLUTION || !m_LastResolutionsOfTypes.get().IsValidIndex(static_cast<uint>(id))) return nullptr;
    return &m_LastResolutionsOfTypes.get()[static_cast<int>(id)];
}

// Linux XP2 RVA 0x2c4e000
const char* Manager::GetResolutionTypeString(ResolutionTypes type) const {
    return Resolution(Types::GetIndex(type)).GetResolutionTypeString();
}

// Linux XP2 RVA 0x2c4b400
const Emergency::Instance* Manager::DiscussionToEmergency(DiscussionTypes type, PlayerTypes receiver) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(type));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(receiver, emergency);
}

// Linux XP2 RVA 0x2c4c250
const Emergency::Instance* Manager::DiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ccc0
Emergency::Instance* Manager::EditDiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Edit().EditEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ad00
void Manager::StoreFavorEnteringCongress() {
    for (auto id : Context::Globals::GetPlayerManager().GetAliveMajorIDs())
        Player::Congress::Edit(id).StoreDiplomaticFavorEnteringCongress();
}

// Linux XP2 RVA 0x2c4a980
int Manager::CalculateSuzerainFavor(PlayerTypes id) const {
    const auto& player = Player::Congress::Edit(id);
    uint total = 0;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other->GetInfluence().GetSuzerain() != id) continue;
        uint percent = 100u + player.GetSuzerainFavorMultiplier();
        const auto bonus = other->GetMinorCivBonus();
        if (static_cast<int>(bonus) != -1) percent += player.GetSuzerainFavorByBonusType(bonus);
        total += static_cast<int>(percent * Context::Globals::GetParameters()->WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN()) / 100;
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2c4aa80
int Manager::CalculateGrievancesFavor(PlayerTypes id) const {
    uint balance = Context::Globals::GetParameters()->FAVOR_GRIEVANCES_START();
    for (const auto* other : Player::Manager::GetInstance().GetAliveMajors())
        if (other->GetID() != id) balance -= other->GetDiplomacy().GetGrievancesFromPlayer(id);
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_GRIEVANCES_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4ab50
int Manager::CalculateCO2Favor(PlayerTypes id) const {
    const uint average = Game::Climate::Manager::Get().GetLastTurnAverageCO2();
    const uint thisTurn = Game::Climate::Manager::Get().GetPlayerThisTurnCO2(id);
    const uint lastTurn = Game::Climate::Manager::Get().GetPlayerLastTurnCO2(id);
    const uint balance = average - thisTurn + lastTurn;
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_CO2_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_CO2_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_CO2_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4abd0
int Manager::CalculateOriginalCapitalFavor(PlayerTypes id) const {
    const uint penalty = Context::Globals::GetParameters()->FAVOR_PER_OWNED_ORIGINAL_CAPITAL();
    uint count = 0;
    const auto& player = Player::Manager::GetInstance().GetPlayer(id);
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->IsOriginalCapital() && city->GetOriginalOwner() != id &&
            Player::Manager::GetInstance().IsMajor(city->GetOriginalOwner())) ++count;
    }
    return static_cast<int>(count * penalty);
}

// Linux XP2 RVA 0x2c49df0
Manager::Manager()
    : m_syncArchive(*this, "WorldCongress", AutoVariable::GetSyncManager()),
      m_iAccumulateStartVotes("m_iAccumulateStartVotes", m_syncArchive, 0, false),
      m_iLastNormalSession("m_iLastNormalSession", m_syncArchive, -1, false),
      m_iLastSpecialSession("m_iLastSpecialSession", m_syncArchive, -1, false),
      m_iEstablishedTurns("m_iEstablishedTurns", m_syncArchive, 0, false),
      m_Resolutions("m_Resolutions", m_syncArchive),
      m_ResolutionsForInjection("m_ResolutionsForInjection", m_syncArchive),
      m_Discussions("m_Discussions", m_syncArchive),
      m_LastResolutionsOfTypes("m_LastResolutionsOfTypes", m_syncArchive) {
    // XP2 also registers World_Congress.csv through the host logging interface.
    Context::Globals::GetLogging()->SetLogFileName(
        0xab763662u, L"World_Congress.csv", 0,
        "Game Turn, Emergency Type, Action, Player, Target");
    Context::Globals::GetLogging()->SetTypeEnabled(0xab763662u, true);
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::WORLD_CONGRESS).GetBits());
}

// Linux XP2 RVA 0x2c4ad50
void Manager::RemoveEffects() {
    auto& modifiers = EditParent()->GetGameEffects()->GetModifierSystem();
    auto congress = GameEffects::MakeCongressObject();
    modifiers.ObjectDestroyed(congress);
}

// Linux XP2 RVA 0x2c4cbd0
void Manager::GetDiscussionsToApplyThisTurn(TargetVector<Discussion*>& output) {
    output.clear();
    for (auto& entry : m_Discussions.edit()) {
        const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
        if (!row || !row->GetEmergencyType()) continue;
        const auto type = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
        const auto* emergency = Emergency::Manager::Get().GetEmergency(
            static_cast<PlayerTypes>(entry.GetTarget()), type);
        if (emergency && !emergency->bExpired && emergency->iEndingTurn == -1)
            output.push_back(&entry);
    }
}

// Linux XP2 RVA 0x2c4c9b0
void Manager::RefundVotes(Resolution& resolution) {
    for (auto id : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (resolution.GetSelectedOption(id) != resolution.GetSelectedOption()) {
            auto& player = Player::Congress::Edit(id);
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost, FavorChangeReason::REFUND);
            continue;
        }
        auto& player = Player::Congress::Edit(id);
        if (!resolution.DidPlayerChooseWinningTarget(id)) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost / 2, FavorChangeReason::REFUND);
            continue;
        }
        const auto type = resolution.GetResolutionType();
        const int percent = player.GetResolutionEffectRefundPercent(type, resolution.GetSelectedOption());
        if (percent) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            const int product = static_cast<int>(static_cast<uint>(cost) * percent);
            player.ChangeDiplomaticFavor(product / 100, FavorChangeReason::REFUND);
        }
        Player::Manager::GetInstance().GetPlayer(id).EditStats().ChangeDiplomaticVictoryPointsBasedOnTooltip(
            "LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS", 1);
    }
}

// Linux XP2 RVA 0x2c4a600
void Manager::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x7237dec9)) {
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        return;
    }

    int currentTurn = GetParent()->GetCurrentGameTurn();
    EraTypes eGameEra = Game::Eras::Get().GetCurrentEra();
    auto& rPlayerManager = Player::Manager::GetInstance();
    AwardFavor();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    m_iAccumulateStartVotes += 1;
    m_iEstablishedTurns += 1;
    if (static_cast<int>(eGameEra) >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA() &&
        GetWorldCongressHasDiscussions()) {
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, false);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        if (log && log->IsEnabled()) log->Message("%d, WORLD CONGRESS, SPECIAL SESSION", currentTurn);
        return;
    }

    if (static_cast<int>(eGameEra) >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA() &&
        m_iAccumulateStartVotes.get() >= Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions()) {
        m_iAccumulateStartVotes = 0;
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, false);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        if (log && log->IsEnabled()) log->Message("%d, WORLD CONGRESS, CALLED TO SESSION", currentTurn);
        return;
    }

    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
}

// Linux XP2 RVA 0x2c4a830
void Manager::AwardFavor() {
    auto& rPlayerManager = Player::Manager::GetInstance();
    for (auto* pPlayer : rPlayerManager.GetAliveMajors()) {
        auto& playerCongress = Player::Congress::Edit(pPlayer->GetID());
        const int iFavorToAdd = playerCongress.GetDiplomaticFavorPerTurn(false).Value().AsInt();
        playerCongress.ChangeDiplomaticFavor(iFavorToAdd, static_cast<FavorChangeReason>(-1));
    }
}

// Linux XP2 RVA 0x2c4a900
const bool Manager::GetWorldCongressHasDiscussions() const {
    for (const auto& nDiscussion : m_Discussions.get()) {
        const Emergency::Instance* pEmergency = EditDiscussionToEmergency(nDiscussion);
        if (pEmergency && !pEmergency->bExpired && pEmergency->iEndingTurn == -1 &&
            pEmergency->eTarget != PlayerTypes::NO_PLAYER && nDiscussion.ePassed == -1)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4b1c0
bool Manager::GetDiscussionsToDecideOn(TargetVector<DiscussionTypes>& outputVec,
                                        TargetVector<PlayerTypes>& targetsVec,
                                        TargetVector<ProposalRestrictionReasons>& alreadySuggested,
                                        PlayerTypes choosingPlayer) const {
    bool canPropose = CanCallSpecialSession();
    bool haveAny = false;
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) return haveAny;
    const auto& playerManager = Player::Manager::GetInstance();
    for (const auto& pPlayer : playerManager.GetAliveMajors()) {
        if (pPlayer->GetDiplomacy().HasMet(choosingPlayer) || pPlayer->GetID() == choosingPlayer) {
            Discussion newDiscussion(pPlayer->GetID(), choosingPlayer);
            FindDiscussionOptions(choosingPlayer, pPlayer->GetID(), newDiscussion.vPossibleDiscussions);
            for (auto iDiscussion : newDiscussion.vPossibleDiscussions) {
                const bool existing = FindDiscussion(choosingPlayer, pPlayer->GetID()) != nullptr;
                outputVec.push_back(iDiscussion);
                targetsVec.push_back(pPlayer->GetID());
                if (!canPropose) {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(0x4adc9496));
                } else if (existing) {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(0xbfae978c));
                } else {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(-1));
                    haveAny = true;
                }
            }
        }
    }
    return haveAny;
}

// Linux XP2 RVA 0x2c4d010
bool Manager::SubmitResolutionVotes(PlayerTypes votingPlayer, ResolutionTypes votedOption, int numVotes) {
    const auto resolutionID = Types::GetIndex(votedOption);
    auto* actualOption = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(),
        // Linux XP2 RVA 0x2c4e840
        [resolutionID](const Resolution& entry) { return entry.GetResolutionType() == resolutionID; });
    if (actualOption == m_Resolutions.get().end()) return false;
    auto& pPlayerManager = Player::Manager::GetInstance();
    if (!Player::Manager::HasInstance() || !actualOption) return false;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    if (!pPlayerManager.EditValidPlayer(votingPlayer)) return false;
    auto& ourPlayerCongress = Player::Congress::Edit(votingPlayer);
    const uint maxVotes = static_cast<uint>(Rules::Economic::Get().GetMaxVoteswithFavor(ourPlayerCongress.GetDiplomaticFavor()));
    const uint absVotes = static_cast<uint>(numVotes < 0 ? -numVotes : numVotes);
    const uint ourVotes = eastl::min(maxVotes, absVotes);
    const int finalVotes = numVotes < 0 ? -static_cast<int>(ourVotes) : static_cast<int>(ourVotes);
    if (!actualOption->IsVotingAllowed() || !actualOption->SetPlayerVotes(votingPlayer, finalVotes)) return false;
    ourPlayerCongress.ChangeDiplomaticFavor(-Rules::Economic::Get().GetFavorCostOfVotes(static_cast<int>(ourVotes)),
        static_cast<FavorChangeReason>(1));
    actualOption->LogVotes(log, votingPlayer, finalVotes);
    return true;
}

// Linux XP2 RVA 0x2c4d1b0
bool Manager::SubmitVotes(PlayerTypes votingPlayer, const Policy& rvotedOption, int numVotes) {
    Policy* pVotedOption = EditPolicy(rvotedOption);
    if (!pVotedOption) return false;
    auto& pPlayerManager = Player::Manager::GetInstance();
    if (Player::Manager::HasInstance()) {
        Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
        if (!pPlayerManager.EditValidPlayer(votingPlayer)) return false;
        auto& ourPlayerCongress = Player::Congress::Edit(votingPlayer);
        uint maxVotes = static_cast<uint>(
            Rules::Economic::Get().GetMaxVoteswithFavor(ourPlayerCongress.GetDiplomaticFavor()));
        uint absVotes = static_cast<uint>(numVotes < 0 ? -numVotes : numVotes);
        uint ourVotes = static_cast<uint>(eastl::min<int>(
            static_cast<int>(maxVotes), static_cast<int>(absVotes)));
        int finalVotes = static_cast<int>(ourVotes);
        if (numVotes < 0) finalVotes = -static_cast<int>(ourVotes);
        if (!pVotedOption->IsVotingAllowed() || !pVotedOption->SetPlayerVotes(votingPlayer, finalVotes)) return false;
        ourPlayerCongress.ChangeDiplomaticFavor(-Rules::Economic::Get().GetFavorCostOfVotes(ourVotes),
            static_cast<FavorChangeReason>(2));
        pVotedOption->LogVotes(log, votingPlayer, finalVotes);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4d2f0
Policy* Manager::EditPolicy(const Policy& PolicyToEdit) {
    if (PolicyToEdit.GetPolicyType() == CongressPolicyTypes::DISCUSSION) {
        const auto* pDiscussion = static_cast<const Discussion*>(&PolicyToEdit);
        if (pDiscussion < m_Discussions.get().begin() || pDiscussion >= m_Discussions.get().end()) return nullptr;
        const std::ptrdiff_t index = pDiscussion - m_Discussions.get().begin();
        return &m_Discussions.edit()[static_cast<size_t>(index)];
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c4d580
template<>
void Manager::GetPossibleResolutionTargets<String::Basic>(
    PlayerTypes player, ResolutionTypes type, TargetVector<String::Basic>& output) const {
    type = Types::GetIndex(type);
    const Resolution* it = std::find_if(m_Resolutions.get().begin(), m_Resolutions.get().end(),
        // Linux XP2 RVA 0x2c4e860
        [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.get().end() && it) it->GetResolutionTargets(player, output);
}

// Linux XP2 RVA 0x2c4d630
template<>
void Manager::GetPossibleResolutionTargetsForUI<String::Basic>(
    PlayerTypes player, ResolutionTypes type, TargetVector<String::Basic>& output) const {
    type = Types::GetIndex(type);
    const Resolution* it = std::find_if(m_Resolutions.get().begin(), m_Resolutions.get().end(),
        // Linux XP2 RVA 0x2c4e880
        [type](const Resolution& entry) { return entry.GetResolutionType() == type; });
    if (it != m_Resolutions.get().end() && it) it->GetResolutionTargetsForUI(player, output);
}

// Linux XP2 RVA 0x2c4d6e0
void Manager::FindDiscussionOptions(PlayerTypes sendingPlayer, PlayerTypes targetPlayer,
                                    TargetVector<DiscussionTypes>& outputDiscussions) const {
    const auto& definitions = Definitions::GetDiscussionDefinitions();
    for (const auto& kDiscussion : definitions) {
        if (!kDiscussion->GetEmergencyType()) continue;
        auto* pEmergency = Emergency::Manager::Edit().EditEmergency(
            targetPlayer, Types::GetIndex(static_cast<EmergencyTypes>(kDiscussion->GetEmergencyTypeHash())));
        if (!pEmergency) continue;
        if (pEmergency->iEndingTurn == -1) {
            if (Emergency::Manager::Get().ConfirmEmergency(pEmergency, false) != -1) {
                pEmergency->bComplete = true;
                pEmergency->iEndingTurn = pEmergency->iStartingTurn;
                continue;
            }
        }
        if (!pEmergency->ContainsPlayerID(sendingPlayer) || pEmergency->GetTarget() == PlayerTypes::NO_PLAYER ||
            pEmergency->iEndingTurn != -1) continue;
        const auto* emergencyXP2Def = Definitions::GetEmergencyAlliance_XP2Definitions().Find(kDiscussion->GetEmergencyTypeHash());
        if (!emergencyXP2Def) continue;
        if (emergencyXP2Def->IsHostile() && sendingPlayer != targetPlayer) {
            outputDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        } else if (!emergencyXP2Def->IsHostile() && sendingPlayer == targetPlayer) {
            outputDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        }
    }
}

// Linux XP2 RVA 0x2c4d880
void Manager::FilterDiscussionOptions() {
    TargetVector<DiscussionTypes> outputVector;
    for (auto& nDiscussion : m_Discussions.edit()) {
        outputVector.resize(nDiscussion.vPossibleDiscussions.size());
        outputVector = nDiscussion.vPossibleDiscussions;
        nDiscussion.vPossibleDiscussions.clear();
        nDiscussion.vPossibleDiscussions.reserve(outputVector.size());
        for (auto eDisc : outputVector) {
            if (static_cast<int>(eDisc) < static_cast<int>(Definitions::GetDiscussionDefinitions().GetCount()))
                (void)Definitions::GetDiscussionDefinitions().At(static_cast<uint>(eDisc));
            else
                (void)Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(eDisc));
            nDiscussion.vPossibleDiscussions.push_back(eDisc);
        }
        nDiscussion.vPossibleDiscussions = TargetVector<DiscussionTypes>(nDiscussion.vPossibleDiscussions);
    }
}

// Linux XP2 RVA 0x2c4da20
bool Manager::SubmitDiscussionDecision(PlayerTypes eSubmitted, PlayerTypes eTarget, DiscussionTypes chosenType) {
    if (CanCallSpecialSession()) {
        const auto* pDefinition = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(chosenType));
        if (!pDefinition) return false;
        Discussion newDiscussion(eTarget, eSubmitted);
        newDiscussion.vPossibleDiscussions.clear();
        newDiscussion.vPossibleDiscussions.push_back(
            static_cast<DiscussionTypes>(pDefinition->GetCollectionIndex()));
        newDiscussion.eDiscussionPoint = static_cast<DiscussionTypes>(pDefinition->GetCollectionIndex());
        m_Discussions.edit().push_back(newDiscussion);
        auto& playerCongress = Player::Congress::Edit(eSubmitted);
        playerCongress.ChangeDiplomaticFavor(-std::min(playerCongress.GetDiplomaticFavor(),
            Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY()),
                                             static_cast<FavorChangeReason>(2));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4e0e0
void Manager::GetItemsFromLastSession(DiscussionVector& outputDiscussions, ResolutionVector& outputResolutions) const {
    outputDiscussions.clear();
    outputResolutions.clear();
    if (m_iLastNormalSession.get() > m_iLastSpecialSession.get() && m_iLastNormalSession.get() != -1) {
        for (const auto& reso : m_Resolutions.get()) outputResolutions.push_back(reso.GetResolutionType());
        for (const auto& disc : m_Discussions.get())
            if (disc.iActivatedTurn >= m_iLastNormalSession.get()) outputDiscussions.push_back(&disc);
    } else if (m_iLastSpecialSession.get() > m_iLastNormalSession.get() && m_iLastSpecialSession.get() != -1) {
        for (const auto& disc : m_Discussions.get())
            if (disc.iActivatedTurn >= m_iLastSpecialSession.get()) outputDiscussions.push_back(&disc);
    }
}

// Linux XP2 RVA 0x2c4adb0
void Manager::OnPlayerTurnStarted(PlayerTypes pP) {
    if (!Phase::Processor::IsTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        TargetVector<DiscussionTypes> outputVec;
        TargetVector<PlayerTypes> targetsVec;
        TargetVector<ProposalRestrictionReasons> alreadySuggested;
        bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
        bool didpropose = false;
        if (bAnythingToPropose) {
            Reporting::Event::Send(0xfdc05d8b, static_cast<int>(pP));
            Reporting::Notification::Send(pP, 0x35600c64);
            didpropose = true;
        }
        if (!didpropose) {
            Reporting::Notification::Send(pP, 0x7179594d);
        }
    } else {
        if ((Game::GetInstance().GetCurrentGameTurn() - m_iLastSpecialSession.get()) - Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS() == 1) {
            TargetVector<DiscussionTypes> outputVec;
            TargetVector<PlayerTypes> targetsVec;
            TargetVector<ProposalRestrictionReasons> alreadySuggested;
            bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
            if (bAnythingToPropose) {
                Reporting::Event::Send(0x54e4377b, static_cast<int>(pP));
                Reporting::Notification::Send(pP, 0xe3fdab07);
            }
        } else {
            TargetVector<DiscussionTypes> outputVec;
            TargetVector<PlayerTypes> targetsVec;
            TargetVector<ProposalRestrictionReasons> alreadySuggested;
            bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
            if (bAnythingToPropose) {
                for (uint i = 0; i < alreadySuggested.size(); ++i) {
                    if (static_cast<int>(alreadySuggested[i]) != -1) continue;
                    const auto* pEmergency = DiscussionToEmergency(outputVec[i], targetsVec[i]);
                    if (pEmergency->GetStartingTurn() + 1 == Game::GetInstance().GetCurrentGameTurn() ||
                        pEmergency->GetStartingTurn() == Game::GetInstance().GetCurrentGameTurn()) {
                        Reporting::Event::Send(0x54e4377b, static_cast<int>(pP));
                        Reporting::Notification::Send(pP, 0x363b8805);
                    }
                }
            }
        }
    }

    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        Reporting::Event::Send(0xdabc2341, static_cast<int>(pP));
        Reporting::Notification::Send(pP, 0x3b627e38);
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        Reporting::Event::Send(0x43b572fb, static_cast<int>(pP));
        Reporting::Notification::Send(pP, 0x3b627e38);
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION)) {
        Reporting::Event::Send(0x34b2426d, static_cast<int>(pP));
    }
}

// Linux XP2 RVA 0x2c4c2c0
void Manager::FindDiscussionInjections() {
    Discussion newDiscussion(PlayerTypes::NO_PLAYER, PlayerTypes::NO_PLAYER);
    Utilities::WeightedVector<DiscussionTypes, 1> wvDiscussions;
    for (auto it_ = Definitions::GetDiscussionDefinitions().begin(), e_ = Definitions::GetDiscussionDefinitions().end(); it_ != e_; ++it_) {
        const auto& kDiscussion = *it_;
        if (!kDiscussion->GetEmergencyType()) continue;
        const Emergency::Instance* pEmergency = Emergency::Manager::Get().GetEmergency(
            PlayerTypes::NO_PLAYER, Types::GetIndex(static_cast<EmergencyTypes>(kDiscussion->GetEmergencyTypeHash())));
        if (pEmergency && pEmergency->GetTarget() == PlayerTypes::NO_PLAYER && pEmergency->iEndingTurn == -1) {
            wvDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()), 1);
            newDiscussion.vPossibleDiscussions.push_back(
                static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        }
    }
    if (newDiscussion.vPossibleDiscussions.size() != 0) {
        auto random = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        const auto chosen = wvDiscussions.RemoveAtRandom(&random, "World Congress Resolutions");
        newDiscussion.eDiscussionPoint = chosen;
        m_Discussions.edit().push_back(newDiscussion);
    }
}

// Linux XP2 RVA 0x2c4c4d0
void Manager::OnPhaseEnded() {
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        RemoveEffects();
        for (auto& resolution : m_Resolutions.edit()) resolution.CalculateWinningPlayer();
        for (auto& rRes : m_Resolutions.edit()) {
            EditParent()->GetSignals().OnWorldCongressResolutionApply.Dispatch(*this, rRes, rRes.GetWinningPlayer());
            ApplyResolution(rRes);
            RefundVotes(rRes);
        }
        TargetVector<Discussion*> discussionsToApply;
        GetDiscussionsToApplyThisTurn(discussionsToApply);
        for (auto* thisDiscussion : discussionsToApply) {
            Emergency::Instance* pEmergency = EditDiscussionToEmergency(*thisDiscussion);
            if (pEmergency && pEmergency->GetTarget() == PlayerTypes::NO_PLAYER) {
                for (const PlayerTypes* ePlayer = pEmergency->GetMemberPlayers();
                     ePlayer != pEmergency->GetMemberPlayersEnd(); ++ePlayer) {
                    if (thisDiscussion->iPlayerVotes[static_cast<int>(*ePlayer)] == 0)
                        thisDiscussion->iPlayerVotes[static_cast<int>(*ePlayer)] = -1;
                }
                ApplyDiscussion(*thisDiscussion);
                RefundVotes(*thisDiscussion);
            }
        }
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        TargetVector<Discussion*> discussionsToApply;
        GetDiscussionsToApplyThisTurn(discussionsToApply);
        for (auto* thisDiscussion : discussionsToApply) {
            ApplyDiscussion(*thisDiscussion);
            RefundVotes(*thisDiscussion);
        }
    }
}

// Linux XP2 RVA 0x2c4c750
void Manager::ApplyResolution(Resolution& resolution) {
    GameEffects::ArgumentList v_Args;
    auto&& v_ = EditParent();
    GameEffects::Instance* pGameEffects = v_->GetGameEffects();
    GameEffects::ModifierSystem& modifierSystem = pGameEffects->GetModifierSystem();
    auto congressObject = GameEffects::MakeCongressObject();
    v_Args.emplace_back(resolution.GetResolutionTypeString(), resolution.GetTargetTypeString().c_str());
    const auto& effects = Definitions::GetResolutionDefinitions().At(
        static_cast<uint>(resolution.GetResolutionType()))->GetEffects();
    for (const auto& effect : effects) {
        if (resolution.GetSelectedOption() == effect->GetWhichEffect())
            modifierSystem.AttachModifier(congressObject, effect->GetModifierId(), v_Args, true);
    }
}

// Linux XP2 RVA 0x2c4cd30
void Manager::ApplyDiscussion(Discussion& pPolicy) {
    pPolicy.iActivatedTurn = GetParent()->GetCurrentGameTurn();
    int iTotalVotes = 0;
    for (uint i = 0; i < pPolicy.iPlayerVotes.size(); ++i) iTotalVotes += pPolicy.iPlayerVotes[i];
    int iMemberVotes = 0;
    const Emergency::Instance* pEmergency = DiscussionToEmergency(pPolicy);
    if (pEmergency) {
        for (const PlayerTypes* eMember = pEmergency->GetMemberPlayers();
             eMember != pEmergency->GetMemberPlayersEnd(); ++eMember)
            iMemberVotes += std::max(0, pPolicy.iPlayerVotes[static_cast<int>(*eMember)]);
    }
    if (iTotalVotes <= 0 || iMemberVotes == 0) {
        pPolicy.ePassed = 0;
        Emergency::Instance* pEditableEmergency = EditDiscussionToEmergency(pPolicy);
        if (pEditableEmergency) {
            pEditableEmergency->bComplete = true;
            pEditableEmergency->iEndingTurn = pEditableEmergency->iStartingTurn;
        }
        return;
    }

    pPolicy.ePassed = 1;
    Emergency::Instance* pEditableEmergency = EditDiscussionToEmergency(pPolicy);
    if (!pEditableEmergency) return;
    for (uint i = 0; i < pPolicy.iPlayerVotes.size(); ++i) {
        if (pPolicy.iPlayerVotes[i] > 0) continue;
        Emergency::Manager::Edit().RejectEmergency(static_cast<PlayerTypes>(i),
            static_cast<PlayerTypes>(pPolicy.GetTarget()), pEmergency->GetType());
    }
    const auto* const& pEmDef =
        Definitions::GetEmergencyAllianceDefinitions().At(static_cast<uint>(pEmergency->GetType()));
    if (pEmDef) {
        pEditableEmergency->iStartingTurn = GetParent()->GetCurrentGameTurn();
        pEditableEmergency->iEndingTurn = GetParent()->GetCurrentGameTurn() +
            Rules::Economic::Get().AdjustForGameSpeed(
                pEmDef->GetDuration(), static_cast<GameSpeed_ScalingTypes>(0xafc894aa)) + 1;
    }
}

// Linux XP2 RVA 0x2c4cf40
void Manager::RefundVotes(Discussion& pPolicy) {
    auto& pPlayerManager = Player::Manager::GetInstance();
    for (auto ePlayer : pPlayerManager.GetAliveMajorIDs()) {
        if ((pPolicy.ePassed && pPolicy.GetPlayerVotes(ePlayer) > 0) ||
            (!pPolicy.ePassed && pPolicy.GetPlayerVotes(ePlayer) < 0)) continue;
        Player::Congress::Edit(ePlayer).ChangeDiplomaticFavor(
            Rules::Economic::Get().GetFavorCostOfVotes(pPolicy.GetPlayerVotes(ePlayer)), FavorChangeReason::REFUND);
    }
}

// Linux XP2 RVA 0x2c4dc20
bool Manager::GetDiscussionsToVoteOn(DiscussionVector& outputVec,
                                     TargetVector<VotingRestrictionReasons>& eVotingRestrictions,
                                     PlayerTypes choosingPlayer) const {
    outputVec.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        for (const auto& disc : m_Discussions.get()) {
            const Emergency::Instance* pEmergency = DiscussionToEmergency(disc);
            if (!pEmergency || pEmergency->bExpired || pEmergency->GetEndingTurn() != -1 ||
                pEmergency->eTarget != PlayerTypes::NO_PLAYER) continue;
            outputVec.push_back(&disc);
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x16032d43));
        }
        return true;
    }
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        const Player::Instance& cPlayer = Player::Manager::GetInstance().GetPlayer(choosingPlayer);
        for (const auto& disc : m_Discussions.get()) {
            const Emergency::Instance* pEmergency = DiscussionToEmergency(disc);
            if (!pEmergency || pEmergency->bExpired || pEmergency->GetEndingTurn() != -1 ||
                pEmergency->eTarget == PlayerTypes::NO_PLAYER) continue;
            const uint emergencyHash = Definitions::GetEmergencyAllianceDefinitions().At(
                static_cast<uint>(pEmergency->GetType()))->GetTypeHash();
            const auto* pEmergencyXP2Definition = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
                emergencyHash);
            if (!pEmergencyXP2Definition) continue;
            if (!cPlayer.GetDiplomacy().HasMet(pEmergency->GetTarget()) &&
                pEmergency->GetTarget() != choosingPlayer)
                eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x132c85af));
            else if (pEmergencyXP2Definition->IsHostile() && choosingPlayer == pEmergency->eTarget)
                eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0xe828215b));
            else if (!pEmergency->ContainsPlayerID(choosingPlayer))
                eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x3b9d34a2));
            else if (!pEmergencyXP2Definition->IsHostile() && choosingPlayer == pEmergency->eTarget)
                eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x40aeebb6));
            else
                eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x16032d43));
            outputVec.push_back(&disc);
        }
        return true;
    }
    return false;
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c068ac
uint Manager::ms_uiComponentID;

} // namespace GameCore::Congress

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Congress {
Manager::~Manager() = default;
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"

#include <algorithm>

// Linux XP2 RVA 0x2c4fef0
bool GameCore::Congress::Policy::IsVotingAllowed() const { return false; }

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e310
bool Policy::HasPlayerInteractedWith(PlayerTypes player) const {
    if (IsVotingAllowed()) {
        const int index = static_cast<int>(player);
        if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return false;
        return iPlayerVotes[index] != 0;
    }
    return true;
}

// Linux XP2 RVA 0x2c4e360
bool Policy::IsNew() const {
    return iActivatedTurn == static_cast<int>(static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - 1);
}

// Linux XP2 RVA 0x2c4e380
bool Policy::SetPlayerVotes(PlayerTypes voter, int votes) {
    const int index = static_cast<int>(voter);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return false;
    iPlayerVotes[index] = votes;
    return true;
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c49c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Resolution & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Congress Resolution");
    return saveTo;
}

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4a520
Game::Instance* Manager::EditParent() { return static_cast<Game::Instance*>(m_pkParent); }

// Linux XP2 RVA 0x2c4a5f0
const Game::Instance* Manager::GetParent() const { return static_cast<const Game::Instance*>(m_pkParent); }

// Linux XP2 RVA 0x2c4c480
void Manager::FindResolutionOptions() {
    for (auto& entry : m_Resolutions.edit()) entry.FindResolutionOptions();
}

// Linux XP2 RVA 0x2c4e480
bool Discussion::IsDiscussionAvailable(DiscussionTypes type) const {
    return std::find(vPossibleDiscussions.begin(), vPossibleDiscussions.end(), type) != vPossibleDiscussions.end();
}

} // namespace GameCore::Congress
