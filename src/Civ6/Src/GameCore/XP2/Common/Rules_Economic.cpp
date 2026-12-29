#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness_XP1.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include <cmath>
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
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
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.inl"

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2de0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xe2d56ff4) return true;
    return false;
}

// Linux XP2 RVA 0x2be2e00
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe2d56ff4; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be2d80
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Economic.cpp"),
            58, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2dd0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be2e30
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2e50
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2e70
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2be31c0
int Instance::GetAmenitiesNeeded(int population) {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7762424)) return 0;
    const int perAmenity = std::max(1, Context::Globals::GetParameters()->CITY_POP_PER_AMENITY());
    const int needed = (population + perAmenity - 1) / perAmenity;
    return std::max(0, needed - Context::Globals::GetParameters()->CITY_AMENITIES_FOR_FREE());
}

// Linux XP2 RVA 0x2be3230
int Instance::GetGrowthThreshold(int population) {
    FixedPoint threshold(Context::Globals::GetParameters()->CITY_GROWTH_THRESHOLD());
    --population;
    threshold += FixedPoint(Context::Globals::GetParameters()->CITY_GROWTH_MULTIPLIER() * population);
    threshold += FixedPoint(std::pow(static_cast<float>(population),
                                    Context::Globals::GetParameters()->CITY_GROWTH_EXPONENT()));
    threshold = AdjustForGameSpeed(threshold);
    return threshold.AsInt();
}

// Linux XP2 RVA 0x2be3380
int Instance::GetFoodConsumption(int population) {
    return Context::Globals::GetParameters()->CITY_FOOD_CONSUMPTION_PER_POPULATION() * population;
}

// Linux XP2 RVA 0x2be33a0
FixedPoint Instance::GetHousingSurplusReduction(int surplus) {
    if (surplus < Context::Globals::GetParameters()->CITY_HOUSING_LEFT_ZERO_GROWTH()) return FixedPoint(0);
    if (surplus <= Context::Globals::GetParameters()->CITY_HOUSING_LEFT_25PCT_GROWTH()) return FixedPoint(0.25f);
    if (surplus == Context::Globals::GetParameters()->CITY_HOUSING_LEFT_50PCT_GROWTH()) return FixedPoint(0.5f);
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2be3500
FixedPoint Instance::GetHappinessGrowthModifier(HappinessTypes type) {
    const FixedPoint zero(0);
    if (type != HappinessTypes::NO_HAPPINESS_LEVEL) {
        const auto* row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
        if (!row || !row->GetGrowthModifier().IsValid()) return zero;
        return FixedPoint(row->GetGrowthModifier().Get());
    }
    return zero;
}

// Linux XP2 RVA 0x2be3590
FixedPoint Instance::GetHappinessNonFoodYieldModifier(const City::Instance& city,
                                                     HappinessTypes type, YieldTypes yield) {
    const FixedPoint xBase(0);
    if (type != HappinessTypes::NO_HAPPINESS_LEVEL) {
        const auto* const row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
        if (row && row->GetNonFoodYieldModifier().IsValid()) {
            FixedPoint modifier(0);
            modifier = FixedPoint(row->GetNonFoodYieldModifier().Get())
                + city.GetCityHappinessYieldModifier(type, yield);
            return modifier;
        }
    }
    return xBase;
}

// Linux XP2 RVA 0x2be3680
int Instance::GetHappinessIdentityPerTurnChange(HappinessTypes type) {
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return 0;
    const auto hash = Types::GetHash(type);
    const auto* row = Definitions::GetHappiness_XP1Definitions().Find(hash);
    return row ? row->GetIdentityPerTurnChange() : 0;
}

// Linux XP2 RVA 0x2be36b0
FixedPoint Instance::GetPowerYieldModifier(YieldTypes, const City::Instance&) { return FixedPoint(0); }

// Linux XP2 RVA 0x2be36c0
bool Instance::IsSpecialtyDistrict(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(type));
    if (row) return row->IsRequiresPopulation();
    return false;
}

// Linux XP2 RVA 0x2be38f0
int Instance::GetDiplomaticActionCost(uint actionHash) {
    const int cost = AdjustForGameSpeed(Definitions::GetDiplomaticActionDefinitions().Find(actionHash)->GetCost());
    return cost - cost % Context::Globals::GetParameters()->PURCHASE_DIVISOR();
}

// Linux XP2 RVA 0x2be5250
int Instance::GetFavorCostOfVotes(int votes) {
    const uint count = votes < 0 ? 0u - static_cast<uint>(votes) : static_cast<uint>(votes);
    const uint previousCount = count - 1;
    return static_cast<int>(static_cast<uint>(AdjustForGameSpeed(5)) * count * previousCount);
}

// Linux XP2 RVA 0x2be5280
int Instance::GetMaxVoteswithFavor(int favor) {
    if (favor > 0) {
        const float scaled = 4.0f * favor / AdjustForGameSpeed(5);
        return static_cast<int>((std::sqrt(scaled + 1.0f) + 1.0f) * 0.5f);
    }
    return 1;
}

// Linux XP2 RVA 0x2be3300
FixedPoint Instance::AdjustForGameSpeed(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    int multiplier;
    if (speed != GameSpeedTypes::NO_GAMESPEED) multiplier = speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    else multiplier = 100;
    return value.ScaleByPercentageClamped(FixedPoint(multiplier), nullptr);
}

// Linux XP2 RVA 0x2be38b0
int Instance::AdjustForGameSpeed(int value) {
    return AdjustForGameSpeed(FixedPoint(value)).AsInt();
}

// Linux XP2 RVA 0x2be3980
int GameSpeedScalingMultiplier(int turns, GameSpeedTypes speed, GameSpeed_ScalingTypes type) {
    const auto* row = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed));
    const auto& scalings = row->GetGameSpeedScalingCollection();
    auto scaling = scalings.begin();
    const auto scalingEnd = scalings.end();
    for (; scaling != scalingEnd; ++scaling) {
        if ((*scaling)->GetScalingTypeHash() != static_cast<uint>(type)) continue;
        const auto& durations = (*scaling)->GetGameSpeedDurationCollection();
        auto duration = durations.begin();
        const auto durationEnd = durations.end();
        for (; duration != durationEnd; ++duration) {
            if ((*duration)->GetNumberOfTurnsOnStandard() == turns)
                return (*duration)->GetNumberOfTurnsScaled();
        }
        return Utilities::ScaleByPercentageClamped(turns, (*scaling)->GetDefaultCostMultiplier());
    }
    return 0;
}

// Linux XP2 RVA 0x2be3a70
int Instance::AdjustForGameSpeed(int value, GameSpeed_ScalingTypes type) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    int multiplier = 100;
    if (speed != GameSpeedTypes::NO_GAMESPEED) {
        if (int scaled = GameSpeedScalingMultiplier(value, speed, type)) return scaled;
        multiplier = speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    }
    return Utilities::ScaleByPercentageClamped(value, multiplier);
}

// Linux XP2 RVA 0x2be3af0
FixedPoint Instance::AdjustForGameSpeedInverted(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    if (multiplier > 0) return value.ScaleByPercentageInvertedClamped(FixedPoint(multiplier), nullptr);
    return value;
}

} // namespace GameCore::Rules::Economic
#include "Reconstruction/inc/GameCore/Rules/Functions.hpp"
namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2ea0
int Instance::ComputeCostEscalation(GameCore::CostProgressionModels eModel, int iBaseCost,
                                    int iParam1, int iData1,
                                    const GameCore::Player::Instance* pkPlayer) {
    int iReturnValue = iBaseCost;
    switch (eModel) {
    case GameCore::CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
    case GameCore::CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES:
    case GameCore::CostProgressionModels::COST_PROGRESSION_PREVIOUS_GROUP_COPIES:
        return iBaseCost + iParam1 * iData1;
    case GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
        const int target = iParam1 * iBaseCost / 100;
        return iBaseCost + (target - iBaseCost) * iData1 / 100;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp(iData1 * dGrowthRate));
        if (iData1 <= 0) return iReturnValue;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_OVER_AVG_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp((iData1 / 100.0f) * dGrowthRate));
        if (iData1 <= 0) return iReturnValue;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_UNDER_AVG_PLUS_TECH: {
        if (iData1 != 0) iReturnValue = (100 - iParam1) * iBaseCost / 100;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_CITIES_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp(iData1 * dGrowthRate));
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_ERA_FLAT: {
        GameCore::EraTypes eCurrentEra = Game::Eras::Get().GetCurrentEra();
        const GameCore::Definition::Era *const pkEraInfo =
            Definitions::GetEraDefinitions().At(static_cast<uint>(eCurrentEra));
        if (!pkEraInfo) return iReturnValue;
        const int chronology = pkEraInfo->GetChronologyIndex();
        if (chronology < 2) return iReturnValue;
        return iReturnValue + (chronology - 1) * iParam1;
    }
    default:
        return iReturnValue;
    }
}

// Linux XP2 RVA 0x2be30c0
int Instance::GetHappinessInEra(GameCore::ResourceTypes resource, GameCore::EraTypes era) {
    const auto& resources = Definitions::GetResourceDefinitions();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* resourceInfo = resources.At(static_cast<uint>(resource));
    const int maxHappiness = resourceInfo->GetHappiness();
    if (maxHappiness <= 0) return 0;
    const auto* currentEra = eras.At(static_cast<uint>(era));
    if (era == GameCore::EraTypes::NO_ERA || !currentEra) return maxHappiness;
    const auto* peakEra = eras.Find(Utilities::MakeHash(resources.At(static_cast<uint>(resource))->GetPeakEra()));
    if (!peakEra || peakEra->GetCollectionIndex() == 0xffffffff) return maxHappiness;
    const int currentChronology = currentEra->GetChronologyIndex();
    const int peakChronology = peakEra->GetChronologyIndex();
    const int minimum = Context::Globals::GetParameters()->LUXURY_HAPPINESS_MINIMUM();
    const int lossPerEra = Context::Globals::GetParameters()->LUXURY_HAPPINESS_LOSS_PER_ERA();
    int happiness = maxHappiness - std::abs(currentChronology - peakChronology) * lossPerEra;
    return std::max(minimum, happiness);
}

// Linux XP2 RVA 0x2be3420
GameCore::HappinessTypes Instance::GetHappinessFromSurplusAmenities(int surplus) {
    const auto& happiness = Definitions::GetHappinessDefinitions();
    auto current = happiness.begin();
    const auto end = happiness.end();
    for (; current != end; ++current) {
        const auto* row = *current;
        if (!row) continue;
        if (row->GetMinimumAmenityScore().IsValid() && row->GetMinimumAmenityScore().Get() > surplus) continue;
        if (row->GetMaximumAmenityScore().IsValid() && row->GetMaximumAmenityScore().Get() < surplus) continue;
        return static_cast<GameCore::HappinessTypes>(row->GetCollectionIndex());
    }
    return GameCore::HappinessTypes::NO_HAPPINESS_LEVEL;
}

// Linux XP2 RVA 0x2be3740
int Instance::CalculatePurchaseCostFromProductionCost(int productionCost, GameCore::YieldTypes purchaseYield) {
    int cost = Context::Globals::GetParameters()->GOLD_PURCHASE_MULTIPLIER() * productionCost;
    if (purchaseYield == GameCore::YIELD_GOLD)
        cost *= Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    return cost;
}

// Linux XP2 RVA 0x2be3780
int Instance::CalculateHarvestYield(int iBaseAmount, const GameCore::Player::Instance* pkPlayer,
                                    const GameCore::Map::Plot::Instance* pkPlot) {
    const int iPercentCivics = pkPlayer->GetCulture().GetPercentCompleteAllCivics();
    int iPercentResearched = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
    if (iPercentResearched < iPercentCivics) iPercentResearched = iPercentCivics;
    const int iGameCostEscalation = Context::Globals::GetParameters()->GAME_COST_ESCALATION();
    int iAmount = ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
                                        iBaseAmount, iGameCostEscalation, iPercentResearched, pkPlayer);
    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
        int iDegradation = Context::Globals::GetParameters()->HARVEST_IMPROVED_DEGRADATION();
        if (pkPlot->IsImprovementPillaged())
            iDegradation += Context::Globals::GetParameters()->HARVEST_PILLAGED_DEGRADATION();
        iAmount = (100 - iDegradation) * iAmount / 100;
    }
    iAmount = AdjustForGameSpeed(iAmount);
    const GameCore::Player::CityID kOwningCityID = pkPlot->GetCityAttributes().GetOwningCity();
    const auto* pkOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
    if (pkOwningCity) {
        int iBonusModifier = pkOwningCity->GetResources().GetHarvestBonusModifier();
        iAmount = (100 + iBonusModifier) * iAmount / 100;
    }
    return iAmount;
}

// Linux XP2 RVA 0x2be3b70
GameCore::FixedPoint Instance::CalculateTradeRouteOriginYield(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::YieldTypes yield, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return GameCore::FixedPoint(0);
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    GameCore::FixedPoint originAmount = rTradeManager.CalculateOriginYieldFromPotentialRoute(
        originCity, destinationCity, yield);
    originAmount += rTradeManager.CalculateOriginYieldFromAttachingResource(
        originCity, destinationCity, yield, resource);
    if (!ignorePath)
        originAmount += rTradeManager.CalculateOriginYieldFromPath(originCity, destinationCity, yield);
    originAmount += rTradeManager.CalculateOriginYieldFromModifiers(
        originCity, destinationCity, yield, resource, !ignorePath);
    originAmount = originAmount *
        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade().GetOriginYieldModifier(yield);
    if (originCity.GetOwner() != destinationCity.GetOwner())
        originAmount = originAmount *
            Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade().GetInternationalYieldModifier(yield);
    return originAmount;
}

// Linux XP2 RVA 0x2be3de0
void Instance::CalculateTradeRouteOriginYields(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::FixedPointBufferVector* outYields, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER)
        outYields->assign(outYields->capacity(), GameCore::FixedPoint(0));
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    rTradeManager.CalculateOriginYieldsFromPotentialRoute(originCity, destinationCity, outYields);
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    GameCore::FixedPointBufferVector aYields(static_cast<GameCore::FixedPoint*>(__builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)), uiYieldCount);
    rTradeManager.CalculateOriginYieldsFromAttachingResource(originCity, destinationCity, &aYields, resource);
    GameCore::Rules::Add(outYields, aYields);
    if (!ignorePath) {
        rTradeManager.CalculateOriginYieldsFromPath(originCity, destinationCity, &aYields);
        GameCore::Rules::Add(outYields, aYields);
    }
    rTradeManager.CalculateOriginYieldsFromModifiers(originCity, destinationCity, &aYields, resource, !ignorePath,
        static_cast<GameCore::YieldTypes>(-1));
    GameCore::Rules::Add(outYields, aYields);
    const auto& kOriginCityTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    for (uint yieldType = 0; yieldType < uiYieldCount; ++yieldType) {
        const auto type = static_cast<GameCore::YieldTypes>(yieldType);
        if (originCity.GetOwner() != destinationCity.GetOwner()) {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kOriginCityTrade.GetOriginYieldModifier(type) *
                kOriginCityTrade.GetInternationalYieldModifier(type);
        } else {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kOriginCityTrade.GetOriginYieldModifier(type);
        }
    }
}

// Linux XP2 RVA 0x2be4120
GameCore::FixedPoint Instance::CalculateTradeRouteDestinationYield(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::YieldTypes yield, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return GameCore::FixedPoint(0);
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    GameCore::FixedPoint destinationAmount = rTradeManager.CalculateDestinationYieldFromPotentialRoute(
        originCity, destinationCity, yield);
    destinationAmount += rTradeManager.CalculateDestinationYieldFromAttachingResource(
        originCity, destinationCity, yield, resource);
    if (!ignorePath)
        destinationAmount += rTradeManager.CalculateDestinationYieldFromPath(originCity, destinationCity, yield);
    destinationAmount += rTradeManager.CalculateDestinationYieldFromModifiers(
        originCity, destinationCity, yield, resource, !ignorePath);
    if (originCity != destinationCity) {
        const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
        destinationAmount *= kDestinationCityTrade.GetInternationalYieldModifier(yield);
    }
    const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
    destinationAmount = destinationAmount * kDestinationCityTrade.GetDestinationYieldModifier(yield);
    return destinationAmount;
}

// Linux XP2 RVA 0x2be4380
void Instance::CalculateTradeRouteDestinationYields(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::FixedPointBufferVector* outYields, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER)
        outYields->assign(outYields->capacity(), GameCore::FixedPoint(0));
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    rTradeManager.CalculateDestinationYieldsFromPotentialRoute(originCity, destinationCity, outYields);
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    GameCore::FixedPointBufferVector aYields(static_cast<GameCore::FixedPoint*>(__builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)), uiYieldCount);
    rTradeManager.CalculateDestinationYieldsFromAttachingResource(originCity, destinationCity, &aYields, resource);
    GameCore::Rules::Add(outYields, aYields);
    if (!ignorePath) {
        rTradeManager.CalculateDestinationYieldsFromPath(originCity, destinationCity, &aYields);
        GameCore::Rules::Add(outYields, aYields);
    }
    rTradeManager.CalculateDestinationYieldsFromModifiers(originCity, destinationCity, &aYields, resource, !ignorePath,
        static_cast<GameCore::YieldTypes>(-1));
    GameCore::Rules::Add(outYields, aYields);
    const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
    for (uint yieldType = 0; yieldType < uiYieldCount; ++yieldType) {
        const auto type = static_cast<GameCore::YieldTypes>(yieldType);
        if (originCity.GetOwner() != destinationCity.GetOwner()) {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kDestinationCityTrade.GetDestinationYieldModifier(type) *
                kDestinationCityTrade.GetInternationalYieldModifier(type);
        } else {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kDestinationCityTrade.GetDestinationYieldModifier(type);
        }
    }
}

// Linux XP2 RVA 0x2be46c0
void Instance::DoCultureBombAt(GameCore::PlotCoord location, bool captureOwnedTerritory) {
    // Linux XP2 RVA 0x2be4a30
    // Linux XP2 RVA 0x2be5410
    struct CultureBombRecord {
        GameCore::PlayerTypes previousOwner;
        GameCore::PlotCoord location;
    };

    eastl::vector<CultureBombRecord, eastl::allocator> aTilesAffected;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(location);
    if (!pkPlot) return;
    auto* pkCity = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) return;
    const auto eBombingPlayer = pkCity->GetOwner();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* neighbor = Context::Globals::GetMap()->GetAdjacentPlot(
            location, static_cast<GameCore::DirectionTypes>(iI));
        if (neighbor && neighbor->GetOwner() != eBombingPlayer &&
            (captureOwnedTerritory || neighbor->GetOwner() == GameCore::PlayerTypes::NO_PLAYER)) {
            if (Context::Globals::GetMap()->GetPlotDistance(pkCity->GetLocation(), neighbor->GetLocation()) <=
                Context::Globals::GetParameters()->CITY_MAX_BUY_PLOT_RANGE()) {
                CultureBombRecord kRecord;
                kRecord.location = location;
                kRecord.previousOwner = neighbor->GetOwner();
                auto iter = eastl::find_if(aTilesAffected.begin(), aTilesAffected.end(),
                    // Linux XP2 RVA 0x2be5400
                    [&kRecord](const CultureBombRecord& other) {
                        return other.previousOwner == kRecord.previousOwner;
                    });
                const bool bTileAcquired = AcquireCultureBombTile(pkCity, neighbor->GetLocation(), location);
                if (bTileAcquired && iter == aTilesAffected.end()) aTilesAffected.push_back(kRecord);
            }
        }
    }

    Localization::String szMessage;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_TILE_LOST_CULTURE_BOMB_MESSAGE");
    Localization::String szSummary;
    for (const CultureBombRecord& kTileRecord : aTilesAffected) {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_TILE_LOST_CULTURE_BOMB_SUMMARY");
        szSummary << Context::Globals::GetPlayer(eBombingPlayer).GetCivilizationDescription();
        GameCore::Reporting::Notification::Send(kTileRecord.previousOwner,
            0x67fc6cfc, kTileRecord.location, szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x2be4ab0
bool Instance::AcquireCultureBombTile(GameCore::City::Instance* acquiringCity,
                                      GameCore::PlotCoord location, GameCore::PlotCoord stealerLocation) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(location);
    if (!pkPlot) return false;

    GameCore::PlayerTypes eOwningPlayer = pkPlot->GetOwner();
    bool bIsNationalPark = GameCore::Game::NationalParks::Get().IsNationalPark(location);
    GameCore::BuildingTypes eRemovedWonder = static_cast<GameCore::BuildingTypes>(-1);
    GameCore::ImprovementTypes eImprovementStolen = GameCore::ImprovementTypes::NO_IMPROVEMENT;
    GameCore::ReligionTypes eNewReligion = GameCore::ReligionTypes::NO_RELIGION;

    if (eOwningPlayer == GameCore::PlayerTypes::NO_PLAYER) {
        acquiringCity->EditCulture().AnnexPlot(location);
        return true;
    }

    GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(acquiringCity->GetOwner());
    auto* pkLosingCity = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    eNewReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
    bool bConvert = kPlayer.GetCulture().DoesCultureBombConvertsCity() &&
        kPlayer.GetReligion().HasCreatedReligion() &&
        pkLosingCity->GetReligion().GetMajorityReligion() != eNewReligion;

    if (pkPlot->GetCityAttributes().GetDistrictType() == GameCore::DistrictTypes::NO_DISTRICT &&
        pkPlot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT && !bIsNationalPark) {
        acquiringCity->EditCulture().AnnexPlot(location);
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    } else if (pkPlot->GetCityAttributes().GetDistrictType() == GameCore::DistrictTypes::NO_DISTRICT &&
               !bIsNationalPark) {
        eImprovementStolen = pkPlot->GetImprovementType();
        bool bPillaged = false;
        if (eImprovementStolen != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
            bPillaged = pkPlot->IsImprovementPillaged();
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
                pkPlot, GameCore::ImprovementTypes::NO_IMPROVEMENT,
                GameCore::PlayerTypes::NO_PLAYER, GameCore::DirectionTypes::NO_DIRECTION, false);
        }
        acquiringCity->EditCulture().AnnexPlot(location);
        if (Context::Globals::EditMap()->GetImprovementBuilder().CanBuildImprovement(
                eImprovementStolen, acquiringCity->GetOwner(),
                GameCore::UnitTypes::NO_UNIT, false)) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
                pkPlot, eImprovementStolen, acquiringCity->GetOwner(),
                GameCore::DirectionTypes::NO_DIRECTION, false);
            if (bPillaged) Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                pkPlot, true, GameCore::PlayerTypes::NO_PLAYER);
            acquiringCity->EditCitizens().ReallocateCitizens();
        }
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    } else if (pkPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) {
        const auto eWonder = pkPlot->GetCityAttributes().GetWonderType();
        if (pkPlot->GetCityAttributes().IsWonderComplete()) return false;
        eRemovedWonder = eWonder;
        pkLosingCity->EditBuildQueue().RemoveBuilding(eWonder);
        acquiringCity->EditCulture().AnnexPlot(location);
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    } else if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
        const auto eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (pkPlot->GetCityAttributes().IsDistrictComplete()) return false;
        pkLosingCity->EditDistricts().RemoveDistrict(eDistrict);
        pkLosingCity->EditBuildQueue().RemoveDistrict(eDistrict);
        acquiringCity->EditCulture().AnnexPlot(location);
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    } else {
        return false;

    }

    kPlayer.EditDiplomacy().ChangeNumTilesCultureBombed(eOwningPlayer, 1);
    GameCore::Game::Instance* const pGame = Context::Globals::GetGame();
    if (pGame)
        pGame->GetSignals().OnPlotAcquiredFromCultureBomb.Dispatch(acquiringCity->GetOwner(), location,
            stealerLocation, eRemovedWonder, eImprovementStolen, eOwningPlayer);
    return true;
}

// Linux XP2 RVA 0x2be2e10
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Economic

// Linux XP2 RVA 0x2be2e40
void GameCore::Rules::Economic::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e60
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2be36f0
bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    return row && (row->GetHousing() > 0 || row->IsAqueduct() || row->IsCityCenter());
}

// Linux XP2 RVA 0x2be51e0
GameCore::FixedPoint Instance::GetGoldPerPlayerForEmergency() {
    const auto& eras = Definitions::GetEraDefinitions();
    const auto currentEra = Game::Eras::Get().GetCurrentEra();
    const auto* era = eras.At(static_cast<uint>(currentEra));
    if (currentEra == GameCore::EraTypes::NO_ERA || !era) return GameCore::FixedPoint(0);
    const int gold = era->GetChronologyIndex() * Context::Globals::GetParameters()->EMERGENCY_GOLD_PER_MEMBER_PER_ERA();
    return GameCore::FixedPoint(gold);
}

// Linux XP2 RVA 0x2be52f0
int Instance::GetFavorForEmergency() {
    return GameCore::Context::Globals::GetParameters()->EMERGENCY_FAVOR();
}

// Linux XP2 RVA 0x2be5300
int Instance::GetPlayerFavorForMemberSucceedEmergency(PlayerTypes player) {
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyMemberFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2be5350
int Instance::GetPlayerFavorForTargetSucceedEmergency(PlayerTypes player) {
    if (player == PlayerTypes::NO_PLAYER) return 0;
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyTargetFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

} // namespace GameCore::Rules::Economic
