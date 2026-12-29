#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2b99260
OStream& operator<<(OStream& stream, const GameCore::Player::Treasury& value) {
    stream << CurrentVersion;
    stream << value.m_xGoldBalance;
    stream << value.m_xGoldRateChange;
    stream << value.m_xCachedNetIncomeExcludingTrade;
    stream << value.m_iBankruptcyAmenities;
    stream << value.m_iMaintDiscountPerUnit;
    stream << value.m_iUnitUpgradeDiscountPercent;
    stream << value.m_iMaintDiscountPerWMDModifier;
    stream << value.m_iLeviedUnitUpgradeDiscountPercent;
    stream << value.m_xCachedNetIncome;
    stream << value.m_xGoldInterestPercent;
    WriteIndexHashArray(stream, value.m_axGoldDispersalChange.get().data(),
                        GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_aiGoldDiplomaticDeals;
    return stream;
}

// Linux XP2 RVA 0x2b99350
IStream& operator>>(IStream& stream, GameCore::Player::Treasury& value) {
    int version;
    stream >> version;
    stream >> value.m_xGoldBalance;
    stream >> value.m_xGoldRateChange;
    ReadVersioned(stream, value.m_xCachedNetIncomeExcludingTrade.edit(), version, 9, 0);
    ReadVersioned(stream, value.m_iBankruptcyAmenities.edit(), version, 2, 0);
    stream >> value.m_iMaintDiscountPerUnit;
    ReadVersioned(stream, value.m_iUnitUpgradeDiscountPercent, version, 3, 0);
    ReadVersioned(stream, value.m_iMaintDiscountPerWMDModifier, version, 7, 0);
    ReadVersioned(stream, value.m_iLeviedUnitUpgradeDiscountPercent, version, 8, 0);
    ReadVersioned(stream, value.m_xCachedNetIncome, version, 5, 0);
    ReadVersioned(stream, value.m_xGoldInterestPercent, version, 10, 0);

    ReadIndexHashArrayVersioned(
        stream, value.m_axGoldDispersalChange.edit().data(),
        GameCore::Definitions::GetImprovementDefinitions(), version, 4, FixedPointT<8>(0));
    ReadVersioned(stream, value.m_aiGoldDiplomaticDeals, version, 6,
                  value.m_aiGoldDiplomaticDeals);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b99ee0
GameCore::FixedPoint Treasury::ApplySiphonLosses() {
    FixedPoint xLosses(0);
    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    decltype(kPlayerCities.Begin()) cityIt;
    cityIt = kPlayerCities.Begin();
    for (; cityIt != kPlayerCities.End(); cityIt++) {
        const GameCore::City::Instance& kCity = *cityIt;
        const int iSiphonedGold = kCity.GetGold().GetSiphonedGold();
        if (iSiphonedGold > 0) {
            int iSiphonReduction;
            FixedPoint xYield = kCity.GetYield(YIELD_GOLD);
            if (iSiphonedGold <= xYield.AsInt()) {
                xLosses += FixedPoint(iSiphonedGold);
                iSiphonReduction = iSiphonedGold;
            } else {
                xLosses += FixedPoint(xYield.AsInt());
                iSiphonReduction = xYield.AsInt();
            }
            GameCore::City::CManager::EditCity(cityIt.operator->()->GetComponentID())->EditGold().ChangeSiphonedGold(-iSiphonReduction);
        }
    }
    return xLosses;
}

// Linux XP2 RVA 0x2b9a280
void Treasury::ApplyBankruptcyPenalties() {
    const int iBalance = m_xGoldBalance.get().AsInt();
    if (iBalance >= 0) return;
    if (iBalance <= Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE()) {
        m_iBankruptcyAmenities = 1;
        const int iExtra = (iBalance - Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_AMENITY_LOSS_LINE()) /
            Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_SUBSEQUENT_AMENITY_LOSS();
        m_iBankruptcyAmenities += iExtra;
    }
    if (iBalance <= Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE()) {
        const int iExtra = (iBalance - Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_DISBAND_UNIT_LINE()) /
            Context::Globals::GetParameters()->GOLD_NEGATIVE_BALANCE_SUBSEQUENT_DISBAND_UNIT();
        if (iExtra >= 0) {
            const int iUnitsToDisband = iExtra + 1;
            for (int iI = 0; iI < iUnitsToDisband; ++iI) {
                DisbandUnit();
            }
        }
    }
    Reporting::Notification::Send(GetPlayer().GetID(), 0x6de806ec);
}

// Linux XP2 RVA 0x2b9a450
GameAttribute Treasury::CalculateGoldYield(bool bIncludeSteps) const {
    GameAttribute value(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        value.Base().AddStep("LOC_PLAYER_YIELD_GOLD_FROM_ANARCHY");
        return value;
    }

    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount()) {
        TrackedValue fromCities(false, FixedPoint(0));
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            fromCities.AddStep(kCity.GetYield(YIELD_GOLD), "LOC_PLAYER_YIELD_GOLD_FROM_CITY", kCity.GetName());
        }
        value.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_GOLD_FROM_CITIES");
    }

    const int iValuePerTourism = Context::Globals::GetParameters()->NATIONAL_PARK_GOLD_YIELD_PER_TOURISM();
    if (iValuePerTourism > 0 && kPlayerCities.GetCount()) {
        int iParkValue = 0;
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            iParkValue += GameCore::Game::NationalParks::Get().GetParkTourismForCity(&kCity) * iValuePerTourism;
        }
        value.Base().AddStep(FixedPoint(iParkValue),
            "LOC_PLAYER_YIELD_GOLD_FROM_NATIONAL_PARKS");
    }

    value.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_BELIEFS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_TOKENS");
    value.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_FROM_TRIBUTARIES");

    TrackedValue fromDeals(bIncludeSteps, FixedPoint(0));
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* const dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (dealItem && dealItem->GetToPlayer() == m_pPlayer->GetID()) {
            const GameCore::Player::Instance& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(dealItem->GetFromPlayer());
            fromDeals.AddStep(FixedPoint(dealItem->GetAmount()), "LOC_PLAYER_YIELD_GOLD_FROM_DEAL_ITEM", otherPlayer.GetName(),
                dealItem->GetDuration() - Context::Globals::GetGame()->GetCurrentGameTurn() + dealItem->GetEnactedTurn());
        }
    }
    value.Base().AddStep(std::move(fromDeals), "LOC_PLAYER_YIELD_GOLD_FROM_DEALS");

    value.Base().AddStep(FixedPoint(GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(YIELD_GOLD)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    value.Base().AddStep(FixedPoint(GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(YIELD_GOLD)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    const auto& economicManager = GameCore::Game::Economic::Manager::Get();
    if (economicManager.IsAllowedToUse(GetPlayer().GetID())) {
        const int iValue = economicManager.GetGoldFromMonopolies(GetPlayer().GetID());
        if (iValue > 0) {
            value.Base().AddStep(FixedPoint(iValue), "LOC_PLAYER_YIELD_GOLD_FROM_MONOPOLIES");
        }
    }

    if (GetGoldInterestPercent() > FixedPoint(0)) {
        FixedPoint xInterest = GetGoldBalance().ScaleByPercentage(GetGoldInterestPercent(), nullptr);
        FixedPoint xMaxInterest(Context::Globals::GetParameters()->GOLD_INTEREST_MAX_PER_TURN());
        xInterest = (xInterest < xMaxInterest) ? xInterest : xMaxInterest;
        value.Base().AddStep(xInterest, "LOC_PLAYER_YIELD_GOLD_FROM_INTEREST");
    }
    value.Base().AddStep(GetGoldRateChange(), "LOC_PLAYER_YIELD_GOLD_FROM_OTHER");
    value.Modifier().AddStep(GetPlayer().GetInfluence().GetYieldModifierFromTributaries(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_MODIFIER_FROM_TRIBUTARIES");
    value.Modifier().AddStep(GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(YIELD_GOLD),
        "LOC_PLAYER_YIELD_GOLD_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    return value;
}

// Linux XP2 RVA 0x2b9b400
GameAttribute Treasury::CalculateTotalMaintenance(bool bIncludeSteps) const {
    GameAttribute value(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    TrackedValue fromCities = CalculateMaintenanceFromCities(false);
    TrackedValue fromUnits = CalculateUnitMaintenance(false);
    TrackedValue fromWMDS = CalculateWMDMaintenance(false);
    value.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_CITIES");
    value.Base().AddStep(std::move(fromUnits), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNITS");
    value.Base().AddStep(std::move(fromWMDS), "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_WMDS");

    TrackedValue fromTrade(bIncludeSteps, FixedPoint(0));
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* const dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (dealItem && dealItem->GetFromPlayer() == m_pPlayer->GetID()) {
            const GameCore::Player::Instance& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(dealItem->GetToPlayer());
            fromTrade.AddStep(FixedPoint(dealItem->GetAmount()), "LOC_PLAYER_GOLD_COST_FROM_DEAL_ITEM", otherPlayer.GetName(),
                dealItem->GetDuration() - Context::Globals::GetGame()->GetCurrentGameTurn() + dealItem->GetEnactedTurn());
        }
    }
    value.Base().AddStep(std::move(fromTrade), "LOC_PLAYER_GOLD_COST_FROM_DEALS");
    return value;
}

// Linux XP2 RVA 0x2b9b6d0
TrackedValue Treasury::CalculateMaintenanceFromCities(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& buildingInfos = Definitions::GetBuildingDefinitions();
    const auto& districtInfos = Definitions::GetDistrictDefinitions();
    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount() > 0) {
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            FixedPoint amount(0);
            const GameCore::City::Instance& kCity = *cityIt;
            const GameCore::City::Buildings& buildings = kCity.GetBuildings();
            for (auto* const& buildingInfo : buildingInfos) {
                amount += FixedPoint(buildings.GetBuildingMaintenance(
                    static_cast<GameCore::BuildingTypes>(buildingInfo->GetCollectionIndex())));
            }
            const GameCore::City::Districts& districts = kCity.GetDistricts();
            for (auto* const& districtInfo : districtInfos) {
                if (districts.HasDistrict(
                        static_cast<GameCore::DistrictTypes>(districtInfo->GetCollectionIndex()), true, false) &&
                    !districts.AreAllPillaged(
                        static_cast<GameCore::DistrictTypes>(districtInfo->GetCollectionIndex()))) {
                    amount += FixedPoint(districtInfo->GetMaintenance());
                }
            }
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_CITY", kCity.GetName());
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9b940
TrackedValue Treasury::CalculateUnitMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& units = Definitions::GetUnitDefinitions();
    int iDiscount = GetMaintDiscountPerUnit();
    for (auto* const& unit : units) {
        int iMaintPer = unit->GetMaintenance();
        if (iMaintPer <= 0) continue;
        if (iMaintPer > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
            FixedPoint amount((iMaintPer - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(), iMaintPer, iDiscount, count);
        }
        int iCorpsMaintenanceCost = (FixedPoint(iMaintPer) * FixedPoint(
            Context::Globals::GetParameters()->UNIT_CORPS_COST_MODIFIER())).Round();
        if (iCorpsMaintenanceCost > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION, false, false);
            FixedPoint amount((iCorpsMaintenanceCost - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(),
                iCorpsMaintenanceCost, iDiscount, count);
        }
        int iArmyMaintenanceCost = (FixedPoint(iMaintPer) * FixedPoint(
            Context::Globals::GetParameters()->UNIT_ARMY_COST_MODIFIER())).Round();
        if (iArmyMaintenanceCost > iDiscount) {
            int count = stats.GetNumUnitsOfType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()),
                GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION, false, false);
            FixedPoint amount((iArmyMaintenanceCost - iDiscount) * count);
            value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_UNIT", unit->GetName(),
                iArmyMaintenanceCost, iDiscount, count);
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9bc60
TrackedValue Treasury::CalculateWMDMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    const auto& wmds = Definitions::GetWMDDefinitions();
    FixedPoint xDiscount(1);
    if (GetMaintDiscountPerWMDModifier() > 0) {
        xDiscount = FixedPoint(GetMaintDiscountPerWMDModifier()) / FixedPoint(100);
    }
    for (auto* const& wmd : wmds) {
        const int iMaintPer = wmd->GetMaintenance();
        if (iMaintPer <= 0) continue;
        const int count = stats.GetNumWMDsOfType(static_cast<GameCore::WMDTypes>(wmd->GetCollectionIndex()));
        const int iAmount = iMaintPer * count;
        const FixedPoint amount = FixedPoint(iAmount) * xDiscount;
        value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_WMD", wmd->GetName());
    }
    return value;
}

// Linux XP2 RVA 0x2b9be00
TrackedValue Treasury::CalculateBuildingMaintenance(bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto* const& bldg : buildings) {
        const GameCore::Definition::Building_XP2* buildingDefXp2 =
            Definitions::GetBuilding_XP2Definitions().Find(bldg->GetBuildingTypeHash());
        const bool bCoastalCostBuilding = buildingDefXp2 && buildingDefXp2->GetCostMultiplierPerTile() > 0 &&
            buildingDefXp2->GetCostMultiplierPerSeaLevel() > 0;
        if (bCoastalCostBuilding) {
            FixedPoint amount(0);
            int count = 0;
            for (const GameCore::City::Instance& city : m_pPlayer->GetCities()) {
                if (city.GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex())) &&
                    !city.GetBuildings().IsPillaged(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex()))) {
                    amount += FixedPoint(GameCore::Game::Climate::Manager::Get().GetFloodBarrierCostMultiplier(
                        &city, buildingDefXp2->GetCostMultiplierPerTile(), buildingDefXp2->GetCostMultiplierPerSeaLevel()));
                    ++count;
                }
            }
            if (amount > FixedPoint(0)) {
                value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_BUILDING",
                    bldg->GetName(), 1, count);
            }
        } else {
            int iMaintPer = bldg->GetMaintenance();
            if (iMaintPer > 0) {
                int count = GetPlayer().GetStats().GetNumBuildingsOfType(static_cast<GameCore::BuildingTypes>(bldg->GetCollectionIndex()));
                const FixedPoint amount(iMaintPer * count);
                value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_BUILDING",
                    bldg->GetName(), iMaintPer, count);
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b9c120
int Treasury::GetBuildingMaintenance() const {
    return CalculateBuildingMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c180
TrackedValue Treasury::CalculateDistrictMaintenance(bool bIncludeSteps) const {
    const GameCore::Player::Stats& stats = GetPlayer().GetStats();
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto* const& dist : districts) {
        int iMaintPer = dist->GetMaintenance();
        if (iMaintPer <= 0) continue;
        int count = stats.GetNumDistrictsOfType(
            static_cast<GameCore::DistrictTypes>(dist->GetCollectionIndex()), false, false, false);
        const FixedPoint amount(iMaintPer * count);
        value.AddStep(amount, "LOC_PLAYER_YIELD_GOLD_MAINTENANCE_FROM_DISTRICT", dist->GetName(), iMaintPer, count);
    }
    return value;
}

// Linux XP2 RVA 0x2b9c2b0
int Treasury::GetDistrictMaintenance() const {
    return CalculateDistrictMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c310
int Treasury::GetUnitMaintenance() const {
    return CalculateUnitMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9c370
int Treasury::GetWMDMaintenance() const {
    return CalculateWMDMaintenance(false).Value().AsInt();
}

// Linux XP2 RVA 0x2b9ae00
void Treasury::DisbandUnit() {
    uint bestCandidateID = 0;
    int iNumPromotionsBestCandidate = 0x7fffffff;
    int iNumChildren = 0x7fffffff;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        const int iMaintenanceCost = unitDefinitions.At(static_cast<uint>(it->GetType()))->GetMaintenance();
        const int iDiscount = iMaintenanceCost > 0 ? GetMaintDiscountPerUnit() : 0;
        if (iMaintenanceCost > iDiscount) {
            const int iChildren = ObjectPairing::Manager::GetInstance().GetNumChildren(it->GetComponentID());
            if (iChildren < iNumChildren) {
                bestCandidateID = it->GetID();
                iNumChildren = iChildren;
            }
            const int iNumPromotions = it->GetExperience().GetPromotions().size();
            if (iNumPromotions < iNumPromotionsBestCandidate) {
                bestCandidateID = it->GetID();
                iNumPromotionsBestCandidate = iNumPromotions;
            }
        }
    }
    if (bestCandidateID != 0) {
        GameCore::Unit::Instance* pkUnit = GetPlayer().GetUnits().Find(bestCandidateID);
        if (pkUnit) {
            const GameCore::PlotCoord kCoord = pkUnit->GetLocation();
            GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
            Localization::String szSummary;
            szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_DISBANDED_SUMMARY");
            szSummary << GameCore::Unit::CManager::GetTypeName(pkUnit);
            Localization::String szMessage;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DISBANDED_MESSAGE");
            Reporting::Notification::Send(pkUnit->GetOwner(), 0x4d7a243b,
                kCoord, szMessage, szSummary);
        }
    }
}

// Linux XP2 RVA 0x2b99570
Treasury::Treasury(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, "PlayerTreasury", AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_xGoldBalance("m_xGoldBalance", m_syncArchive),
      m_xGoldRateChange("m_xGoldRateChange", m_syncArchive),
      m_xCachedNetIncome("m_xCachedNetIncome", m_syncArchive),
      m_xGoldInterestPercent("m_xGoldInterestPercent", m_syncArchive),
      m_xCachedNetIncomeExcludingTrade("m_xCachedNetIncomeExcludingTrade", m_syncArchive),
      m_iBankruptcyAmenities("m_iBankruptcyAmenities", m_syncArchive),
      m_iMaintDiscountPerUnit("m_iMaintDiscountPerUnit", m_syncArchive),
      m_iUnitUpgradeDiscountPercent("m_iUnitUpgradeDiscountPercent", m_syncArchive),
      m_iMaintDiscountPerWMDModifier("m_iMaintDiscountPerWMDModifier", m_syncArchive),
      m_iLeviedUnitUpgradeDiscountPercent("m_iLeviedUnitUpgradeDiscountPercent", m_syncArchive),
      m_axGoldDispersalChange("m_axGoldDispersalChange", m_syncArchive),
      m_aiGoldDiplomaticDeals("m_aiGoldDiplomaticDeals", m_syncArchive) {}

// Linux XP2 RVA 0x2b99af0
void Treasury::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    Reset();
    m_syncArchive.SetID(pPlayer->IsParticipant()
        ? ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_TREASURY).GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2b99b90
void Treasury::Reset() {
    m_xGoldBalance.edit() = 0;
    m_xGoldRateChange.edit() = 0;
    m_xCachedNetIncomeExcludingTrade.edit() = 0;
    m_xCachedNetIncome = 0;
    m_xGoldInterestPercent = 0;
    m_iMaintDiscountPerUnit.edit() = 0;
    m_iBankruptcyAmenities.edit() = 0;
    m_iUnitUpgradeDiscountPercent.edit() = 0;
    m_iMaintDiscountPerWMDModifier.edit() = 0;
    m_iLeviedUnitUpgradeDiscountPercent.edit() = 0;
    m_axGoldDispersalChange.edit().clear();
    m_axGoldDispersalChange.edit().resize(Definitions::GetImprovementDefinitions().GetCount(), FixedPointT<8>{0});
    m_aiGoldDiplomaticDeals.edit().clear();
}

// Linux XP2 RVA 0x2b99cf0
void Treasury::Uninitialize() {
    m_axGoldDispersalChange.edit().clear();
    m_aiGoldDiplomaticDeals.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b99d30
void Treasury::DoTaxForGold() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x798f719c)) {
        return;
    }
    m_xCachedNetIncome = GetGoldYield();
    m_xCachedNetIncome -= ApplySiphonLosses();
    m_xCachedNetIncome -= GetTotalMaintenance();
    CalculateGoldYieldExcludingTrade();
    ChangeGoldBalance(m_xCachedNetIncome.get());
    if (GetGoldBalance() < FixedPointT<8>{0}) {
        ApplyBankruptcyPenalties();
        SetGoldBalance(FixedPointT<8>{0});
    } else {
        m_iBankruptcyAmenities = 0;
    }
}

// Linux XP2 RVA 0x2b99e90
GameCore::FixedPoint Treasury::GetGoldYield() const {
    return CalculateGoldYield(false).Value();
}

// Linux XP2 RVA 0x2b9a070
GameCore::FixedPoint Treasury::GetTotalMaintenance() const {
    return CalculateTotalMaintenance(false).Value();
}

// Linux XP2 RVA 0x2b9a0c0
GameCore::FixedPoint Treasury::CalculateGoldYieldExcludingTrade() {
    m_xCachedNetIncomeExcludingTrade = GetGoldYield();
    for (const auto& dealId : m_aiGoldDiplomaticDeals.get()) {
        const auto* dealItem = GameCore::Diplomacy::Deal::Manager::GetDealItemByID(dealId.first, dealId.second);
        if (!dealItem) continue;
        if (dealItem->GetToPlayer() == m_pPlayer.operator->()->GetID()) {
            m_xCachedNetIncomeExcludingTrade = m_xCachedNetIncomeExcludingTrade.get() -
                FixedPointT<8>(dealItem->GetAmount());
        } else if (dealItem->GetFromPlayer() == m_pPlayer.operator->()->GetID()) {
            m_xCachedNetIncomeExcludingTrade = m_xCachedNetIncomeExcludingTrade.get() +
                FixedPointT<8>(dealItem->GetAmount());
        }
    }
    return m_xCachedNetIncomeExcludingTrade.get();
}

// Linux XP2 RVA 0x2b9a240
void Treasury::ChangeGoldBalance(GameCore::FixedPoint iDelta) {
    SetGoldBalance(m_xGoldBalance.get().AddClamped(iDelta, nullptr));
}

// Linux XP2 RVA 0x2b9a3a0
void Treasury::SetGoldBalance(GameCore::FixedPoint xNewValue) {
    if (!(m_xGoldBalance.get() != xNewValue)) return;
    m_xGoldBalance = xNewValue;
    Reporting::Event::Send(0x20f2116e, static_cast<int>(GetPlayer().GetID()));
    if (Context::Globals::GetGame()) {
        const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
        const int iBalance = m_xGoldBalance.get().AsInt();
        Context::Globals::GetGame()->GetSignals().OnPlayerTreasuryChanged.Dispatch(ePlayer, iBalance);
    }
}

// Linux XP2 RVA 0x2b9ac30
void Treasury::SetGoldRateChange(GameCore::FixedPoint xNewValue) {
    if (!(GetGoldRateChange() != xNewValue)) return;
    m_xGoldRateChange = xNewValue;
    Reporting::Event::Send(0x20f2116e, static_cast<int>(GetPlayer().GetID()));
    if (Context::Globals::GetGame()) {
        const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
        const int iBalance = m_xGoldBalance.get().AsInt();
        Context::Globals::GetGame()->GetSignals().OnPlayerTreasuryChanged.Dispatch(ePlayer, iBalance);
    }
}

// Linux XP2 RVA 0x2b9ad80
void Treasury::MultiplyGoldBalance(GameCore::FixedPoint iDelta) {
    FixedPoint xValue = m_xGoldBalance.get().ScaleByPercentageClamped(FixedPointT<8>{100} + iDelta, nullptr);
    SetGoldBalance(xValue);
}

// Linux XP2 RVA 0x2b9b140
void Treasury::ChangeGoldDiplomaticDeal(uint dealId, uint dealItemId, bool addDeal) {
    const auto dealIdPair = std::make_pair(dealId, dealItemId);
    if (addDeal) {
        m_aiGoldDiplomaticDeals.edit().push_back(dealIdPair);
    } else {
        m_aiGoldDiplomaticDeals.edit().erase(
            std::remove(m_aiGoldDiplomaticDeals.edit().begin(),
                        m_aiGoldDiplomaticDeals.edit().end(), dealIdPair),
            m_aiGoldDiplomaticDeals.edit().end());
    }
    CalculateGoldYieldExcludingTrade();
}

// Linux XP2 RVA 0x2b9b1f0
bool Treasury::CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetUnitPurchaseCost(YIELD_GOLD, eUnit, eFormation);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b270
bool Treasury::CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetBuildingPurchaseCost(YIELD_GOLD, eBuilding);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b2f0
bool Treasury::CanAffordPlot(uint uiCityID, GameCore::PlotCoord& location) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetPlotPurchaseCost(location, false);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b9b380
bool Treasury::CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const {
    const auto* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(YIELD_GOLD, eDistrict);
        if (iGoldCost <= GetGoldBalance().AsInt()) return true;
    }
    return false;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b99a40
Treasury::~Treasury() {

}

} // namespace GameCore::Player
