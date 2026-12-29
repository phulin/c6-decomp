#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Religions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Techs/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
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
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Improvement_Shared.h"

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_FAITH; }

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8c0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xd23c514a) return true;
    return false;
}

// Linux XP2 RVA 0x2bea8e0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd23c514a; }

} // namespace GameCore::Rules::Improvements

// Linux XP2 RVA 0x2bea9e0
bool GameCore::Rules::Improvements::Instance::UnitActivateImprovement(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    const GameCore::ImprovementTypes eBarbCampImprovementType =
        GameCore::Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (pkUnit && !pkUnit->IsBarbarian()) {
        GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        if (eImprovement == GameCore::ImprovementTypes(-1)) return false;
        const GameCore::Definition::ImprovementReference pkImprovementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
        GameCore::Context::Globals::EditMap();
        const GameCore::Barbarian::Manager & kBarbarianManager = GameCore::Barbarian::Manager::Get();
        if (eImprovement == eBarbCampImprovementType && kBarbarianManager.GetClansManager().IsActive()) {
            GameCore::Barbarian::Manager::Edit().EditClansManager().OnUnitEnterBarbarianCamp(pkUnit, pkPlot);
            return true;
        }
        bool bCanRemove = pkImprovementDef->IsRemoveOnEntry();
        if (!bCanRemove) return false;
        GameCore::Player::Instance & kPlayer =
            GameCore::Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
        GameCore::ImprovementTypes modifiedGoody = kPlayer.GetModifiedGoody(eImprovement);
        if (pkPlot->IsGoodyHut() ||
            (modifiedGoody != GameCore::ImprovementTypes(-1) &&
             GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
            bCanRemove = kPlayer.IsMajor();
        }
        if (pkUnit->GetDefinition() && pkUnit->GetDefinition()->IsMakeTradeRoute()) bCanRemove = false;
        const GameCore::UnitTypes eUnitTypeIndex = GameCore::Types::GetIndex(pkUnit->GetType());
        if (eUnitTypeIndex != GameCore::UnitTypes(-1)) {
            const uint hType = GameCore::Types::GetHash(pkUnit->GetType());
            if (GameCore::Context::Globals::GetTags()->HasTag(hType, "CLASS_RELIGIOUS_ALL"))
                bCanRemove = false;
        }
        if (!bCanRemove) return false;

        GameCore::Reporting::Event::Send(
            0xf391d7b3, pkPlot->GetLocation(), 0);
        if (pkPlot->IsGoodyHut() ||
            (modifiedGoody != GameCore::ImprovementTypes(-1) &&
             GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
            kPlayer.EditGoodyHut().ApplyGoodyHut(
                pkUnit, pkPlot, modifiedGoody == GameCore::ImprovementTypes(-1) ? eImprovement : modifiedGoody);
        }

        GameCore::Events::ImprovementEvent::EventSubTypes eActivationSubType =
            GameCore::Events::ImprovementEvent::EventSubTypes::NONE;
        int iGold = pkImprovementDef->GetDispersalGold() +
            kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eImprovement).AsInt();
        if (iGold != 0) {
            iGold = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iGold);
            kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(iGold));
            const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkPlot->GetLocation());
            if (bVisible) {
                Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION");
                szString << iGold;
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_GOLD)),
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
            }
            int iFaith = kPlayer.GetReligion().GetFaithFromDispersal();
            iFaith = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iFaith);
            if (iFaith > 0) {
                kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iFaith));
                if (bVisible) {
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_FAITH");
                    szString << iFaith;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            }
            eActivationSubType = GameCore::Events::ImprovementEvent::EventSubTypes::GOLD;
            int iHealing = kPlayer.GetHealingFromDispersal();
            if (iHealing > 0) {
                pkUnit->ChangeDamage(-iHealing);
                if (bVisible) {
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_HEALING");
                    szString << iHealing;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
                }
            }
        }
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xd857b21b, static_cast<uint>(eActivationSubType)),
            pkUnit->GetComponentID(), pkUnit->GetLocation(), static_cast<int>(eImprovement),
            static_cast<int>(pkPlot->GetImprovementOwner()), iGold);
        GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
            const_cast<GameCore::Map::Plot::Instance *>(pkPlot), GameCore::ImprovementTypes(-1),
            GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
        if (eImprovement == eBarbCampImprovementType) kPlayer.EditStats().ChangeBarbarianCampsCleared(1);
        GameCore::Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Dispatch(eImprovement, pkUnit);
        uint32 replaceImprovHash = pkImprovementDef->GetImprovementOnRemoveHash();
        if (replaceImprovHash != 0) {
            GameCore::ImprovementTypes replaceImprov = GameCore::Types::GetIndex(
                GameCore::ImprovementTypes(replaceImprovHash));
            if (replaceImprov != GameCore::ImprovementTypes(-1)) {
                GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
                    const_cast<GameCore::Map::Plot::Instance *>(pkPlot),
                    replaceImprov, GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
            }
        }
        return true;
    }

    if (pkUnit || !pkPlot) return false;
    if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return false;
    GameCore::Player::Instance & kPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(pkPlot->GetOwner());
    if (kPlayer.IsBarbarian()) return false;
    GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    if (eImprovement == GameCore::ImprovementTypes(-1)) return false;
    const GameCore::Definition::ImprovementReference pkImprovementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(eImprovement));
    bool bCanRemove = pkImprovementDef->IsRemoveOnEntry();
    if (eImprovement != eBarbCampImprovementType && !bCanRemove) return false;
    GameCore::ImprovementTypes modifiedGoody = kPlayer.GetModifiedGoody(eImprovement);
    if (pkPlot->IsGoodyHut() ||
        (modifiedGoody != GameCore::ImprovementTypes(-1) &&
         GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
        if (!kPlayer.IsMajor()) return false;
    }
    GameCore::Reporting::Event::Send(
        0xf391d7b3, pkPlot->GetLocation(), 0);
    if (pkPlot->IsGoodyHut() ||
        (modifiedGoody != GameCore::ImprovementTypes(-1) &&
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(modifiedGoody))->IsGoody())) {
        kPlayer.EditGoodyHut().ApplyGoodyHut(
            nullptr, pkPlot, modifiedGoody == GameCore::ImprovementTypes(-1) ? eImprovement : modifiedGoody);
    }
    GameCore::Events::ImprovementEvent::EventSubTypes eActivationSubType =
        GameCore::Events::ImprovementEvent::EventSubTypes::NONE;
    int iGold = pkImprovementDef->GetDispersalGold() +
        kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eImprovement).AsInt();
    const GameCore::Barbarian::Manager & kBarbarianManager = GameCore::Barbarian::Manager::Get();
    if (iGold != 0) {
        if (!kBarbarianManager.GetClansManager().IsActive()) {
            kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(iGold));
            const bool bVisible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkPlot->GetLocation());
            if (bVisible) {
                if (pkPlot->GetCityAttributes().GetOwningCity() != GameCore::Player::ComponentID(nullptr)) {
                    GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
                    const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(kPlotCity);
                    Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION");
                    szString << iGold;
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_GOLD)),
                        pCity->GetComponentID(), pkPlot->GetLocation(), szString);
                }
            }
            int iFaith = kPlayer.GetReligion().GetFaithFromDispersal();
            eActivationSubType = GameCore::Events::ImprovementEvent::EventSubTypes::GOLD;
            if (iFaith > 0) {
                kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iFaith));
                if (bVisible) {
                    if (pkPlot->GetCityAttributes().GetOwningCity() != GameCore::Player::ComponentID(nullptr)) {
                        GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
                        const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(kPlotCity);
                        Localization::String szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_FAITH");
                        szString << iFaith;
                        GameCore::Reporting::Event::Send(
                            GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH)),
                            pCity->GetComponentID(), pkPlot->GetLocation(), szString);
                    }
                }
            }
        }
    }
    if (pkPlot->GetCityAttributes().GetOwningCity() != GameCore::Player::ComponentID(nullptr)) {
        GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(kPlotCity);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xd857b21b, static_cast<uint>(eActivationSubType)),
            pCity->GetComponentID(), pkPlot->GetLocation(),
            static_cast<int>(eImprovement), static_cast<int>(pkPlot->GetImprovementOwner()),
            iGold);
    }
    GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
        const_cast<GameCore::Map::Plot::Instance *>(pkPlot), GameCore::ImprovementTypes(-1),
        GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
    return true;
}

// Linux XP2 RVA 0x2beb550
int GameCore::Rules::Improvements::Instance::UnitTakeMovementDamage(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    if (!pkUnit) return 0;
    if (pkUnit->IsDelayedDeath()) return 0;
    if (!pkUnit->GetPlot()) return 0;
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    GameCore::Player::Instance & kPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(pkUnit->GetOwner());
    const GameCore::Player::Diplomacy & kPlayerDiplomacy = kPlayer.GetDiplomacy();
    const GameCore::Map::Plot::Instance * pkPrevPlot = pkMap->GetPlot(kPreviousLocation);
    if (!pkPrevPlot) return 0;
    int iPlayerDamage[64] = {};
    int iDamageDealt = 0;
    const GameCore::Map::Plot::Instance * pkCenterPlot = pkPlot;
    int iPropertyIncrementValue = 1;
    // Linux XP2 RVA 0x2bebfa0
    auto tilecheck = [this, &iDamageDealt, &iPlayerDamage, &pkCenterPlot, &kPlayerDiplomacy,
                      &iPropertyIncrementValue](const GameCore::Map::Plot::Instance * pkOtherPlot) {
        if (!pkOtherPlot) return;
        if (pkOtherPlot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
        if (pkOtherPlot->GetImprovementOwner() == GameCore::PlayerTypes(-1) ||
            pkOtherPlot->IsImprovementPillaged()) return;
        if (!kPlayerDiplomacy.IsAtWarWith(pkOtherPlot->GetImprovementOwner())) return;
        const GameCore::Definition::Improvement * const pkImprovementDef =
            GameCore::Definitions::GetImprovementDefinitions().Find(
                static_cast<uint>(pkOtherPlot->GetImprovementType()));
        if (!pkImprovementDef) return;
        if (pkOtherPlot->GetLocation() == pkCenterPlot->GetLocation()) {
            const GameCore::Definition::Property * pProp = pkImprovementDef->FindProperty(0x7d27db83);
            if (!pProp) return;
            if (static_cast<int>(*pProp) <= 0) return;
            iDamageDealt += static_cast<int>(*pProp);
            iPlayerDamage[static_cast<int>(pkOtherPlot->GetImprovementOwner())] +=
                static_cast<int>(*pProp);
        } else {
            const GameCore::Definition::Property * pProp = pkImprovementDef->FindProperty(0x8634aa0f);
            if (!pProp) return;
            if (static_cast<int>(*pProp) <= 0) return;
            iDamageDealt += static_cast<int>(*pProp);
            iPlayerDamage[static_cast<int>(pkOtherPlot->GetImprovementOwner())] +=
                static_cast<int>(*pProp);
        }
        HandleImprovementVisUpdates(pkOtherPlot, iPropertyIncrementValue);
    };
    pkMap->IterateNeighbors(pkCenterPlot, 1, tilecheck);
    GameCore::Unit::Manager::Edit().ChangeDamage(pkUnit, iDamageDealt, GameCore::PlayerTypes(-1));
    for (const GameCore::PlayerTypes ePlayer : GameCore::Context::Globals::GetPlayerManager().GetAliveIDs()) {
        if (iPlayerDamage[static_cast<int>(ePlayer)] > 0) {
            GameCore::Game::GetInstance().GetSignals().OnUnitTakeDefenseDamage.Dispatch(
                pkUnit, ePlayer, iPlayerDamage[static_cast<int>(ePlayer)]);
        }
    }
    iPropertyIncrementValue = -1;
    pkCenterPlot = pkPrevPlot;
    pkMap->IterateNeighbors(pkCenterPlot, 1, tilecheck);
    if (iDamageDealt != 0) {
        pkUnit->EditDynamicProperties().SetVariant(0xa281ca07, pkPlot->GetIndex());
    }
    return iDamageDealt;
}

// Linux XP2 RVA 0x2beb930
void GameCore::Rules::Improvements::Instance::ExecuteImprovementCaptures(
    GameCore::Player::Instance * pkOwningPlayer) {
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    const GameCore::Player::ImprovementPlotVec & ownedImprovementPlotIDs =
        pkOwningPlayer->GetImprovements().GetImprovementPlots();
    for (const int & ownedImprovementPlotID : ownedImprovementPlotIDs) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(ownedImprovementPlotID);
        if (!pkPlot) continue;
        GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        const GameCore::Definition::ImprovementReference & improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pkPlot->GetImprovementType()));
        if (!improvementDef || !improvementDef->IsCanBuildOutsideTerritory() ||
            !improvementDef->IsCapturable() ||
            !pkOwningPlayer->GetImprovements().IsOccupiedByEnemy(ownedImprovementPlotID)) continue;
        if (improvementDef->GetAirSlots() > 0) {
            GameCore::ObjectPairing::Manager & kPairingMgr = GameCore::ObjectPairing::Manager::GetInstance();
            GameCore::Player::ComponentID kImprovementID = pkPlot->GetImprovementID();
            if (kImprovementID != kPairingMgr.GetParent(kImprovementID)) {
                const GameCore::ObjectPairing::IDArray kChildArray = kPairingMgr.GetChildren(kImprovementID);
                for (GameCore::ObjectPairing::IDArray::const_iterator it = kChildArray.begin();
                     it != kChildArray.end(); ++it) {
                    if (it->GetType() != 1) continue;
                    GameCore::Unit::Instance * unit = GameCore::Unit::CManager::EditUnit(
                        GameCore::Player::ComponentID(&*it));
                    if (!unit) continue;
                    if (GameCore::Unit::Manager::Edit().TryReBase(unit, pkPlot, true)) continue;
                    Localization::String szMessage =
                        Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
                    Localization::String szSummary =
                        Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
                    szSummary << unit->GetName();
                    GameCore::Reporting::Notification::Send(
                        unit->GetOwner(), 0xf9daff70,
                        pkPlot->GetLocation(), szMessage, szSummary);
                    GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
                }
            }
        }
        GameCore::PlayerTypes eOccupyingPlayer =
            pkOwningPlayer->GetImprovements().GetOccupyingPlayer(pkPlot->GetIndex());
        const GameCore::Player::CityID cityId = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const & city = GameCore::City::CManager::GetCity(cityId);
        if (city) continue;
        GameCore::Map::Improvement::Builder & kBuilder = pkMap->GetImprovementBuilder();
        if (eOccupyingPlayer == GameCore::PlayerTypes(-1)) continue;
        kBuilder.SetImprovementType(pkPlot->GetX(), pkPlot->GetY(), GameCore::ImprovementTypes(-1),
            GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
        kBuilder.SetImprovementType(pkPlot->GetX(), pkPlot->GetY(), eImprovement,
            eOccupyingPlayer, GameCore::DirectionTypes(-1), false);
    }
}

namespace GameCore::Rules::Improvements {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bea830
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Improvement.cpp"),
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bea8b0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bea920
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bea940
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bea960
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bea8f0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Improvements

// Linux XP2 RVA 0x2bea930
void GameCore::Rules::Improvements::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bea950
void GameCore::Rules::Improvements::Instance::InitializePostLoad() {
}

// Linux XP2 RVA 0x2bea990
void GameCore::Rules::Improvements::Instance::UnitMoved(
    GameCore::Unit::Instance * pkUnit, GameCore::PlotCoord kPreviousLocation) {
    const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
    UnitActivateImprovement(pkUnit, pkPlot);
    UnitTakeMovementDamage(pkUnit, kPreviousLocation);
}

// Linux XP2 RVA 0x2bebd00
void GameCore::Rules::Improvements::Instance::HandleImprovementVisUpdates(
    const GameCore::Map::Plot::Instance * pkPlot, int iIncrementValue) {
    if (!pkPlot) return;
    if (pkPlot->GetImprovementType() == GameCore::ImprovementTypes(-1)) return;
    const GameCore::Definition::ImprovementReference improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(pkPlot->GetImprovementType()));
    if (!improvementDef) return;
    const GameCore::Definition::Property * pProp = improvementDef->FindProperty(0x1f3a39fa);
    if (!pProp) return;
    if (static_cast<int>(*pProp) <= 0) return;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    GameCore::Map::Plot::Instance * pkPlotNonConst = pkMap->EditPlot(pkPlot->GetLocation());
    if (!pkPlotNonConst) return;
    const Data::TypedVariant * pState = pkPlot->GetImprovement().GetProperties().FindVariant(0xd4c291d2);
    int iOldValue = 0;
    if (pState) iOldValue = static_cast<int>(*pState);
    pkPlotNonConst->EditImprovement().EditProperties().SetVariant(
        0xd4c291d2, iOldValue + iIncrementValue < 0 ? 0 : iOldValue + iIncrementValue);
    if (iOldValue != 0 && iOldValue + iIncrementValue == 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0xb973bf06), pkPlot->GetLocation());
    }
    if (iOldValue == 0 && iOldValue + iIncrementValue != 0) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x30ae2a3d, 0x6461324a), pkPlot->GetLocation());
    }
}

// Linux XP2 RVA 0x2bebea0
void GameCore::Rules::Improvements::Instance::HandleImprovementVisResets(GameCore::PlayerTypes) {}
