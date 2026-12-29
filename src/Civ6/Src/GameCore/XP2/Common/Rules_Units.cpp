#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include <algorithm>
#include <functional>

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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fb0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xe11b4906) return true;
    return false;
}

// Linux XP2 RVA 0x2bf3fd0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe11b4906; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf3f20
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Units.cpp"),
            53, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf3fa0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf4010
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf4030
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf4050
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf4100
static GameCore::UnitTypes GetNextUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    auto kUpgrade = pkUnit->GetUpgradeUnitCollection().begin();
    GameCore::UnitTypes eUpgrade = static_cast<GameCore::UnitTypes>(-1);
    for (; kUpgrade != pkUnit->GetUpgradeUnitCollection().end(); ++kUpgrade) {
        const auto* pkUpgradeUnit = (*kUpgrade)->GetUpgradeUnitReference();
        if (!pkUpgradeUnit) continue;
        const GameCore::UnitTypes eUpgradeUnit =
            static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());
        eUpgrade = pkPlayer->GetUnits().GetBuildUnit(eUpgradeUnit);
        if (eUpgrade == static_cast<GameCore::UnitTypes>(-1)) eUpgrade = eUpgradeUnit;
        break;
    }
    return eUpgrade;
}

// Linux XP2 RVA 0x2bf52e0
static GameCore::UnitTypes GetNextUpgrade(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance* pkPlayer) {
    if (eUnit == static_cast<GameCore::UnitTypes>(-1))
        return static_cast<GameCore::UnitTypes>(-1);
    const GameCore::Definition::Unit* pkUnit =
        GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    return GetNextUpgrade(pkUnit, pkPlayer);
}

// Linux XP2 RVA 0x2bf4200
static bool CheckForUnitUpgradeCycle(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eSlow = GetNextUpgrade(pkUnit, pkPlayer);
    GameCore::UnitTypes eFast = GetNextUpgrade(eSlow, pkPlayer);
    while (eSlow != static_cast<GameCore::UnitTypes>(-1) &&
           eFast != static_cast<GameCore::UnitTypes>(-1)) {
        if (eFast == eSlow) return true;
        eSlow = GetNextUpgrade(eSlow, pkPlayer);
        eFast = GetNextUpgrade(GetNextUpgrade(eFast, pkPlayer), pkPlayer);
    }
    return false;
}

// Linux XP2 RVA 0x2bf4080
GameCore::UnitTypes Instance::GetAvailableUpgrade(
    const GameCore::Definition::UnitReference& pkUnit,
    const GameCore::Player::Instance* pkPlayer) {
    GameCore::UnitTypes eUpgradeUnit = GetNextUpgrade(pkUnit, pkPlayer);
    if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const GameCore::Definition::UnitReference& pUpgradeUnit =
            GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
        if (HasPrerequisites(pUpgradeUnit, pkPlayer)) {
            if (!CheckForUnitUpgradeCycle(pUpgradeUnit, pkPlayer)) {
                const GameCore::UnitTypes eNextUpgrade =
                    GetAvailableUpgrade(pUpgradeUnit, pkPlayer);
                if (eNextUpgrade != static_cast<GameCore::UnitTypes>(-1))
                    eUpgradeUnit = eNextUpgrade;
            }
            return eUpgradeUnit;
        }
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4190
bool Instance::HasPrerequisites(const GameCore::Definition::UnitReference& pkUnit,
                                const GameCore::Player::Instance* pkPlayer) {
    const auto* pkTechnology = pkUnit->GetPrereqTechReference();
    if (pkTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
        if (!pkPlayer->GetTechs().HasTech(eTechnology)) return false;
    }

    const auto* pkCivic = pkUnit->GetPrereqCivicReference();
    if (pkCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
        if (!pkPlayer->GetCulture().HasCivic(eCivic)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bf4260
int Instance::GetUpgradeCost(GameCore::UnitTypes eCurrentUnit, GameCore::UnitTypes eUpgradeUnit,
                             const GameCore::Player::Instance* pkPlayer, int iDiscount,
                             GameCore::MilitaryFormationTypes eMilitaryFormation,
                             const GameCore::Unit::Instance* pkReferenceUnit) {
    if (pkPlayer->IsBarbarian()) return 0;
    if (eUpgradeUnit == static_cast<GameCore::UnitTypes>(-1)) return 0;

    GameCore::FixedPoint xUpgradeCost(
        GameCore::Context::Globals::GetParameters()->UPGRADE_BASE_COST());
    xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(xUpgradeCost);

    int iProductionCostCurrentUnit = pkPlayer->GetUnits().GetCost(eCurrentUnit);
    int iProductionCostUpgradeUnit = pkPlayer->GetUnits().GetCost(eUpgradeUnit);
    int iNetProduction = (iProductionCostUpgradeUnit - iProductionCostCurrentUnit) *
        GameCore::Context::Globals::GetParameters()->UPGRADE_NET_PRODUCTION_PERCENT_COST();
    if (iNetProduction >= -99)
        iNetProduction /= 100;
    else
        iNetProduction = 0;
    const int iGoldEquivalent = iNetProduction *
        GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    xUpgradeCost += GameCore::FixedPoint(iGoldEquivalent);
    xUpgradeCost -= GameCore::FixedPoint(iDiscount);

    if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
        xUpgradeCost *= GameCore::FixedPoint(2);
    } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
        xUpgradeCost *= GameCore::FixedPoint(3);
    }

    int iUnitUpgradeDiscountPercent =
        pkPlayer->GetTreasury().GetUnitUpgradeDiscountPercent();
    xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
        static_cast<float>(iUnitUpgradeDiscountPercent) / 100.0f);

    int iMin = GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST();
    if (xUpgradeCost < GameCore::FixedPoint(iMin))
        xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);

    if (pkReferenceUnit && pkReferenceUnit->IsLevied()) {
        int iLeviedUnitUpgradeDiscountPercent =
            pkPlayer->GetTreasury().GetLeviedUnitUpgradeDiscountPercent();
        xUpgradeCost -= xUpgradeCost * GameCore::FixedPoint(
            static_cast<float>(iLeviedUnitUpgradeDiscountPercent) / 100.0f);

        int iMin =
            GameCore::Context::Globals::GetParameters()->UPGRADE_MINIMUM_COST_LEVY();
        if (xUpgradeCost < GameCore::FixedPoint(iMin))
            xUpgradeCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iMin);
    }

    int iDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    int iCostAsInt = xUpgradeCost.AsInt();
    return iCostAsInt - iCostAsInt % iDivisor;
}

// Linux XP2 RVA 0x2bf4560
bool Instance::IsUnitObsolete(GameCore::UnitTypes eUnit,
                              const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));

    const auto* pkMandatoryTechnology = pkUnit->GetMandatoryObsoleteTechReference();
    if (pkMandatoryTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkMandatoryTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology) == true) return true;
    }

    const auto* pkMandatoryCivic = pkUnit->GetMandatoryObsoleteCivicReference();
    if (pkMandatoryCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkMandatoryCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic) == true) return true;
    }

    const auto* pkObsoleteTechnology = pkUnit->GetObsoleteTechReference();
    if (pkObsoleteTechnology) {
        const GameCore::TechTypes eTechnology =
            static_cast<GameCore::TechTypes>(pkObsoleteTechnology->GetCollectionIndex());
        if (kPlayer.GetTechs().HasTech(eTechnology) == true) return true;
    }

    const auto* pkObsoleteCivic = pkUnit->GetObsoleteCivicReference();
    if (pkObsoleteCivic) {
        const GameCore::CivicTypes eCivic =
            static_cast<GameCore::CivicTypes>(pkObsoleteCivic->GetCollectionIndex());
        if (kPlayer.GetCulture().HasCivic(eCivic) == true) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bf4650
GameCore::UnitTypes Instance::HasAvailableReplacementForUnit(
    GameCore::UnitTypes eUnit, const GameCore::Player::Instance& kPlayer) {
    const auto* pkUnit = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const auto& kReplacements = pkUnit->GetReplacedByCollection();
    if (kReplacements.GetCount() != 0) {
        auto kReplacement = kReplacements.begin();
        const auto kEnd = kReplacements.end();
        for (; kReplacement != kEnd; ++kReplacement) {
            const auto* pkReplacement = *kReplacement;
            if (!pkReplacement) continue;
            const auto* pkReplacementUnit = pkReplacement->GetReplacementUnitReference();
            const GameCore::UnitTypes eReplacement =
                static_cast<GameCore::UnitTypes>(pkReplacementUnit->GetCollectionIndex());
            const auto* pkReplacementDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eReplacement));
            const bool bCanEverTrain = kPlayer.GetUnits().CanEverTrain(eReplacement);
            if (!pkReplacementDefinition || !bCanEverTrain) continue;

            const auto* pkTechnology = pkReplacementDefinition->GetPrereqTechReference();
            if (pkTechnology) {
                const GameCore::TechTypes eTechnology =
                    static_cast<GameCore::TechTypes>(pkTechnology->GetCollectionIndex());
                if (!kPlayer.GetTechs().HasTech(eTechnology))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            const auto* pkCivic = pkReplacementDefinition->GetPrereqCivicReference();
            if (pkCivic) {
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkCivic->GetCollectionIndex());
                if (!kPlayer.GetCulture().HasCivic(eCivic))
                    return static_cast<GameCore::UnitTypes>(-1);
            }
            return static_cast<GameCore::UnitTypes>(
                pkReplacementDefinition->GetCollectionIndex());
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf4770
bool Instance::CanFormMilitaryFormation(
    GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain,
    GameCore::MilitaryFormationTypes eMilitaryFormation,
    const GameCore::Unit::Instance* pkUnit) {
    if (eDomain != GameCore::DomainTypes::DOMAIN_LAND && eDomain != GameCore::DomainTypes::DOMAIN_SEA) {
        return false;
    } else {
        const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const bool bLand = eDomain == GameCore::DomainTypes::DOMAIN_LAND;
        auto eUnlockCivic = static_cast<GameCore::CivicTypes>(-1);
        auto eUnlockTech = static_cast<GameCore::TechTypes>(-1);
        if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, true);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, true);
        } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            eUnlockCivic = kPlayer.GetUnits().GetCorpsArmyUnlockCivic(bLand, false);
            eUnlockTech = kPlayer.GetUnits().GetCorpsArmyUnlockTech(bLand, false);
        }
        if (eUnlockCivic != static_cast<GameCore::CivicTypes>(-1) && !kPlayer.GetCulture().HasCivic(eUnlockCivic))
            return false;
        if (eUnlockTech != static_cast<GameCore::TechTypes>(-1) && !kPlayer.GetTechs().HasTech(eUnlockTech))
            return false;

        if (pkUnit != nullptr) {
            if (!pkUnit->IsCombat()) return false;
            if (pkUnit->GetAirSlots() > 0) return false;
            if (pkUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR) return false;

            const auto pkUnitDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
            if (pkUnitDefinition != nullptr) {
                const auto pkXP2Definition = GameCore::Definitions::GetUnit_XP2Definitions().Find(
                    pkUnitDefinition->GetTypeHash());
                if (pkXP2Definition != nullptr) {
                    if (!pkXP2Definition->IsCanFormMilitaryFormation()) return false;
                }
            }

            if (eMilitaryFormation == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION ||
                    pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            } else if (eMilitaryFormation == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
                if (pkUnit->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    return false;
            }

            const auto* pkDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
                static_cast<uint>(pkUnit->GetType()));
            if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) return false;
            if (!pkUnit->CanMove()) return false;
            if (pkUnit->IsLevied()) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2bf4940
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit) {
    GameCore::Player::Manager& kPlayers = GameCore::Player::Manager::GetInstance();
    if (!kPlayers.IsValid(eViewer)) return;

    GameCore::Player::Instance& kPlayer = kPlayers.GetPlayer(eViewer);
    const GameCore::UnitTypes eUnit = pkUnit->GetType();
    if (kPlayer.HasEncountered(eUnit)) return;
    kPlayer.SetHasEncountered(eUnit, true);
    GameCore::Game::GetInstance().GetSignals().OnEncounterUnit.Dispatch(eViewer, eUnit);
}

// Linux XP2 RVA 0x2bf49d0
void Instance::ViewUnit(GameCore::PlayerTypes eViewer,
                        const GameCore::Unit::Instance* pkUnit,
                        int iRevealedFromPlotIndex, bool bFirstRevealOfPlotForViewer) {
    ViewUnit(eViewer, pkUnit);

    GameCore::Player::Instance& kViewer = GameCore::Context::Globals::GetPlayer(eViewer);
    if (pkUnit->GetOwner() == eViewer || !kViewer.IsBarbarian()) return;

    const GameCore::Barbarian::ClansManager& kClans =
        GameCore::Barbarian::Manager::Get().GetClansManager();
    if (!kClans.IsActive()) return;

    const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iRevealedFromPlotIndex);
    if (!pkPlot) return;
    GameCore::Barbarian::Manager::Edit().EditClansManager().OnViewForeignUnit(pkUnit, pkPlot);
}

// Linux XP2 RVA 0x2bf4a70
void Instance::UnitMoved(const GameCore::Unit::Instance* pkUnit,
                         const GameCore::PlotCoord kPrevLocation) {
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    if (!kLocation.IsValid()) return;

    const auto& kAlive = GameCore::Player::Manager::GetInstance().GetAlive();
    for (const auto* pkPlayer : kAlive) {
        if (pkPlayer->GetID() == pkUnit->GetOwner()) continue;
        if (GameCore::Context::Globals::GetPlayerVisibility(pkPlayer->GetID()).IsVisible(kLocation))
            ViewUnit(pkPlayer->GetID(), pkUnit);

        if (!pkPlayer->IsBarbarian()) continue;
        const GameCore::Barbarian::Manager& kBarbarians = GameCore::Barbarian::Manager::Get();
        if (!kBarbarians.GetClansManager().IsActive()) continue;

        const GameCore::Map::Instance& kMap = *GameCore::Context::Globals::GetMap();
        kMap.IterateNeighbors(pkUnit->GetLocation(), 1,
            [&kBarbarians, &pkUnit](const GameCore::Map::Plot::Instance* pkPlot) {
                if (kBarbarians.IsPlotBarbarianCamp(pkPlot))
                    GameCore::Barbarian::Manager::Edit().EditClansManager().OnForeignUnitMovedNearCamp(
                        pkUnit, pkPlot);
            });
    }
}

// Linux XP2 RVA 0x2bf4c10
void Instance::HealUnit(GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit) return;

    const GameCore::Player::Instance& kUnitOwner =
        GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::TerritoryTypes eTerritory = GameCore::Rules::Movement::Get().GetDiplomaticTerritory(
        pkUnit->GetOwner(), pkUnit->GetPlot());

    if (!pkUnit->IsEligibleToHeal()) return;
    if (pkUnit->IsDelayedDeath()) return;
    if (!pkUnit->GetPlot()) return;

    bool bCanHeal = true;
    GameCore::Definition::UnitReference pUnitInfo = pkUnit->GetDefinition();
    static_cast<void>(pUnitInfo);
    const auto* pkResource =
        pkUnit->GetDefinition()->GetStrategicResourceReference();
    if (pkResource) {
        GameCore::ResourceTypes strategicType =
            static_cast<GameCore::ResourceTypes>(pkResource->GetCollectionIndex());
        const GameCore::Player::Resources& kPlayerResources = kUnitOwner.GetResources();
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForUnitHealing(kUnitOwner, strategicType)) {
            bCanHeal = kPlayerResources.GetResourceAmount(
                strategicType, static_cast<GameCore::ResourceOwnershipTypes>(0), true) > 0;
        }
    }

    if (eTerritory == static_cast<GameCore::TerritoryTypes>(3) &&
        kUnitOwner.GetUnits().IsNoForeignHeal())
        bCanHeal = false;
    else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2) &&
        kUnitOwner.GetUnits().IsNoNeutralHeal())
        bCanHeal = false;
    if (!bCanHeal) return;

    int iHealRate = 0;
    if (pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) {
        if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_FRIENDLY() +
                pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_ENEMY() +
                pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
        } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
            iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_NAVAL_NEUTRAL() +
                pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
        }
    } else {
        const auto* pPlot = pkUnit->GetPlot();
        if (!pPlot) return;

        if (pkUnit->GetReligion().GetReligiousStrength() > 0) {
            int iDistrictHealRate = kUnitOwner.GetDistricts().GetReligionHealRate(pPlot);
            int iImprovementHealRate = 0;
            if (pPlot->GetOwner() == pkUnit->GetOwner() &&
                pPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
                !pPlot->IsImprovementPillaged()) {
                const auto* const pImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<uint>(pPlot->GetImprovementType()));
                if (pImprovementInfo && pImprovementInfo->GetReligiousUnitHealRate() > 0)
                    iImprovementHealRate = pImprovementInfo->GetReligiousUnitHealRate();
            }
            iHealRate = iDistrictHealRate > iImprovementHealRate ? iDistrictHealRate : iImprovementHealRate;

            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraFriendlyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraEnemyHealReligion();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                iHealRate += pkUnit->GetHealthReligionModifiers().GetExtraNeutralHealReligion();
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) iHealRate += pkCity->GetReligion().GetExtraReligiousHeal();
            }
        } else {
            if (eTerritory == static_cast<GameCore::TerritoryTypes>(1)) {
                const auto* plot = pkUnit->GetPlot();
                iHealRate = plot->IsCity()
                    ? GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON()
                    : GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_FRIENDLY();
                iHealRate += pkUnit->GetHealthModifiers().GetExtraFriendlyHeal();
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(3)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_ENEMY() +
                        pkUnit->GetHealthModifiers().GetExtraEnemyHeal();
                }
            } else if (eTerritory == static_cast<GameCore::TerritoryTypes>(2)) {
                if (!pkUnit->IsEmbarked()) {
                    iHealRate = GameCore::Context::Globals::GetParameters()->COMBAT_HEAL_LAND_NEUTRAL() +
                        pkUnit->GetHealthModifiers().GetExtraNeutralHeal();
                }
            }

            if (pPlot->GetOwner() == pkUnit->GetOwner()) {
                const auto* pkCity = GameCore::Context::Globals::GetMap()->GetCityPlots()
                                         .GetPurchasedByCity(pPlot->GetLocation());
                if (pkCity) {
                    const auto& kGovernorManager = GameCore::Player::Governors::Get(
                        GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()));
                    const auto* pkGovernor = kGovernorManager.GetAssignedGovernor(pkCity);
                    if (pkGovernor && pkGovernor->IsEstablished())
                        iHealRate += pkGovernor->GetExtraHeal();
                }
            }
        }
    }

    if (iHealRate <= 0) return;
    int preHealDamage = pkUnit->GetDamage();
    pkUnit->ChangeDamage(-iHealRate);
    int postHealDamage = pkUnit->GetDamage();
    int damageHealed = preHealDamage - postHealDamage;
    GameCore::Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkUnit, iHealRate, damageHealed);
}

// Linux XP2 RVA 0x2bf50f0
GameCore::UnitTypes Instance::GetUpgradeUnitTypeForGoodyHut(
    const GameCore::Unit::Instance* pkUnit) {
    if (!pkUnit || pkUnit->GetCombat(false) <= 0 || pkUnit->IsBarbarian())
        return static_cast<GameCore::UnitTypes>(-1);

    const auto* pkUnitDefinition = pkUnit->GetDefinition();
    if (pkUnitDefinition) {
        for (const GameCore::Definition::UnitUpgrade* it :
             pkUnitDefinition->GetUpgradeUnitCollection()) {
            const GameCore::Definition::UnitReference& pkUpgradeUnit =
                it->GetUpgradeUnitReference();
            GameCore::UnitTypes eUpgradeUnit =
                static_cast<GameCore::UnitTypes>(pkUpgradeUnit->GetCollectionIndex());

            const GameCore::Player::Instance* pkPlayer =
                &GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
            const auto* pkCurrentPlayerEra = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<uint>(pkPlayer->GetEra()));
            const auto* pkUpgradeDefinition =
                GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUpgradeUnit));
            const auto& kEras = GameCore::Definitions::GetEraDefinitions();
            int iUpgradeUnitEra = 0;

            if (const auto* pkTechnologyReference =
                    pkUpgradeDefinition->GetPrereqTechReference()) {
                const auto& pkRequiredTech = *pkTechnologyReference;
                const GameCore::TechTypes eTech =
                    static_cast<GameCore::TechTypes>(pkRequiredTech.GetCollectionIndex());
                const auto* prereqTech = GameCore::Definitions::GetTechnologyDefinitions().At(
                    static_cast<uint>(eTech));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqTech->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }
            if (const auto* pkCivicReference =
                    pkUpgradeDefinition->GetPrereqCivicReference()) {
                const auto& pkRequiredCivic = *pkCivicReference;
                const GameCore::CivicTypes eCivic =
                    static_cast<GameCore::CivicTypes>(pkRequiredCivic.GetCollectionIndex());
                const auto* prereqCivic = GameCore::Definitions::GetCivicDefinitions().At(
                    static_cast<uint>(eCivic));
                const uint eraHash = GameCore::Utilities::MakeHash(prereqCivic->GetEraType());
                const auto* pkEra = kEras.Find(eraHash);
                const int iChronologyIndex = pkEra->GetChronologyIndex();
                iUpgradeUnitEra = iChronologyIndex;
            }

            if (eUpgradeUnit != static_cast<GameCore::UnitTypes>(-1)) {
                iUpgradeUnitEra -= pkCurrentPlayerEra->GetChronologyIndex();
                if (iUpgradeUnitEra < 2) return eUpgradeUnit;
            }
        }
        return static_cast<GameCore::UnitTypes>(-1);
    }
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf52d0
bool Instance::CanUpgradeUnitWithGoodyHut(const GameCore::Unit::Instance* pkUnit) {
    return GetUpgradeUnitTypeForGoodyHut(pkUnit) != static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x2bf3fe0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Units

// Linux XP2 RVA 0x2bf4020
void GameCore::Rules::Units::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bf4040
void GameCore::Rules::Units::Instance::InitializePostLoad() {
}
