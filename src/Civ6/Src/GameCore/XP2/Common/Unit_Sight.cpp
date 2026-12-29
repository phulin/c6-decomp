#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Reconstruction/src/GameCore/Map/PlotCoord.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include <algorithm>
#include <cstddef>
#include <cstring>

namespace Serialization {

// Linux XP2 RVA 0x2c458e0
OStream& operator<<(OStream& stream, const GameCore::Unit::Sight::PlotEntry& value) {
    stream << value.m_iRing;
    stream << value.m_uiIndex;
    return stream;
}

// Linux XP2 RVA 0x2c45910
IStream& operator>>(IStream& stream, GameCore::Unit::Sight::PlotEntry& value) {
    stream >> value.m_iRing;
    stream >> value.m_uiIndex;
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2c45940
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Sight::PlotEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c459f0
uint Manager::GetSightPlotBufferSize(int iSightRange) {
    uint count = 1;
    for (uint ring = 1; ring <= static_cast<uint>(iSightRange); ++ring) count += 6 * ring;
    return count;
}

// Linux XP2 RVA 0x2c45a30
void Manager::UpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc, bool bAddToMap) {
    PlotArray kTempSightPlotsArray;
    if (!bAddToMap) {
        if (pkInstance->m_kSightPlots.get().size() > 0) {
            const GameCore::PlotCoord kPrevLoc = GameCore::Map::GetInstance().GetPlotXY(pkInstance->m_kSightPlots.get().front().m_uiIndex);
            DoUpdateMap(pkInstance, kPrevLoc, pkInstance->m_kSightPlots.get(), false);
            pkInstance->m_kSightPlots.edit().clear();
        }
    } else {
        int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
        if (iSightRange > 0) {
            kTempSightPlotsArray.reserve(GetSightPlotBufferSize(iSightRange));
            PlayerTypes eOwner = pkInstance->GetOwner();
            GetSightPlots(eOwner, iSightRange, kLoc.x, kLoc.y,
                          pkInstance->CanSeeThroughFeatures(), pkInstance->CanSeeThroughTerrain(),
                          kTempSightPlotsArray);
            DoUpdateMap(pkInstance, kLoc, kTempSightPlotsArray, true);
        }

        if (pkInstance->m_kSightPlots.get().size() > 0) {
            const GameCore::PlotCoord kPrevLoc =
                GameCore::Map::GetInstance().GetPlotXY(pkInstance->m_kSightPlots.get().front().m_uiIndex);
            DoUpdateMap(pkInstance, kPrevLoc, pkInstance->m_kSightPlots.get(), false);
        }

        pkInstance->m_kSightPlots.edit().clear();
        if (kTempSightPlotsArray.size() != 0) {
            pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
            for (const GameCore::Unit::Sight::PlotEntry& kEntry : kTempSightPlotsArray) {
                pkInstance->m_kSightPlots.edit().push_back(kEntry);
            }
        }
    }
}

// Linux XP2 RVA 0x2c45c40
void Manager::DoUpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc,
                          const PlotArray& kSightPlotsArray, bool bAddToMap) {
    int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibilityManager =
        Context::Globals::EditPlayerVisibility();
    int iChange = bAddToMap ? 1 : -1;
    GameCore::HiddenVisibilityTypes eHiddenType = pkInstance->GetSightModifiers().GetSeeHiddenType();
    GameCore::PlayerTypes eOwner = pkInstance->GetOwner();
    int iSourceCenter = pkMap->GetPlotIndex(kLoc);
    const GameCore::Map::Player::Visibility::Instance& kPlayerVisibility =
        kPlayerVisibilityManager.GetVisibility(eOwner);
    GameCore::DomainTypes eDomain = pkInstance->GetDomain();
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
    GameCore::Player::UnitID kUnitID = pkInstance->GetComponentID();

    for (PlotArray::const_iterator itr = kSightPlotsArray.begin(); itr != kSightPlotsArray.end(); ++itr) {
        const GameCore::Unit::Sight::PlotEntry& kEntry = *itr;
        const GameCore::Map::Plot::Instance* pkPlot = pkMap->GetPlotUnchecked(static_cast<int>(kEntry.m_uiIndex));
        const int iPlotIndex = pkPlot->GetIndex();
        (void)iPlotIndex;
        GameCore::HiddenVisibilityTypes eHiddenVisibilityForPlot = pkPlot->IsWater()
            ? (eDomain == GameCore::DomainTypes::DOMAIN_SEA ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1))
            : (eDomain == GameCore::DomainTypes::DOMAIN_LAND ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1));
        bool bNaturalWonderRevealedBefore = kPlayer.GetRevealedFeature(pkPlot->GetFeatureType());
        bool bFirstReveal = !kPlayerVisibility.IsRevealed(kEntry.m_uiIndex);
        GameCore::Map::Player::Visibility::VisibilityChangeResult eResult =
            kPlayerVisibilityManager.ChangeVisibilityCount(eOwner, kEntry.m_uiIndex, iChange,
                eHiddenVisibilityForPlot, true, kEntry.m_iRing < 2, iSourceCenter, iSightRange, kUnitID);
        if (eResult != GameCore::Map::Player::Visibility::VISIBILITY_CHANGE_TO_VISIBLE) continue;

        bool bNaturalWonderRevealedNow = kPlayer.GetRevealedFeature(pkPlot->GetFeatureType());
        if (bFirstReveal && !bNaturalWonderRevealedBefore && bNaturalWonderRevealedNow) {
            const char* promotionClass = pkInstance->GetDefinition()->GetPromotionClass();
            if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_RECON") == 0) {
                int iExperienceFromNatWonder =
                    Context::Globals::GetParameters()->EXPERIENCE_REVEAL_NATURAL_WONDER();
                GameCore::FixedPoint xModifiedXP =
                    pkInstance->GetExperience().GetExperienceModifier(false) * GameCore::FixedPoint(iExperienceFromNatWonder);
                pkInstance->EditExperience().ChangeExperience(xModifiedXP.AsInt());
            }
        }

        GameCore::Rules::Players::Get().OnPlotVisibilityChanged(
            pkPlot, &kPlayer, kUnitID, static_cast<GameCore::PlayerTypes>(-1), bFirstReveal);
        GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
        pkGame->GetSignals().OnPlotRevealed.Dispatch(pkInstance, pkPlot);
    }
}

// Linux XP2 RVA 0x2c45f70
void Manager::GetSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                            bool bSeeThroughFeatures, bool bSeeThroughTerrain, PlotArray& aPlotArray) {
    aPlotArray.clear();
    const int iRangeWithOneExtraRing = iRange + 1;
    int thisRing = 0;
    DirectionTypes direction = DirectionTypes::DIRECTION_NORTHWEST;
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    int iDX = 0;
    int iDY = 0;
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    // Both counters are cumulative, including off-map steps on unwrapped edges.
    int iPlotCounter = 0;
    int iMaxPlotNumberOnThisRing = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const uint iMapWidth = pkMap->GetGridWidth();
    const uint iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    // XP2 assumes a valid center and a map whose cell count fits in uint.
    const size_t scratchPadSize = iMapWidth * iMapHeight * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    GameCore::PlotCoord kPlotToCheck(iCenterX, iCenterY);
    uint kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);

    while (thisRing <= iRangeWithOneExtraRing) {
        if (kPlotToCheck.IsValid()) {
            if (thisRing != 0) {
                GameCore::PlotCoord kFirstInwardPlot;
                GameCore::PlotCoord kSecondInwardPlot;
                constexpr int INVALID_RING = -1;
                constexpr int HALF_BLOCKED = 0x1000000;
                int iRingOfFirstInwardPlot = INVALID_RING;
                int iRingOfSecondInwardPlot = INVALID_RING;
                int iFirstInwardLevel = INVALID_RING;
                int iSecondInwardLevel = INVALID_RING;
                bool bFirstHalfBlocked = false;
                bool bSecondHalfBlocked = false;
                switch (direction) {
                    case DirectionTypes::DIRECTION_NORTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_EAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_WEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_NORTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    default:
                        break;
                }

                if (kFirstInwardPlot.IsValid()) {
                    iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfFirstInwardPlot == thisRing - 1) {
                        iFirstInwardLevel = scratchPad[iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x];
                        if (iFirstInwardLevel >= HALF_BLOCKED) {
                            iFirstInwardLevel -= HALF_BLOCKED;
                            bFirstHalfBlocked = true;
                        }
                    }
                }
                if (kSecondInwardPlot.IsValid()) {
                    iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfSecondInwardPlot == thisRing - 1) {
                        iSecondInwardLevel = scratchPad[iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x];
                        if (iSecondInwardLevel >= HALF_BLOCKED) {
                            iSecondInwardLevel -= HALF_BLOCKED;
                            bSecondHalfBlocked = true;
                        }
                    }
                }

                bool bIncludeFeatures = thisRing != iRangeWithOneExtraRing;
                if (bSeeThroughFeatures) bIncludeFeatures = false;
                bool bIncludeTerrain = thisRing != iRangeWithOneExtraRing;
                if (bSeeThroughTerrain) bIncludeTerrain = false;
                const int iThisPlotLevel = GetSightThroughDistanceModifer(
                    kPlotToCheck.x, kPlotToCheck.y, bIncludeFeatures, bIncludeTerrain);
                // Prefer the nearer inward plot. Near ties can leave one half of the sight line blocked.
                if (iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING &&
                    iFirstInwardLevel != iSecondInwardLevel && !bFirstHalfBlocked && !bSecondHalfBlocked) {
                    GameCore::FixedPoint fP0X(iCenterX);
                    const GameCore::FixedPoint fP0Y(iCenterY);
                    GameCore::FixedPoint fP1X(kPlotToCheck.x);
                    const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                    if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                    if ((kPlotToCheck.y & 1) != 0) fP1X += xConstHalf;
                    const GameCore::FixedPoint a = fP1Y - fP0Y;
                    const GameCore::FixedPoint b = fP0X - fP1X;
                    const GameCore::FixedPoint c = fP0Y * fP1X - fP1Y * fP0X;
                    GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                    const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                    if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                    GameCore::FixedPoint fFirstDist =
                        (a * fFirstInwardX + b * fFirstInwardY + c);
                    fFirstDist = fFirstDist.Abs();
                    GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                    const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                    if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                    GameCore::FixedPoint fSecondDist =
                        (a * fSecondInwardX + b * fSecondInwardY + c);
                    fSecondDist = fSecondDist.Abs();
                    if (fFirstDist - fSecondDist > xConstCloseDelta) {
                        const int iHighestLevel =
                            iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                        scratchPad[kPlotToCheckIndex] = iHighestLevel;
                        if (iSecondInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                        const int iHighestLevel =
                            iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                        scratchPad[kPlotToCheckIndex] = iHighestLevel;
                        if (iFirstInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    } else {
                        const int iHighestInwardLevel =
                            iFirstInwardLevel > iSecondInwardLevel ? iFirstInwardLevel : iSecondInwardLevel;
                        const int iLowestInwardLevel =
                            iFirstInwardLevel > iSecondInwardLevel ? iSecondInwardLevel : iFirstInwardLevel;
                        const int iHighestLevel =
                            iHighestInwardLevel > iThisPlotLevel ? iHighestInwardLevel : iThisPlotLevel;
                        const int iHighestLowestLevel =
                            iLowestInwardLevel > iThisPlotLevel ? iLowestInwardLevel : iThisPlotLevel;
                        if (iHighestLevel > iThisPlotLevel) {
                            scratchPad[kPlotToCheckIndex] = iHighestLowestLevel + HALF_BLOCKED;
                        } else {
                            scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                        }
                        if (iLowestInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iLowestInwardLevel && thisRing <= iRange)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    }
                } else if (iFirstInwardLevel != INVALID_RING && !bFirstHalfBlocked) {
                    const int iHighestLevel =
                        iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iFirstInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iSecondInwardLevel != INVALID_RING && !bSecondHalfBlocked) {
                    const int iHighestLevel =
                        iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iSecondInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iFirstInwardLevel != INVALID_RING) {
                    const int iHighestLevel =
                        iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iFirstInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iSecondInwardLevel != INVALID_RING) {
                    const int iHighestLevel =
                        iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iSecondInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else {
                    scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                }
            } else {
                aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                scratchPad[kPlotToCheckIndex] = 0;
            }
        }

        using GameCore::Map::Hexspace::Direction;
        int iNextDX;
        int iNextDY;
        if (iPlotCounter >= iMaxPlotNumberOnThisRing) {
            iNextDX = iDX + Direction::X()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            ++thisRing;
            iMaxPlotNumberOnThisRing += 6 * thisRing;
            direction = DirectionTypes::DIRECTION_EAST;
        } else {
            iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            if (GameCore::Map::Hexspace::Distance(iNextDX, iNextDY) > thisRing) {
                direction = Direction::TurnRight(static_cast<int>(direction));
                iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
                iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            }
        }
        iDX = iNextDX;
        iDY = iNextDY;
        if (GameCore::Map::Hexspace::Distance(iDX, iDY) <= iRangeWithOneExtraRing) {
            kPlotToCheck = Map::GetPlotCoord(iCenterX, iCenterY, iDX, iDY, iMapWidth, iMapHeight, bWrapX, bWrapY);
            kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
        } else {
            kPlotToCheck.set(GameCore::PlotCoord::INVALID_COORD, GameCore::PlotCoord::INVALID_COORD);
        }
        ++iPlotCounter;
    }
}

// Linux XP2 RVA 0x2c46af0
void Manager::PolulateSight(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc) {
    int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    if (iSightRange <= 0) return;
    if (pkInstance->m_kSightPlots.get().size() != 0) return;

    pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
    const bool bSeeThroughFeatures = pkInstance->CanSeeThroughFeatures();
    const bool bSeeThroughTerrain = pkInstance->CanSeeThroughTerrain();
    GetSightPlots(pkInstance->GetOwner(), iSightRange, kLoc.x, kLoc.y,
                  bSeeThroughFeatures, bSeeThroughTerrain, pkInstance->m_kSightPlots.edit());
}

// Linux XP2 RVA 0x2c46bb0
int Manager::GetSightDistanceModifier(PlayerTypes ePlayer, int iPlotX, int iPlotY) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (plot) {
        int modifier = 0;
        if (plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
            modifier = Definitions::GetTerrainDefinitions().At(static_cast<uint>(plot->GetTerrainType()))->GetSightModifier();
        }
        const auto* district = City::CManager::GetDistrictAt(plot->GetIndex());
        if (district) {
            const bool bDefensible = district->IsDefensible();
            modifier = bDefensible ? 1 : modifier;
        }
        return modifier;
    }
    return 0;
}

// Linux XP2 RVA 0x2c46c40
int Manager::GetSightThroughDistanceModifer(int iPlotX, int iPlotY, bool bIncludeFeatures, bool bIncludeTerrain) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (plot) {
        int modifier = 0;
        if (bIncludeTerrain && plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
            modifier = Definitions::GetTerrainDefinitions().At(static_cast<uint>(plot->GetTerrainType()))->GetSightThroughModifier();
        }
        if (bIncludeFeatures && plot->GetFeatureType() != FeatureTypes::NO_FEATURE) {
            modifier += Definitions::GetFeatureDefinitions().At(static_cast<uint>(plot->GetFeatureType()))->GetSightThroughModifier();
        }
        return modifier;
    }
    return 0;
}

// Linux XP2 RVA 0x2c46cf0
bool Manager::IsInSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                             bool bSeeThroughFeatures, int iTargetPlot) {
    const int iRangeWithOneExtraRing = iRange + 1;
    int thisRing = 0;
    DirectionTypes direction = DirectionTypes::DIRECTION_NORTHWEST;
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    int iDX = 0;
    int iDY = 0;
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    // Both counters are cumulative, including off-map steps on unwrapped edges.
    int iPlotCounter = 0;
    int iMaxPlotNumberOnThisRing = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const uint iMapWidth = pkMap->GetGridWidth();
    const uint iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    // XP2 assumes a valid center and a map whose cell count fits in uint.
    const size_t scratchPadSize = iMapWidth * iMapHeight * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    GameCore::PlotCoord kPlotToCheck(iCenterX, iCenterY);
    uint kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);

    while (thisRing <= iRangeWithOneExtraRing) {
        if (kPlotToCheck.IsValid()) {
            if (thisRing != 0) {
                GameCore::PlotCoord kFirstInwardPlot;
                GameCore::PlotCoord kSecondInwardPlot;
                constexpr int INVALID_RING = -1;
                constexpr int HALF_BLOCKED = 0x1000000;
                int iRingOfFirstInwardPlot = INVALID_RING;
                int iRingOfSecondInwardPlot = INVALID_RING;
                int iFirstInwardLevel = INVALID_RING;
                int iSecondInwardLevel = INVALID_RING;
                bool bFirstHalfBlocked = false;
                bool bSecondHalfBlocked = false;
                switch (direction) {
                    case DirectionTypes::DIRECTION_NORTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_EAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_WEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_NORTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    default:
                        break;
                }

                if (kFirstInwardPlot.IsValid()) {
                    iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfFirstInwardPlot == thisRing - 1) {
                        iFirstInwardLevel = scratchPad[iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x];
                        if (iFirstInwardLevel >= HALF_BLOCKED) {
                            iFirstInwardLevel -= HALF_BLOCKED;
                            bFirstHalfBlocked = true;
                        }
                    }
                }
                if (kSecondInwardPlot.IsValid()) {
                    iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfSecondInwardPlot == thisRing - 1) {
                        iSecondInwardLevel = scratchPad[iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x];
                        if (iSecondInwardLevel >= HALF_BLOCKED) {
                            iSecondInwardLevel -= HALF_BLOCKED;
                            bSecondHalfBlocked = true;
                        }
                    }
                }

                bool bIncludeFeatures = thisRing != iRangeWithOneExtraRing;
                if (bSeeThroughFeatures) bIncludeFeatures = false;
                const bool bIncludeTerrain = true;
                const int iThisPlotLevel = GetSightThroughDistanceModifer(
                    kPlotToCheck.x, kPlotToCheck.y, bIncludeFeatures, bIncludeTerrain);
                // Prefer the nearer inward plot. Near ties can leave one half of the sight line blocked.
                if (iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING &&
                    iFirstInwardLevel != iSecondInwardLevel && !bFirstHalfBlocked && !bSecondHalfBlocked) {
                    GameCore::FixedPoint fP0X(iCenterX);
                    const GameCore::FixedPoint fP0Y(iCenterY);
                    GameCore::FixedPoint fP1X(kPlotToCheck.x);
                    const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                    if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                    if ((kPlotToCheck.y & 1) != 0) fP1X += xConstHalf;
                    const GameCore::FixedPoint a = fP1Y - fP0Y;
                    const GameCore::FixedPoint b = fP0X - fP1X;
                    const GameCore::FixedPoint c = fP0Y * fP1X - fP1Y * fP0X;
                    GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                    const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                    if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                    GameCore::FixedPoint fFirstDist =
                        (a * fFirstInwardX + b * fFirstInwardY + c);
                    fFirstDist = fFirstDist.Abs();
                    GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                    const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                    if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                    GameCore::FixedPoint fSecondDist =
                        (a * fSecondInwardX + b * fSecondInwardY + c);
                    fSecondDist = fSecondDist.Abs();
                    if (fFirstDist - fSecondDist > xConstCloseDelta) {
                        const int iHighestLevel =
                            iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                        scratchPad[kPlotToCheckIndex] = iHighestLevel;
                        if (iSecondInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                        const int iHighestLevel =
                            iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                        scratchPad[kPlotToCheckIndex] = iHighestLevel;
                        if (iFirstInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    } else {
                        const int iHighestInwardLevel =
                            iFirstInwardLevel > iSecondInwardLevel ? iFirstInwardLevel : iSecondInwardLevel;
                        const int iLowestInwardLevel =
                            iFirstInwardLevel > iSecondInwardLevel ? iSecondInwardLevel : iFirstInwardLevel;
                        const int iHighestLevel =
                            iHighestInwardLevel > iThisPlotLevel ? iHighestInwardLevel : iThisPlotLevel;
                        const int iHighestLowestLevel =
                            iLowestInwardLevel > iThisPlotLevel ? iLowestInwardLevel : iThisPlotLevel;
                        if (iHighestLevel > iThisPlotLevel) {
                            scratchPad[kPlotToCheckIndex] = iHighestLowestLevel + HALF_BLOCKED;
                        } else {
                            scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                        }
                        if (iLowestInwardLevel < iThisPlotLevel ||
                            (iCenterLevel >= iLowestInwardLevel && thisRing <= iRange)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    }
                } else if (iFirstInwardLevel != INVALID_RING && !bFirstHalfBlocked) {
                    const int iHighestLevel =
                        iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iFirstInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iSecondInwardLevel != INVALID_RING && !bSecondHalfBlocked) {
                    const int iHighestLevel =
                        iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iSecondInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iFirstInwardLevel != INVALID_RING) {
                    const int iHighestLevel =
                        iFirstInwardLevel > iThisPlotLevel ? iFirstInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iFirstInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iFirstInwardLevel && thisRing <= iRange)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iSecondInwardLevel != INVALID_RING) {
                    const int iHighestLevel =
                        iSecondInwardLevel > iThisPlotLevel ? iSecondInwardLevel : iThisPlotLevel;
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iSecondInwardLevel < iThisPlotLevel ||
                        (iCenterLevel >= iSecondInwardLevel && thisRing <= iRange)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else {
                    scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                }
            } else {
                if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                scratchPad[kPlotToCheckIndex] = 0;
            }
        }

        using GameCore::Map::Hexspace::Direction;
        int iNextDX;
        int iNextDY;
        if (iPlotCounter >= iMaxPlotNumberOnThisRing) {
            iNextDX = iDX + Direction::X()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            ++thisRing;
            iMaxPlotNumberOnThisRing += 6 * thisRing;
            direction = DirectionTypes::DIRECTION_EAST;
        } else {
            iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            if (GameCore::Map::Hexspace::Distance(iNextDX, iNextDY) > thisRing) {
                direction = Direction::TurnRight(static_cast<int>(direction));
                iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
                iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            }
        }
        iDX = iNextDX;
        iDY = iNextDY;
        if (GameCore::Map::Hexspace::Distance(iDX, iDY) <= iRangeWithOneExtraRing) {
            kPlotToCheck = Map::GetPlotCoord(iCenterX, iCenterY, iDX, iDY, iMapWidth, iMapHeight, bWrapX, bWrapY);
            kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
        } else {
            kPlotToCheck.set(GameCore::PlotCoord::INVALID_COORD, GameCore::PlotCoord::INVALID_COORD);
        }
        ++iPlotCounter;
    }
    return false;
}

// Linux XP2 RVA 0x2c47940
bool Manager::CanSeePlot(const GameCore::Unit::Instance* pkUnit, GameCore::PlayerTypes ePlayer, int iRange,
                         const GameCore::PlotCoord& origin, const GameCore::PlotCoord& destination) {
    const GameCore::Map::Instance* pkMap = &GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance* pkDestination = pkMap->GetPlot(destination);
    if (!pkDestination) return false;
    const int desiredPlot = pkDestination->GetIndex();

    if (pkUnit) {
        if (pkUnit->GetLocation() == origin && iRange <= pkUnit->GetSightRange()) {
            const PlotArray& sightPlots = pkUnit->GetSightPlots();
            const auto itr = std::find_if(sightPlots.begin(), sightPlots.end(),
                [desiredPlot](const GameCore::Unit::Sight::PlotEntry& kEntry) {
                    return kEntry.m_uiIndex == static_cast<uint>(desiredPlot);
                });
            return itr != sightPlots.end();
        }
    }
    int iCenterX;
    int iCenterY;
    bool bSeeThroughFeatures;
    if (pkUnit) {
        ePlayer = pkUnit->GetOwner();
        iCenterX = origin.x;
        iCenterY = origin.y;
        bSeeThroughFeatures = pkUnit->CanSeeThroughFeatures();
    } else {
        iCenterX = origin.x;
        iCenterY = origin.y;
        bSeeThroughFeatures = false;
    }
    return IsInSightPlots(ePlayer, iRange, iCenterX, iCenterY,
                          bSeeThroughFeatures, desiredPlot);
}

// Linux XP2 RVA 0x2c47a60
bool Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes, const GameCore::Map::Plot::Instance* origin,
                                  const GameCore::Map::Plot::Instance* destination, int dX, int dY,
                                  bool, bool) {
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    const auto& terrains = Definitions::GetTerrainDefinitions();
    if (destination) {
        int iHexDistanceBetweenPlots = pkMap->GetPlotDistance(origin->GetLocation(), destination->GetLocation());
        GameCore::FixedPoint fHexDistanceBetweenPlots(iHexDistanceBetweenPlots);
        if (iHexDistanceBetweenPlots <= 1) return true;

        int fromLevel = terrains.At(static_cast<uint>(origin->GetTerrainType()))->GetSightModifier();
        GameCore::FixedPoint fDeltaXPerStep = GameCore::FixedPoint(dX) / fHexDistanceBetweenPlots;
        GameCore::FixedPoint fDeltaYPerStep = GameCore::FixedPoint(dY) / fHexDistanceBetweenPlots;
        GameCore::FixedPoint absDeltaXPerStep = fDeltaXPerStep.Abs();
        GameCore::FixedPoint absDeltaYPerStep = fDeltaYPerStep.Abs();
        GameCore::FixedPoint epsilon;
        epsilon.SetRaw(1);
        bool bSpecialCaseX = absDeltaXPerStep > -(epsilon - GameCore::FixedPoint(0.5f)) &&
            absDeltaXPerStep < epsilon + GameCore::FixedPoint(0.5f);
        bool bSpecialCaseY = absDeltaYPerStep > -(epsilon - GameCore::FixedPoint(0.5f)) &&
            absDeltaYPerStep < epsilon + GameCore::FixedPoint(0.5f);

        GameCore::FixedPoint fThisStepX(0);
        GameCore::FixedPoint fThisStepY(0);
        for (int iThisStep = 1; iThisStep < iHexDistanceBetweenPlots; ++iThisStep) {
            fThisStepX += fDeltaXPerStep;
            fThisStepY += fDeltaYPerStep;
            int iNextDX = fThisStepX.AsInt();
            int iNextDY = fThisStepY.AsInt();
            const bool bOdd = (iThisStep & 1) != 0;
            bool bBlocked = false;

            if (bSpecialCaseX && bSpecialCaseY && bOdd) {
                const GameCore::Map::Plot::Instance* passThroughPlot =
                    pkMap->GetPlotFromDelta(origin->GetLocation(), (fThisStepX + fDeltaXPerStep).AsInt(), iNextDY);
                if (passThroughPlot) {
                    const int passThroughLevel =
                        terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                    if (fromLevel < passThroughLevel) {
                        const auto* otherPassThroughPlot = pkMap->GetPlotFromDelta(
                            origin->GetLocation(), iNextDX, (fThisStepY + fDeltaYPerStep).AsInt());
                        if (otherPassThroughPlot) {
                            const int otherPassThroughLevel =
                                terrains.At(static_cast<uint>(otherPassThroughPlot->GetTerrainType()))->GetSightModifier();
                            if (fromLevel < otherPassThroughLevel) bBlocked = true;
                        }
                    }
                } else {
                    bBlocked = true;
                }
            } else {
                const auto* passThroughPlot = pkMap->GetPlotFromDelta(origin->GetLocation(), iNextDX, iNextDY);
                if (passThroughPlot) {
                    const int passThroughLevel =
                        terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                    if (fromLevel < passThroughLevel) bBlocked = true;
                } else {
                    bBlocked = true;
                }
                if (bBlocked && bOdd) {
                    if (bSpecialCaseX) {
                        bBlocked = false;
                        iNextDX = (fThisStepX + fDeltaXPerStep).AsInt();
                    }
                    if (bSpecialCaseY) {
                        bBlocked = false;
                        iNextDY = (fThisStepY + fDeltaYPerStep).AsInt();
                    }
                    if (!bBlocked) {
                        const auto* alternate = pkMap->GetPlotFromDelta(origin->GetLocation(), iNextDX, iNextDY);
                        if (alternate) {
                            const int passThroughLevel =
                                terrains.At(static_cast<uint>(alternate->GetTerrainType()))->GetSightModifier();
                            if (fromLevel < passThroughLevel) bBlocked = true;
                        } else {
                            bBlocked = true;
                        }
                    }
                }
            }
            if (bBlocked) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2c45990
AutoVariableString PlotEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Plot %d, ring %d", m_uiIndex, m_iRing);
    return text;
}

} // namespace GameCore::Unit::Sight
