#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civics/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civilizations/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Governments/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Religions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Techs/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Yield_Shared.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a00
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x83626bbf) return true;
    return false;
}

// Linux XP2 RVA 0x2bf5a20
bool Instance::IsFinalKindOf(uint type) const { return type == 0x83626bbf; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf5970
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Yield.cpp"),
            61, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf59f0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf5a60
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf5a80
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf5aa0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf5ad0
int Instance::GetYield(const GameCore::Map::Plot::Instance * pkPlot,
                       GameCore::YieldTypes eYield,
                       GameCore::PlayerTypes eObservingPlayer,
                       bool natureOnly) {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) {
        pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    }

    int iYield = 0;
    const GameCore::PlayerTypes eOwner = pkPlot->GetCityAttributes().GetPlayer();
    GameCore::PlayerTypes ePlayer = eObservingPlayer;
    if (eOwner != GameCore::PlayerTypes::NO_PLAYER) {
        ePlayer = eOwner;
    }
    if (pkPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) {
        return 0;
    }
    if (pkPlot->IsImpassable()) {
        if (pkPlot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) {
            return 0;
        }
        const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
        if (!kPlayer.GetTerrainWorkImpassable(pkPlot->GetTerrainType())) {
            return 0;
        }
    }

    if (!pkPlot->IsCity() && pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
        if (natureOnly || !pkPlot->GetCityAttributes().IsDistrictComplete()) {
            return 0;
        }
        int iValue = 0;
        const GameCore::Definition::District * pkDistrictRef =
            GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkPlot->GetCityAttributes().GetDistrictType()));
        if (!pkDistrictRef) {
            return iValue;
        }
        const GameCore::Definition::District_CitizenYieldChangeReferenceCollection & kDistrictCitizenYieldChanges =
            pkDistrictRef->GetCitizenYieldChangesReference();
        for (const GameCore::Definition::District_CitizenYieldChange * const & yieldChange : kDistrictCitizenYieldChanges) {
            if (yieldChange) {
                const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType(yieldChange->GetYieldTypeHash());
                if (eLoopYield == eYield) {
                    iValue += yieldChange->GetYieldChange();
                }
            }
        }

        const GameCore::Player::CityID kOwningCity = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const pkOwningCity = GameCore::City::CManager::GetCity(kOwningCity);
        if (pkOwningCity) {
            ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::DefaultInline<GameCore::BuildingTypes, 3, 1, 0> > kPlotBuildings;
            const GameCore::City::Buildings & kBuildings = pkOwningCity->GetBuildings();
            kBuildings.GetBuildingsAtLocation(pkPlot->GetIndex(), kPlotBuildings);
            for (GameCore::BuildingTypes ePlotBuilding : kPlotBuildings) {
                const GameCore::Definition::Building * pkBuildingRef =
                    GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(ePlotBuilding));
                const GameCore::Definition::Building_CitizenYieldChangeReferenceCollection & kBuildingCitizenYieldChanges =
                    pkBuildingRef->GetCitizenYieldChangesReference();
                for (const GameCore::Definition::Building_CitizenYieldChange * const & yieldChange : kBuildingCitizenYieldChanges) {
                    if (yieldChange) {
                        const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType(yieldChange->GetYieldTypeHash());
                        if (eLoopYield == eYield) {
                            iValue += yieldChange->GetYieldChange();
                        }
                    }
                }
            }
        }
        return iValue;
    }

    if (pkPlot->GetTerrainType() != GameCore::TerrainTypes::NO_TERRAIN) {
        const GameCore::Definition::Terrain * pkTerrainDef =
            GameCore::Definitions::GetTerrainDefinitions().At(static_cast<uint>(pkPlot->GetTerrainType()));
        const GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & kTerrainYieldChanges =
            GameCore::Definitions::GetTerrain_YieldChangeDefinitions();
        for (auto it = kTerrainYieldChanges.begin(); it != kTerrainYieldChanges.end(); ++it) {
            if (pkTerrainDef->GetTerrainTypeHash() != (*it)->GetTerrainTypeHash()) {
                continue;
            }
            const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType((*it)->GetYieldTypeHash());
            if (eLoopYield != eYield) {
                continue;
            }
            int iMultiplier = 1;
            for (int iI = 0; iI < 6; ++iI) {
                const GameCore::Map::Plot::Instance * pAdjacentPlot =
                    kMap.GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI));
                if (pAdjacentPlot && pAdjacentPlot->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
                    const GameCore::Definition::Feature * const & kFeature =
                        GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(pAdjacentPlot->GetFeatureType()));
                    if (kFeature->IsDoubleAdjacentTerrainYield()) {
                        iMultiplier = 2;
                    }
                }
            }
            iYield = (*it)->GetYieldChange() * iMultiplier;
            break;
        }
    }

    if (pkPlot->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
        const GameCore::Definition::Feature * pkFeatureDef =
            GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(pkPlot->GetFeatureType()));
        const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & kFeatureYieldChanges =
            GameCore::Definitions::GetFeature_YieldChangeDefinitions();
        if (pkFeatureDef->IsNaturalWonder()) {
            iYield = 0;
        }
        for (auto featIt = kFeatureYieldChanges.begin(); featIt != kFeatureYieldChanges.end(); ++featIt) {
            if (pkFeatureDef->GetFeatureTypeHash() != (*featIt)->GetFeatureTypeHash()) {
                continue;
            }
            const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType((*featIt)->GetYieldTypeHash());
            if (eLoopYield == eYield) {
                iYield += (*featIt)->GetYieldChange();
                break;
            }
        }
    }
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    iYield += kFeatureManager.GetPlotYield(pkPlot->GetIndex(), eYield);

    const GameCore::ResourceTypes eResource = GameCore::Map::Resource::Manager::GetVisibleResource(ePlayer, pkPlot->GetResourceType());
    if (eResource != GameCore::ResourceTypes::NO_RESOURCE) {
        const GameCore::Definition::Resource * pkResourceDef = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
        const GameCore::Definition::Resource_YieldChangeReferenceCollection & kResourceYieldChanges =
            pkResourceDef->GetYieldChangeCollection();
        for (const GameCore::Definition::Resource_YieldChange * const & resourceYield : kResourceYieldChanges) {
            if (!resourceYield) {
                continue;
            }
            const GameCore::Definition::Yield * pYield = resourceYield->GetYieldReference();
            if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(eYield)) {
                iYield += resourceYield->GetYieldChange();
                break;
            }
        }
    }

    if (!natureOnly && pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT &&
        !pkPlot->IsImprovementPillaged()) {
        const GameCore::Definition::Improvement * pkImprovementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
        const GameCore::Definition::Improvement_YieldChangeReferenceCollection & kImprovementYieldChanges =
            pkImprovementDef->GetYieldChanges();
        for (const GameCore::Definition::Improvement_YieldChange * const & improvementYield : kImprovementYieldChanges) {
            const GameCore::Definition::Yield * pYield = improvementYield->GetYieldReference();
            if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(eYield)) {
                iYield += kMap.GetImprovementYields().GetYieldFrom(
                    pkPlot->GetImprovementType(), eYield, pkPlot, nullptr);
                break;
            }
        }
        const GameCore::YieldTypes eYieldFromAppeal =
            GameCore::Definition::Utility::NameToYieldType(pkImprovementDef->GetYieldFromAppealHash());
        const int iPercent = pkImprovementDef->GetYieldFromAppealPercent();
        if (eYieldFromAppeal == eYield) {
            FixedPointT<8> xYield(pkPlot->GetAppeal() * iPercent / 100);
            iYield += xYield.AsInt();
        }
        const GameCore::Definition::Yield * pYieldDef = GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield));
        const GameCore::Map::Improvement::Instance & rImprovement = pkPlot->GetImprovement();
        if (rImprovement.IsValid() && pYieldDef) {
            const Data::TypedVariant * pYieldsMap = rImprovement.GetProperties().FindVariant(0x877b95f0);
            if (pYieldsMap) {
                const Data::TypedVariantMap * pYieldsThing = *pYieldsMap;
                if (pYieldsThing) {
                    const Data::TypedVariant * pkValue = pYieldsThing->FindVariant(pYieldDef->GetYieldTypeHash());
                    if (pkValue) {
                        iYield += static_cast<int>(*pkValue);
                    }
                }
            }
        }
    }
    if (!natureOnly) {
        if (pkPlot->IsCity()) {
            if (eYield == GameCore::YIELD_FOOD) {
                const int iMinimum = GameCore::Context::Globals::GetParameters()->YIELD_FOOD_CITY_TERRAIN_REPLACE();
                if (iYield < iMinimum) {
                    iYield = iMinimum;
                }
            } else if (eYield == GameCore::YIELD_PRODUCTION) {
                const int iMinimum = GameCore::Context::Globals::GetParameters()->YIELD_PRODUCTION_CITY_TERRAIN_REPLACE();
                if (iYield < iMinimum) {
                    iYield = iMinimum;
                }
            }
        }
        const GameCore::Map::CityPlots & cityPlots = kMap.GetCityPlots();
        const GameEffects::PlotYieldData * plotYieldData = cityPlots.GetPlotYieldData(pkPlot->GetIndex());
        if (plotYieldData) {
            iYield += plotYieldData->GetPlotYield(eYield);
        }
    }

    for (int dir = 0; dir < 6; ++dir) {
        const GameCore::Map::Plot::Instance * neighbor =
            kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(dir));
        if (!neighbor) {
            continue;
        }
        const GameCore::FeatureTypes eNeighborFeature = neighbor->GetFeatureType();
        if (eNeighborFeature != GameCore::FeatureTypes::NO_FEATURE) {
            const GameCore::Definition::Feature * pkNeighborFeatureDef =
                GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(eNeighborFeature));
            const GameCore::Definition::Feature_AdjacentYieldReferenceCollection & kAdjacentFeatureYield =
                pkNeighborFeatureDef->GetAdjacentYields();
            for (const GameCore::Definition::Feature_AdjacentYield * const & featureYield : kAdjacentFeatureYield) {
                const GameCore::Definition::Yield * pYield = featureYield->GetYieldReference();
                if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(eYield)) {
                    const int iChange = featureYield->GetYieldChange();
                    iYield += iChange;
                }
            }
        }

        const GameCore::Definition::District * pDistrictDef =
            GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(neighbor->GetCityAttributes().GetDistrictType()));
        if (pDistrictDef && !natureOnly) {
            const GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection & kAdjacent_AppealYieldChanges =
                pDistrictDef->GetAdjacencyAppealYieldChanges();
            const GameCore::City::Instance * const pkOwningCity =
                GameCore::City::CManager::GetCity(neighbor->GetCityAttributes().GetOwningCity());
            if (pkOwningCity && pkOwningCity->GetOwner() == pkPlot->GetOwner()) {
                for (const GameCore::Definition::Adjacent_AppealYieldChange * appealYield : kAdjacent_AppealYieldChanges) {
                    const GameCore::Definition::Yield * pYield = appealYield->GetYieldReference();
                    if (!pYield || pYield->GetCollectionIndex() != static_cast<uint>(eYield)) {
                        continue;
                    }
                    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT
                        && appealYield->IsUnimproved()) {
                        continue;
                    }
                    const GameCore::Definition::Building * pReqBuilding =
                        GameCore::Definitions::GetBuildingDefinitions().Find(appealYield->GetBuildingTypeHash());
                    if (pReqBuilding) {
                        if (pkOwningCity->GetBuildings().GetBuildingLocation(
                                static_cast<GameCore::BuildingTypes>(pReqBuilding->GetCollectionIndex()))
                                != neighbor->GetIndex()
                            || pkOwningCity->GetBuildings().IsPillaged(
                                static_cast<GameCore::BuildingTypes>(pReqBuilding->GetCollectionIndex()))) {
                            continue;
                        }
                    }
                    const int iAppeal = pkPlot->GetAppeal();
                    if (iAppeal >= appealYield->GetMinimumValue()
                        && iAppeal <= appealYield->GetMaximumValue()) {
                        iYield += appealYield->GetYieldChange();
                    }
                }
            }
        }
    }

    if (!natureOnly) {
        if (GameCore::Player::Manager::Get().IsValid(ePlayer) &&
            pkPlot->GetResourceType() != GameCore::ResourceTypes::NO_RESOURCE) {
            const GameCore::Player::Instance * pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(ePlayer);
            if (pkPlayer) {
                iYield += pkPlayer->GetGreatPeoplePoints().CalculateYieldChangePerEarnedGreatPersonClassOnResource(
                    eYield, pkPlot->GetResourceType());
            }
        }

        if (pkPlot->GetCityAttributes().GetOwningCity() != GameCore::Player::ComponentID(nullptr)) {
            GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(kPlotCity);
            if (pCity) {
                if (pCity->GetYieldPerFlood(eYield) > 0) {
                    FixedPointT<8> xFloodValue(0);
                    const GameCore::Map::River::Manager & kRiverManager = GameCore::Map::River::Manager::Get();
                    const int iPlotIndex = pkPlot->GetIndex();
                    const GameCore::NamedRiverTypes eRiverType = kRiverManager.GetRiverForFloodplain(iPlotIndex);
                    const GameCore::Map::River::Instance * pkRiver = kRiverManager.GetRiver(eRiverType);
                    if (pkRiver) {
                        GameCore::Map::Feature::Manager::Edit();
                        const int iNumFloods = pkRiver->GetFloods(static_cast<GameCore::RandomEventSeverityTypes>(-1));
                        iYield += iNumFloods * pCity->GetYieldPerFlood(eYield);
                    }
                }

                const GameCore::TerrainTypes eCityTerrain = pkPlot->GetTerrainType();
                if (pCity->HasCityTerrainAdjacentImprovementModifier(eCityTerrain, eYield)) {
                    for (int dir = 0; dir < 6; ++dir) {
                        const GameCore::Map::Plot::Instance * neighbor =
                            kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(dir));
                        if (neighbor && neighbor->GetOwner() == pkPlot->GetOwner()) {
                            const GameCore::ImprovementTypes eImprovement = neighbor->GetImprovementType();
                            if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                                iYield += pCity->GetCityTerrainAdjacentImprovementModifier(eCityTerrain, eImprovement, eYield).AsInt();
                            }
                        }
                    }
                }

                if (pkPlot && pkPlot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                    const GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                    if (pCity->GetYieldPerTerrainClassCitiesImprovement(eYield, eImprovement) > 0) {
                        const GameCore::Player::Instance & kPlayer =
                            GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
                        const int iYieldPerTerrainClassCitiesImprovement =
                            pCity->GetYieldPerTerrainClassCitiesImprovement(eYield, eImprovement);
                        iYield += kPlayer.GetStats().GetNumDifferentTerrainTypesForCities()
                            * iYieldPerTerrainClassCitiesImprovement;
                    }
                }
            }
        }
    }

    const GameCore::Game::Climate::Manager & kClimateManager = GameCore::Game::Climate::Manager::Get();
    if (eYield == GameCore::YIELD_FOOD
        && kClimateManager.GetDroughtModel().GetActiveDroughtTypeAtPlot(pkPlot->GetIndex())
            != GameCore::RandomEventTypes::NO_RANDOM_EVENT) {
        bool bMitigated = false;
        const GameCore::PlayerTypes ePlotOwner = pkPlot->GetOwner();
        if (ePlotOwner != GameCore::PlayerTypes::NO_PLAYER) {
            const GameCore::City::Instance * pkCity =
                GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                bMitigated = pkCity->GetGrowth().HasDroughtPrevention();
            }
        }
        if (!bMitigated) {
            const int iFoodLoss = GameCore::Context::Globals::GetParameters()->DROUGHT_FOOD_LOSS_PER_TILE();
            iYield -= iFoodLoss;
            if (iYield < 0) {
                iYield = 0;
            }
        }
    }
    return iYield;
}

// Linux XP2 RVA 0x2bf6880
int Instance::GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot,
                                GameCore::PlayerTypes ePlayer,
                                GameCore::IDType cityID,
                                GameCore::DistrictTypes eDistrict,
                                GameCore::YieldTypes eYield) {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) {
        pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    }
    return kMap.GetImprovementYields().GetPlayerYieldFrom(ePlayer, cityID, eDistrict, eYield, pkPlot, nullptr);
}

// Linux XP2 RVA 0x2bf5a30
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Yields

// Linux XP2 RVA 0x2bf5a70
void GameCore::Rules::Yields::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bf5a90
void GameCore::Rules::Yields::Instance::InitializePostLoad() {
}
