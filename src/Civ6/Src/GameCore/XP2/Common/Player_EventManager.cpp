#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.parts/Visibility.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b00540
void EventManager::Initialize(GameCore::Player::Instance * value) { this->m_pPlayer = value; }

// Linux XP2 RVA 0x2afff60
EventManager::EventManager(GameCore::Player::Instance * pPlayer) : m_pPlayer(pPlayer) {}

// Linux XP2 RVA 0x2b00560
void EventManager::InitializeListeners(GameCore::Game::Instance * game) {
    if (!game) return;

    m_governmentEnactedHandle = game->GetSignals().OnGovernmentEnacted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGovernmentEnacted));
    m_governmentRevokedHandle = game->GetSignals().OnGovernmentRetracted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGovernmentRetracted));
    m_playerEraChangedHandle = m_pPlayer->GetSignals().OnPlayerEraChanged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerEraChanged));
    m_playerTechResearchedHandle = game->GetSignals().OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerTechResearched));
    m_playerCivicCulturevatedHandle = game->GetSignals().OnCivicCulturevated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerCivicCulturevated));
    m_playerDestroyedHandle = game->GetSignals().OnPlayerDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerDestroyed));
    m_cityLiberatedHandle = game->GetSignals().OnCityLiberated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnCityLiberated));
    m_districtConstructedHandle = game->GetSignals().OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictConstructed));
    m_districtPillagedHandle = game->GetSignals().OnDistrictPillaged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictPillaged));
    m_districtRepairedHandle = game->GetSignals().OnDistrictRepaired.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictRepaired));
    m_districtDestroyedHandle = game->GetSignals().OnDistrictDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictDestroyed));
    m_buildingConstructedHandle = game->GetSignals().OnBuildingConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnBuildingConstructed));
    m_buildingDestroyedHandle = game->GetSignals().OnBuildingDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnBuildingDestroyed));
    m_projectAdvancedHandle = m_pPlayer->GetSignals().OnProjectAdvancedInCity.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnProjectAdvanced));
    m_cityBuiltHandle = game->GetSignals().OnCityBuilt.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnCityBuilt));
    m_playerResourcesChangedHandle = game->GetSignals().OnPlayerResourcesChanged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerResourcesChanged));
    m_improvementConstructedHandle = game->GetSignals().OnImprovementConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementConstructed));
    m_improvementPillagedHandle = game->GetSignals().OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementPillaged));
    m_improvementRepairedHandle = game->GetSignals().OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementRepaired));
    m_improvementDestroyedHandle = game->GetSignals().OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementDestroyed));
    m_improvementDestroyedByUnitHandle = game->GetSignals().OnImprovementDestroyedByUnit.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementDestroyedByUnit));
    m_resourceTradedHandle = game->GetSignals().OnResourceTraded.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnResourceTraded));
    m_tradePostToBeCreatedHandle = game->GetSignals().TradePostToBeCreated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnTradePostToBeCreated));
    m_tradeRouteStartedHandle = game->GetSignals().OnTradeRouteStarted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnTradeRouteStarted));
    m_playersMetHandle = game->GetSignals().OnPlayersMet.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayersMet));
    m_warDeclaredHandle = game->GetSignals().OnWarDeclared.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnWarDeclared));
    m_peaceDeclaredHandle = game->GetSignals().OnPeaceDeclared.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPeaceDeclared));
    m_featureRemovedHandle = game->GetSignals().OnFeatureRemoved.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnFeatureRemoved));
    m_nationalParkConstructedHandle = game->GetSignals().OnNationalParkConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnNationalParkConstructed));
    m_featurePlacedHandle = game->GetSignals().OnFeaturePlaced.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnFeaturePlaced));
    m_greatPersonCreatedHandle = game->GetSignals().OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGreatPersonCreated));
}

// Linux XP2 RVA 0x2b015f0
void EventManager::OnGovernmentEnacted(GameCore::Player::Instance * player, GameCore::GovernmentTypes newGovernment) {
    m_pPlayer->EditInfluence().OnGovernmentEnacted(player, newGovernment);
}

// Linux XP2 RVA 0x2b01620
void EventManager::OnGovernmentRetracted(GameCore::Player::Instance * player, GameCore::GovernmentTypes oldGovernment) {
    m_pPlayer->EditInfluence().OnGovernmentRetracted(player, oldGovernment);
}

// Linux XP2 RVA 0x2b01650
void EventManager::OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes era) {
    m_pPlayer->EditTechs().OnPlayerEraChanged(player, era);
    m_pPlayer->EditCulture().OnPlayerEraChanged(player, era);
    m_pPlayer->EditTrade().OnPlayerEraChanged(player, era);
}

// Linux XP2 RVA 0x2b016b0
void EventManager::OnPlayerTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech) {
    m_pPlayer->EditTechs().OnPlayerTechResearched(player, tech);
    m_pPlayer->EditResources().OnPlayerTechResearched(player, tech);
}

// Linux XP2 RVA 0x2b016f0
void EventManager::OnPlayerCivicCulturevated(GameCore::Player::Instance * player, GameCore::CivicTypes civic) {
    m_pPlayer->EditCulture().OnPlayerCivicCulturevated(player, civic);
    m_pPlayer->EditResources().OnPlayerCivicCulturevated(player, civic);
    if (m_pPlayer != player) return;

    const auto & civicDef = GameCore::Definitions::GetCivicDefinitions().At(static_cast<uint32_t>(civic));
    const auto & randomAgendaDefinitions = GameCore::Definitions::GetRandomAgendaForCivicDefinitions();
    for (const auto & randomCivicAgenda : randomAgendaDefinitions) {
        if (randomCivicAgenda->GetCivicReference()->GetCollectionIndex() != static_cast<uint32_t>(civic)) continue;
        const int numRandomAgendas = randomCivicAgenda->GetNumAgendas();
        const auto & agendaTags = randomCivicAgenda->GetAgendaTagCollection();
        const auto * visibility = randomCivicAgenda->GetVisibilityReference();
        GameCore::Game::Initializer::InitializePlayerRandomAgendas(
            numRandomAgendas, agendaTags, static_cast<GameCore::DiplomaticVisibilityTypes>(visibility->GetCollectionIndex()), player->GetID());
    }
}

// Linux XP2 RVA 0x2b017e0
void EventManager::OnPlayerDestroyed(GameCore::Player::Instance * player) {
    m_pPlayer->EditInfluence().OnPlayerDestroyed(player);
}

// Linux XP2 RVA 0x2b01800
void EventManager::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * pCity) {
    m_pPlayer->EditInfluence().OnCityLiberated(liberator, pCity);
}

// Linux XP2 RVA 0x2b01830
void EventManager::OnDistrictConstructed(GameCore::District::Instance * pDistrict, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnDistrictConstructed(pDistrict);
    m_pPlayer->EditDistricts().OnDistrictConstructed(pDistrict, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b01870
void EventManager::OnDistrictPillaged(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictPillaged(pDistrict);
}

// Linux XP2 RVA 0x2b01890
void EventManager::OnDistrictRepaired(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictRepaired(pDistrict);
}

// Linux XP2 RVA 0x2b018b0
void EventManager::OnDistrictDestroyed(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictDestroyed(pDistrict);
}

// Linux XP2 RVA 0x2b018d0
void EventManager::OnBuildingConstructed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnPlayerCreatesBuilding(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditDistricts().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditTechs().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b01980
void EventManager::OnBuildingDestroyed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnBuildingDestroyed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnPlayerBuildingDestroyed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b019e0
void EventManager::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityId) {
    m_pPlayer->EditGreatPeoplePoints().OnProjectAdvanced(eProject, cityId);
}

// Linux XP2 RVA 0x2b01a10
void EventManager::OnCityBuilt(GameCore::City::Instance * pCity, bool bFirstInstance) {
    if (pCity->GetOwner() != m_pPlayer->GetID()) return;
    GameCore::Player::Governors::Edit(m_pPlayer).HandleGovernorTitleMessaging();
}

// Linux XP2 RVA 0x2b01a50
void EventManager::OnPlayerResourcesChanged(GameCore::Player::Instance * player, GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownershipType, int amountChange) {
    m_pPlayer->EditInfluence().OnPlayerResourcesChanged(player, resource, ownershipType, amountChange);
}

// Linux XP2 RVA 0x2b01a90
void EventManager::OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params) {
    m_pPlayer->EditResources().OnImprovementConstructed(plot, params);
}

// Linux XP2 RVA 0x2b01ac0
void EventManager::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement) {
    m_pPlayer->EditResources().OnImprovementPillaged(plot, improvement);
}

// Linux XP2 RVA 0x2b01af0
void EventManager::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement) {
    m_pPlayer->EditResources().OnImprovementRepaired(plot, improvement);
}

// Linux XP2 RVA 0x2b01b60
void EventManager::OnImprovementDestroyedByUnit(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance * pUnit) {
    m_pPlayer->EditStats().OnPlayerClearedBanditCamp(impType, pUnit);
}

// Linux XP2 RVA 0x2b01b90
void EventManager::OnResourceTraded(GameCore::ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity) {
    m_pPlayer->EditResources().OnResourceTraded(resource, fromCity, toCity);
}

// Linux XP2 RVA 0x2b01bc0
void EventManager::OnTradePostToBeCreated(GameCore::City::Instance * pCity, GameCore::Player::Instance & player) {
    m_pPlayer->EditTrade().OnTradePostToBeCreated(pCity, player);
}

// Linux XP2 RVA 0x2b01c50
void EventManager::OnPlayersMet(GameCore::Player::Instance * firstPlayer, GameCore::Player::Instance * secondPlayer) {
    m_pPlayer->EditInfluence().OnPlayersMet(firstPlayer, secondPlayer);
    m_pPlayer->EditTrade().OnPlayersMet(firstPlayer, secondPlayer);
}

// Linux XP2 RVA 0x2b01c90
void EventManager::OnWarDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver, GameCore::WarTypes eWarType, bool bIsJointWar) {
    m_pPlayer->EditDiplomacy().OnWarDeclared(declarer, receiver, eWarType, bIsJointWar);
    m_pPlayer->EditInfluence().OnWarDeclared(declarer, receiver, eWarType);
}

// Linux XP2 RVA 0x2b01cf0
void EventManager::OnPeaceDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver) {
    m_pPlayer->EditInfluence().OnPeaceDeclared(declarer, receiver);
}

// Linux XP2 RVA 0x2b01d20
void EventManager::OnFeatureRemoved(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature) {
    m_pPlayer->EditStats().OnPlayerRemovedPlotFeature(plot, feature);
}

// Linux XP2 RVA 0x2b01d50
void EventManager::OnNationalParkConstructed(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    m_pPlayer->EditStats().OnNationalParkConstructed(player, location);
}

// Linux XP2 RVA 0x2b01d90
void EventManager::OnFeaturePlaced(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature) {
    m_pPlayer->EditStats().OnPlayerPlacedFeature(plot, feature);
    if (feature == static_cast<GameCore::FeatureTypes>(0x0a220944))
        m_pPlayer->EditStats().OnPlayerPlacedForest(plot, feature);
}

// Linux XP2 RVA 0x2b01de0
void EventManager::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent) {
    m_pPlayer->EditGreatPeoplePoints().OnGreatPersonCreated(greatPerson, individualType, ePatronageYield, iPatronagePercent);
}

// Linux XP2 RVA 0x2b01e20
void EventManager::Uninitialize() {
    if (!GameCore::Context::Globals::EditGame()) return;

    m_governmentEnactedHandle.Unsubscribe();
    m_governmentRevokedHandle.Unsubscribe();
    m_playerEraChangedHandle.Unsubscribe();
    m_playerTechResearchedHandle.Unsubscribe();
    m_playerCivicCulturevatedHandle.Unsubscribe();
    m_playerDestroyedHandle.Unsubscribe();
    m_cityLiberatedHandle.Unsubscribe();
    m_districtConstructedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_districtRepairedHandle.Unsubscribe();
    m_districtDestroyedHandle.Unsubscribe();
    m_buildingConstructedHandle.Unsubscribe();
    m_buildingDestroyedHandle.Unsubscribe();
    m_projectAdvancedHandle.Unsubscribe();
    m_cityBuiltHandle.Unsubscribe();
    m_playerResourcesChangedHandle.Unsubscribe();
    m_improvementConstructedHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_improvementRepairedHandle.Unsubscribe();
    m_improvementDestroyedHandle.Unsubscribe();
    m_improvementDestroyedByUnitHandle.Unsubscribe();
    m_resourceTradedHandle.Unsubscribe();
    m_tradePostToBeCreatedHandle.Unsubscribe();
    m_tradeRouteStartedHandle.Unsubscribe();
    m_playersMetHandle.Unsubscribe();
    m_warDeclaredHandle.Unsubscribe();
    m_peaceDeclaredHandle.Unsubscribe();
    m_featureRemovedHandle.Unsubscribe();
    m_nationalParkConstructedHandle.Unsubscribe();
    m_featurePlacedHandle.Unsubscribe();
    m_greatPersonCreatedHandle.Unsubscribe();
}

EventManager::~EventManager() {}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b00550
void EventManager::Reset() {}

// Linux XP2 RVA 0x2b01b20
void EventManager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged) {
    m_pPlayer->EditResources().OnImprovementDestroyed(plot, ePreviousOwner, improvement, wasPillaged);
}

// Linux XP2 RVA 0x2b01bf0
void EventManager::OnTradeRouteStarted(GameCore::Player::CityID origin, GameCore::Player::CityID destination) {
    m_pPlayer->EditInfluence().OnTradeRouteStarted(origin, destination);
}

} // namespace GameCore::Player
