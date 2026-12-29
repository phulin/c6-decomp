#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct DealItemEval; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using DealItemList = ::Types::Vector<GameCore::AI::DealItemEval, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include <algorithm>
#include <iterator>
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

struct DealItemEval {
    int DealItemIndex;
    GameCore::FixedPoint DealItemValue;
    uint NumItems;
    // XP2 declaration 0x206f570
    DealItemEval(int itemIndex, GameCore::FixedPoint val);
    // XP2 declaration 0x206f3b0
    DealItemEval();
    // XP2 declaration 0x2065540
    GameCore::AI::DealItemEval operator+(const GameCore::AI::DealItemEval & rhs) const;
    // XP2 declaration 0x2065600
    bool operator>(const GameCore::AI::DealItemEval & rhs) const;
};

} // namespace GameCore::AI

#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"

namespace GameCore::AI {
inline DealItemEval::DealItemEval() : DealItemIndex(0), DealItemValue(0), NumItems(0) {}
}
namespace GameCore::AI {
inline GameCore::AI::DealItemEval DealItemEval::operator+(const GameCore::AI::DealItemEval & rhs) const {
    DealItemEval total;
    if (DealItemValue + rhs.DealItemValue <= FixedPoint{100}) {
        total.DealItemValue = DealItemValue + rhs.DealItemValue;
        total.NumItems = NumItems + rhs.NumItems;
    } else {
        if (DealItemValue > rhs.DealItemValue) {
            total.DealItemValue = DealItemValue;
            total.NumItems = NumItems;
        } else {
            total.DealItemValue = rhs.DealItemValue;
            total.NumItems = rhs.NumItems;
        }
    }
    return total;
}
}
namespace GameCore::AI {
inline bool DealItemEval::operator>(const GameCore::AI::DealItemEval & rhs) const {
    if (NumItems >= 3) {
        if (rhs.NumItems < 3) return false;
    } else if (rhs.NumItems >= 3) {
        return true;
    }
    return DealItemValue > rhs.DealItemValue;
}
}
namespace GameCore::AI {
inline DealItemEval::DealItemEval(int itemIndex, GameCore::FixedPoint val)
    : DealItemIndex(itemIndex), DealItemValue(val), NumItems(1) {}
}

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
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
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
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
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
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include <cmath>

namespace Serialization {

// Linux XP2 RVA 0x205b820
OStream& operator<<(OStream& stream, const GameCore::AI::Diplomatic& value) {
    const unsigned int version = 18;
    stream << version;
    stream << value.m_pPlayer->GetID();
    stream << value.m_minForceToNotice;
    stream << value.m_minTroublingForce;
    stream << value.m_diplomaticScores;
    stream << value.m_baseDiploScores;
    stream << value.m_visibleScores;
    stream << value.m_diplomaticStates;
    stream << value.m_diploActionEvaluator;
    stream << value.m_numMajorsMet;
    stream << value.m_playerThreats;
    stream << value.m_playerMajorThreats;
    stream << value.m_playerTrusts;
    stream << value.m_managedContracts;
    stream << value.m_bestPotentialFriend;
    stream << value.m_partnerActionPreference.get().size();
    for (unsigned int i = 0; i < value.m_partnerActionPreference.get().size(); ++i) {
        stream << value.m_partnerActionPreference.get()[i];
    }
    stream << value.m_partnerActionWorth.get().size();
    for (unsigned int i = 0; i < value.m_partnerActionWorth.get().size(); ++i) {
        stream << value.m_partnerActionWorth.get()[i];
    }
    stream << value.m_closedPartnerAction.get().size();
    for (unsigned int i = 0; i < value.m_closedPartnerAction.get().size(); ++i) {
        stream << value.m_closedPartnerAction.get()[i];
    }
    stream << value.m_requestedItems;
    stream << value.m_excludedItems;
    stream << value.m_favorTradedThisTurn;
    stream << value.m_doneOffTurn;
    return stream;
}

// Linux XP2 RVA 0x205ba90
IStream& operator>>(IStream& stream, GameCore::AI::Diplomatic& value) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_pPlayer = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.InitializeLists(value.m_pPlayer);
    stream >> value.m_minForceToNotice;
    stream >> value.m_minTroublingForce;
    stream >> value.m_diplomaticScores;
    stream >> value.m_baseDiploScores;
    stream >> value.m_visibleScores;
    stream >> value.m_diplomaticStates;
    if (version <= 4) {
        Types::Vector<int, Types::LinearAlloc::Default<1, 0>> dummyVar(
            GameCore::Definitions::GetDiplomaticStateTransitionDefinitions().GetCount());
        ReadVersioned(stream, dummyVar, version, 2,
                      decltype(dummyVar)(GameCore::Definitions::GetDiplomaticStateTransitionDefinitions().GetCount(), 0));
    }
    stream >> value.m_diploActionEvaluator;
    ReadVersioned(stream, value.m_numMajorsMet, version, 12, 1);
    ReadVersioned(stream, value.m_playerThreats, version, 9, value.m_playerThreats);
    value.m_playerThreats.edit().resize(64, GameCore::FixedPoint(0));
    value.m_playerMajorThreats.edit().resize(64, false);
    ReadVersioned(stream, value.m_playerMajorThreats, version, 13, value.m_playerMajorThreats);
    ReadVersioned(stream, value.m_playerTrusts, version, 10, value.m_playerTrusts);
    value.m_playerTrusts.edit().resize(64, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_managedContracts.edit(), version, 3, value.m_managedContracts.edit());
    stream >> value.m_bestPotentialFriend;
    unsigned int partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 7, partnerActionSize);
    value.m_partnerActionPreference.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_partnerActionPreference.edit()[i].Reset(0);
        ReadVersioned(stream, value.m_partnerActionPreference.edit()[i], version, 15,
                      value.m_partnerActionPreference.edit()[i]);
        if (version <= 13) {
            using GameCore::AI::DiplomaticPreference;
            Types::Vector<DiplomaticPreference, Types::LinearAlloc::Default<1, 0>> tempVector(
                GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
            ReadIndexHashArrayVersioned(stream, tempVector.data(),
                                        GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 7,
                                        DiplomaticPreference::NEUTRAL);
            value.m_partnerActionPreference.edit()[i].Reset(0);
            for (unsigned int j = 0; j < GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount(); ++j) {
                if (tempVector[j] == DiplomaticPreference::FAVORED)
                    value.m_partnerActionPreference.edit()[i][j] = 1;
                else if (tempVector[j] == DiplomaticPreference::DISFAVORED)
                    value.m_partnerActionPreference.edit()[i][j] = -1;
            }
        } else if (version == 14) {
            Types::Vector<int, Types::LinearAlloc::Default<1, 0>> tempVector(
                GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
            ReadVersioned(stream, tempVector, version, 14, tempVector);
            const unsigned int numActions = GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount();
            for (unsigned int j = 0; j < tempVector.size(); ++j) {
                if (j < numActions) {
                    value.m_partnerActionPreference.edit()[i][j] = tempVector[j];
                }
            }
        }
    }
    partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 16, partnerActionSize);
    value.m_partnerActionWorth.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_partnerActionWorth.edit()[i].Reset(GameCore::FixedPoint(0));
        ReadVersioned(stream, value.m_partnerActionWorth.edit()[i], version, 16, value.m_partnerActionWorth.edit()[i]);
    }
    partnerActionSize = 64;
    ReadVersioned(stream, partnerActionSize, version, 18, partnerActionSize);
    value.m_closedPartnerAction.edit().resize(partnerActionSize);
    for (unsigned int i = 0; i < partnerActionSize; ++i) {
        value.m_closedPartnerAction.edit()[i].Reset(false);
        ReadVersioned(stream, value.m_closedPartnerAction.edit()[i], version, 18, value.m_closedPartnerAction.edit()[i]);
    }
    if (version < 6) {
        Types::Vector<String::Basic, Types::LinearAlloc::Default<1, 0>> unusedMessages;
        unusedMessages.resize(64);
        ReadVersioned(stream, unusedMessages, version, 4, decltype(unusedMessages)(64));
    }
    ReadVersioned(stream, value.m_requestedItems, version, 11, value.m_requestedItems);
    ReadVersioned(stream, value.m_excludedItems, version, 18, value.m_excludedItems);
    ReadVersioned(stream, value.m_favorTradedThisTurn, version, 17, 0);
    ReadVersioned(stream, value.m_doneOffTurn, version, 8, false);
    for (auto& state : value.m_diplomaticStates.edit()) {
        state.InitializeSignals(&value);
    }
    value.InitArchive();
    return stream;
}

} // namespace Serialization

#ifdef _MSC_VER
// XP2's EASTL swap fallback copies elements for unequal allocators.
// The default allocators are interchangeable and deal items are move-only.
namespace eastl {
template <>
inline void vector<GameCore::Diplomacy::Deal::ItemArray::value_type, allocator>::swap(this_type& other) {
    DoSwap(other);
}
}
#endif

namespace GameCore::AI {

// Linux XP2 RVA 0x205d390
void Diplomatic::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_DIPLOMACY}.GetBits()
        : UINT32_MAX);

    using LogString = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII>;
    LogString log("Game Turn, Player, Action, ");
    LogString player;
    for (int i = 0; i < 64; ++i) {
        if (Context::Globals::GetConfiguration()->GetPlayerConfiguration(i).IsParticipant()) {
            player.Format(", %d", i);
            log += player;
        }
    }
    Context::Globals::GetLogging()->SetLogFileName(0x63048aa5u, L"AI_Diplomacy.csv", 0, log.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(
        0x63048aa5u, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Context::Globals::GetLogging()->SetTypeLevel(
        0x63048aa5u, Context::Globals::GetLogging()->GetTypeLevel(0xddb0b817u));
}

// Linux XP2 RVA 0x205e620
void Diplomatic::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    InitArchive();

    m_diplomaticScores.edit().clear();
    m_diplomaticScores.edit().assign(64, FixedPoint{0});
    m_baseDiploScores.edit().clear();
    m_baseDiploScores.edit().assign(64, FixedPoint{0});
    m_visibleScores.edit().clear();
    m_visibleScores.edit().resize(5);
    for (int i = 0; i < 5; ++i)
        m_visibleScores.edit()[i].assign(64, FixedPoint{0});

    m_diploActionEvaluator.edit().Initialize(64);
    m_diplomaticStates.edit().Initialize(64);
    m_partnerActionPreference.edit().clear();
    m_partnerActionPreference.edit().resize(64);
    m_partnerActionWorth.edit().clear();
    m_partnerActionWorth.edit().resize(64);
    m_closedPartnerAction.edit().clear();
    m_closedPartnerAction.edit().resize(64);
    m_favoredAlliances.Initialize(DiplomaticPreference::NEUTRAL);
    m_numMajorsMet = 0;
    m_playerThreats.edit().clear();
    m_playerThreats.edit().assign(64, FixedPoint{0});
    m_playerMajorThreats.edit().assign(64, false);
    m_playerTrusts.edit().clear();
    m_playerTrusts.edit().assign(64, FixedPoint{0});
    m_requestedItems.edit().clear();
    m_excludedItems.edit().clear();
    m_favorTradedThisTurn = 0;

    Definitions::GetDiplomaticActionDefinitions().GetCount();
    for (int i = 0; i < 64; ++i) {
        m_diplomaticStates.edit()[i].Initialize(m_pPlayer->GetID(), static_cast<PlayerTypes>(i), true);
        m_partnerActionPreference.edit()[i].Reset(0);
        m_partnerActionWorth.edit()[i].Reset(FixedPoint{0});
        m_closedPartnerAction.edit()[i].Reset(false);
    }

    if (!pPlayer->IsBarbarian() && GlobalAi::HasAiPersonality(pPlayer))
        InitializeLists(pPlayer);

    m_tradeWithHuman = false;
    m_doneOffTurn = false;
    m_canAcceptPeace = true;
    m_bestPotentialFriend = static_cast<PlayerTypes>(-1);
    m_minForceToNotice = FixedPoint{0};
    m_minTroublingForce = FixedPoint{0};
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x205c360
void Diplomatic::InitializeLists(const GameCore::Player::Instance * player) {
    m_doneOffTurn = false;
    if (GlobalAi::HasAiPersonality(player) && !player->IsBarbarian()) {
        const auto type = GlobalAi::GetLeaderType(player);
        auto& allianceHandler = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
        auto& diploActionHandler = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
        auto& policyListReader = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
        (void)policyListReader;

        if (type != static_cast<LeaderTypes>(-1)) {
            const auto* leader = Definitions::GetLeaderDefinitions().At(static_cast<uint>(type));
            const char* leaderName = leader->GetLeaderType();
            allianceHandler.ExecuteLeaderQuery(m_favoredAlliances.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            diploActionHandler.ExecuteLeaderQuery(m_actionPreference.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());

            const GameEffects::DatabaseUtility& databaseUtility =
                Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
            const char* const& modifierQuery = databaseUtility.GetPlayerTraitModifiersSql();
            const auto& playerMods = databaseUtility.GetModifierDefinitions(modifierQuery, leaderName);
            const GameEffects::RequirementSystem& requirementSystem =
                Context::Globals::GetGame()->GetGameEffects()->GetRequirementSystem();
            const GameCore::Tag::Repository* const& tags = Context::Globals::GetTags();
            auto& effectAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
            m_influenceModifiers.reserve(static_cast<uint>(playerMods.size()));
            for (const auto& mod : playerMods) {
                const auto& subjectRequirementSet =
                    requirementSystem.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId());
                if (subjectRequirementSet) {
                    for (const auto& requirement : subjectRequirementSet->GetRequirements()) {
                        const auto& requirementDef = requirementSystem.GetRequirementDefinition(requirement);
                        if (requirementDef && tags->HasTag(requirementDef->GetTypeId(), "INFLUENCE_REQUIREMENT")) {
                            auto& analyzer = m_influenceModifiers.emplace_back();
                            effectAnalyzer.InitializeModifierAnalysis(mod, analyzer);
                            break;
                        }
                    }
                }
            }
        } else {
            m_actionPreference.edit().assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), 0);
        }

        auto& worldBuilder = Context::Globals::GetContext()->GetWorldBuilder();
        if (!worldBuilder.IsActive()) {
            m_metPlayerSignal = Context::Globals::GetGame()->GetSignals().OnPlayersMet.Subscribe(
                Message::Slot(this, &Diplomatic::OnHasMet));
            m_warStartedSignal = Context::Globals::GetGame()->GetSignals().OnWarDeclared.Subscribe(
                Message::Slot(this, &Diplomatic::GoToWarWith));
            m_warEndedSignal = Context::Globals::GetGame()->GetSignals().OnPeaceDeclared.Subscribe(
                Message::Slot(this, &Diplomatic::MakePeaceWith));
            m_dealEnactedSignal = Context::Globals::GetGame()->GetSignals().OnDealEnacted.Subscribe(
                Message::Slot(this, &Diplomatic::OnDealEnacted));
            m_dealRenegedSignal = Context::Globals::GetGame()->GetSignals().OnDealItemReneged.Subscribe(
                Message::Slot(this, &Diplomatic::OnDealReneged));
            m_denouncementHandle = Context::Globals::GetGame()->GetSignals().OnPlayerDenounced.Subscribe(
                Message::Slot(this, &Diplomatic::OnDenounce));
            m_denouncementEndedHandle = Context::Globals::GetGame()->GetSignals().OnDenounceEnded.Subscribe(
                Message::Slot(this, &Diplomatic::OnDenounceEnded));
            m_declaredFriendHandle = Context::Globals::GetGame()->GetSignals().OnFriendshipDeclared.Subscribe(
                Message::Slot(this, &Diplomatic::OnDeclaredFriend));
            m_declaredFriendEndedHandle = Context::Globals::GetGame()->GetSignals().OnFriendshipEnded.Subscribe(
                Message::Slot(this, &Diplomatic::OnDeclaredFriendEnded));
            m_allianceHandle = Context::Globals::GetGame()->GetSignals().OnAllianceDeclared.Subscribe(
                Message::Slot(this, &Diplomatic::OnAlliance));
            m_allianceEndedHandle = Context::Globals::GetGame()->GetSignals().OnAllianceEnded.Subscribe(
                Message::Slot(this, &Diplomatic::OnAllianceEnded));
            m_playerRevivedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerRevived.Subscribe(
                Message::Slot(this, &Diplomatic::ReinitializeStates));
            m_playerIntroducedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Subscribe(
                Message::Slot(this, &Diplomatic::OnPlayerIntroduced));
            m_emergencyAllianceSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyAvailable.Subscribe(
                Message::Slot(this, &Diplomatic::OnEmergencyAllianceOffered));
            m_emergencyStartedSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyStarted.Subscribe(
                Message::Slot(this, &Diplomatic::OnEmergencyAllianceStarted));
            m_emergencyEndedSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyEnded.Subscribe(
                Message::Slot(this, &Diplomatic::OnEmergencyAllianceEnded));

            m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
                Message::Slot(this, &Diplomatic::DoTurnActivate));
            m_startTurnSignal = m_pPlayer->GetSignals().OnStartNewTurn.Subscribe(
                // Linux XP2 RVA 0x2069a10
                [this](const Control::ControlPriority&) {
                    m_diplomaticStates.edit().ResetTurn();
                    m_diploActionEvaluator.edit().ResetTurn();
                    m_doneOffTurn = false;
                    return true;
                });
            m_offTurnSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
                Message::Slot(this, &Diplomatic::DoOffTurn));
            m_gaveInfluenceSignal = m_pPlayer->GetSignals().OnInfluenceGivenTo.Subscribe(
                // Linux XP2 RVA 0x2069b30
                [this](PlayerTypes other, int amount) {
                    m_baseDiploScores.edit()[static_cast<int>(other)] += FixedPoint{amount};
                });
            m_receivedInfluenceSignal = m_pPlayer->GetSignals().OnInfluenceReceivedFrom.Subscribe(
                // Linux XP2 RVA 0x2069c50
                [this](PlayerTypes other, int amount) {
                    m_baseDiploScores.edit()[static_cast<int>(other)] += FixedPoint{amount};
                });
            m_receivedContractSignal = m_pPlayer->GetSignals().OnReceivedNewContract.Subscribe(
                Message::Slot(this, &Diplomatic::ReceiveContract));
            m_changedDiplomaticStateSignal = m_pPlayer->GetSignals().ChangedDiplomaticState.Subscribe(
                Message::Slot(this, &Diplomatic::OnChangedDiplomaticState));
        }
    }

    Database::IDatabaseConnection1* connection =
        Context::Globals::GetContext()->GetGameplayDatabase();
    m_modTagQuery.reset(connection->Query(
        "SELECT Tags.Type FROM TypeTags AS Tags INNER JOIN Types as ModifierTypes ON Tags.Type=ModifierTypes.Type "
        "WHERE Tags.Tag='DIPLOMACY_MODIFIER' AND ModifierTypes.Hash=?", -1));
}

// Linux XP2 RVA 0x2063c40
void Diplomatic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x2061fb0
void Diplomatic::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    if (m_pPlayer->GetID() == a || m_pPlayer->GetID() == b)
        AdjustTrustValue(m_pPlayer->GetID() == a ? b : a, 2);
}

// Linux XP2 RVA 0x2062020
void Diplomatic::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    if (m_pPlayer->GetID() == b) AdjustTrustValue(a, -10);
}

// Linux XP2 RVA 0x20629e0
void Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    if (action != static_cast<DiplomaticActions>(-1))
        m_partnerActionWorth.edit()[static_cast<int>(opponent)][static_cast<int>(action)] += amount;
}

// Linux XP2 RVA 0x2063230
void Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    if (action == static_cast<DiplomaticActions>(-1)) return;
    m_diploActionEvaluator.edit()[static_cast<int>(opponent)].ChangeDesirability(action, value);
}

// Linux XP2 RVA 0x2067ec0
bool Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requestedItems;
    const bool canMakeDeal = CanBuildDeal(deal, allowedDelta, requestedItems, baseWorth,
                                          isEmergencyDeal, noChange, goldChangeOnly);
    if (canMakeDeal && noChange == static_cast<PlayerTypes>(-1) && requestedItems.size() != 0) {
        std::copy(requestedItems.begin(), requestedItems.end(), std::back_inserter(m_requestedItems.edit()));
    }
    return canMakeDeal;
}

// Linux XP2 RVA 0x2063c90
void Diplomatic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& alliances = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
    auto& actions = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
    Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    alliances.ExecuteAgendaQuery(m_favoredAlliances.edit(), agenda, m_pPlayer->GetHandicap());
    actions.ExecuteAgendaQuery(m_actionPreference.edit(), agenda, m_pPlayer->GetHandicap());
}

// Linux XP2 RVA 0x2062ca0
GameCore::PlayerTypes Diplomatic::GetPlayerId() const {
    return m_pPlayer->GetID();
}

} // namespace GameCore::AI

#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

// Instantiated in Types/Instances.cpp.

namespace GameCore {
extern YieldTypes YIELD_GOLD, YIELD_CULTURE;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY, PSEUDOYIELD_TOURISM;
extern PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS;
}

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;

// Linux XP2 RVA 0x2061330
void Diplomatic::OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
    if (m_pPlayer == player1 && !m_diplomaticStates.get()[static_cast<int>(player2->GetID())].IsValid()) {
        if (!player2->IsBarbarian() && !player2->IsFreeCities()) {
            m_diploActionEvaluator.edit()[static_cast<int>(player2->GetID())].Initialize(m_pPlayer->GetID(), player2->GetID());
            m_diploActionEvaluator.edit()[static_cast<int>(player2->GetID())].Execute(0);
        }
        m_diplomaticStates.edit()[static_cast<int>(player2->GetID())].Activate(true);
        return;
    }
    if (m_pPlayer == player2 && !m_diplomaticStates.get()[static_cast<int>(player1->GetID())].IsValid()) {
        if (!player1->IsBarbarian() && !player1->IsFreeCities()) {
            m_diploActionEvaluator.edit()[static_cast<int>(player1->GetID())].Initialize(m_pPlayer->GetID(), player1->GetID());
            m_diploActionEvaluator.edit()[static_cast<int>(player1->GetID())].Execute(0);
        }
        m_diplomaticStates.edit()[static_cast<int>(player1->GetID())].Activate(true);
    }
}

// Linux XP2 RVA 0x2063960
GameCore::AI::CityDisposition Diplomatic::DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const {
    const int MINIMUM_LOYALTY_TO_KEEP = -10;
    CityDisposition defaultAction = static_cast<CityDisposition>(0);
    if (Rules::Players::Get().CanRaze(capturedCity, m_pPlayer->GetID()) &&
        m_pPlayer->GetCities().GetCount() > 2) {
        if (City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
                m_pPlayer->GetID(), capturedCity->GetLocation(), true) < MINIMUM_LOYALTY_TO_KEEP)
            defaultAction = static_cast<CityDisposition>(3);
        else if (!capturedCity->GetPlot()->IsFreshWater() &&
                 !capturedCity->GetPlot()->IsCoastalLand(-1))
            defaultAction = static_cast<CityDisposition>(3);
    }

    DiplomaticPreference actionFavorability =
        GetActionDesirability(INDEX_DIPLOACTION_LIBERATE_CITY);
    if (actionFavorability == DiplomaticPreference::DISFAVORED) return defaultAction;

    if (capturedCity->GetOriginalOwner() != capturedCity->GetJustConqueredFrom()) {
        const auto & originalOwner = Player::Manager::GetInstance().GetPlayer(capturedCity->GetOriginalOwner());
        if (actionFavorability == DiplomaticPreference::FAVORED || !originalOwner.IsMajor() ||
            m_pPlayer->GetDiplomacy().HasAllied(originalOwner.GetID()))
            return static_cast<CityDisposition>(2);
    }

    if (capturedCity->GetOwnerBeforeOccupation() != capturedCity->GetJustConqueredFrom() &&
        (actionFavorability == DiplomaticPreference::FAVORED ||
         m_pPlayer->GetDiplomacy().HasAllied(capturedCity->GetOwnerBeforeOccupation())))
        return static_cast<CityDisposition>(1);
    return defaultAction;
}

// Linux XP2 RVA 0x2062d80
void Diplomatic::MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise) {
    const int targetPlayer = static_cast<int>(toPlayer);
    const auto * map = Context::Globals::GetMap();
    switch (static_cast<std::uint32_t>(promise)) {
    case 0xfadf5055u: {
        const auto & units = m_pPlayer->GetUnits();
        for (const auto& unit : units) {
            if (!unit.GetDefinition()->IsFoundCity()) continue;
            auto * behaviorTree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!behaviorTree || !behaviorTree->GetOperation()) continue;
            const PlotCoord operationGoal = behaviorTree->GetOperation()->GetTargetPoint();
            if (!operationGoal.IsValid()) continue;
            for (const auto& cityKnowledge : m_pPlayer->GetTargets().GetKnowledgeBase().GetKnownCities()) {
                if (static_cast<int>(cityKnowledge.GetOwner()) == targetPlayer &&
                    map->GetPlotDistance(cityKnowledge.GetLocation(), operationGoal) <= Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION())
                    behaviorTree->MarkForDestroy();
            }
        }
        break;
    }
    case 0xc298a89cu: {
        auto & units = m_pPlayer->EditUnits();
        for (auto& unit : units) {
            if (unit.GetEspionage().GetOperation() == static_cast<GameCore::UnitOperationTypes>(-1)) continue;
            if (unit.GetPlot() && static_cast<int>(unit.GetPlot()->GetOwner()) == targetPlayer)
                Unit::Operations::Manager::Edit().Clear(&unit);
        }
        break;
    }
    case 0x1347b09fu: {
        const auto & units = m_pPlayer->GetUnits();
        for (const auto& unit : units) {
            if (!unit.GetDefinition()->IsExtractsArtifacts()) continue;
            auto * behaviorTree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!behaviorTree) continue;
            const auto * goalPlot = behaviorTree->GetTrigger().Plot;
            if (goalPlot && static_cast<int>(goalPlot->GetOwner()) == targetPlayer)
                behaviorTree->MarkForDestroy();
        }
        break;
    }
    default:
        break;
    }
}

// Linux XP2 RVA 0x20692e0
GameCore::Diplomacy::Deal::ProposalAction Diplomatic::ProcessAction(
    const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer) {
    using GameCore::Diplomacy::Deal::ProposalAction;
    ProposalAction response = ProposalAction::ACCEPTED;
    DiplomaticActions proposedAction = static_cast<DiplomaticActions>(-1);
    bool forceActionValidity = false;

    switch (static_cast<uint>(kAction.GetType())) {
    case 0xc08d3473u:
        proposedAction = INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
        break;
    case 0xe7bac8f1u:
        proposedAction = INDEX_DIPLOACTION_RESIDENT_EMBASSY;
        break;
    case 0xb4f9542du:
        proposedAction = INDEX_DIPLOACTION_OPEN_BORDERS;
        break;
    case 0xc0b4a8bfu:
        proposedAction = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
        break;
    case 0x0f46727fu: {
        AllianceTypes currentAllianceType = Game::DiplomaticRelations::Get().GetAllianceType(m_pPlayer->GetID(), eFromPlayer);
        if (currentAllianceType != static_cast<AllianceTypes>(-1)) {
            forceActionValidity = true;
            const auto * alliance = Definitions::GetAllianceDefinitions().At(static_cast<uint>(currentAllianceType));
            for (const auto * const & actionRef : alliance->GetActionCollection()) {
                if (actionRef) {
                    proposedAction = static_cast<DiplomaticActions>(int(actionRef->GetCollectionIndex()));
                    break;
                }
            }
        }
        break;
    }
    case 0x7a5c1020u:
        switch (static_cast<uint>(kAction.GetSubType())) {
        case 0x9c55a0d8u:
            response = ProposalAction::REJECTED;
            break;
        case 0xc298a89cu:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
            break;
        case 0xef5ea8c1u:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
            break;
        case 0xfadf5055u:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
            break;
        case 0x1347b09fu:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (!m_diploActionEvaluator.get()[static_cast<int>(kAction.GetFromPlayer())].IsInitialized()) {
        m_diploActionEvaluator.edit()[static_cast<int>(kAction.GetFromPlayer())].Initialize(
            m_pPlayer->GetID(), kAction.GetFromPlayer());
        if (!m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())].IsValid()) {
            if (m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())].GetStateIndex() == -1)
                m_diplomaticStates.edit()[static_cast<int>(kAction.GetFromPlayer())].Initialize(
                    m_pPlayer->GetID(), kAction.GetFromPlayer(), true);
            m_diplomaticStates.edit()[static_cast<int>(kAction.GetFromPlayer())].Activate(true);
        }
        return ProposalAction::REJECTED;
    }

    if (proposedAction != static_cast<DiplomaticActions>(-1)) {
        const auto & currentState = m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())];
        const auto & allowedActions = currentState.GetAllowedActions();
        bool isValidAction = std::find(allowedActions.begin(), allowedActions.end(), proposedAction) != allowedActions.end();
        if (!isValidAction) {
            const auto & responseActions = currentState.GetResponseActions();
            const bool isResponseAction =
                std::find(responseActions.begin(), responseActions.end(), proposedAction) != responseActions.end();
            isValidAction = forceActionValidity || isResponseAction;
        }
        if (!isValidAction || m_diploActionEvaluator.get()[static_cast<int>(kAction.GetFromPlayer())].Cost(
                proposedAction, nullptr, nullptr, static_cast<DealDirection>(1)) > FixedPoint{0})
            response = ProposalAction::REJECTED;
        ChangePartnerActionClosed(eFromPlayer, proposedAction, false);
    }
    return response;
}

// Linux XP2 RVA 0x2069740
void Diplomatic::ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction,
                                    GameCore::PlayerTypes eToPlayer,
                                    GameCore::Diplomacy::Deal::ProposalAction eResult) {
    DiplomaticActions proposedAction = static_cast<DiplomaticActions>(-1);
    switch (static_cast<uint>(kAction.GetType())) {
    case 0xb4f9542du:
        proposedAction = INDEX_DIPLOACTION_OPEN_BORDERS;
        break;
    case 0xc08d3473u:
        proposedAction = INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
        break;
    case 0xc0b4a8bfu:
        proposedAction = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
        break;
    case 0xe7bac8f1u:
        proposedAction = INDEX_DIPLOACTION_RESIDENT_EMBASSY;
        break;
    default:
        break;
    }

    const auto * deal = Definitions::GetDiplomaticActionDefinitions().At(static_cast<uint>(proposedAction));
    if (eResult != static_cast<GameCore::Diplomacy::Deal::ProposalAction>(1)) {
        if (deal && deal->GetCost() > 0)
            m_pPlayer->GetEconomicAI().Spend(FixedPoint{-deal->GetCost()}, Economic::SAVINGS_TYPE::EXPANSION_SAVING);
        if (eResult == static_cast<GameCore::Diplomacy::Deal::ProposalAction>(12) && proposedAction != static_cast<DiplomaticActions>(-1))
            ChangePartnerActionClosed(eToPlayer, proposedAction, true);
    }
    if (proposedAction != static_cast<DiplomaticActions>(-1))
        m_diploActionEvaluator.edit()[static_cast<int>(eToPlayer)].ClearAction(proposedAction);
}

// Linux XP2 RVA 0x20642b0
GameCore::FixedPoint Diplomatic::EvaluateDealItemConst(
    const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem,
    uint & dealSecondParam, bool isEmergency) const {
    FixedPoint value{0};
    PlayerTypes curPlayer = m_pPlayer->GetID();
    PlayerTypes otherPlayer = item.GetOtherPlayer(curPlayer);
    FixedPoint otherPlayerDiscount = GetTradeDiscountValue(otherPlayer);
    FixedPoint myDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    switch (item.GetType()) {
    case 0x8bbf84ccu: {
        DiplomaticActions agreement = ConvertDealActionToDiplomaticAction(
            Diplomacy::Deal::Item::ActionTypes(static_cast<int>(item.GetSubType())));
        if (agreement != static_cast<DiplomaticActions>(-1)) {
            if (agreement == INDEX_DIPLOACTION_ALLIANCE) {
                const auto * const& alliance = Definitions::GetAllianceDefinitions().Find(static_cast<uint>(dealValueItem));
                if (alliance && alliance->GetActionCollection().GetCount() == 1)
                    agreement = static_cast<DiplomaticActions>(int(alliance->GetActionCollection().At(0)->GetCollectionIndex()));
            }
            if (item.GetFromPlayer() == curPlayer) {
                value -= m_diploActionEvaluator.get()[static_cast<int>(item.GetToPlayer())].Cost(
                    agreement, &dealValueItem, &dealSecondParam, static_cast<DealDirection>(0));
            } else {
                value += m_diploActionEvaluator.get()[static_cast<int>(item.GetFromPlayer())].Desirability(
                    agreement, &dealValueItem, &dealSecondParam, static_cast<DealDirection>(1));
            }
            if (item.IsBidirectional()) value *= FixedPoint{0.5f};
        }
        break;
    }
    case 0x9cadb110u: {
        if (item.GetFromPlayer() == curPlayer) {
            const auto * pkSpy = m_pPlayer->GetEspionage().GetCapturedSpy(
                item.GetToPlayer(), static_cast<int>(item.GetValueType()));
            if (pkSpy) {
                value -= ValueManager::NormalizePseudoYields(
                    FixedPoint{1}, GameCore::PSEUDOYIELD_UNIT_SPY, m_pPlayer,
                    static_cast<PlayerTypes>(-1)) * FixedPoint{7.5f};
                value -= FixedPoint{int(unsigned(pkSpy->m_iLevel) * 100u)};
            }
        } else {
            const auto & otherPlayer =
                Player::Manager::GetInstance().GetPlayer(item.GetFromPlayer());
            const auto * pkSpy = otherPlayer.GetEspionage().GetCapturedSpy(
                item.GetToPlayer(), static_cast<int>(item.GetValueType()));
            if (pkSpy) {
                value += ValueManager::NormalizePseudoYields(
                    FixedPoint{1}, GameCore::PSEUDOYIELD_UNIT_SPY, m_pPlayer,
                    static_cast<PlayerTypes>(-1)) * FixedPoint{7.5f};
                value += FixedPoint{int(unsigned(pkSpy->m_iLevel) * 100u)};
            }
        }
        break;
    }
    case 0xd384eeb7u: {
        PlayerTypes cityOwner = item.GetSubType() == 1 ? item.GetToPlayer() : item.GetFromPlayer();
        const CityKnowledge * city = m_pPlayer->GetTargets().GetKnowledgeBase().GetKnownCity(
            Player::CityID(cityOwner, static_cast<uint>(item.GetValueType())));
        if (!city) {
            const City::Instance * const& actualCity = City::CManager::GetCity(
                Player::CityID(cityOwner, static_cast<uint>(item.GetValueType())));
            if (actualCity) {
                for (const auto& district : actualCity->GetDistricts())
                    m_pPlayer->EditTargets().EditKnowledgeBase().UpdateCity(
                        Player::DistrictID{cityOwner, district});
            }
            city = m_pPlayer->GetTargets().GetKnowledgeBase().GetKnownCity(
                Player::CityID(cityOwner, static_cast<uint>(item.GetValueType())));
            if (!city) break;
        }
        if (item.GetFromPlayer() == curPlayer) {
            if (cityOwner != curPlayer) {
                value -= FixedPoint{0};
            } else if (!city->IsOccupied()) {
                if (!isEmergency)
                    value += ValueManager::INVALID_PV;
                else
                    value -= ValueManager::CityValue(*city, m_pPlayer) * FixedPoint{10};
            } else {
                auto cityValue = std::max(ValueManager::CityValue(*city, m_pPlayer), FixedPoint{0});
                const int DEAL_CITY_VALUE_MULTIPLIER = 2;
                value -= cityValue * FixedPoint{DEAL_CITY_VALUE_MULTIPLIER};
                if (m_pPlayer->GetTargets().GetKnowledgeBase().GetWarKnowledge(otherPlayer)
                        .CurrentWarScore() > FixedPoint{0})
                    value -= cityValue;
            }
        } else if (item.GetSubType() != 1) {
            value += ValueManager::CityValue(*city, m_pPlayer);
        }
        break;
    }
    case 0x89431d84u: {
        if (item.GetFromPlayer() == curPlayer) {
            if (int(unsigned(item.GetAmount()) + unsigned(GetFavorTradedThisTurn())) > 20 ||
                Player::Manager::GetInstance().GetPlayer(otherPlayer).GetStats()
                    .GetDiplomaticVictoryPoints().Value().AsInt() >
                    Context::Globals::GetParameters()->DIPLOMATIC_VICTORY_POINTS_REQUIRED() / 2) {
                value += ValueManager::INVALID_PV;
                break;
            }
            value -= ValueManager::NormalizePseudoYields(
                FixedPoint{item.GetAmount()}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, m_pPlayer, static_cast<PlayerTypes>(-1)) * FixedPoint{10};
        } else {
            value += ValueManager::NormalizePseudoYields(
                FixedPoint{item.GetAmount()}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, m_pPlayer, static_cast<PlayerTypes>(-1)) * FixedPoint{5};
        }
        break;
    }
    case 0x5eb0df7u: {
        if (item.GetFromPlayer() == curPlayer) {
            if (!isEmergency && item.GetDuration() > 0 &&
                item.GetAmount() > m_pPlayer->GetTreasury().GetLastIncomeExcludingTrade().AsInt()) {
                value += ValueManager::INVALID_PV;
            } else {
                value -= ValueManager::DiscountTimedIncomeStream(
                    ValueManager::NormalizeYields(FixedPoint{item.GetAmount()}, GameCore::YIELD_GOLD, m_pPlayer),
                    myDiscount, 0, item.GetDuration());
            }
        } else {
            value += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(FixedPoint{item.GetAmount()}, GameCore::YIELD_GOLD, m_pPlayer),
                otherPlayerDiscount, 0, item.GetDuration());
        }
        break;
    }
    case 0x7b595c2du: {
        GreatWorkListIndex greatWorkIndex = static_cast<GreatWorkListIndex>(static_cast<int>(item.GetValueType()));
        if (greatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
            const auto & playerCulture = m_pPlayer->GetCultureAI();
            if (item.GetFromPlayer() == curPlayer) {
                if (IsMajorThreat(otherPlayer) && !isEmergency)
                    value += ValueManager::INVALID_PV;
                else
                    value -= playerCulture.GetGreatWorkValue(greatWorkIndex, true);
            } else {
                value += playerCulture.GetGreatWorkValue(greatWorkIndex, false);
            }
        }
        break;
    }
    case 0xc03f9783u: {
        ResourceTypes resource = static_cast<ResourceTypes>(static_cast<int>(static_cast<uint>(item.GetValueType())));
        int turnsToNextCongress = Congress::Manager::Get().GetTurnsUntilNextNormalSession();
        int startTurn = 0;
        if (m_pPlayer->GetResources().IsBannedResource(resource)) startTurn = turnsToNextCongress;
        if (item.GetFromPlayer() == curPlayer) {
            const FixedPoint minValue =
                (item.GetDuration() == 0 ? FixedPoint{5} : FixedPoint{25}) * FixedPoint{-1};
            auto resourceValue = std::min(minValue, ValueManager::GainResourceValue(
                *m_pPlayer, resource, int(0u - unsigned(item.GetAmount())), myDiscount, startTurn,
                item.GetDuration()));
            if (item.GetDuration() > 0 && !isEmergency &&
                m_pPlayer->GetResources().GetResourceAmount(
                    static_cast<ResourceTypes>(static_cast<int>(static_cast<uint>(item.GetValueType()))),
                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) == item.GetAmount())
                resourceValue = ValueManager::INVALID_PV;
            value += resourceValue;
        } else if (!item.GetDuration() ||
                   !m_pPlayer->GetResources().GetAvailableResourceAmount(resource, true) ||
                   m_pPlayer->GetResources().IsNoCapResource(resource) ||
                   m_pPlayer->GetGrandStrategicAI().PseudoYieldBonus(GameCore::PSEUDOYIELD_RESOURCE_LUXURY) > FixedPoint{0}) {
            value += ValueManager::GainResourceValue(*m_pPlayer, resource, item.GetAmount(),
                                                     otherPlayerDiscount, startTurn, item.GetDuration());
        }
        break;
    }
    default:
        break;
    }
    return value;
}

// Linux XP2 RVA 0x20602e0
void Diplomatic::LogDiplomaticScores() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x63048aa5u);
    if (!log || !log->IsEnabled()) return;
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic scores("");
    ::String::Basic score("");
    ::String::Basic threats("");
    ::String::Basic threat("");
    scores.Format("%d, %d, ,", gameTurn, m_pPlayer->GetID());
    threats.Format("%d, %d, Threat and Trust,", gameTurn, m_pPlayer->GetID());
    for (int i = 0; i < 64; ++i) {
        if (m_diplomaticStates.get()[i].IsValid() == true) {
            score.Format(", %d:%s", m_diplomaticScores.get()[i].AsInt(), m_diplomaticStates.get()[i].GetStateName());
            threat.Format(", %3.2f:%d:%3.2f", m_playerThreats.get().at(i).AsFloat(),
                          GetThreatRanking(static_cast<PlayerTypes>(i)), m_playerTrusts.get().at(i).AsFloat());
        } else {
            score = ",";
            threat = ",";
        }
        scores += score;
        threats += threat;
    }
    log->Message(scores.c_str());
    log->Message(threats.c_str());
}

// Linux XP2 RVA 0x20605d0
void Diplomatic::LogActionScores() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x63048aa5u);
    if (!log || !log->IsEnabled()) return;
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const auto& definition : Definitions::GetDiplomaticActionDefinitions()) {
        ::String::Basic scores("");
        ::String::Basic score("");
        scores.Format("%d, %d, %s, ", gameTurn, m_pPlayer->GetID(), definition->GetDiplomaticActionType());
        const auto action = static_cast<DiplomaticActions>(definition->GetCollectionIndex());
        for (int i = 0; i < 64; ++i) {
            if (m_diploActionEvaluator.get()[i].IsInitialized()) {
                score.Format(", %3.1f:%3.1f", m_diploActionEvaluator.get()[i].Desirability(action, nullptr, nullptr, DealDirection::FROM_A_TO_B).AsFloat(),
                             m_diploActionEvaluator.get()[i].Cost(action, nullptr, nullptr, DealDirection::FROM_B_TO_A).AsFloat());
                scores += score;
            } else {
                score = ",";
                scores += score;
            }
        }
        log->Message(scores.c_str());
    }
}

// Linux XP2 RVA 0x2062b50
const char * Diplomatic::GetDiplomaticState(GameCore::PlayerTypes player) const {
    return m_diplomaticStates.get()[static_cast<int>(player)].GetStateName();
}

// Linux XP2 RVA 0x2062b70
int Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes player) const {
    return m_diplomaticStates.get()[static_cast<int>(player)].GetStateIndex();
}

// Linux XP2 RVA 0x2060290
GameCore::AI::DiplomaticPreference Diplomatic::GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    if (action == static_cast<DiplomaticActions>(-1)) return DiplomaticPreference::DISFAVORED;
    const int value = m_partnerActionPreference.get().at(static_cast<int>(opponent))[static_cast<int>(action)];
    return value > 0 ? DiplomaticPreference::FAVORED :
           value < 0 ? DiplomaticPreference::DISFAVORED : DiplomaticPreference::NEUTRAL;
}

// Linux XP2 RVA 0x2063290
GameCore::FixedPoint Diplomatic::GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    if (action != static_cast<DiplomaticActions>(-1)) return m_partnerActionWorth.get().at(static_cast<int>(opponent))[static_cast<int>(action)];
    return FixedPoint{0};
}

// Linux XP2 RVA 0x20612d0
bool Diplomatic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (contract != nullptr && contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2063120
GameCore::FixedPoint Diplomatic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const {
    const auto index = static_cast<int>(opponent);
    if (yield != GameCore::PSEUDOYIELD_DIPLOMATIC_BONUS || index == -1)
        return FixedPoint(0);
    if (m_diplomaticStates.get()[index].IsValid())
        return m_diplomaticStates.get()[index].GetDiplomaticBonus();
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2063b50
GameCore::AI::CityDisposition Diplomatic::DisposeOfRebelledCity(
    const GameCore::City::Instance * rebelledCity) const {
    if (rebelledCity->GetJustRebelledFrom() != static_cast<GameCore::PlayerTypes>(-1)) {
        const GameCore::PlayerTypes ownerBeforeRebellion = rebelledCity->GetJustRebelledFrom();
        if (GetPlayer()->GetDiplomacy().HasAllied(ownerBeforeRebellion) &&
            !GetPlayer()->GetDiplomacy().HasPermanentAlliance(ownerBeforeRebellion))
            return static_cast<GameCore::AI::CityDisposition>(4);
    }
    return static_cast<GameCore::AI::CityDisposition>(0);
}

// Linux XP2 RVA 0x2062070
void Diplomatic::OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(2));
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(2));
    }
}

// Linux XP2 RVA 0x20620f0
void Diplomatic::OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(3));
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(3));
    }
}

// Linux XP2 RVA 0x2062230
void Diplomatic::OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(5));
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(5));
    }
}

// Linux XP2 RVA 0x20622b0
void Diplomatic::OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(6));
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(6));
    }
}

// Linux XP2 RVA 0x2062b90
void Diplomatic::AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount) {
    m_baseDiploScores.edit()[int(player)] += FixedPoint{amount};
    AdjustDiplomaticScore(FixedPoint{amount}, player, static_cast<DiplomaticVisibilityTypes>(5));
}

// Linux XP2 RVA 0x2062c10
void Diplomatic::AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility) {
    m_diplomaticScores.edit()[int(player)] += adjustment;
    for (int i = int(visibility); i < 5; ++i)
        m_visibleScores.edit()[i][int(player)] += adjustment;
}

// Linux XP2 RVA 0x2063190
GameCore::FixedPoint Diplomatic::DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const {
    const auto& other = Context::Globals::GetPlayer(opponent);
    if (!m_pPlayer->GetDiplomacy().IsDiplomaticActionValid(
            action, opponent, false, true, true, nullptr, true)) return FixedPoint{0};
    return m_diploActionEvaluator.get()[static_cast<int>(other.GetID())]
        .Desirability(action, nullptr, nullptr, static_cast<DealDirection>(0));
}

// Linux XP2 RVA 0x2063d50
GameCore::AI::DiplomaticActions Diplomatic::ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action) {
    switch (static_cast<std::uint32_t>(action)) {
    case 0xb4f62da2u: return INDEX_DIPLOACTION_THIRD_PARTY_WAR;
    case 0xd836ccfcu: return INDEX_DIPLOACTION_RESIDENT_EMBASSY;
    case 0xf18dfd9au: return INDEX_DIPLOACTION_OPEN_BORDERS;
    case 0x209afa81u: return INDEX_DIPLOACTION_MAKE_PEACE;
    case 0x236dda8au: return INDEX_DIPLOACTION_JOINT_WAR;
    case 0x580f9d64u: return INDEX_DIPLOACTION_DEFENSIVE_PACT;
    case 0x607fb415u: return INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
    case 0x6932036bu: return INDEX_DIPLOACTION_ALLIANCE;
    default: return static_cast<DiplomaticActions>(-1);
    }
}

// Linux XP2 RVA 0x2061ef0
void Diplomatic::MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(1));
        m_pPlayer->GetMilitaryAI().EndOperationsAgainst(second->GetID());
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(1));
        m_pPlayer->GetMilitaryAI().EndOperationsAgainst(first->GetID());
    }
}

// Linux XP2 RVA 0x2062170
void Diplomatic::OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second) {
    if (first == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(4));
        m_pPlayer->GetMilitaryAI().EndOperationsAgainst(second->GetID());
    } else if (second == m_pPlayer) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(4));
        m_pPlayer->GetMilitaryAI().EndOperationsAgainst(first->GetID());
    }
}

// Linux XP2 RVA 0x2062330
void Diplomatic::OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int) {
    if (first && second && first->GetDiplomacy().HasPermanentAlliance(second->GetID())) return;
    if (second && m_pPlayer == first) {
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(7));
    } else if (first && m_pPlayer == second) {
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(7));
    }
}

// Linux XP2 RVA 0x2061e30
void Diplomatic::GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar) {
    if (first == m_pPlayer) {
        const auto opponent = second->GetID();
        m_diplomaticStates.edit()[static_cast<int>(second->GetID())].Trigger(static_cast<DiplomaticTriggers>(0));
        m_pPlayer->GetMilitaryAI().EndNonwarOperations();
        m_pPlayer->GetMilitaryAI().PrepareForWarWith(opponent, false);
    } else if (second == m_pPlayer) {
        const auto opponent = first->GetID();
        m_diplomaticStates.edit()[static_cast<int>(first->GetID())].Trigger(static_cast<DiplomaticTriggers>(0));
        m_pPlayer->GetMilitaryAI().EndNonwarOperations();
        m_pPlayer->GetMilitaryAI().PrepareForWarWith(opponent, false);
    }
}

// Linux XP2 RVA 0x20633f0
int Diplomatic::GetThreatRanking(GameCore::PlayerTypes opponent) const {
    const FixedPoint threat = m_playerThreats.get()[int(opponent)];
    if (threat >= FixedPoint{0}) {
        // Linux XP2 RVA 0x20698f0
        int ranking = std::count_if(m_playerThreats.get().begin(), m_playerThreats.get().end(),
            [threat](const FixedPoint& other) { return other > threat; });
        return ranking + 1;
    }
    return -1;
}

// Linux XP2 RVA 0x20641a0
GameCore::FixedPoint Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const {
    int dealValueItem = item.GetValueType();
    unsigned secondParam = ~0u;
    if (const Data::TypedVariant* typedVariant =
            item.EditParameters().FindVariant(0xc9f3bfe3u))
        secondParam = typedVariant->GetValue();
    FixedPoint value =
        EvaluateDealItemConst(item, dealValueItem, secondParam, isEmergency);
    if (item.GetType() == 0x8bbf84ccu) {
        item.SetValueType(Data::TypedVariant{dealValueItem});
        if (secondParam != ~0u)
            item.EditParameters().SetVariant(0xc9f3bfe3u, secondParam);
    }
    return value;
}

// Linux XP2 RVA 0x20623f0
void Diplomatic::OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState) {
    if (opponent != static_cast<PlayerTypes>(-1) && newState >= 0)
        m_diploActionEvaluator.edit()[int(opponent)].Execute(0);
    Reporting::Event::Send(
        Reporting::Event::Type{0xeaa9d373u, 0x8654469fu},
        Reporting::Value{0xd6fcf3e4u, static_cast<int>(m_pPlayer->GetID())},
        Reporting::Value{0xa1fbc372u, static_cast<int>(opponent)},
        Reporting::Value{0x15808e44u, oldState != newState});
}

// Linux XP2 RVA 0x20628c0
void Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference) {
    const int i = static_cast<int>(opponent);
    const int j = static_cast<int>(action);
    switch (preference) {
    case DiplomaticPreference::FAVORED:
        ++m_partnerActionPreference.edit()[i][j];
        break;
    case DiplomaticPreference::DISFAVORED:
        --m_partnerActionPreference.edit()[i][j];
        break;
    case DiplomaticPreference::NEUTRAL:
        if (m_partnerActionPreference.get().at(i)[j] > 0)
            m_partnerActionPreference.edit()[i][j] = std::max(m_partnerActionPreference.edit()[i][j] - 1, 0);
        else
            m_partnerActionPreference.edit()[i][j] = std::min(m_partnerActionPreference.edit()[i][j] + 1, 0);
        break;
    }
}

// Linux XP2 RVA 0x2062a30
void Diplomatic::OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergencyType));
    const auto* emergency = Emergency::Manager::Get().GetEmergency(target, emergencyType);
    if (emergency && emergency->ContainsPlayerID(m_pPlayer->GetID())) {
        const auto* xp2Alliance = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
            alliance->GetEmergencyTypeHash());
        if (xp2Alliance) {
            for (const auto* const & source : xp2Alliance->GetScoreSources()) {
                if (!source->IsFromGold()) continue;
                SetPartnerActionPreference(target, INDEX_DIPLOACTION_PROPOSE_TRADE,
                                           DiplomaticPreference::NEUTRAL);
                ChangePartnerActionWorth(target, INDEX_DIPLOACTION_PROPOSE_TRADE,
                    FixedPoint{-Context::Globals::GetParameters()->AI_TRADE_VALUE_FOR_AID()});
            }
        }
    }
}

// Linux XP2 RVA 0x2062510
void Diplomatic::OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062510: push   rbp
    0x2062511: push   r15
    0x2062513: push   r14
    0x2062515: push   r13
    0x2062517: push   r12
    0x2062519: push   rbx
    0x206251a: sub    rsp,0x28
    0x206251e: mov    ebx,ecx
    0x2062520: mov    r14d,edx
    0x2062523: mov    r12d,esi
    0x2062526: mov    rbp,rdi
    0x2062529: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x206252e: mov    rdi,rax
    0x2062531: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2062536: cmp    eax,ebx
    0x2062538: jne    206265b
    0x206253e: call   1e68cd0 <GameCore::Emergency::Manager::Edit()@plt>
    0x2062543: mov    rbx,rax
    0x2062546: mov    rdi,QWORD PTR [rbp+0xa0]
    0x206254d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2062552: test   al,al
    0x2062554: jne    206265b
    0x206255a: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062561: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062566: cmp    eax,r12d
    0x2062569: je     206265b
    0x206256f: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2062576: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x206257b: lea    rdi,[rsp+0x10]
    0x2062580: mov    rsi,rax
    0x2062583: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2062588: mov    rdi,rbx
    0x206258b: mov    esi,r12d
    0x206258e: mov    edx,r14d
    0x2062591: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x2062596: mov    r15,rax
    0x2062599: test   r15,r15
    0x206259c: je     206265b
    0x20625a2: xor    esi,esi
    0x20625a4: mov    rdi,r15
    0x20625a7: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x20625ac: mov    rbx,rax
    0x20625af: mov    rdi,r15
    0x20625b2: call   1f9b560 <GameCore::Emergency::Instance::GetDataEnd() const@plt>
    0x20625b7: cmp    rbx,rax
    0x20625ba: je     2062605
    0x20625bc: mov    edi,DWORD PTR [rbx]
    0x20625be: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x20625c3: mov    rbx,rax
    0x20625c6: test   rbx,rbx
    0x20625c9: je     2062605
    0x20625cb: mov    rdi,QWORD PTR [rbp+0xa0]
    0x20625d2: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x20625d7: mov    rdi,rax
    0x20625da: call   1e5b400 <GameCore::AI::Targets::EditKnowledgeBase()@plt>
    0x20625df: mov    r13,rax
    0x20625e2: mov    rdi,rbx
    0x20625e5: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20625ea: lea    rbx,[rsp+0x20]
    0x20625ef: mov    rdi,rbx
    0x20625f2: mov    rsi,rax
    0x20625f5: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x20625fa: mov    rdi,r13
    0x20625fd: mov    rsi,rbx
    0x2062600: call   1f39b70 <GameCore::AI::CivKnowledge::UpdateCity(GameCore::Player::ComponentID const&)@plt>
    0x2062605: mov    BYTE PTR [rsp+0xf],0x0
    0x206260a: lea    rbx,[rsp+0x18]
    0x206260f: lea    rsi,[rsp+0x10]
    0x2062614: mov    rdi,rbx
    0x2062617: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206261c: mov    rdi,r15
    0x206261f: call   1f4fda0 <GameCore::Emergency::Instance::GetTurnsRemaining() const@plt>
    0x2062624: mov    r9,QWORD PTR [rbp+0xa0]
    0x206262b: lea    r10,[rsp+0xf]
    0x2062630: lea    rbp,[rsp+0x20]
    0x2062635: mov    ecx,0x0
    0x206263a: mov    esi,r14d
    0x206263d: mov    rdi,rbp
    0x2062640: mov    rdx,rbx
    0x2062643: mov    r8d,eax
    0x2062646: push   r10
    0x2062648: push   r12
    0x206264a: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x206264f: add    rsp,0x10
    0x2062653: mov    rdi,rbp
    0x2062656: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x206265b: add    rsp,0x28
    0x206265f: pop    rbx
    0x2062660: pop    r12
    0x2062662: pop    r13
    0x2062664: pop    r14
    0x2062666: pop    r15
    0x2062668: pop    rbp
    0x2062669: ret
    */
    if (Context::Globals::GetGame()->GetCurrentGameTurn() != turn) return;
    auto& manager = Emergency::Manager::Edit();
    if (m_pPlayer->IsHuman() || target == m_pPlayer->GetID()) return;
    const auto discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    const auto* emergency = manager.GetEmergency(target, emergencyType);
    if (!emergency) return;
    const auto firstData = emergency->GetData(Emergency::Instance::CITY_ID);
    if (firstData != emergency->GetDataEnd()) {
        if (const auto* city = City::CManager::GetCityAt(*firstData)) {
            auto& knowledgeBase = m_pPlayer->EditTargets().EditKnowledgeBase();
            const auto id = city->GetDistrict().GetComponentID();
            knowledgeBase.UpdateCity(id);
        }
    }
    bool ignoreFavored = false;
    ValueManager::Value(emergencyType, discount, 0,
                        emergency->GetTurnsRemaining(), *m_pPlayer, target, ignoreFavored).AsInt();
}

// Linux XP2 RVA 0x2062670
void Diplomatic::OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn) {
    /* XP2 assembly
    0x2062670: push   rbp
    0x2062671: push   r15
    0x2062673: push   r14
    0x2062675: push   r13
    0x2062677: push   r12
    0x2062679: push   rbx
    0x206267a: sub    rsp,0x28
    0x206267e: mov    ebx,edx
    0x2062680: mov    DWORD PTR [rsp+0xc],esi
    0x2062684: mov    QWORD PTR [rsp+0x10],rdi
    0x2062689: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x206268e: mov    rdi,rax
    0x2062691: mov    esi,ebx
    0x2062693: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2062698: mov    r15,rax
    0x206269b: test   r15,r15
    0x206269e: je     206289c
    0x20626a4: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x20626a9: mov    rdi,rax
    0x20626ac: mov    esi,DWORD PTR [rsp+0xc]
    0x20626b0: mov    edx,ebx
    0x20626b2: call   1e365f0 <GameCore::Emergency::Manager::GetEmergency(GameCore::PlayerTypes, GameCore::EmergencyTypes) const@plt>
    0x20626b7: mov    rbx,rax
    0x20626ba: test   rbx,rbx
    0x20626bd: je     206289c
    0x20626c3: mov    rax,QWORD PTR [rsp+0x10]
    0x20626c8: mov    rdi,QWORD PTR [rax+0xa0]
    0x20626cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20626d4: mov    rdi,rbx
    0x20626d7: mov    esi,eax
    0x20626d9: call   1e9d4f0 <GameCore::Emergency::Instance::ContainsPlayerID(GameCore::PlayerTypes) const@plt>
    0x20626de: test   al,al
    0x20626e0: je     206289c
    0x20626e6: mov    rdi,r15
    0x20626e9: call   1f95a50 <GameCore::Definition::EmergencyAlliance::IsWarOnTarget() const@plt>
    0x20626ee: test   al,al
    0x20626f0: je     20627dc
    0x20626f6: mov    rdi,rbx
    0x20626f9: call   1e0c960 <GameCore::Emergency::Instance::GetTarget() const@plt>
    0x20626fe: mov    ebp,eax
    0x2062700: mov    rax,QWORD PTR [rsp+0x10]
    0x2062705: mov    rdi,QWORD PTR [rax+0xa0]
    0x206270c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2062711: cmp    ebp,eax
    0x2062713: je     20627dc
    0x2062719: xor    esi,esi
    0x206271b: mov    rdi,rbx
    0x206271e: call   1ec6dd0 <GameCore::Emergency::Instance::GetData(GameCore::Emergency::Instance::DataTypes) const@plt>
    0x2062723: test   rax,rax
    0x2062726: je     20627dc
    0x206272c: mov    edi,DWORD PTR [rax]
    0x206272e: call   1f7df10 <GameCore::City::CManager::GetCityAt(unsigned int)@plt>
    0x2062733: mov    r12,rax
    0x2062736: test   r12,r12
    0x2062739: je     20627dc
    0x206273f: mov    rdi,r12
    0x2062742: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2062747: cmp    eax,DWORD PTR [rsp+0xc]
    0x206274b: jne    20627dc
    0x2062751: call   1ed3bd0 <GameCore::Definitions::GetAiOperationTypeDefinitions()@plt>
    0x2062756: mov    rbx,rax
    0x2062759: lea    rdi,[rip+0xda191c]        # 2e0407c <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4dc>
    0x2062760: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2062765: mov    rdi,rbx
    0x2062768: mov    esi,eax
    0x206276a: call   1e1dd60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiOperationType>::Find(unsigned int) const@plt>
    0x206276f: mov    rbx,rax
    0x2062772: test   rbx,rbx
    0x2062775: je     20627dc
    0x2062777: mov    rax,QWORD PTR [rsp+0x10]
    0x206277c: mov    rdi,QWORD PTR [rax+0xa0]
    0x2062783: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x2062788: mov    r14,rax
    0x206278b: mov    rdi,rbx
    0x206278e: call   1f05b50 <GameCore::Definition::AiOperationType::GetValue() const@plt>
    0x2062793: mov    ebp,eax
    0x2062795: lea    rsi,[rip+0xf199e5]        # 2f7c181 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x911>
    0x206279c: lea    rdi,[rsp+0x18]
    0x20627a1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x20627a6: mov    rdi,r12
    0x20627a9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627ae: mov    rbx,rax
    0x20627b1: mov    rdi,r12
    0x20627b4: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20627b9: lea    rdx,[rsp+0x18]
    0x20627be: mov    rdi,r14
    0x20627c1: mov    esi,ebp
    0x20627c3: mov    ecx,DWORD PTR [rsp+0xc]
    0x20627c7: mov    r8,rbx
    0x20627ca: mov    r9,rax
    0x20627cd: call   1ec1480 <GameCore::AI::Military::StartEmergencyOperation(unsigned int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x20627d2: lea    rdi,[rsp+0x18]
    0x20627d7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20627dc: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x20627e1: mov    rbx,rax
    0x20627e4: mov    rdi,r15
    0x20627e7: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x20627ec: mov    rdi,rbx
    0x20627ef: mov    esi,eax
    0x20627f1: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x20627f6: test   rax,rax
    0x20627f9: je     206289c
    0x20627ff: mov    rdi,rax
    0x2062802: call   1e9f720 <GameCore::Definition::EmergencyAlliance_XP2::GetScoreSources() const@plt>
    0x2062807: mov    rbp,rax
    0x206280a: mov    rdi,rbp
    0x206280d: call   1f0ebe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::begin() const@plt>
    0x2062812: mov    rbx,rax
    0x2062815: mov    rdi,rbp
    0x2062818: call   1eb4950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::end() const@plt>
    0x206281d: mov    r12,rax
    0x2062820: cmp    rbx,r12
    0x2062823: je     206289c
    0x2062825: lea    r15,[rsp+0x20]
    0x206282a: mov    r13,QWORD PTR [rsp+0x10]
    0x206282f: mov    r14d,DWORD PTR [rsp+0xc]
    0x2062834: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2062840: mov    rdi,QWORD PTR [rbx]
    0x2062843: call   1f67e20 <GameCore::Definition::EmergencyScoreSource::IsFromGold() const@plt>
    0x2062848: test   al,al
    0x206284a: je     2062893
    0x206284c: mov    rax,QWORD PTR [rip+0x1aa70fd]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x2062853: mov    rbp,rax
    0x2062856: mov    edx,DWORD PTR [rbp+0x0]
    0x2062859: mov    ecx,0x1
    0x206285e: mov    rdi,r13
    0x2062861: mov    esi,r14d
    0x2062864: call   1fa7df0 <GameCore::AI::Diplomatic::SetPartnerActionPreference(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticPreference)@plt>
    0x2062869: mov    ebp,DWORD PTR [rbp+0x0]
    0x206286c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2062871: mov    rdi,rax
    0x2062874: call   1f2ba40 <GameCore::Game::GlobalParameters::AI_TRADE_VALUE_FOR_AID() const@plt>
    0x2062879: mov    rdi,r15
    0x206287c: mov    esi,eax
    0x206287e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2062883: mov    rdi,r13
    0x2062886: mov    esi,r14d
    0x2062889: mov    edx,ebp
    0x206288b: mov    rcx,r15
    0x206288e: call   1eb2330 <GameCore::AI::Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions, FixedPointT<8u>)@plt>
    0x2062893: add    rbx,0x8
    0x2062897: cmp    r12,rbx
    0x206289a: jne    2062840
    0x206289c: add    rsp,0x28
    0x20628a0: pop    rbx
    0x20628a1: pop    r12
    0x20628a3: pop    r13
    0x20628a5: pop    r14
    0x20628a7: pop    r15
    0x20628a9: pop    rbp
    0x20628aa: ret
    0x20628ab: mov    rbx,rax
    0x20628ae: lea    rdi,[rsp+0x18]
    0x20628b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20628b8: mov    rdi,rbx
    0x20628bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().At(
        static_cast<uint>(emergencyType));
    if (!alliance) return;
    const auto* emergency = Emergency::Manager::Get().GetEmergency(target, emergencyType);
    if (!emergency || !emergency->ContainsPlayerID(m_pPlayer->GetID())) return;

    if (alliance->IsWarOnTarget() && emergency->GetTarget() != m_pPlayer->GetID()) {
        const auto plot = emergency->GetData(Emergency::Instance::CITY_ID);
        if (plot) {
            const auto* city = City::CManager::GetCityAt(*plot);
            if (city && city->GetOwner() == target) {
                const auto* operationType = Definitions::GetAiOperationTypeDefinitions().Find(
                    Utilities::MakeHash("CITY_ASSAULT"));
                if (operationType) {
                    const auto operationTypeHash = operationType->GetValue();
                    const String::Basic targetType{"WAR"};
                    m_pPlayer->GetMilitaryAI().StartEmergencyOperation(operationTypeHash, targetType, target,
                                                     city->GetLocation(), city->GetLocation());
                }
            }
        }
    }

    if (!Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        alliance->GetEmergencyTypeHash())) return;
    for (const auto* const & source : Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        alliance->GetEmergencyTypeHash())->GetScoreSources()) {
        if (!source->IsFromGold()) continue;
        SetPartnerActionPreference(target, INDEX_DIPLOACTION_PROPOSE_TRADE,
                                   DiplomaticPreference::FAVORED);
        ChangePartnerActionWorth(target, INDEX_DIPLOACTION_PROPOSE_TRADE,
            FixedPoint{Context::Globals::GetParameters()->AI_TRADE_VALUE_FOR_AID()});
    }
}

// Linux XP2 RVA 0x2063f10
GameCore::FixedPoint Diplomatic::EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int> * invalidDealItems) const {
    FixedPoint value{0};
    const GameCore::Player::Instance& otherPlayer =
        Player::Manager::GetInstance().GetPlayer(
            deal.GetOtherPlayer(m_pPlayer->GetID()));
    bool isEmergency = false;
    if (m_pPlayer->GetDiplomacy().IsAtWarWith(otherPlayer.GetID())) {
        const auto score = m_pPlayer->GetTargets().GetKnowledgeBase()
                               .GetWarKnowledge(otherPlayer.GetID()).CurrentWarScore();
        const auto& handler = m_diploActionEvaluator.get()[
            static_cast<int>(otherPlayer.GetID())];
        if (handler.IsInitialized()) {
            const auto worth = handler.Desirability(INDEX_DIPLOACTION_MAKE_PEACE,
                                                    nullptr, nullptr, static_cast<DealDirection>(0));
            if (score < 0 && worth > 0 && score.Abs() > worth / FixedPoint{2})
                isEmergency = true;
        }
    }
    bool hasInvalidItems = false;
    for (const auto& item : deal.GetItems()) {
        if (!item) continue;
        FixedPoint itemValue = EvaluateDealItem(*item, isEmergency);
        value += itemValue;
        if (invalidDealItems && itemValue == ValueManager::INVALID_PV) {
            invalidDealItems->push_back(
                int(&item - deal.GetItems().begin()));
            hasInvalidItems = true;
        }
    }
    return hasInvalidItems ? ValueManager::INVALID_PV : value;
}

// Linux XP2 RVA 0x2060b70
GameCore::AI::OffTurnProcessingStatus Diplomatic::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (!m_doneOffTurn.get()) {
        if (!m_pPlayer->GetMilitaryAI().HasAnalyzedForces())
            return OffTurnProcessingStatus::PROCESSED_CONTINUE;
        if (!m_diploActionEvaluator.get().IsReady()) {
            std::copy(m_baseDiploScores.edit().begin(), m_baseDiploScores.edit().end(),
                      m_diplomaticScores.edit().begin());
            for (const auto playerId : Player::Manager::GetInstance().GetAliveIDs()) {
                const int id = static_cast<int>(playerId);
                m_diplomaticScores.edit()[id] += m_pPlayer->GetDiplomacy().GetBlackboard().GetDiplomaticModifier(
                    playerId, static_cast<DiplomaticVisibilityTypes>(-1));
                if (Player::Manager::GetInstance().IsMinor(playerId))
                    m_pPlayer->IsMajor();
                for (int access = 0; access < 5; ++access) {
                    m_visibleScores.edit()[access][id] =
                        m_pPlayer->GetDiplomacy().GetBlackboard().GetDiplomaticModifier(
                            playerId, static_cast<DiplomaticVisibilityTypes>(access));
                }
            }
            CalculateThreatAndTrust();
            for (auto& state : m_diplomaticStates.edit()) state.UpdateScore(this);
        }
        m_doneOffTurn = true;
        return shouldContinue();
    }
    return OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x2061510
void Diplomatic::ReinitializeStates(const GameCore::Player::Instance * revivedPlayer) {
    if (revivedPlayer == m_pPlayer) {
        for (const auto& other : Player::Manager::GetInstance().GetAliveIDs()) {
            if (Player::Manager::GetInstance().GetPlayer(other).IsBarbarian()) continue;
            if (m_pPlayer->GetDiplomacy().HasMet(other)) {
                m_diploActionEvaluator.edit()[int(other)].Initialize(m_pPlayer->GetID(), other);
                m_diplomaticStates.edit()[int(other)].Initialize(m_pPlayer->GetID(), other, false);
                m_diplomaticStates.edit()[int(other)].Activate(true);
                if (m_pPlayer->GetDiplomacy().HasPermanentAlliance(other)) {
                    const auto& world = Game::DiplomaticRelations::Get();
                    for (const auto& enemyId : Player::Manager::GetInstance().GetAliveIDs()) {
                        if (Player::Manager::GetInstance().GetPlayer(enemyId).IsBarbarian()) continue;
                        if (world.IsAtWar(other, enemyId)) {
                            m_pPlayer->EditDiplomacy().IndividualDeclareWarOn(enemyId, world.GetWarType(other, enemyId), true, false);
                        }
                    }
                }
            }
        }
    } else if (!m_pPlayer->IsBarbarian() && m_pPlayer->GetDiplomacy().HasMet(revivedPlayer->GetID())) {
        const auto id = revivedPlayer->GetID();
        m_diploActionEvaluator.edit()[int(id)].Initialize(m_pPlayer->GetID(), id);
        m_diplomaticStates.edit()[int(id)].Initialize(m_pPlayer->GetID(), id, false);
        m_diplomaticStates.edit()[int(id)].Activate(true);
    }
}

// Linux XP2 RVA 0x2060870
void Diplomatic::AnalyzeDiplomaticPartners() {
    int numFriendsNeeded = 1;
    const auto& playerDiplomacy = m_pPlayer->GetDiplomacy();
    const auto& gameDiplomacy = Game::DiplomaticRelations::Get();
    int expiringFriendshipTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + 1 -
        Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->DIPLOMACY_ALLIANCE_TIME_LIMIT(),
            static_cast<GameSpeed_ScalingTypes>(0xafc894aa));
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> currentKnownScores;
    currentKnownScores.assign(64, -1);
    int bestScore = 0;
    m_bestPotentialFriend = static_cast<PlayerTypes>(-1);
    for (auto* const otherPlayer : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (otherPlayer != m_pPlayer && playerDiplomacy.HasMet(otherPlayer->GetID())) {
            auto diploVisibility = m_pPlayer->GetDiplomacy().GetVisibilityOn(otherPlayer->GetID());
            int knownScore = otherPlayer->GetDiplomaticAI().GetKnownDiplomaticScore(m_pPlayer->GetID(), diploVisibility);
            if (playerDiplomacy.HasDeclaredFriendship(otherPlayer->GetID())) {
                if (knownScore > bestScore &&
                    gameDiplomacy.GetDeclaredFriendshipTurn(m_pPlayer->GetID(), otherPlayer->GetID()) <= expiringFriendshipTurn) {
                    bestScore = knownScore;
                    m_bestPotentialFriend = otherPlayer->GetID();
                    --numFriendsNeeded;
                } else {
                    numFriendsNeeded -= 2;
                }
            } else if (playerDiplomacy.IsAtWarWith(otherPlayer->GetID()) ||
                       otherPlayer->GetDiplomacy().HasDenounced(m_pPlayer->GetID())) {
                ++numFriendsNeeded;
            } else if (knownScore > bestScore) {
                bestScore = knownScore;
                m_bestPotentialFriend = otherPlayer->GetID();
            }
        }
    }
    if (numFriendsNeeded <= 0) m_bestPotentialFriend = static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x205fd60
void Diplomatic::AdjustAllianceCosts() {
    const auto& alliances = Definitions::GetAllianceDefinitions();
    for (auto& actionHandler : m_diploActionEvaluator.edit()) {
        if (!actionHandler.IsInitialized()) continue;
        const bool isAiOpponent =
            GameCore::Player::Manager::GetInstance().IsAI(actionHandler.GetOpponent());
        const auto& opponent =
            GameCore::Player::Manager::GetInstance().GetPlayer(actionHandler.GetOpponent());
        DiplomaticActions favoredAllianceAction = DiplomaticActions::NO_DIPLOMATIC_ACTION;
        FixedPoint bestAllianceValue{0};
        for (const auto& alliance : alliances) {
            for (const auto* const& action : alliance->GetActionCollection()) {
                if (action != nullptr) {
                    const auto actionIndex =
                        static_cast<DiplomaticActions>(action->GetCollectionIndex());
                    const FixedPoint desire = actionHandler.Desirability(
                        actionIndex, nullptr, nullptr, static_cast<DealDirection>(0));
                    if (desire > bestAllianceValue) {
                        favoredAllianceAction = actionIndex;
                        bestAllianceValue = desire;
                    }
                }
            }
        }
        if (favoredAllianceAction != DiplomaticActions::NO_DIPLOMATIC_ACTION) {
            for (const auto& alliance : alliances) {
                for (const auto* const& action : alliance->GetActionCollection()) {
                    if (action != nullptr) {
                        const auto actionIndex =
                            static_cast<DiplomaticActions>(action->GetCollectionIndex());
                        const FixedPoint desire = actionHandler.Desirability(
                            actionIndex, nullptr, nullptr, static_cast<DealDirection>(0));
                        const FixedPoint delta = bestAllianceValue - desire;
                        actionHandler.ChangeDesirability(actionIndex, delta * FixedPoint{-1});
                        if (isAiOpponent) {
                            if (opponent.GetDiplomaticAI().GetDiploActionEvaluators()[
                                static_cast<int>(m_pPlayer->GetID())].Cost(actionIndex, nullptr, nullptr, static_cast<DealDirection>(1)) > desire) {
                                actionHandler.ChangeDesirability(
                                    actionIndex, actionHandler.Desirability(
                                        actionIndex, nullptr, nullptr, static_cast<DealDirection>(0)) * FixedPoint{-1});
                            }
                        }
                        actionHandler.ChangeCost(actionIndex, delta);
                        if (actionHandler.Cost(actionIndex, nullptr, nullptr, static_cast<DealDirection>(1)) <
                                FixedPoint{0} && actionIndex != favoredAllianceAction) {
                            actionHandler.ChangeCost(
                                actionIndex,
                                actionHandler.Cost(actionIndex, nullptr, nullptr, static_cast<DealDirection>(1)) *
                                        FixedPoint{-1} + FixedPoint{50});
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x205eab0
void Diplomatic::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    for (auto& handler : m_diploActionEvaluator.edit()) handler.Uninitialize();
    m_diplomaticStates.edit().Uninitialize();
    m_diploActionEvaluator.edit().Uninitialize();
    m_influenceModifiers.clear();
    m_managedContracts.edit().clear();
    m_requestedItems.edit().clear();
    m_excludedItems.edit().clear();
    m_favorTradedThisTurn = 0;
    if (!m_pPlayer) return;
    if (!Context::Globals::GetContext()->GetWorldBuilder().IsActive()) {
        Context::Globals::GetGame()->GetSignals().OnPlayersMet.Unsubscribe(m_metPlayerSignal);
        Context::Globals::GetGame()->GetSignals().OnWarDeclared.Unsubscribe(m_warStartedSignal);
        Context::Globals::GetGame()->GetSignals().OnPeaceDeclared.Unsubscribe(m_warEndedSignal);
        Context::Globals::GetGame()->GetSignals().OnDealEnacted.Unsubscribe(m_dealEnactedSignal);
        Context::Globals::GetGame()->GetSignals().OnDealItemReneged.Unsubscribe(m_dealRenegedSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerDenounced.Unsubscribe(m_denouncementHandle);
        Context::Globals::GetGame()->GetSignals().OnDenounceEnded.Unsubscribe(m_denouncementEndedHandle);
        Context::Globals::GetGame()->GetSignals().OnFriendshipDeclared.Unsubscribe(m_declaredFriendHandle);
        Context::Globals::GetGame()->GetSignals().OnFriendshipEnded.Unsubscribe(m_declaredFriendEndedHandle);
        Context::Globals::GetGame()->GetSignals().OnAllianceDeclared.Unsubscribe(m_allianceHandle);
        Context::Globals::GetGame()->GetSignals().OnAllianceEnded.Unsubscribe(m_allianceEndedHandle);
        Context::Globals::GetGame()->GetSignals().OnPlayerRevived.Unsubscribe(m_playerRevivedSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Unsubscribe(m_playerIntroducedSignal);
        Context::Globals::GetGame()->GetSignals().OnEmergencyAvailable.Unsubscribe(m_emergencyAllianceSignal);
        Context::Globals::GetGame()->GetSignals().OnEmergencyStarted.Unsubscribe(m_emergencyStartedSignal);
        Context::Globals::GetGame()->GetSignals().OnEmergencyEnded.Unsubscribe(m_emergencyEndedSignal);
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_pPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_pPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_pPlayer->GetSignals().OnInfluenceGivenTo.Unsubscribe(m_gaveInfluenceSignal);
        m_pPlayer->GetSignals().OnInfluenceReceivedFrom.Unsubscribe(m_receivedInfluenceSignal);
        m_pPlayer->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
        m_pPlayer->GetSignals().ChangedDiplomaticState.Unsubscribe(m_changedDiplomaticStateSignal);
    }
    for (auto& state : m_diplomaticStates.edit()) state.Uninitialize(this);
    for (auto& handler : m_diploActionEvaluator.edit()) handler.Uninitialize();
    m_pPlayer = nullptr;
}

// Linux XP2 RVA 0x2060e10
void Diplomatic::CalculateThreatAndTrust() {
    const auto& playerDiplomacy = m_pPlayer->GetDiplomacy();
    const auto& playerKnowledge = m_pPlayer->GetTargets().GetKnowledgeBase();
    const auto& playerMilitary = m_pPlayer->GetMilitaryAI();
    const int& myMilitaryStrength = m_pPlayer->GetStats().GetMilitaryStrength(static_cast<DomainTypes>(-1), true);
    m_numMajorsMet = 0;
    std::fill(m_playerThreats.edit().begin(), m_playerThreats.edit().end(), FixedPoint{0});
    std::fill(m_playerMajorThreats.edit().begin(), m_playerMajorThreats.edit().end(), false);
    const auto& victoryManager = Context::Globals::GetGame()->GetVictoryManager();
    for (auto* const& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
        if (!playerDiplomacy.HasMet(majorCiv->GetID()) &&
            majorCiv->GetID() != m_pPlayer->GetID()) continue;
        ++m_numMajorsMet;
        auto& currentThreat = m_playerThreats.edit()[static_cast<int>(majorCiv->GetID())];
        const FixedPoint victoryThreat =
            playerKnowledge.GetPlayerKnowledge(majorCiv->GetID()).VictoryProgress();
        if (victoryThreat > FixedPoint{0.4f}) {
            currentThreat += (victoryThreat - FixedPoint{0.4f}) * FixedPoint{100};
        }
        if (playerDiplomacy.GetAllianceLevelWithPlayer(majorCiv->GetID()) <= 2 &&
            victoryManager.GetWinningTeam() == static_cast<TeamTypes>(-1)) {
            for (const auto& victory : Definitions::GetVictoryDefinitions()) {
                const auto type = static_cast<VictoryTypes>(victory->GetCollectionIndex());
                if (!victoryManager.IsVictoryEnabled(type)) continue;
                const int critical = victory->GetCriticalPercentage();
                int curProgress, totalProgress;
                (void)victoryManager.GetVictoryProgress(
                    majorCiv->GetTeam(), type, curProgress, totalProgress);
                m_playerMajorThreats.edit()[static_cast<int>(majorCiv->GetID())] |=
                    critical < 100 && critical * totalProgress <= 100 * curProgress;
            }
        }
        const int militaryDelta =
            majorCiv->GetStats().GetMilitaryStrength(static_cast<DomainTypes>(-1), true) - myMilitaryStrength;
        if (militaryDelta > 100)
            currentThreat += FixedPoint{float(militaryDelta) * 0.05f};
        const int regionMilitaryDelta =
            playerMilitary.GetRegionalStrengthOf(majorCiv->GetID()) - myMilitaryStrength;
        if (regionMilitaryDelta > 100)
            currentThreat += FixedPoint{float(regionMilitaryDelta) * 0.2f};
    }
}

// Linux XP2 RVA 0x20617f0
std::vector<std::pair<FixedPointT<8>, Localization::String>> Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes player) const {
    std::vector<std::pair<FixedPoint, Localization::String>> result;
    if (m_pPlayer->IsBarbarian()) return result;
    auto modifiers = Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem()
                         .GetModifiersOwnedBy(GameEffects::MakeObject(m_pPlayer));
    // Linux XP2 RVA 0x2069880
    const auto remove = std::remove_if(modifiers.begin(), modifiers.end(), [this](GameEffects::ModifierReference modifier) {
        m_modTagQuery->Bind(1, int(modifier->GetDefinition()->GetTypeId()));
        bool remove = true;
        while (m_modTagQuery->Step()) remove = false;
        m_modTagQuery->Reset();
        return remove;
    });
    modifiers.erase(remove, modifiers.end());
    const auto* pPlayer = Context::Globals::GetPlayerManager().GetValidPlayer(player);
    auto subject = GameEffects::MakeObject(pPlayer);
    auto& metadata = Context::Globals::GetGame()->GetGameEffects()->GetMetaDataProvider();
    auto& text = Context::Globals::GetGame()->GetGameEffects()->GetTextProvider();
    result.reserve(modifiers.size());
    for (auto& modifier : modifiers) {
        FixedPoint value{0};
        std::string field = "DiplomaticValue";
        bool success = metadata.GetValue(modifier, field, subject, value);
        if (success && !value.IsZero()) {
            std::string sample = "Sample";
            auto key = text.GetTextKeyByContext(modifier->GetDefinition()->GetId(), sample);
            if (!key.empty()) {
                auto toolTip = text.GetText(modifier, key, subject);
                result.emplace_back(value, toolTip);
            } else {
                auto toolTip = Localization::Lookup("LOC_TOOLTIP_DIPLOMACY_UNKNOWN_REASON");
                result.emplace_back(value, toolTip);
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x2064fb0
GameCore::AI::TradeItemDesirability Diplomatic::EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const {
    namespace Item = Diplomacy::Deal::Item;
    FixedPoint base{1};
    const auto owner = m_pPlayer->GetID();
    [[maybe_unused]] const auto otherPlayerDiscount = GetTradeDiscountValue(item.GetOtherPlayer(owner));
    const auto discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    switch (item.GetType()) {
    case static_cast<uint>(Item::Types::AGREEMENTS): base = 100; break;
    case static_cast<uint>(Item::Types::CAPTIVE): {
        const FixedPoint spyValue = Definitions::GetPseudoYieldDefinitions()
                                   .At(static_cast<uint>(PSEUDOYIELD_UNIT_SPY))
                                   ->GetDefaultValue() * 7.5f;
        base = spyValue + 100;
        break;
    }
    case static_cast<uint>(Item::Types::CITIES): base = 1000; break;
    case static_cast<uint>(Item::Types::FAVOR):
        base = Definitions::GetPseudoYieldDefinitions()
                   .At(static_cast<uint>(PSEUDOYIELD_DIPLOMATIC_FAVOR))
                   ->GetDefaultValue();
        break;
    case static_cast<uint>(Item::Types::GOLD): {
        const FixedPoint goldValue{Definitions::GetYieldDefinitions().At(static_cast<uint>(YIELD_GOLD))->GetDefaultValue()};
        base = ValueManager::DiscountTimedIncomeStream(
            goldValue * FixedPoint{item.GetAmount()}, discount, 0, item.GetDuration());
        break;
    }
    case static_cast<uint>(Item::Types::GREATWORK): {
        const FixedPoint culture{Definitions::GetYieldDefinitions().At(static_cast<uint>(YIELD_CULTURE))->GetDefaultValue()};
        const FixedPoint tourism{Definitions::GetPseudoYieldDefinitions()
                                     .At(static_cast<uint>(PSEUDOYIELD_TOURISM))
                                     ->GetDefaultValue()};
        const GameCore::GreatWorkListIndex greatWorkIndex = static_cast<GameCore::GreatWorkListIndex>(static_cast<int>(item.GetValueType()));
        const auto* const& row = Definitions::GetGreatWorkDefinitions().At(
            static_cast<uint>(Game::Culture::Get().GetGreatWorks()[static_cast<uint>(greatWorkIndex)].m_eType));
        base = tourism * FixedPoint{row->GetTourism()};
        for (const auto* const& change : row->GetYieldChanges())
            base += culture * FixedPoint{change->GetYieldChange()};
        base = ValueManager::DiscountTimedIncomeStream(
            base, discount, 0, Context::Globals::GetGame()->GetGlobalAi().GetHorizon(static_cast<ValueHorizon>(1)));
        break;
    }
    case static_cast<uint>(Item::Types::RESOURCES):
        base = ValueManager::DiscountTimedIncomeStream(5, discount, 0, item.GetDuration());
        break;
    }
    if (item.GetFromPlayer() == m_pPlayer->GetID()) base *= FixedPoint{-1};
    if (base.Abs() < 1) base = 1;
    // XP2 passes uninitialized scratch slots. Alliance evaluation can read
    // the first slot before writing to it.
    int extra;
    unsigned second;
    const auto value = EvaluateDealItemConst(item, extra, second, false);
    if (value == ValueManager::INVALID_PV || value == -ValueManager::INVALID_PV)
        return TradeItemDesirability::FORBIDDEN;
    if (value < 0) return TradeItemDesirability::POOR;
    const auto ratio = value / base;
    if (ratio >= FixedPoint{1.3f}) return TradeItemDesirability::DESIRED;
    return ratio < FixedPoint{0.7f} ? TradeItemDesirability::DISFAVORED
                                    : TradeItemDesirability::NEUTRAL;
}

// Linux XP2 RVA 0x2065630
GameCore::Diplomacy::Deal::ItemArray Diplomatic::GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const {
    namespace Deal = Diplomacy::Deal;
    Deal::ItemArray dealItems;
    auto discountValue = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    bool hasItemFromOwner = false;
    bool hasItemFromOpponent = false;
    bool dealHasDuration = false;
    for (const auto& item : currentDeal.GetItems()) {
        if (item->GetType() != static_cast<uint>(Deal::Item::Types::GOLD)) {
            if (item->GetFromPlayer() == owner) hasItemFromOwner = true;
            else if (item->GetFromPlayer() == opponent) hasItemFromOpponent = true;
            if (item->GetDuration() > 0) dealHasDuration = true;
        } else {
            goldNeeded += EvaluateDealItem(*item, isEmergency);
        }
    }
    if (hasItemFromOpponent && !hasItemFromOwner) {
        Deal::Manager::GetPossibleDealItems(
            &currentDeal, owner, opponent, Deal::Item::Types::GOLD, dealItems);
        goldNeeded = std::min(goldNeeded, FixedPoint{1}).Abs();
    } else if (hasItemFromOwner && !hasItemFromOpponent) {
        Deal::Manager::GetPossibleDealItems(
            &currentDeal, opponent, owner, Deal::Item::Types::GOLD, dealItems);
        goldNeeded = std::max(goldNeeded, FixedPoint{1});
    } else if (goldNeeded < 0) {
        Deal::Manager::GetPossibleDealItems(
            &currentDeal, owner, opponent, Deal::Item::Types::GOLD, dealItems);
        goldNeeded *= FixedPoint{-1};
    } else if (goldNeeded > 0) {
        Deal::Manager::GetPossibleDealItems(
            &currentDeal, opponent, owner, Deal::Item::Types::GOLD, dealItems);
        discountValue = GetTradeDiscountValue(opponent);
    }
    goldNeeded = std::max(goldNeeded, FixedPoint{1});
    FixedPoint maxGoldPerTurn =
        std::max(m_pPlayer->GetTreasury().GetLastIncomeExcludingTrade(), FixedPoint{0});
    FixedPoint possibleValue{0};
    for (auto& item : dealItems) {
        if (!isEmergency && item->GetDuration() >= 2 &&
            item->GetAmount() > maxGoldPerTurn.AsInt())
            item->SetAmount(maxGoldPerTurn.AsInt());
        possibleValue += EvaluateDealItem(*item, false);
    }
    if (!possibleValue.IsPositive()) possibleValue *= FixedPoint{-1};
    if (possibleValue < goldNeeded && !isEmergency) return {};

    bool hasAnyItem = false;
    bool prioritizeTimedGold = true;
    for (int i = 0; i < 2; ++i) {
        FixedPoint maxOtherGoldValue{0};
        for (auto& item : dealItems) {
            if (prioritizeTimedGold == (item->GetDuration() == 0)) {
                maxOtherGoldValue = EvaluateDealItem(*item, false).Abs();
                continue;
            }
            if (goldNeeded <= 5 && item->GetDuration() > 0) {
                item->SetAmount(0);
                continue;
            }
            if (!(goldNeeded > FixedPoint{0}) && !requireItem) {
                item->SetAmount(0);
                continue;
            }
            possibleValue = EvaluateDealItem(*item, false).Abs();
            if (possibleValue > goldNeeded) {
                const auto unit = ValueManager::DiscountTimedIncomeStream(
                    ValueManager::NormalizeYields(1, YIELD_GOLD, m_pPlayer), discountValue, 0, item->GetDuration());
                const auto amount = goldNeeded / (unit == 0 ? FixedPoint{1} : unit);
                if (unit > goldNeeded && (!dealHasDuration || maxOtherGoldValue > goldNeeded) &&
                    item->GetDuration() > 0) {
                    item->SetAmount(0);
                    possibleValue = 0;
                } else if (amount.Round() > 0 || (!hasAnyItem && requireItem)) {
                    if (amount < FixedPoint{item->GetAmount()})
                        item->SetAmount(std::max(amount.Round(), 1));
                    possibleValue = EvaluateDealItem(*item, false);
                    if (!possibleValue.IsPositive()) possibleValue *= FixedPoint{-1};
                    hasAnyItem = true;
                } else {
                    item->SetAmount(0);
                    possibleValue = 0;
                }
            }
            goldNeeded -= possibleValue;
        }
        prioritizeTimedGold = false;
    }
    return dealItems;
}

// Linux XP2 RVA 0x20601d0
static void LogIt(Interfaces::ILogFile1* log, PlayerTypes player, const char* message) {
    if (log && log->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> line;
        line.Format("%d, %d, %s", turn, int(player), message ? message : "");
        // The caller formats only numeric values and fixed labels.
        log->Message(line.c_str());
    }
}

// Linux XP2 RVA 0x205ef60
void Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (m_priority != priority || !firstActivation) return;

    m_diploActionEvaluator.edit().Execute(0);
    m_diplomaticStates.edit().Execute(0);

    using Progress = Control::Contract::ContractProgress;
    for (auto& contract : m_managedContracts.edit()) {
        if (!contract.get() || !contract->Validate(*this) ||
            (contract->GetProgress() != Progress::CP_IN_PROGRESS &&
             contract->GetProgress() != Progress::CP_ACCEPTED)) {
            contract.Release();
        } else if (contract->Update(*this)) {
            contract->Execute(*this);
        }
    }
    m_managedContracts.edit().erase(
        std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
        m_managedContracts.edit().end());

    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int cutoff = static_cast<int>(static_cast<unsigned>(turn) - 50u);
    m_requestedItems.edit().erase(
        std::remove_if(m_requestedItems.edit().begin(), m_requestedItems.edit().end(),
            // Linux XP2 RVA 0x2069870
            [cutoff](TradeItem& item) { return item.GameTurn <= cutoff; }),
        m_requestedItems.edit().end());
    m_favorTradedThisTurn = 0;
    AdjustAllianceCosts();

    m_minTroublingForce = m_minForceToNotice = FixedPoint{0};
    for (const auto& city : m_pPlayer->GetCities()) {
        const auto defense = city.GetDistrict().GetDefenseStrength(false);
        if (m_minForceToNotice.get() == FixedPoint{0} || defense < m_minForceToNotice.get())
            m_minForceToNotice = defense;
        if (defense > m_minTroublingForce.get()) m_minTroublingForce = defense;
    }

    for (auto& state : m_diplomaticStates.edit()) {
        state.UpdateState(this);
        if (!state.IsValid() && state.GetOpponent() != static_cast<PlayerTypes>(-1) &&
            m_pPlayer->GetDiplomacy().HasMet(state.GetOpponent()))
            state.Activate(true);
    }

    if (!m_pPlayer->IsHuman()) {
        FixedPoint best{0};
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> acted;
        acted.assign(64, false);

        auto* log = Context::Globals::GetLogging()->GetLogFile(0x63048aa5u);
        if (log && !log->IsEnabled()) log = nullptr;
        auto* const logLevel2 = log && log->GetLevel() > 1 ? log : nullptr;
        auto* const logLevel3 = log && log->GetLevel() > 2 ? log : nullptr;
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> message;
        const PlayerTypes player = m_pPlayer->GetID();

        for (;;) {
            DiplomaticActions bestAction = DiplomaticActions::NO_DIPLOMATIC_ACTION;
            PlayerTypes bestPlayer = PlayerTypes::NO_PLAYER;
            bool bestFavored = false;
            // InitializeLists only includes live players with roster IDs.
            for (Player::Instance* const& otherPlayer : Player::Manager::GetInstance().GetAlive()) {
                const auto other = otherPlayer->GetID();
                if (acted[int(other)]) {
                    if (logLevel3) {
                        message.Format("Has Action Against: %d", int(other));
                        LogIt(logLevel3, player, message.c_str());
                    }
                    continue;
                }
                const auto& state = m_diplomaticStates.get()[int(other)];
                if (!state.IsValid()) {
                    if (logLevel3) {
                        message.Format("Other player diplo invalid: %d", int(other));
                        LogIt(logLevel3, player, message.c_str());
                    }
                    continue;
                }
                if (state.HasChangedState()) {
                    if (logLevel3) {
                        message.Format("Other player diplo changed: %d", int(other));
                        LogIt(logLevel3, player, message.c_str());
                    }
                    continue;
                }
                if (Diplomacy::Manager::HasPendingSessionStatements(
                        m_pPlayer->GetID(), other, static_cast<Diplomacy::DiplomacyDirection>(2))) {
                    if (logLevel3) {
                        message.Format("Pending diplo to: %d", int(other));
                        LogIt(logLevel3, player, message.c_str());
                    }
                    continue;
                }
                for (const auto& action : state.GetAllowedActions()) {
                    const auto& handler = m_diploActionEvaluator.get()[int(other)];
                    if (!handler.IsInitialized()) continue;
                    const auto value = handler.Desirability(action, nullptr, nullptr, static_cast<DealDirection>(0));
                    if (m_actionPreference.get().size() <= static_cast<unsigned>(action)) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, m_actionPreference: %d : Target %d",
                                           int(action), value.AsFloat(), int(m_actionPreference.get().size()), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                    } else if (GetActionDesirability(action) == DiplomaticPreference::DISFAVORED) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, Desirability DISFAVORED : Target %d",
                                           int(action), value.AsFloat(), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                    } else if (GetPartnerActionPreference(other, action) == DiplomaticPreference::DISFAVORED) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, Partner action DISFAVORED : Target %d",
                                           int(action), value.AsFloat(), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                    } else if (!(value > FixedPoint{0})) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, score 0 : Target %d", int(action), value.AsFloat(), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                    } else if (!m_pPlayer->GetDiplomacy().IsDiplomaticActionValid(
                                   action, other, false, false, false, nullptr, true)) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, action invalid : Target %d",
                                           int(action), value.AsFloat(), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                    } else if (!handler.IsReady(action, true)) {
                        if (logLevel3) {
                            message.Format("Action %d, Score %.3f, not ready : Target %d", int(action), value.AsFloat(), int(other));
                            LogIt(logLevel3, player, message.c_str());
                        }
                        m_diploActionEvaluator.edit()[int(other)].PrepareForAction(action);
                    } else {
                        const bool favored = GetActionDesirability(action) == DiplomaticPreference::FAVORED ||
                                             GetPartnerActionPreference(other, action) == DiplomaticPreference::FAVORED;
                        if (bestAction == DiplomaticActions::NO_DIPLOMATIC_ACTION ||
                            (favored && (!bestFavored || value > best)) || (!bestFavored && value > best)) {
                            if (logLevel3) {
                                message.Format("Action %d, Score %.3f, new best : Target %d; fav : %s, "
                                               "Prev: score %.3f ; Action %d ; Target %d ; Fav %s",
                                               int(action), value.AsFloat(), int(other), favored ? "TRUE" : "FALSE",
                                               best.AsFloat(), int(bestAction), int(bestPlayer),
                                               bestFavored ? "TRUE" : "FALSE");
                                LogIt(logLevel3, player, message.c_str());
                            }
                            best = value;
                            bestAction = action;
                            bestPlayer = other;
                            bestFavored = favored;
                        } else if (logLevel3) {
                            message.Format("Action %d, Score %.3f, not better, "
                                           "Prev: score %.3f ; Action %d ; Target %d ; Fav %s",
                                           int(action), value.AsFloat(), best.AsFloat(), int(bestAction),
                                           int(bestPlayer), bestFavored ? "TRUE" : "FALSE");
                            LogIt(logLevel3, player, message.c_str());
                        }
                    }
                }
            }
            if (bestAction == DiplomaticActions::NO_DIPLOMATIC_ACTION) break;
            if (logLevel2) {
                message.Format("Take Action %d, %.3f, Target %d", int(bestAction), best.AsFloat(), int(bestPlayer));
                LogIt(logLevel2, player, message.c_str());
            }
            m_diploActionEvaluator.edit()[static_cast<int>(bestPlayer)].TakeAction(bestAction);
            acted[static_cast<int>(bestPlayer)] = true;
            best = 0;
        }
    }
    LogDiplomaticScores();
    if (Context::Globals::GetLogging()->GetTypeLevel(0xddb0b817u) != 0) LogActionScores();
    AnalyzeDiplomaticPartners();
    for (auto& contract : m_managedContracts.edit())
        if (contract.get()) contract->Update(*this);
}

// Linux XP2 RVA 0x205d5a0
Diplomatic::Diplomatic()
    : m_syncArchive(*this, "AI::Diplomatic", AutoVariable::GetSyncManager()),
      m_pPlayer(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(3), false),
      m_doneOffTurn("m_doneOffTurn", m_syncArchive, false, false),
      m_diplomaticScores("m_diplomaticScores", m_syncArchive),
      m_baseDiploScores("m_baseDiploScores", m_syncArchive),
      m_visibleScores("m_visibleScores", m_syncArchive),
      m_diploActionEvaluator("m_diploActionEvaluator", m_syncArchive),
      m_diplomaticStates("m_diplomaticStates", m_syncArchive),
      m_canAcceptPeace("m_canAcceptPeace", m_syncArchive, true, false),
      m_actionPreference("m_actionPreference", m_syncArchive),
      m_partnerActionPreference("m_partnerActionPreference", m_syncArchive),
      m_partnerActionWorth("m_partnerActionWorth", m_syncArchive),
      m_closedPartnerAction("m_closedPartnerAction", m_syncArchive),
      m_favoredAlliances(DiplomaticPreference::NEUTRAL),
      m_numMajorsMet("m_numMajorsMet", m_syncArchive, 0, false),
      m_playerThreats("m_playerThreats", m_syncArchive),
      m_playerMajorThreats("m_playerMajorThreats", m_syncArchive),
      m_playerTrusts("m_playerTrusts", m_syncArchive),
      m_requestedItems("m_requestedItems", m_syncArchive),
      m_excludedItems("m_excludedItems", m_syncArchive),
      m_favorTradedThisTurn("m_favorTradedThisTurn", m_syncArchive, 0, false),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_bestPotentialFriend("m_bestPotentialFriend", m_syncArchive, static_cast<PlayerTypes>(-1), false),
      m_minForceToNotice("m_minForceToNotice", m_syncArchive, FixedPoint{0}, false),
      m_minTroublingForce("m_minTroublingForce", m_syncArchive, FixedPoint{0}, false),
      m_tradeWithHuman(false) {}

// Linux XP2 RVA 0x2067fd0
GameCore::Diplomacy::Deal::ProposalAction Diplomatic::ProcessDeal(
    GameCore::Diplomacy::Deal::ProposalAction action,
    const GameCore::Diplomacy::Deal::Instance& deal, bool isEvaluation) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;
    using GameCore::AI::DiploActions::GetActionCost;
    using GameCore::AI::DiploActions::GetActionWorth;
    const auto opponent = deal.GetOtherPlayer(m_pPlayer->GetID());
    const auto owner = m_pPlayer->GetID();
    const auto& other = Player::Manager::GetInstance().GetPlayer(opponent);
    FixedPoint acceptanceValue{0};
    bool modifiableDeal = false;
    bool goldFirst = false;
    PlayerTypes frozen = PlayerTypes::NO_PLAYER;
    for (const auto& item : deal.GetItems()) {
        if (!item) continue;
        if (frozen == PlayerTypes::NO_PLAYER) frozen = item->GetFromPlayer();
        else if (frozen != item->GetFromPlayer()) {
            modifiableDeal = true;
            frozen = PlayerTypes::NO_PLAYER;
            break;
        }
    }

    if (!modifiableDeal && frozen == m_pPlayer->GetID() && !deal.IsDemand()) modifiableDeal = true;
    FixedPoint total{0};
    FixedPoint base{0};
    if (action != Deal::ProposalAction::DEMANDED) {
        if (deal.FindItemByType(
            owner, opponent, Item::Types::AGREEMENTS, static_cast<uint>(Item::ActionTypes::MAKE_PEACE))) {
            if (deal.GetPlayer1() == owner)
                total += GetActionWorth(*m_pPlayer, other, this, INDEX_DIPLOACTION_MAKE_PEACE);
            else
                total -= GetActionCost(*m_pPlayer, other, this, INDEX_DIPLOACTION_MAKE_PEACE);
        } else {
            if (deal.GetPlayer1() == owner)
                total += GetActionWorth(*m_pPlayer, other, this, INDEX_DIPLOACTION_PROPOSE_TRADE);
            else
                total -= GetActionCost(*m_pPlayer, other, this, INDEX_DIPLOACTION_PROPOSE_TRADE);
        }
        base = total;
    }
    if (action == Deal::ProposalAction::ACCEPTED) {
        [[maybe_unused]] const auto result = Deal::Manager::EnactWorkingDeal(opponent, owner, nullptr);
        return Deal::ProposalAction::CLOSED;
    }
    bool reject = false;
    bool counter = false;
    bool close = false;
    bool accept = false;
    eastl::vector<int, eastl::allocator> invalidItems;
    switch (action) {
    case Deal::ProposalAction::REJECTED:
        close = true;
        break;
    case Deal::ProposalAction::REJECTED_PERMANENT:
        for (const auto& item : deal.GetItems()) {
            if (item->GetFromPlayer() != m_pPlayer->GetID() && item->IsUnacceptable()) {
                TradeItem tradeItem;
                tradeItem.OtherPlayer = item->GetFromPlayer();
                tradeItem.ItemType = item->GetType();
                tradeItem.ItemSubType = item->GetSubType();
                m_excludedItems.edit().push_back(tradeItem);
            }
        }
        close = true;
        break;
    case Deal::ProposalAction::PROPOSED:
        total += EvaluateDeal(deal, &invalidItems);
        for (const auto& item : deal.GetItems())
            if (item->GetFromPlayer() != m_pPlayer->GetID())
                ClearExcludedItem(item->GetFromPlayer(), item->GetType(), item->GetSubType());
        if (total < acceptanceValue) {
            if (total < acceptanceValue - FixedPoint{50}) reject = true;
            else if (modifiableDeal) counter = true;
            else reject = true;
        } else {
            accept = true;
        }
        break;
    case Deal::ProposalAction::ADJUSTED:
        total += EvaluateDeal(deal, &invalidItems);
        if (total <= acceptanceValue - FixedPoint{5}) reject = true;
        else accept = true;
        break;
    case Deal::ProposalAction::EQUALIZE: {
        total += EvaluateDeal(deal, &invalidItems);
        bool hasNonGoldItems = false;
        for (const auto& item : deal.GetItems()) {
            if (item->GetType() != static_cast<uint>(Item::Types::GOLD)) {
                hasNonGoldItems = true;
                break;
            }
        }
        if (hasNonGoldItems) goldFirst = true;
        counter = true;
        frozen = PlayerTypes::NO_PLAYER;
        break;
    }
    case Deal::ProposalAction::INSPECT:
        total += EvaluateDeal(deal, &invalidItems);
        if (total < acceptanceValue - FixedPoint{0.5f}) reject = true;
        else accept = true;
        break;
    case Deal::ProposalAction::DEMANDED: {
        bool threatened = false;
        for (const auto& current : m_pPlayer->GetCities()) {
            const auto& cityAi = current.GetCityBuildAI();
            CivKnowledge::ArmyInfo army;
            if (cityAi.IsUnderThreat() &&
                m_pPlayer->GetTargets().GetKnowledgeBase().GetArmyAt(
                    opponent, current.GetLocation(), 5, army, 0, 2, false) >
                current.GetDistrict().GetBaseDefenseStrength().AsInt()) {
                threatened = true;
                break;
            }
        }
        FixedPoint budget{std::max(
            other.GetStats().GetMilitaryStrength(static_cast<DomainTypes>(-1), true) -
            m_pPlayer->GetStats().GetMilitaryStrength(static_cast<DomainTypes>(-1), true), 50)};
        for (auto* const& active : Deal::Manager::GetPlayerDeals(m_pPlayer->GetID())) {
            if (active->GetOtherPlayer(m_pPlayer->GetID()) == opponent) {
                for (const auto& item : active->GetItems()) {
                    if (!item->GetDuration()) budget = ValueManager::INVALID_PV;
                    else if (item->GetToPlayer() == opponent) {
                        switch (static_cast<Item::Types>(item->GetType())) {
                        case Item::Types::GOLD:
                            budget -= ValueManager::DiscountTimedIncomeStream(
                                ValueManager::NormalizeYields(item->GetAmount(), GameCore::YIELD_GOLD, m_pPlayer),
                                m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount(), 0,
                                item->GetDuration());
                            break;
                        case Item::Types::RESOURCES: {
                            auto value = std::max(FixedPoint{10}, EvaluateDealItem(*item, false));
                            if (value > ValueManager::DiscountTimedIncomeStream(
                                    FixedPoint{1.5f},
                                    m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount(), 0,
                                    item->GetDuration()))
                                value = -ValueManager::INVALID_PV;
                            budget -= value;
                            break;
                        }
                        default:
                            budget -= EvaluateDealItem(*item, false);
                            break;
                        }
                    }
                }
            }
        }
        FixedPoint requested{0};
        for (const auto& item : deal.GetItems()) {
            if (!item->GetDuration()) {
                requested = ValueManager::INVALID_PV;
                reject = true;
            } else if (item->GetToPlayer() == opponent) {
                switch (static_cast<Item::Types>(item->GetType())) {
                case Item::Types::RESOURCES: {
                    auto value = std::max(FixedPoint{10}, EvaluateDealItem(*item, false));
                    if (value > ValueManager::DiscountTimedIncomeStream(
                            FixedPoint{1.5f},
                            m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount(), 0,
                            item->GetDuration())) {
                        value = ValueManager::INVALID_PV;
                        reject = true;
                    }
                    requested += value;
                    break;
                }
                default:
                    requested += EvaluateDealItem(*item, false);
                    break;
                }
            }
        }
        if (threatened && !reject && budget + requested > FixedPoint{0}) accept = true;
        else reject = true;
        break;
    }
    default:
        close = false;
        break;
    }

    Deal::Manager::CopyIncomingToOutgoingWorkingDeal(m_pPlayer->GetID(), opponent);
    auto* working = Deal::Manager::GetWorkingDeal(Deal::Direction::OUTGOING, owner, opponent);
    if (working) {
        working->SetIsDemand(deal.IsDemand() && !counter);
        working->SetIsGift(deal.IsGift() && !counter);
    }
    const int defaultGold = 50;
    if (counter) {
        // Valid participants have an outgoing working deal. XP2 retains a CLOSED
        // notification using that same pointer even on the missing-deal path.
        if (working) {
            if (invalidItems.size()) {
                working->SetUnacceptableItems(invalidItems);
                [[maybe_unused]] const auto result = Deal::Manager::SendWorkingDeal(
                    Deal::ProposalAction::REJECTED, owner, opponent, action, nullptr);
            } else {
                Deal::Instance original;
                original = *working;
                if (goldFirst) {
                    if (TryBuildDeal(*working, FixedPoint{defaultGold}, base, false, frozen, true)) {
                        const auto result = Deal::Manager::SendWorkingDeal(
                            Deal::ProposalAction::ADJUSTED, owner, opponent, action, nullptr);
                        if (result != Deal::ValidationResult::VALID) {
                            if (!isEvaluation)
                                Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                                    m_pPlayer, &other, Deal::ProposalAction::CLOSED, *working);
                            return Deal::ProposalAction::CLOSED;
                        }
                    } else {
                        *working = original;
                        goldFirst = false;
                    }
                }
                if (!goldFirst) {
                    if (TryBuildDeal(*working, FixedPoint{defaultGold}, base, false, frozen, false)) {
                        const auto result = Deal::Manager::SendWorkingDeal(
                            Deal::ProposalAction::ADJUSTED, owner, opponent, action, nullptr);
                        if (result != Deal::ValidationResult::VALID) {
                            if (!isEvaluation)
                                Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                                    m_pPlayer, &other, Deal::ProposalAction::CLOSED, *working);
                            return Deal::ProposalAction::CLOSED;
                        }
                    } else {
                        *working = original;
                        [[maybe_unused]] const auto result = Deal::Manager::SendWorkingDeal(
                            Deal::ProposalAction::EQUALIZE_FAILED, owner, opponent, action, nullptr);
                    }
                }
            }
            const auto reply = total >= FixedPoint{0} ? Deal::ProposalAction::ADJUSTED : Deal::ProposalAction::REJECTED;
            if (!isEvaluation)
                Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                    m_pPlayer, &other, reply, *working);
            return reply;
        }
        if (!isEvaluation)
            Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                m_pPlayer, &other, Deal::ProposalAction::CLOSED, *working);
        return Deal::ProposalAction::CLOSED;
    }
    if (reject) {
        if (working) working->SetUnacceptableItems(invalidItems);
        [[maybe_unused]] const auto result = Deal::Manager::SendWorkingDeal(
            Deal::ProposalAction::REJECTED, owner, opponent, action, nullptr);
        if (action != Deal::ProposalAction::INSPECT && !isEvaluation) {
            Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                m_pPlayer, &other, Deal::ProposalAction::REJECTED,
                *Deal::Manager::GetWorkingDeal(Deal::Direction::OUTGOING, owner, opponent));
        }
        return Deal::ProposalAction::REJECTED;
    }
    if (accept) {
        if (action != Deal::ProposalAction::INSPECT && !isEvaluation) {
            Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                m_pPlayer, &other, Deal::ProposalAction::ACCEPTED,
                *Deal::Manager::GetWorkingDeal(Deal::Direction::OUTGOING, owner, opponent));
        }
        [[maybe_unused]] const auto result = Deal::Manager::SendWorkingDeal(
            Deal::ProposalAction::ACCEPTED, owner, opponent, action, nullptr);
        return Deal::ProposalAction::ACCEPTED;
    }
    if (close) {
        if (!isEvaluation) {
            Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                m_pPlayer, &other, Deal::ProposalAction::CLOSED,
                *Deal::Manager::GetWorkingDeal(Deal::Direction::OUTGOING, owner, opponent));
        }
        return Deal::ProposalAction::CLOSED;
    }

    if (!isEvaluation) {
        Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                m_pPlayer, &other, Deal::ProposalAction::ACCEPTED,
                *Deal::Manager::GetWorkingDeal(Deal::Direction::OUTGOING, owner, opponent));
    }
    [[maybe_unused]] const auto result = Deal::Manager::SendWorkingDeal(
        Deal::ProposalAction::ACCEPTED, owner, opponent, action, nullptr);
    return Deal::ProposalAction::ACCEPTED;
}

// Linux XP2 RVA 0x2065eb0
bool Diplomatic::CanBuildDeal(
    GameCore::Diplomacy::Deal::Instance& deal, GameCore::FixedPoint allowedDelta,
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>& requestedItems,
    GameCore::FixedPoint baseWorth, bool isEmergencyDeal,
    GameCore::PlayerTypes noChange, bool goldChangeOnly) const {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;
    Deal::ItemArray offers;
    Deal::ItemArray requests;
    const auto owner = m_pPlayer->GetID();
    const auto opponent = deal.GetOtherPlayer(owner);
    if (owner != deal.GetPlayer1() && owner != deal.GetPlayer2()) return false;

    using GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack;
    using Evaluations = ::Types::Vector<DealItemEval, ::Types::LinearAlloc::Default<1, 0>>;
    using DealItem = Deal::ItemArray::value_type;
    const auto initial = EvaluateDeal(deal, nullptr) + baseWorth;
    FixedPoint received{0};
    Evaluations incoming;

    // Prefer fewer items when the combined request score exceeds 100.
    if (opponent != noChange && !goldChangeOnly) {
        Deal::Manager::GetPossibleDealItems(&deal, opponent, owner, Item::Types::ALL, requests);
        incoming.reserve(requests.size());
        requestedItems.reserve(requests.size());
        if (initial <= FixedPoint{0}) {
            for (int index = 0; index < static_cast<int>(requests.size()); ++index) {
                auto& item = requests.at(index);
                if (!item) continue;
                const auto existingItem = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                    // Linux XP2 RVA 0x2069ca0
                    [&item](const DealItem& term) {
                        return term->IsEquivalent(*item) || term->IsMutuallyExclusiveWith(*item);
                    });
                if (existingItem != deal.GetItems().end()) continue;
                const auto alreadyTried = std::find_if(m_requestedItems.get().begin(), m_requestedItems.get().end(),
                    // Linux XP2 RVA 0x2069cf0
                    [opponent, &item](const TradeItem& old) {
                        return old.OtherPlayer == opponent && old.ItemType == item->GetType() &&
                               old.ItemSubType == item->GetSubType() &&
                               old.ItemValue == static_cast<unsigned>(item->GetValueType());
                    });
                if (alreadyTried != m_requestedItems.get().end()) continue;
                const auto excludedItem = std::find_if(m_excludedItems.get().begin(), m_excludedItems.get().end(),
                    // Linux XP2 RVA 0x2069d60
                    [opponent, &item](const TradeItem& old) {
                        return old.OtherPlayer == opponent && old.ItemType == item->GetType() &&
                               old.ItemSubType == item->GetSubType();
                    });
                if (excludedItem != m_excludedItems.get().end()) continue;

                FixedPoint value{0};
                switch (static_cast<Item::Types>(item->GetType())) {
                case Item::Types::AGREEMENTS: {
                    auto existing = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                        // Linux XP2 RVA 0x2069db0
                        [&item](const DealItem& term) {
                            return term->GetType() == item->GetType() &&
                                   static_cast<unsigned>(term->GetValueType()) ==
                                       static_cast<unsigned>(item->GetValueType()) &&
                                   term->GetFromPlayer() == item->GetFromPlayer();
                        });
                    if (existing == deal.GetItems().end() && item->IsBidirectional()) {
                        existing = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                            // Linux XP2 RVA 0x2069e30
                            [&item](const DealItem& term) {
                                return term->GetType() == item->GetType() &&
                                       static_cast<unsigned>(term->GetValueType()) ==
                                           static_cast<unsigned>(item->GetValueType()) &&
                                       term->GetToPlayer() == item->GetFromPlayer();
                            });
                    }
                    if (existing == deal.GetItems().end()) value = EvaluateDealItem(*item, false);
                    break;
                }
                case Item::Types::FAVOR: {
                    const int minFavor = 30;
                    item->SetAmount(std::min(item->GetAmount(), minFavor));
                    value = EvaluateDealItem(*item, false);
                    break;
                }
                case Item::Types::CITIES:
                case Item::Types::GOLD:
                    break;
                case Item::Types::GREATWORK: {
                    const GreatWorkListIndex work = static_cast<GreatWorkListIndex>(static_cast<int>(item->GetValueType()));
                    if (m_pPlayer->GetCulture().HasSlotForGreatWork(work, nullptr, nullptr))
                        value = EvaluateDealItem(*item, false);
                    break;
                }
                case Item::Types::RESOURCES: {
                    if (Player::Manager::GetInstance().GetPlayer(opponent).GetResources().GetResourceAmount(
                            static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType())),
                            ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 1) {
                        const int numResources = 20;
                        const int maxResource = 200;
                        const int maxStrategic = 750;
                        int limit = Rules::Economic::Get().AdjustForGameSpeed(numResources);
                        const auto requested = static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType()));
                        const int capacity = m_pPlayer->GetResources().GetResourceStockpileCap(requested);
                        const int owned = m_pPlayer->GetResources().GetResourceAmount(
                            requested, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                        limit = std::min(limit, std::max(0, capacity - owned));
                        item->SetAmount(item->GetDuration() == 0 ? std::min(item->GetAmount(), limit) : 1);
                        if (Definition::Utility::IsResourceStrategic(requested))
                            value = std::min(EvaluateDealItem(*item, false), FixedPoint{maxStrategic});
                        else
                            value = std::min(EvaluateDealItem(*item, false), FixedPoint{maxResource});
                    }
                    break;
                }
                default:
                    value = EvaluateDealItem(*item, false);
                    break;
                }
                if (value > FixedPoint{25}) incoming.push_back(DealItemEval(index, value));
            }
            const unsigned maxItems = 3;
            const auto end = bounded_knapsack(incoming.begin(), incoming.end(), maxItems,
                // Linux XP2 RVA 0x206a000
                [](const DealItemEval& a, const DealItemEval& b) {
                    if (a.DealItemValue > FixedPoint{100}) {
                        if (a.NumItems == b.NumItems) return a.DealItemValue > b.DealItemValue;
                        return a.NumItems < b.NumItems;
                    }
                    return a > b;
                },
                [](const DealItemEval&) { return 1u; });
            for (auto it = incoming.begin(); it != end; ++it) {
                auto& item = requests.at(it->DealItemIndex);
                received += it->DealItemValue;
                requestedItems.push_back();
                requestedItems.back().OtherPlayer = opponent;
                requestedItems.back().GameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
                requestedItems.back().ItemType = item->GetType();
                requestedItems.back().ItemSubType = item->GetSubType();
                requestedItems.back().ItemValue = static_cast<unsigned>(item->GetValueType());
            }
            incoming.erase(end, incoming.end());
        }
    }

    // Select owner offers by whole score points while keeping their Q8 value
    // for the final balance comparison.
    Evaluations outgoing;
    FixedPoint given{0};
    if (owner != noChange && !goldChangeOnly) {
        Deal::Manager::GetPossibleDealItems(&deal, owner, opponent, Item::Types::ALL, offers);
        outgoing.reserve(offers.size());
        if (initial + received > FixedPoint{0}) {
            for (int index = 0; index < static_cast<int>(offers.size()); ++index) {
                auto& item = offers.at(index);
                if (!item) continue;
                const auto existingItem = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                    // Linux XP2 RVA 0x206aa40
                    [&item](const DealItem& term) {
                        return term->IsEquivalent(*item) || term->IsMutuallyExclusiveWith(*item);
                    });
                if (existingItem != deal.GetItems().end()) continue;
                const auto possibleDealItem = std::find_if(incoming.begin(), incoming.end(),
                    // Linux XP2 RVA 0x206aa90
                    [&item, &requests](const DealItemEval& chosen) {
                        return requests.at(chosen.DealItemIndex)->IsEquivalent(*item) ||
                               requests.at(chosen.DealItemIndex)->IsMutuallyExclusiveWith(*item);
                    });
                if (possibleDealItem != incoming.end()) continue;
                FixedPoint value{0};
                switch (static_cast<Item::Types>(item->GetType())) {
                case Item::Types::AGREEMENTS: {
                    auto existing = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                        // Linux XP2 RVA 0x206aaf0
                        [&item](const DealItem& term) {
                            return static_cast<unsigned>(term->GetValueType()) ==
                                       static_cast<unsigned>(item->GetValueType()) &&
                                   term->GetFromPlayer() == item->GetFromPlayer();
                        });
                    if (existing == deal.GetItems().end() && item->IsBidirectional()) {
                        existing = std::find_if(deal.GetItems().begin(), deal.GetItems().end(),
                            // Linux XP2 RVA 0x206ab50
                            [&item](const DealItem& term) {
                                return static_cast<unsigned>(term->GetValueType()) ==
                                           static_cast<unsigned>(item->GetValueType()) &&
                                       term->GetToPlayer() == item->GetFromPlayer();
                            });
                    }
                    if (existing == deal.GetItems().end()) {
                        const auto agreement = ConvertDealActionToDiplomaticAction(
                            static_cast<Item::ActionTypes>(
                                static_cast<const Item::Agreements&>(*item).GetAgreementType()));
                        if (agreement != static_cast<DiplomaticActions>(-1)) value = -EvaluateDealItem(*item, false);
                    }
                    break;
                }
                case Item::Types::CITIES:
                    if (isEmergencyDeal) value = -EvaluateDealItem(*item, false);
                    break;
                case Item::Types::FAVOR: {
                    const int minFavor = 10;
                    const int maxFavor = 25;
                    if (item->GetAmount() >= minFavor) {
                        item->SetAmount(std::min(item->GetAmount(), maxFavor));
                        value -= EvaluateDealItem(*item, false);
                    }
                    break;
                }
                case Item::Types::GOLD:
                    break;
                case Item::Types::GREATWORK: {
                    const GreatWorkListIndex work = static_cast<GreatWorkListIndex>(static_cast<int>(item->GetValueType()));
                    if (Player::Manager::GetInstance().GetPlayer(opponent).GetCulture().HasSlotForGreatWork(
                            work, nullptr, nullptr))
                        value = -EvaluateDealItem(*item, false);
                    break;
                }
                case Item::Types::RESOURCES: {
                    const int minResource = 100;
                    const int minAccumulated = 5;
                    if (!Definition::Utility::IsResourceBonus(
                            static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType())))) {
                        if (Definition::Utility::IsResourceLuxury(
                                static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType()))) &&
                            !Player::Manager::GetInstance().GetPlayer(opponent).GetResources()
                                 .GetAvailableResourceAmount(
                                     static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType())), true)) {
                            item->SetAmount(1);
                            value = std::max(-EvaluateDealItem(*item, false), FixedPoint{minResource});
                        } else if (Definition::Utility::IsResourceStrategic(
                                       static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType()))) &&
                                   Player::Manager::GetInstance().GetPlayer(opponent).GetResources()
                                       .GetResourceAmount(
                                           static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType())),
                                           ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 1) {
                            const int numResources = 20;
                            int limit = Rules::Economic::Get().AdjustForGameSpeed(numResources);
                            const auto offered = static_cast<ResourceTypes>(static_cast<uint>(item->GetValueType()));
                            const auto& recipient = Player::Manager::GetInstance().GetPlayer(opponent);
                            const int capacity = recipient.GetResources().GetResourceStockpileCap(offered);
                            const int owned = recipient.GetResources().GetResourceAmount(
                                offered, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                            limit = std::min(limit, std::max(0, capacity - owned));
                            item->SetAmount(std::min(item->GetAmount(), limit));
                            const auto expected = EvaluateDealItem(*item, false);
                            if (expected != ValueManager::INVALID_PV)
                                value = std::max(-expected, FixedPoint{minAccumulated});
                        }
                    } else {
                        value = -EvaluateDealItem(*item, false);
                    }
                    break;
                }
                default:
                    value = -EvaluateDealItem(*item, false);
                    break;
                }
                if (value > FixedPoint{0}) outgoing.push_back(DealItemEval(index, value));
            }
            const auto desired = initial + received;
            const int maxAdditional = 100;
            const auto maxValue = static_cast<unsigned>(desired.AsInt() +
                std::min(maxAdditional, m_pPlayer->GetTreasury().GetGoldBalance().AsInt() >> 1));
            const auto end = bounded_knapsack(outgoing.begin(), outgoing.end(), maxValue,
                // Linux XP2 RVA 0x206ad10
                [desired](const DealItemEval& a, const DealItemEval& b) {
                    if ((a.DealItemValue > desired) != (b.DealItemValue > desired))
                        return a.DealItemValue <= desired;
                    return a > b;
                },
                // Linux XP2 RVA 0x206acf0
                [](const DealItemEval& item) { return item.DealItemValue.AsInt(); });
            for (auto it = outgoing.begin(); it != end; ++it) {
                [[maybe_unused]] auto& item = offers.at(it->DealItemIndex);
                given += it->DealItemValue;
            }
            outgoing.erase(end, outgoing.end());
        }
    }

    const auto remainder = initial + received - given;
    auto target = remainder;
    bool balanceGold = true;
    if (remainder > FixedPoint{0} && owner == noChange) {
        balanceGold = !deal.GetItemCount(opponent, owner, Item::Types::ALL, ~0u);
        if (balanceGold) target = -0.5f;
    } else if (remainder < FixedPoint{0} && opponent == noChange) {
        balanceGold = !deal.GetItemCount(owner, opponent, Item::Types::ALL, ~0u);
        if (balanceGold) target = 0.5f;
    }
    if (isEmergencyDeal && remainder < FixedPoint{0}) balanceGold = false;

    bool mine = false;
    bool theirs = false;
    for (const auto& item : deal.GetItems()) {
        mine |= item->GetFromPlayer() == owner;
        theirs |= item->GetFromPlayer() == opponent;
    }
    mine |= outgoing.size() != 0;
    theirs |= incoming.size() != 0;
    if (noChange == PlayerTypes::NO_PLAYER && !goldChangeOnly && baseWorth == FixedPoint{0} &&
        ((!incoming.size() && !theirs && initial + given <= allowedDelta) ||
         (!outgoing.size() && !mine && initial + received >= allowedDelta)))
        return false;
    bool requireItem = goldChangeOnly;
    if (noChange != PlayerTypes::NO_PLAYER)
        requireItem = (noChange == owner && !theirs) || (noChange == opponent && !mine);
    auto gold = balanceGold
        ? GetGoldToBalance(m_pPlayer->GetID(), opponent, deal, -target, requireItem, isEmergencyDeal)
        : Deal::ItemArray{};
    for (auto& selected : incoming) {
        auto& item = requests.at(selected.DealItemIndex);
        deal.AddItem(item);
    }
    for (auto& selected : outgoing) {
        auto& item = offers.at(selected.DealItemIndex);
        deal.AddItem(item);
    }
    deal.ClearItemsByType(m_pPlayer->GetID(), opponent, Item::Types::GOLD, 0);
    deal.ClearItemsByType(opponent, m_pPlayer->GetID(), Item::Types::GOLD, 0);
    for (auto& item : gold)
        if (item->GetAmount()) deal.AddItem(item);
    const auto finalValue = EvaluateDeal(deal, nullptr);
    if (!isEmergencyDeal && (finalValue > allowedDelta || finalValue < -allowedDelta)) return false;
    return true;
}

// Linux XP2 RVA 0x2062cb0
bool Diplomatic::WillUseNukesAgainst(GameCore::PlayerTypes enemy) const {
    if (!m_pPlayer->GetDiplomacy().IsAtWarWith(enemy)) return false;
    DiplomaticPreference preference = GetActionDesirability(INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON);
    if (preference == DiplomaticPreference(0))
        preference = GetPartnerActionPreference(enemy, INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON);
    if (preference == DiplomaticPreference(1)) return true;
    if (preference == DiplomaticPreference(-1)) return false;
    if (m_pPlayer->GetDiplomacy().NukesUsedAgainstMe(enemy) <= 0) { if (m_pPlayer->GetTargets().GetKnowledgeBase().GetWarKnowledge(enemy).CurrentWarScore() < FixedPoint(0)) return true; return false; }
    return true;
}

// Linux XP2 RVA 0x2063e00
GameCore::AI::DiplomaticActions Diplomatic::GetBestAction(const ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const {
    GameCore::FixedPoint localScore = 0;
    if (!bestScore) bestScore = &localScore;
    *bestScore = ValueManager::INVALID_PV;
    DiplomaticActions best = DiplomaticActions(-1);
    const DiplomaticActionHandler & handler = m_diploActionEvaluator.get()[static_cast<int>(opponent)];
    if (!handler.IsInitialized()) return best;
    for (const DiplomaticActions & action : choices) {
        if (action == DiplomaticActions(-1)) continue;
        const GameCore::FixedPoint score = handler.Desirability(action, nullptr, nullptr, DealDirection(0));
        if (score > *bestScore && (!mustBeReady || handler.IsReady(action, mustBePrepped))) {
            *bestScore = score;
            best = action;
        }
    }
    return best;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x205d530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TradeItem & readFrom) {
    AutoVariableString text;
    text.reserve(128);
    text.sprintf("Offered trade: turn %d item %d", readFrom.GameTurn, readFrom.ItemType);
    saveTo += text;
    return saveTo;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Diplomatic::~Diplomatic() = default;
}

namespace GameCore::AI {

GameCore::FixedPoint Diplomatic::GetTradeDiscountValue(GameCore::PlayerTypes opponent) const {
    FixedPoint baseDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    return baseDiscount * std::max(
        FixedPoint(3) - GetTrustValue(opponent) * FixedPoint(0.05f), FixedPoint(1));
}

void Diplomatic::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    m_excludedItems.edit().erase(
        std::remove_if(m_excludedItems.edit().begin(), m_excludedItems.edit().end(),
                       // Linux XP2 RVA 0x2069920
                       [=](const TradeItem& item) {
                           return item.OtherPlayer == otherPlayer && item.ItemType == itemType &&
                                  item.ItemSubType == itemSubtype;
                       }),
        m_excludedItems.edit().end());
}

// Linux XP2 RVA 0x20635a0
DiplomaticThreat Diplomatic::GetOpponentThreatRatingOfMe(PlayerTypes eOpponent) const {
    const int iNeeded = Context::Globals::GetParameters()->DIPLOMACY_VISIBILITY_TO_SEE_THREAT();
    if (static_cast<int>(m_pPlayer->GetDiplomacy().GetVisibilityOn(eOpponent)) < iNeeded) return static_cast<DiplomaticThreat>(-1);
    auto& kOpponentAI = Player::Manager::GetInstance().GetPlayer(eOpponent).GetDiplomaticAI();
    const float fRank = static_cast<float>(kOpponentAI.GetThreatRanking(m_pPlayer->GetID()));
    const int iRating = static_cast<int>(
        std::ceil(fRank / static_cast<float>(Player::Manager::GetInstance().GetAliveMajorsCount()) * 4.0f));
    return static_cast<DiplomaticThreat>(iRating < 5 ? iRating : 4);
}

// Linux XP2 RVA 0x2063660
DiplomaticTrust Diplomatic::GetOpponentTrustRatingOfMe(PlayerTypes eOpponent) const {
    const int iNeeded = Context::Globals::GetParameters()->DIPLOMACY_VISIBILITY_TO_SEE_TRUST();
    if (static_cast<int>(m_pPlayer->GetDiplomacy().GetVisibilityOn(eOpponent)) >= iNeeded) {
        const auto xDiscount = Player::Manager::GetInstance().GetPlayer(eOpponent).GetDiplomaticAI().GetTradeDiscountValue(m_pPlayer->GetID());
        const auto xPlayerDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
        const int iRating = (xDiscount / xPlayerDiscount).AsInt();
        return static_cast<DiplomaticTrust>(iRating < 7 ? iRating : 6);
    }
    return static_cast<DiplomaticTrust>(-1);
}

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x205b750
OStream& operator<<(OStream& stream, const GameCore::AI::TradeItem& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.GameTurn;
    stream << value.OtherPlayer;
    stream << value.ItemType;
    stream << value.ItemSubType;
    stream << value.ItemValue;
    return stream;
}

// Linux XP2 RVA 0x205b7c0
IStream& operator>>(IStream& stream, GameCore::AI::TradeItem& value) {
    unsigned int version;
    stream >> version;
    stream >> value.GameTurn;
    stream >> value.OtherPlayer;
    stream >> value.ItemType;
    stream >> value.ItemSubType;
    stream >> value.ItemValue;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2062500
void Diplomatic::OnPlayerIntroduced(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) {}

// Linux XP2 RVA 0x20632e0
bool Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const {
    return action != static_cast<DiplomaticActions>(-1) && m_closedPartnerAction.get().at(int(opponent))[int(action)];
}

// Linux XP2 RVA 0x2063310
void Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    if (action != static_cast<DiplomaticActions>(-1)) m_closedPartnerAction.edit()[int(opponent)][int(action)] = close;
}

// Linux XP2 RVA 0x2063730
bool Diplomatic::IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const {
    const auto& items = m_excludedItems.get();
    const auto excluded = std::find_if(items.begin(), items.end(),
        // Linux XP2 RVA 0x2069900
        [otherPlayer, itemType, itemSubtype](const TradeItem& item) {
            return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
        });
    return excluded != items.end();
}

// Linux XP2 RVA 0x2063900
void Diplomatic::SetExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    GameCore::AI::TradeItem item;
    item.OtherPlayer = otherPlayer;
    item.ItemType = itemType;
    item.ItemSubType = itemSubtype;
    m_excludedItems.edit().push_back(item);
}

// Linux XP2 RVA 0x2063bc0
void Diplomatic::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitArchive();
    m_pPlayer = owner;
}

} // namespace GameCore::AI
