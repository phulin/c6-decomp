#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/FAutoArchiveFactory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/Shared/DatabaseLogger.h"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Tutorial_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_DatabaseWriter.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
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
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "EASTL/string.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Interfaces/IAchievements1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.h"

namespace Data {
::Serialization::OStream& operator<<(::Serialization::OStream&, const TypedVariantMap&);
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Game::Instance&);
OStream& operator<<(OStream&, const GameCore::Tutorial::Instance&);
OStream& operator<<(OStream&, const GameCore::Context::Achievements&);
IStream& operator>>(IStream&, GameCore::Game::Instance&);
IStream& operator>>(IStream&, GameCore::Tutorial::Instance&);
IStream& operator>>(IStream&, GameCore::Context::Achievements&);
}

namespace GameCore::Configuration::Game {
::Serialization::IStream& operator>>(::Serialization::IStream&, Instance&);
}

namespace Database {
IDatabaseConnection1* CreateConnection(const char*, int, IDatabaseLogger*);
}

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/GUID.hpp"
#else
namespace Platform {
void ClearGUID(::Types::GUID&);
bool IsEmptyGUID(const ::Types::GUID&);
::Types::GUID StringToGUID(const char*);
void GUIDToString(char*, unsigned int, const ::Types::GUID&, bool);
}
#endif

void FAutoArchive_ShutdownClassNameMap();

namespace GameCore::Context {
static const int CurrentVersion = 5;
}

// Linux XP2 RVA 0x290c000
GameCore::Context::Instance::Instance()
    : m_Initialized(false), m_pkGame(nullptr), m_pkParameters(nullptr), m_uiReflectionID(0),
      m_pkTutorial(nullptr), m_pkWorldBuilder(nullptr), m_pkCacheContext(nullptr), m_bIsLoading(false) {
    m_Achievements.reset(new Achievements(this));
}

// Linux XP2 RVA 0x290c910
bool GameCore::Context::Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x290cd40
bool GameCore::Context::Instance::RestoreVisualState() { { if (m_pkGame) return m_pkGame->RestoreVisualState(); return false; } }

// Linux XP2 RVA 0x290cd60
bool GameCore::Context::Instance::InitializeVisualState() { { if (m_pkGame) return m_pkGame->InitializeVisualState(); return false; } }

namespace GameCore::Context {

// Linux XP2 RVA 0x290c920
::Database::IDatabaseConnection1 * Instance::GetConfigurationDatabase() {
    return m_pConfigurationDatabase.get();
}

// Linux XP2 RVA 0x290c930
::Database::IDatabaseConnection1 * Instance::GetGameplayDatabase() {
    return m_pGameplayDatabase.get();
}

// Linux XP2 RVA 0x290c9b0
const GameCore::Definition::Repository * Instance::GetDefinitions() const {
    return m_pkDefinitions.get();
}

// Linux XP2 RVA 0x290d590
GameCore::Tutorial::Instance * Instance::CreateTutorial() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        630, 51, 0) Tutorial::Instance(this);
}

// Linux XP2 RVA 0x290d610
GameCore::Scripting::Manager * Instance::CreateScriptingManager() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        636, 51, 0) GameCore::Scripting::Manager;
}

// Linux XP2 RVA 0x290d680
GameCore::WorldBuilder::Manager * Instance::CreateWorldBuilderManager() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        642, 51, 0) WorldBuilder::Manager;
}

// Linux XP2 RVA 0x290c9c0
const GameCore::Game::Capabilities::Manager * Instance::GetCapabilities() const {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9d0
GameCore::Game::Capabilities::Manager * Instance::EditCapabilities() {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290bbf0
GameCore::Serializer::Result Instance::Write(::Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    ::Data::TypedVariantMap metaData;
    MakeMetaData(metaData);
    ::Data::operator<<(saveTo, metaData);
    GameCore::IndexSerializer::SaveVersion(saveTo);
    ::Serialization::operator<<(saveTo, *m_pkGame);
    ::Serialization::operator<<(saveTo, *m_pkTutorial);
    ::Serialization::operator<<(saveTo, *m_Achievements);
    return GameCore::Serializer::Result::OK;
}

// Linux XP2 RVA 0x290bca0
GameCore::Serializer::Result Instance::Read(::Serialization::IStream& loadFrom) {
    SetLoadingState(true);
    int version;
    loadFrom >> version;
    GameCore::Serializer::Result result = GameCore::Serializer::Result::VERSION_MISMATCH;
    if (version <= 5) {
        ::Data::TypedVariantMap metaData;
        if (version >= 5) ::Data::operator>>(loadFrom, metaData);
        result = ReadMetaData(metaData);
        if (result == GameCore::Serializer::Result::OK) {
            if (version >= 4) GameCore::IndexSerializer::LoadVersion(loadFrom);
            else GameCore::IndexSerializer::SetNoVersion();
            if (version < 2) {
                GameCore::Configuration::Game::Instance configuration;
                ::GameCore::Configuration::Game::operator>>(loadFrom, configuration);
            }
            ::Serialization::operator>>(loadFrom, *m_pkGame);
            ::Serialization::operator>>(loadFrom, *m_pkTutorial);
            if (version >= 3) ::Serialization::operator>>(loadFrom, *m_Achievements);
            InitializeExistingGame();
            GameCore::IndexSerializer::InitializePostLoad();
        }
    }
    SetLoadingState(false);
    return result;
}

// Linux XP2 RVA 0x290bde0
void Instance::MakeMetaData(::Data::TypedVariantMap& metaData) const {
    uint majorVersion = 0;
    uint minorVersion = 0;
    GetSerializationVersion(&majorVersion, &minorVersion, nullptr);
    const ::Types::GUID dllGuid = GetDLLGUID();
    metaData.SetVariant(0xfd1bbf76, majorVersion);
    metaData.SetVariant(0x4e33fe49, minorVersion);
    String::Buffer<256, String::ASCII> guidBuffer;
    Platform::GUIDToString(guidBuffer.GetBufferWriter(), guidBuffer.GetBufferSize(), dllGuid, true);
    metaData.SetVariant(0xf4e540d8, guidBuffer.c_str());
}

// Linux XP2 RVA 0x290bf00
GameCore::Serializer::Result Instance::ReadMetaData(const ::Data::TypedVariantMap& metaData) {
    const uint savedMajorVersion = metaData.GetVariant(0xfd1bbf76).operator unsigned int();
    (void)metaData.GetVariant(0x4e33fe49).operator unsigned int();
    ::Types::GUID savedGuid;
    Platform::ClearGUID(savedGuid);
    const ::Data::TypedVariant* variant = metaData.FindVariant(0xf4e540d8);
    if (variant) {
        const char* gameCoreId = variant->operator const char*();
        if (gameCoreId) savedGuid = Platform::StringToGUID(gameCoreId);
    }
    uint currentMajorVersion = 0;
    uint currentMinorVersion = 0;
    GetSerializationVersion(&currentMajorVersion, &currentMinorVersion, nullptr);
    const ::Types::GUID dllGuid = GetDLLGUID();
    GameCore::Serializer::Result result = GameCore::Serializer::Result::OK;
    if (savedMajorVersion > currentMajorVersion ||
        (!Platform::IsEmptyGUID(savedGuid) && savedGuid != dllGuid)) {
        result = GameCore::Serializer::Result::VERSION_MISMATCH;
    }
    return result;
}

// Linux XP2 RVA 0x290c320
bool Instance::Initialize() {
    if (m_Initialized) return true;
    if (auto* logging = Globals::GetLogging())
        logging->SetLogFileName(0x2a318542, L"GameCore.log", 5, nullptr);
    Globals::ms_pkCurrentContext = this;
    m_pConfigurationDatabase.reset(Database::CreateConnection(
        Globals::GetEngineUtility()->GetConfigurationDatabaseUri(), 0x41,
        new GameCore::DatabaseLogger("Configuration")));
    m_pGameplayDatabase.reset(Database::CreateConnection(
        Globals::GetEngineUtility()->GetGameplayDatabaseUri(), 0x41,
        new GameCore::DatabaseLogger("Gameplay")));
    Globals::ms_pkConfiguration = &EditConfiguration();
    m_pkScriptingManager = CreateScriptingManager();
    m_pkScriptingManager->Initialize();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x290c460
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    if (m_pkCacheContext) {
        delete m_pkCacheContext;
    }
    m_pkCacheContext = nullptr;
    GetTuner().Uninitialize();
    if (m_pkWorldBuilder) {
        m_pkWorldBuilder->Uninitialize();
        delete m_pkWorldBuilder;
    }
    m_pkWorldBuilder = nullptr;
    if (m_pkTutorial) {
        delete m_pkTutorial;
    }
    m_pkTutorial = nullptr;
    GameCore::Rules::Manager::Set(nullptr);
    if (m_pkGame) {
        if (m_pkGame->IsInitialized()) m_pkGame->Uninitialize();
        delete m_pkGame;
        m_pkGame = nullptr;
    }
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkParameters = nullptr;
    if (m_pkScriptingManager) {
        delete m_pkScriptingManager;
    }
    m_pkScriptingManager = nullptr;
    m_pGameplayDatabase.reset();
    m_pConfigurationDatabase.reset();
    UnRegisterAutoArchiveTypes();
    FAutoArchive_ShutdownClassNameMap();
    Globals::SetEngineUtility(nullptr);
}

// Linux XP2 RVA 0x290c5d0
void Instance::UnRegisterAutoArchiveTypes() {
    auto* engineUtility = Globals::GetEngineUtility();
    if (!engineUtility) return;
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Unit"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Formation"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("City::Instance"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Trade::Edge"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Control::Contract"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("District::Instance"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("AI::CityBuild"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("BehaviorTree"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("AI::Operation"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("DynamicModifier"));
}

// Linux XP2 RVA 0x290c940
bool Instance::InitializeDatabase(::Database::IDatabaseConnection1* db) const {
    GameEffects::DatabaseWriter writer(db);
    writer.Write();
    return true;
}

// Linux XP2 RVA 0x290c9f0
void Instance::SetConfiguration(const ::Data::TypedVariantMap& sourceConfig) {
    m_kConfiguration = sourceConfig;
    for (int player = 0; player < 64; ++player)
        (void)m_kConfiguration.GetPlayerConfiguration(player);
}

// Linux XP2 RVA 0x290ca30
bool Instance::InitializeNewGame(const ::Data::TypedVariantMap* sourceConfig,
                                 GameCore::Interfaces::IErrorResults1* results) {
    if (sourceConfig) SetConfiguration(*sourceConfig);
    if (m_pkScriptingManager) m_pkScriptingManager->StartupGame();
    const bool initialized = GameCore::Game::Initializer::InitializeNewGame(
        m_pkGame, m_kConfiguration, results);
    if (initialized) {
        if (m_Achievements) m_Achievements->StartupGame();
        if (m_pkWorldBuilder) m_pkWorldBuilder->StartupGame();
    }
    return initialized;
}

// Linux XP2 RVA 0x290caa0
void Instance::InitializeExistingGame() {
    if (m_pkScriptingManager) {
        m_pkScriptingManager->StartupGame();
        m_pkScriptingManager->LoadGameplayScripts();
    }
    if (m_Achievements) m_Achievements->StartupGame();
    if (m_pkGame) m_pkGame->GetGameSummary().InitializeExistingGame();
}

// Linux XP2 RVA 0x290caf0
void Instance::InitializeSyncRandomSeed(int seed) {
    if (!m_pkGame) return;
    std::uint64_t loggingEnabled = 1;
    std::uint64_t loggingOptions = 1;
    Platform::DateTime time;
    char message[0x117];
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        uint messageLength = Platform::vscprintf_dargs("Initialized Random Seed: %i\r\n", seed);
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year, time.Month,
            time.Day, time.Hour, time.Minute, time.Second);
        messageLength += timeLength;
        if (messageLength >= 0x118) {
            const std::uint64_t allocationSize = messageLength + 1;
            char* event = static_cast<char*>(Platform::Malloc(
                allocationSize,
                C6_SRC_CORE_COMMON("Context_Instance.cpp"),
                0x1df, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                allocationSize,
                C6_SRC_CORE_COMMON("Context_Instance.cpp"),
                0x1df, 3, 0));
            Platform::memset(event, 0, allocationSize);
            Platform::memset(fullMessage, 0, allocationSize);
            Platform::snprintf(event, messageLength, "Initialized Random Seed: %i\r\n", seed);
            Platform::strncat(fullMessage, message, messageLength);
            Platform::strncat(fullMessage, event, messageLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, messageLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event), "Initialized Random Seed: %i\r\n", seed);
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, messageLength);
        }
    } else {
        const int messageLength = Platform::snprintf(
            message, sizeof(message), "Initialized Random Seed: %i\r\n", seed);
        Platform::LogEvent(L"net_message_debug.log", message, static_cast<uint>(messageLength));
    }
    m_pkGame->GetSyncRandom().Initialize(static_cast<uint>(seed));
}

// Linux XP2 RVA 0x290cd10
GameCore::WorldBuilder::Manager& Instance::GetWorldBuilder() {
    if (!m_pkWorldBuilder) m_pkWorldBuilder = CreateWorldBuilderManager();
    return *m_pkWorldBuilder;
}

// Linux XP2 RVA 0x290cd80
void Instance::PostInitialize(bool wasLoad) {
    if (m_pkGame) m_pkGame->PostInitialize(wasLoad);
}

// Linux XP2 RVA 0x290cfc0
void Instance::RegisterAutoArchiveTypes() {
    auto* engineUtility = Globals::GetEngineUtility();
    if (!engineUtility) return;
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Unit"),
        GameCore::Unit::Manager::CreateUnit, GameCore::Unit::Manager::DestroyUnit);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Formation"),
        GameCore::Unit::Manager::CreateFormation, GameCore::Unit::Manager::DestroyFormation);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("City::Instance"),
        GameCore::City::Manager::CreateCity, GameCore::City::Manager::DestroyCity);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Trade::Edge"),
        GameCore::Trade::Manager::CreateEdge, GameCore::Trade::Manager::DestroyEdge);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Control::Contract"),
        GameCore::AI::Control::Factory::CreateContract, GameCore::AI::Control::Factory::DestroyContract);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("District::Instance"),
        GameCore::City::Manager::CreateDistrict, GameCore::City::Manager::DestroyDistrict);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("AI::CityBuild"),
        GameCore::AI::CityManager::CreateCityBuildAi, GameCore::AI::CityManager::DestroyCityBuildAi);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("BehaviorTree"),
        GameCore::AI::BehaviorTree::Manager::CreateBehaviorTree,
        GameCore::AI::BehaviorTree::Manager::DestroyBehaviorTree);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("AI::Operation"),
        GameCore::AI::Military::CreateOperation, GameCore::AI::Military::DestroyOperation);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("DynamicModifier"),
        GameEffects::ModifierSystem::CreateDynamicModifier,
        GameEffects::ModifierSystem::DestroyDynamicModifier);
}

// Linux XP2 RVA 0x290d380
void Instance::ShutdownGame() {
    GetTuner().Uninitialize();
    if (m_Achievements) m_Achievements->ShutdownGame();
    if (m_pkWorldBuilder) m_pkWorldBuilder->ShutdownGame();
    if (m_pkScriptingManager) m_pkScriptingManager->ShutdownGame();
    if (m_pkGame) {
        GameCore::Cache::Context::EditGame().Uninitialize();
        m_pkGame->Uninitialize();
    }
    if (m_pkCacheContext) {
        delete m_pkCacheContext;
    }
    m_pkCacheContext = nullptr;
    if (m_pkWorldBuilder) {
        m_pkWorldBuilder->Uninitialize();
        delete m_pkWorldBuilder;
    }
    m_pkWorldBuilder = nullptr;
    if (m_pkTutorial) {
        delete m_pkTutorial;
    }
    m_pkTutorial = nullptr;
    GameCore::Rules::Manager::Set(nullptr);
    if (m_pkGame) {
        delete m_pkGame;
    }
    m_pkGame = nullptr;
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkParameters = nullptr;
    m_pkDefinitions.reset();
    m_pkCapabilities.reset();
    m_pkTags.reset();
    FAutoArchive_ShutdownClassNameMap();
}

// Linux XP2 RVA 0x290d510
GameCore::Game::Instance* Instance::CreateGame() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        624, 51, 0) GameCore::Game::Instance(this);
}

// Linux XP2 RVA 0x290d6f0
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        648, 51, 0) GameCore::Cache::Context::Instance;
}

Instance::~Instance() {}
}

namespace GameCore::Context {

const GameCore::Tag::Repository * Instance::GetTags() const {
    return m_pkTags.get();
}

} // namespace GameCore::Context

#ifdef _MSC_VER

namespace GameCore::Context {

Achievements* Instance::EditAchievements() { return m_Achievements.get(); }

} // namespace GameCore::Context
#endif

#include "Civ6/Src/GameCore/XP2/UnitTests/GameplayDatabaseTests.h"

#include <vector>

namespace Testing {

// Database checks register themselves here. The shipped game has none left.
template<class T>
class UnitTest {
public:
    virtual ~UnitTest();
    virtual const char* GetName() const;
    virtual const char* GetFile() const;
    virtual int GetLine() const;
    virtual bool Run(T& subject) const;

    static std::vector<UnitTest*>& GetTests() {
        static std::vector<UnitTest*> ms_Instance;
        return ms_Instance;
    }
};

// The shipped game runs every test directly, without the filter and runner.
template<class T, class Filter, class Runner>
static bool RunTests(T subject, bool, Filter&, Runner&) {
    bool passed = true;
    for (UnitTest<T>* test : UnitTest<T>::GetTests()) passed &= test->Run(subject);
    return passed;
}

template<class T, class Runner>
static bool RunTests(T subject, bool verbose, Runner& run) {
    auto all = [](const UnitTest<T>&) { return true; };
    return RunTests(subject, verbose, all, run);
}

template<class T>
static bool RunTests(T subject, bool verbose) {
    auto run = [](const UnitTest<T>& test, T subject, bool) { return test.Run(subject); };
    return RunTests(subject, verbose, run);
}

} // namespace Testing

namespace GameCore::Context {

// Linux XP2 RVA 0x290c980
bool Instance::ValidateDatabase(Database::IDatabaseConnection1* database) const {
    return Testing::RunTests(GameplayDatabase_t(database), false);
}

// Linux XP2 RVA 0x290cda0
void Instance::StartupGame() {
    m_pkDefinitions.reset(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        0x20c, 51, 0) GameCore::Definition::Repository);
    m_pkCapabilities.reset(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        0x20d, 51, 0) GameCore::Game::Capabilities::Manager(m_pGameplayDatabase.get()));
    m_pkTags.reset(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        0x20e, 51, 0) GameCore::Tag::Repository(m_pGameplayDatabase.get()));
    m_pkDefinitions->Initialize(m_pGameplayDatabase.get());
    GameCore::IndexSerializer::Initialize();
    if (m_pkGame) return;
    m_pkGame = CreateGame();
    Globals::ms_pkCurrentGame = m_pkGame;
    GameCore::Rules::Manager::Create();
    m_pkGame->RegisterComponents();
    m_pkGame->CreateComponents();
    Globals::ms_pkParameters = &m_pkGame->GetParameters();
    GetWorldBuilder().Initialize();
    RegisterAutoArchiveTypes();
    m_pkTutorial = CreateTutorial();
    m_pkCacheContext = CreateCacheContext();
    m_pkCacheContext->Initialize(this);
    GetTuner().Initialize();
}

} // namespace GameCore::Context

// Linux XP2 RVA 0x290d760
void GameCore::Context::Instance::RegisterComponents(uint) {}
