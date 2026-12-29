#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2a2c0c0
OStream& operator<<(OStream& stream, const GameCore::Game::TechNode& value) {
    stream << CurrentVersion;
    stream << value.m_eType;
    stream << value.m_bActive;
    stream << value.m_xCost;
    stream << value.m_vPrereqs;
    return stream;
}

// Linux XP2 RVA 0x2a2c120
IStream& operator>>(IStream& stream, GameCore::Game::TechNode& value) {
    int version;
    stream >> version;
    stream >> value.m_eType;
    ReadVersioned(stream, value.m_bActive, version, 2, true);
    ReadVersioned(stream, value.m_xCost, version, 3, -1);
    stream >> value.m_vPrereqs;
    return stream;
}

// Linux XP2 RVA 0x2a2c1b0
OStream& operator<<(OStream& stream, const GameCore::Game::Techs& value) {
    stream << CurrentVersion;
    stream << value.m_vTechNodes.get();
    stream << value.m_vActiveTechs.get();
    return stream;
}

// Linux XP2 RVA 0x2a2c200
IStream& operator>>(IStream& stream, GameCore::Game::Techs& value) {
    int version;
    stream >> version;
    value.ClearTechs();
    stream >> value.m_vTechNodes.edit();
    stream >> value.m_vActiveTechs.edit();
    value.ValidateTechs();
    return stream;
}

} // namespace Serialization

#include <EASTL/algorithm.h>
#include "Reconstruction/inc/c6elems.hpp"
#include <EASTL/sort.h>
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c4b0
Techs * Techs::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Techs.cpp"),
        0x5c, 0x33, 0) Techs();
}

// Linux XP2 RVA 0x2a2c6c0
Techs::Techs()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("Game::Techs"), AutoVariable::GetSyncManager()),
      m_vTechNodes(AutoVariableString("m_vTechNodes"), m_syncArchive),
      m_vActiveTechs(AutoVariableString("m_vActiveTechs"), m_syncArchive),
      m_vEmptyPrereqList() {
    const GameCore::Player::ComponentID componentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_TECHS);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2a2c8e0
void Techs::BuildTechs() {
    ClearTechs();
    if (!Context::Globals::EditGame()) return;

    const uint uiMaxNodesPerCostColumn = 6;
    eastl::vector<eastl::pair<FixedPoint,
        eastl::vector<TechTypes, eastl::allocator>>, eastl::allocator> vCostColumns;
    for (auto * const pkTechInfo : Definitions::GetTechnologyDefinitions()) {
        if (!pkTechInfo) continue;

        TechTypes eType = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
        bool bActive = true;
        FixedPoint xCost(pkTechInfo->GetCost());
        Utilities::WeightedVector<FixedPoint, 1> vRandomCosts;
        for (auto * const pkTechRandomCostInfo : Definitions::GetTechnologyRandomCostDefinitions()) {
            if (!pkTechRandomCostInfo || !pkTechRandomCostInfo->GetTechnologyReference()) continue;
            if (!pkTechInfo->GetTechnologyTypeHash() !=
                pkTechRandomCostInfo->GetTechnologyReference()->GetTechnologyTypeHash()) {
                FixedPoint xRandomCost(pkTechRandomCostInfo->GetCost());
                auto * const pkRandomCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
                    // Linux XP2 RVA 0x2a2d780
                    [xRandomCost](const eastl::pair<FixedPoint,
                        eastl::vector<TechTypes, eastl::allocator>> & kCostColumn) {
                        return xRandomCost == kCostColumn.first;
                    });
                if (pkRandomCostColumn && pkRandomCostColumn != vCostColumns.end() &&
                    pkRandomCostColumn->second.size() > uiMaxNodesPerCostColumn) continue;
                vRandomCosts.push_back(xRandomCost, 1);
            }
        }

        if (vRandomCosts.size() != 0) {
            Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                Context::Globals::EditGame(), &Game::Instance::GetRandNum);
            xCost = vRandomCosts.ChooseAtRandom(&fcn, "Choosing a random cost for a tech to have");
        }

        TechNode kTechNode(eType, bActive, xCost);
        m_vTechNodes.edit().push_back(kTechNode);
        m_vActiveTechs.edit().push_back(eType);

        auto * const pkCostColumn = eastl::find_if(vCostColumns.begin(), vCostColumns.end(),
            // Linux XP2 RVA 0x2a2d790
            [xCost](const eastl::pair<FixedPoint,
                eastl::vector<TechTypes, eastl::allocator>> & kCostColumn) {
                return xCost == kCostColumn.first;
            });
        if (pkCostColumn && pkCostColumn != vCostColumns.end()) {
            pkCostColumn->second.push_back(eType);
        } else {
            eastl::vector<TechTypes, eastl::allocator> vTechs;
            vTechs.push_back(eType);
            vCostColumns.push_back(eastl::make_pair(FixedPoint(xCost),
                eastl::vector<TechTypes, eastl::allocator>(vTechs)));
        }
    }

    eastl::sort(vCostColumns.begin(), vCostColumns.end(),
        // Linux XP2 RVA 0x2a2dc60
        [](const eastl::pair<FixedPoint, eastl::vector<TechTypes, eastl::allocator>> & kLeft,
           const eastl::pair<FixedPoint, eastl::vector<TechTypes, eastl::allocator>> & kRight) {
            return kLeft.first < kRight.first;
        });

    for (int iColumnIndex = 0; iColumnIndex < static_cast<int>(vCostColumns.size()); ++iColumnIndex) {
        Utilities::WeightedVector<TechTypes, 1> vPreviousColumnTechs;
        for (int iPreviousColumnIndex = iColumnIndex - 1;
             iPreviousColumnIndex >= 0 && vPreviousColumnTechs.size() == 0; --iPreviousColumnIndex) {
            for (TechTypes ePreviousColumnTech :
                    vCostColumns[static_cast<uint>(iPreviousColumnIndex)].second) {
                vPreviousColumnTechs.push_back(ePreviousColumnTech, 100);
            }
        }

        for (const TechTypes eType : vCostColumns[static_cast<uint>(iColumnIndex)].second) {
            TechNode * pkTechNode = EditTechNode(eType);
            if (!pkTechNode) continue;
            const Definition::Technology * pkTechInfo = Definitions::GetTechnologyDefinitions().Find(
                static_cast<unsigned>(eType));
            if (!pkTechInfo) continue;
            const Definition::Technology_XP2 * pkTechInfoXP2 = Definitions::GetTechnology_XP2Definitions().Find(
                pkTechInfo->GetTechnologyTypeHash());
            if (pkTechInfoXP2 && pkTechInfoXP2->IsRandomPrereqs()) {
                if (vPreviousColumnTechs.size() == 0 ||
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size() == 0) continue;

                FixedPoint xEqualShareNumPrereqs(
                    static_cast<float>(vPreviousColumnTechs.size()) /
                    vCostColumns[static_cast<uint>(iColumnIndex)].second.size());
                if (xEqualShareNumPrereqs > FixedPoint(0)) {
                    int iNumPrereqs = Context::Globals::EditGame()->GetRandNum(xEqualShareNumPrereqs.Ceil(),
                        "Choosing how many prerequisites for a tech to have");
                    iNumPrereqs = vPreviousColumnTechs.size() > iNumPrereqs
                        ? iNumPrereqs + 1 : vPreviousColumnTechs.size();
                    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                        Context::Globals::EditGame(), &Game::Instance::GetRandNum);
                    for (int iPrereq = 0; iPrereq < iNumPrereqs; ++iPrereq) {
                        TechTypes ePrereq = vPreviousColumnTechs.ChooseByWeight(
                            &fcn, "Choosing a random prerequisite for a tech to have");
                        pkTechNode->AddPrereq(ePrereq);
                        for (int i = 0; i < vPreviousColumnTechs.size(); ++i) {
                            if (vPreviousColumnTechs.GetElement(static_cast<unsigned>(i)) == ePrereq) {
                                vPreviousColumnTechs.SetWeight(static_cast<unsigned>(i), 1);
                                break;
                            }
                        }
                    }
                }
            } else {
                for (const Definition::TechnologyPrereq * const pkPrereqTechPair :
                        pkTechInfo->GetPrereqTechCollection()) {
                    if (!pkPrereqTechPair) continue;
                    const Definition::Technology * pkPrereqTechInfo =
                        pkPrereqTechPair->GetPrereqTechReference();
                    if (!pkPrereqTechInfo) continue;
                    TechTypes ePrereqTech = static_cast<TechTypes>(pkPrereqTechInfo->GetCollectionIndex());
                    pkTechNode->AddPrereq(ePrereqTech);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2a2d160
bool Techs::HasTech(TechTypes eTech) const {
    const TechNode * const pkTechNode = GetTechNode(eTech);
    if (pkTechNode) return pkTechNode->IsActive();
    return false;
}

// Linux XP2 RVA 0x2a2d180
const TechNode * Techs::GetTechNode(TechTypes eTech) const {
    if (eTech != static_cast<TechTypes>(-1)) {
        if (static_cast<int>(eTech) >= 0) {
            const auto & nodes = m_vTechNodes.get();
            if (static_cast<int>(eTech) < static_cast<int>(nodes.size())) {
                const TechNode * pkNode = &nodes.at(static_cast<uint>(eTech));
                if (pkNode->GetType() == eTech) return pkNode;
            }
        }
        const auto & nodes = m_vTechNodes.get();
        const TechNode * pkNode = eastl::find_if(nodes.begin(), nodes.end(),
            // Linux XP2 RVA 0x2a2d740
            [eTech](const TechNode & kNode) { return kNode.GetType() == eTech; });
        if (pkNode && pkNode != nodes.end()) return pkNode;
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a2d210
int Techs::GetTechCost(TechTypes eTech, bool bBaseCostOnly) const {
    FixedPoint xCost(-1);
    const TechNode * const pkTechNode = GetTechNode(eTech);
    const Definition::Technology * const pkTechInfo = Definitions::GetTechnologyDefinitions().Find(
        static_cast<unsigned>(eTech));
    if (pkTechNode && pkTechInfo) {
        int iBaseCost = pkTechNode->GetCost().AsInt();
        if (iBaseCost == -1) iBaseCost = pkTechInfo->GetCost();
        xCost = iBaseCost;
        if (!bBaseCostOnly) {
            Game::Instance * const pkGame = Context::Globals::GetGame();
            const Definition::Era * const pkEraInfo = pkTechInfo->GetEraReference();
            if (pkGame && pkEraInfo) {
                const EraTypes eEra = static_cast<EraTypes>(pkEraInfo->GetCollectionIndex());
                const EraTypes eGameEra = Game::Eras::Get().GetCurrentEra();
                if (eGameEra != static_cast<EraTypes>(-1) && eEra != eGameEra) {
                    if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eEra) {
                        xCost = xCost.ScaleByPercentage(FixedPoint(100 +
                            Context::Globals::GetParameters()->TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA()),
                            nullptr);
                    } else if (Rules::Era::Get().GetMaxEra(eEra, eGameEra) == eGameEra) {
                        xCost = xCost.ScaleByPercentage(FixedPoint(100 +
                            Context::Globals::GetParameters()->TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA()),
                            nullptr);
                    }
                }
            }
            xCost = Rules::Economic::Get().AdjustForGameSpeed(xCost);
        }
        FixedPoint xZero(0);
        if (xCost <= xZero) xCost = 1;
    }
    return xCost.AsInt();
}

// Linux XP2 RVA 0x2a2d3e0
const TechList & Techs::GetTechPrerequisites(TechTypes eTech) const {
    const TechNode * const pkTechNode = GetTechNode(eTech);
    return pkTechNode ? pkTechNode->GetPrereqs() : m_vEmptyPrereqList;
}

// Linux XP2 RVA 0x2a2d460
TechNode * Techs::EditTechNode(TechTypes eTech) {
    if (eTech != static_cast<TechTypes>(-1)) {
        if (static_cast<int>(eTech) >= 0) {
            if (static_cast<int>(eTech) < static_cast<int>(m_vTechNodes.edit().size())) {
                TechNode * pkNode = &m_vTechNodes.edit().at(static_cast<uint>(eTech));
                if (pkNode->GetType() == eTech) return pkNode;
            }
        }
        TechNode * pkNode = eastl::find_if(m_vTechNodes.edit().begin(), m_vTechNodes.edit().end(),
            // Linux XP2 RVA 0x2a2d760
            [eTech](const TechNode & kNode) { return kNode.GetType() == eTech; });
        if (pkNode && pkNode != m_vTechNodes.get().end()) return pkNode;
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a2c8b0
void Techs::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ClearTechs();
}

uint Techs::ms_uiComponentIndex = ~0u;
uint Techs::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a2c8c0
void Techs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d110
void Techs::Reset() {
    ClearTechs();
}

// Linux XP2 RVA 0x2a2c3f0
const GameCore::Game::Techs & Techs::Get() {
    return *static_cast<const Techs*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c410
GameCore::Game::Techs & Techs::Edit() {
    return *static_cast<Techs*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a2c430
void Techs::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a2c290
void Techs::ValidateTechs() {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    auto nodesEnd = eastl::remove_if(m_vTechNodes.edit().begin(), m_vTechNodes.edit().end(),
        // Linux XP2 RVA 0x2a2e040
        [&definitions](TechNode& node) {
            return !definitions.Find(static_cast<unsigned>(node.GetType()));
        });
    m_vTechNodes.edit().erase(nodesEnd, m_vTechNodes.edit().end());
    auto activeEnd = eastl::remove_if(m_vActiveTechs.edit().begin(), m_vActiveTechs.edit().end(),
        // Linux XP2 RVA 0x2a2e100
        [&definitions](TechTypes type) {
            return !definitions.Find(static_cast<unsigned>(type));
        });
    m_vActiveTechs.edit().erase(activeEnd, m_vActiveTechs.edit().end());
    for (auto& node : m_vTechNodes.edit()) {
        auto& prerequisites = node.m_vPrereqs;
        auto end = eastl::remove_if(prerequisites.begin(), prerequisites.end(),
            // Linux XP2 RVA 0x2a2e1c0
            [&definitions](TechTypes type) {
                return !definitions.Find(static_cast<unsigned>(type));
            });
        prerequisites.erase(end, prerequisites.end());
    }
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {
Techs::~Techs() = default;
}

// Linux XP2 RVA 0x2a2d6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::TechNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c260
void Techs::ClearTechs() {
    m_vTechNodes.edit().clear();
    m_vActiveTechs.edit().clear();
}

// Linux XP2 RVA 0x2a2c580
void TechNode::AddPrereq(GameCore::TechTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        // Linux XP2 RVA 0x2a2d730
        [ePrereq](GameCore::TechTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}

// Linux XP2 RVA 0x2a2c630
AutoVariableString TechNode::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_bActive = %i, m_xCost = %d",
        m_eType, m_bActive, m_xCost.AsFloat());
    text += ", m_vPrereqs = ";
    AutoVariable::toStringVec(text, m_vPrereqs);
    return text;
}

// Linux XP2 RVA 0x2a2c8d0
void Techs::InitializeNewGame() {
    BuildTechs();
}

// Linux XP2 RVA 0x2a2d120
void Techs::InitializePostLoad() {
    if (m_vActiveTechs.get().empty() || m_vTechNodes.get().empty()) BuildTechs();
}

} // namespace GameCore::Game
