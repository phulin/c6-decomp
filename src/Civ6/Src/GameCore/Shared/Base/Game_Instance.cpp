#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Data/VariantMap.inl"

// The shared GameEffects unit instantiates this signal destructor (0x241b350).
namespace GameCore::Message::SignalBase {
// Unit movement is also owned by GameEffects (0x243d170).
} // namespace GameCore::Message::SignalBase

namespace GameCore::Game {

// Linux XP2 RVA 0x2660bf0
// Linux XP2 RVA 0x2660a70
Instance::~Instance() {
    delete m_pkAnalysisManager;
    delete m_pkPlayers;
    delete m_pkMap;
    delete m_pkGlobalAi;
    delete m_pkVictoryManager;
    delete m_pkFixedParameters;
    delete m_pkGameSummary;
}

// Linux XP2 RVA 0x26614e0
void Instance::InitializeComponents() {
    for (unsigned int i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->Initialize(this);
}

// Linux XP2 RVA 0x2661540
void Instance::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

// Linux XP2 RVA 0x2667a40
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2667a50
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2661cb0
bool Instance::IsTurnProcessing() const {
    return Game::Processor::IsTurnProcessing();
}

// Linux XP2 RVA 0x2661cc0
bool Instance::IsHumanFirstActivated() const {
    return Player::Processor::IsHumanFirstActivated();
}

// Linux XP2 RVA 0x2661cd0
int Instance::GetCurrentTurnPhase() const {
    return Phase::Processor::GetCurrentPhase();
}

// Linux XP2 RVA 0x2661d00
const char * Instance::GetCurrentTurnPhaseName() const {
    return Phase::Processor::GetPhaseName();
}

// Linux XP2 RVA 0x2661d20
const char * Instance::GetCurrentTurnSegmentName() const {
    return Phase::Processor::GetCurrentTurnSegmentName();
}

// Linux XP2 RVA 0x2661d10
GameCore::TurnSegmentTypes Instance::GetCurrentTurnSegment() const {
    return Phase::Processor::GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x2661ce0
bool Instance::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowStrategicCommands(ePlayer);
}

// Linux XP2 RVA 0x2661cf0
bool Instance::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowTacticalCommands(ePlayer);
}

// Linux XP2 RVA 0x2661dc0
uint32 Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    return Player::Processor::GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
}

// Linux XP2 RVA 0x2661dd0
uint32 Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    return Player::Processor::CountSeqHumanTurnsUntilPlayerTurn(playerID, onlyCountFinishedPlayers);
}

// Linux XP2 RVA 0x2661de0
uint32 Instance::GetBasePhaseTimeLimit() {
    return Phase::Processor::GetPhaseTimeLimit();
}

// Linux XP2 RVA 0x2661af0
GameCore::PlayerTypes Instance::GetLocalPlayer() const {
    return m_pkPlayers->GetLocalPlayer();
}

// Linux XP2 RVA 0x2661b00
GameCore::PlayerTypes Instance::GetLocalObserver() const {
    return m_pkPlayers->GetLocalObserver();
}

// Linux XP2 RVA 0x2661b10
bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2661ae0
GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b20
GameCore::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b30
const GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661d30
GameEffects::Instance * Instance::GetGameEffects() {
    return m_GameEffects.get();
}

// Linux XP2 RVA 0x2660e70
GameCore::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x2660620
const GameCore::Game::Instance & Instance::Get() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660630
GameCore::Game::Instance & Instance::Edit() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660640
bool Instance::IsInstanced() {
    return Context::Globals::GetGame() != nullptr;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2661530
bool GameCore::Game::Instance::IsInitialized() const { return m_Initialized; }

namespace GameCore::Game {

// Linux XP2 RVA 0x2660670
Instance::Instance(GameCore::Context::Instance * pkParent)
    : m_syncArchive(*this, AutoVariableString("Game::Instance"), AutoVariable::GetSyncManager()),
      m_iCurrentTurn(AutoVariableString("m_iCurrentTurn"), m_syncArchive, 1, false),
      m_iMaxTurns(AutoVariableString("m_iMaxTurns"), m_syncArchive, 0, false),
      m_kSyncRandom(AutoVariableString("m_kSyncRandom"), m_syncArchive),
      m_kKeyedParameters(AutoVariableString("m_kKeyedParameters"), m_syncArchive),
      m_kProperties(AutoVariableString("m_kProperties"), m_syncArchive),
      m_gamePaused(AutoVariableString("m_gamePaused"), m_syncArchive, false, false),
      m_pkPlayers(nullptr), m_pkMap(nullptr), m_pkGlobalAi(nullptr), m_pkVictoryManager(nullptr),
      m_pkGameSummary(nullptr), m_pkParent(pkParent), m_pkFixedParameters(nullptr),
      m_pkAnalysisManager(nullptr), m_uiGameStateLock(0), m_Initialized(false),
      m_Initializing(false), m_Uninitializing(false), m_autoPlayerGame(true) {
    m_kSyncRandom.edit().SetSynchronous(true);
    m_syncArchive.SetID(GameCore::Game::GameID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME).GetBits());
}

// Linux XP2 RVA 0x2660c10
void Instance::CreateComponents() {
    m_pkFixedParameters = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 167, 51, 0)
        GameCore::Game::GlobalParameters(nullptr);
    for (const auto& entry : m_kComponentRegistry) {
        AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    }
    m_pkPlayers = CreatePlayerManager();
    m_pkMap = CreateMap();
    m_pkMap->RegisterComponents();
    m_pkMap->CreateComponents();
    m_pkGlobalAi = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 179, 51, 0)
        GameCore::AI::GlobalAi();
    m_pkVictoryManager = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 180, 51, 0)
        GameCore::Game::VictoryManager();
    m_pkAnalysisManager = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 181, 51, 0)
        GameCore::Analysis::Manager();
    m_pkGameSummary = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 182, 51, 0)
        GameCore::GameSummary::Instance(this);
    m_pkPlayers->CreateComponents();
}

// Linux XP2 RVA 0x2660e50
void Instance::RegisterComponents() {
    EditParent().RegisterComponents(0xbd0269ddu);
}

// Linux XP2 RVA 0x2660e80
uint Instance::RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc) {
    if (pszComponentName) {
        const uint uiComponentID = GameCore::Utilities::MakeHash(pszComponentName);
        auto itr = m_kComponentRegistry.begin();
        uint uiIndex = 0;
        for (; itr != m_kComponentRegistry.end(); ++itr, ++uiIndex) {
            if (itr->m_uiID == uiComponentID) break;
        }
        if (itr != m_kComponentRegistry.end()) {
            itr->m_uiID = uiComponentID;
            itr->m_szID = pszComponentName;
            itr->m_kCreator = kFunc;
        } else {
            ComponentEntry kEntry;
            kEntry.m_uiID = uiComponentID;
            kEntry.m_szID = pszComponentName;
            kEntry.m_kCreator = kFunc;
            uiIndex = m_kComponentRegistry.size();
            m_kComponentRegistry.push_back(std::move(kEntry));
        }
        return uiIndex;
    }
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2660fb0
void Instance::Reset() {
    if (m_Initialized) Uninitialize();
    Initialize();
}

// Linux XP2 RVA 0x2660fd0
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Uninitializing = true;
    m_Initialized = false;
    m_iCurrentTurn = 1;
    m_autoPlayerGame = true;
    UninitializeComponents();
    GameCore::Lua::GameSignals::Unsubscribe();
    m_kMapInitializedSignal.Unsubscribe();
    EditGlobalAi().Uninitialize();
    EditVictoryManager().Uninitialize();
    EditAnalysisManager().Uninitialize();
    m_GameEffects.reset();
    EditGameSummary().Uninitialize();
    GameCore::Diplomacy::Deal::Manager::Uninitialize();
    GameCore::Diplomacy::Manager::Uninitialize();
    GameCore::Game::Processor::Uninitialize();
    GameCore::Messages::Manager::Uninitialize();
    GameCore::Player::Operations::Manager::Uninitialize();
    GameCore::Combat::Manager::Uninitialize();
    GameCore::Trade::Movement::GetInstance().Uninitialize();
    GameCore::Formation::Movement::GetInstance().Uninitialize();
    EditPlayerManager().Uninitialize();
    EditMap().Uninitialize();
    GameCore::Rules::Manager::Get().Uninitialize();
    m_pkGameSignals.reset();
    m_kKeyedParameters.edit().Clear(nullptr);
    m_Uninitializing = false;
    m_uiGameStateLock = 0;
}

// Linux XP2 RVA 0x2661150
bool Instance::Initialize() {
    if (m_Initialized) return true;
    m_Initializing = true;
    m_uiGameStateLock = 0;
    EditSyncRandom().Lock();
    m_pkGameSignals.reset(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 261, 51, 0)
        GameCore::Game::Signals);
    m_GameEffects.reset(new GameEffects::Instance());
    m_pkFixedParameters->Initialize(m_pkParent->GetGameplayDatabase());
    GameCore::Game::Capabilities::Manager::Edit().Initialize(this);
    GameCore::Rules::Manager::Get().Initialize();
    m_iCurrentTurn = 1;
    m_iMaxTurns = CalculateMaxTurn();
    EditPlayerManager().Initialize();
    m_kMapInitializedSignal = GetSignals().OnMapInitialized.Subscribe(
        GameCore::Message::Slot<Instance, void, GameCore::Map::Instance*>(this, &Instance::OnMapInitialized));
    GameCore::Formation::Movement::GetInstance().Initialize();
    GameCore::Trade::Movement::GetInstance().Initialize();
    EditGlobalAi().Uninitialize();
    if (GameCore::AI::IsActive()) EditGlobalAi().Initialize();
    EditMap().Initialize();
    GameCore::Game::Processor::Initialize(this);
    GameCore::Messages::Manager::Initialize(this);
    GameCore::Diplomacy::Manager::Initialize(this);
    GameCore::Diplomacy::Deal::Manager::Initialize(this);
    GameCore::Player::Operations::Manager::Initialize();
    GameCore::Combat::Manager::Initialize(this);
    EditVictoryManager().Initialize();
    EditGameSummary().Initialize();
    GameCore::Lua::GameSignals::Subscribe();
    InitializeComponents();
    EditSyncRandom().Unlock();
    m_Initialized = true;
    m_Initializing = false;
    return true;
}

// Linux XP2 RVA 0x2661420
int Instance::CalculateMaxTurn() {
    const auto * pConfig = GameCore::Context::Globals::GetConfiguration();
    const auto turnLimit = pConfig->GetTurnLimitType();
    int maxTurns = 0;
    if (turnLimit == static_cast<GameCore::TurnLimitTypes>(-1) ||
        turnLimit == static_cast<GameCore::TurnLimitTypes>(0x809925deu)) return 0;
    if (turnLimit == static_cast<GameCore::TurnLimitTypes>(0x026a0850u)) {
        const int maxTurns = pConfig->GetMaxTurns();
        if (maxTurns > 0) return maxTurns;
    } else {
        const auto gameSpeed = pConfig->GetGameSpeedType();
        const auto& definitions = GameCore::Definitions::GetGameSpeedDefinitions();
        const auto * definition = definitions.Find(static_cast<unsigned int>(gameSpeed));
        if (definition) {
            const auto& turns = definition->GetGameSpeedTurnCollection();
            for (const auto * turn : turns) {
                if (turn) maxTurns += turn->GetTurnsPerIncrement();
            }
        }
    }
    if (maxTurns <= 0) maxTurns = 500;
    return maxTurns;
}

// Linux XP2 RVA 0x26615a0
GameCore::Player::Manager * Instance::CreatePlayerManager() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 413, 51, 0)
        GameCore::Player::Manager();
}

// Linux XP2 RVA 0x2661610
GameCore::Map::Instance * Instance::CreateMap() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_Instance.cpp"), 419, 51, 0)
        GameCore::Map::Instance(this);
}

// Linux XP2 RVA 0x26618f0
bool Instance::RestoreVisibility() {
    return EditMap().RestoreVisibility(static_cast<GameCore::Map::Player::Visibility::VisibilityMask>(0xff));
}

// Linux XP2 RVA 0x2661910
bool Instance::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer != static_cast<GameCore::PlayerTypes>(-1)) return EditMap().SwapVisibility(ePrevPlayer);
    return RestoreVisibility();
}

// Linux XP2 RVA 0x2661930
void Instance::InitializeLocalPlayer() {
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        EditPlayerManager().InitializeLocalPlayer(static_cast<GameCore::PlayerTypes>(-1));
        EditPlayerManager().InitializeLocalObserver(static_cast<GameCore::PlayerTypes>(1000));
        return;
    }
    if (GameCore::Context::Globals::GetConfiguration()->IsHotseat()) {
        auto localPlayer = static_cast<GameCore::PlayerTypes>(1000);
        for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
            if (player->IsHuman() && player->IsTurnActive()) {
                localPlayer = player->GetID();
                break;
            }
        }
        if (localPlayer == static_cast<GameCore::PlayerTypes>(1000)) {
            for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
                if (player->IsHuman()) {
                    localPlayer = player->GetID();
                    break;
                }
            }
        }
        EditPlayerManager().InitializeLocalPlayer(localPlayer);
        return;
    }
    const auto localPlayer = GameCore::Context::Globals::GetEngineUtility()->GetNetworkLocalPlayerID();
    if (!GetPlayerManager().IsValid(localPlayer)) {
        EditPlayerManager().InitializeLocalPlayer(static_cast<GameCore::PlayerTypes>(-1));
        return;
    }
    GameCore::Player::Instance & kPlayer = GetPlayer(localPlayer);
    EditPlayerManager().InitializeLocalPlayer(kPlayer.GetID());
}

// Linux XP2 RVA 0x2661ba0
void Instance::Update() {
    GameCore::Game::Processor::Update();
    GameCore::Diplomacy::Manager::ProcessPending();
    GameCore::Cache::Dispatcher::DoProfile();
}

// Linux XP2 RVA 0x2661bc0
bool Instance::IsAiProcessing() const {
    if (GetGlobalAi().IsProcessingAi()) {
        const auto& players = GameCore::Context::Globals::GetPlayerManager().GetWasEverAlive();
        for (auto * player : players) {
            if (player->IsHuman() || !player->IsTurnActive()) continue;
            const auto playerID = player->GetID();
            if (GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer()) continue;
            const auto active = static_cast<GameCore::PlayerControlTypes>(1);
            const auto direction = static_cast<GameCore::Diplomacy::DiplomacyDirection>(2);
            if (GameCore::Diplomacy::Manager::HasPendingSessionStatements(active, direction) ||
                GameCore::Diplomacy::Manager::HasOpenSession(active) ||
                GameCore::Diplomacy::Manager::HasPendingAction(playerID, direction) ||
                GameCore::Diplomacy::Manager::HasPendingDeal(playerID, direction)) return false;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2661d50
int Instance::GetGameStartTurn() const {
    return GameCore::Game::Initializer::GetStartTurn(*GameCore::Context::Globals::GetConfiguration());
}

// Linux XP2 RVA 0x2661d60
int Instance::GetGameEndTurn() const {
    int iGameEndTurn = GetGameStartTurn() + GetMaxGameTurns();
    const GameCore::Configuration::Game::Instance * kConfig = GameCore::Context::Globals::GetConfiguration();
    if (kConfig) {
        const GameCore::TurnLimitTypes turnlimit = kConfig->GetTurnLimitType();
        switch (turnlimit) {
        case GameCore::TurnLimitTypes::NO_TURNLIMIT:
        case GameCore::TurnLimitTypes::TURNLIMIT_NONE:
            iGameEndTurn = 0;
            break;
        case GameCore::TurnLimitTypes::TURNLIMIT_GAMESPEED:
            iGameEndTurn = GetMaxGameTurns() + 1;
            break;
        default:
            break;
        }
    }
    return iGameEndTurn;
}

// Linux XP2 RVA 0x2661df0
void Instance::SetPaused(bool gamePaused) {
    CopyAssignment(m_gamePaused, gamePaused);
    GameCore::Reporting::Event::Send(0x562fd140u, int(gamePaused));
}

// Linux XP2 RVA 0x2661e30
void Instance::PostInitialize(bool bWasLoad) {
    GameCore::Game::Processor::PostInitialize(bWasLoad);
}

// Linux XP2 RVA 0x2661690
bool Instance::RestoreVisualState() {
    bool bResult = EditMap().RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->RestoreVisualState(Component::VisualStateSequence::PrePlayer);
    GetSignals().OnRestoreVisualState.Dispatch(Component::VisualStateSequence::PrePlayer, bResult);
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().EditAlive())
        bResult &= pkPlayer->RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->RestoreVisualState(Component::VisualStateSequence::PostPlayer);
    GetSignals().OnRestoreVisualState.Dispatch(Component::VisualStateSequence::PostPlayer, bResult);
    return bResult;
}

// Linux XP2 RVA 0x26617c0
bool Instance::InitializeVisualState() {
    bool bResult = EditMap().RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->InitializeVisualState(Component::VisualStateSequence::PrePlayer);
    GetSignals().OnInitializeVisualState.Dispatch(Component::VisualStateSequence::PrePlayer, bResult);
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().EditAlive())
        bResult &= pkPlayer->RestoreVisibility();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->InitializeVisualState(Component::VisualStateSequence::PostPlayer);
    GetSignals().OnInitializeVisualState.Dispatch(Component::VisualStateSequence::PostPlayer, bResult);
    return bResult;
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2661e50
uint Instance::IncrementGameStateLock() {
    if (m_uiGameStateLock++ == 0)
        GetSignals().OnGameStateLocked.Dispatch(true);
    return m_uiGameStateLock;
}

// Linux XP2 RVA 0x2661e90
uint Instance::DecrementGameStateLock() {
    if (m_uiGameStateLock == 1) {
        m_uiGameStateLock = 0;
        GetSignals().OnGameStateLocked.Dispatch(false);
    } else if (m_uiGameStateLock != 0) {
        --m_uiGameStateLock;
    }
    return m_uiGameStateLock;
}

// Linux XP2 RVA 0x2660660
bool IsInstanced() {
    return Context::Globals::GetGame() != nullptr;
}

// Linux XP2 RVA 0x2660650
GameCore::Game::Instance & GetInstance() {
    return *Context::Globals::GetGame();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x26614d0
void GameCore::Game::Instance::OnMapInitialized(GameCore::Map::Instance *) {}

namespace GameCore::Game {

// Linux XP2 RVA 0x2661590
const GameCore::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x2661b40
int Instance::GetNumPlayersAlive() const {
    int count = 0;
    for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        count += player->IsBarbarian();
    }
    return count;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2661e40
void GameCore::Game::Instance::DoBeginTurn() {}
