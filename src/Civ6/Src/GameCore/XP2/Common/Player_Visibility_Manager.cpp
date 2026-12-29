#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2bc0f50
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        EnumToStream(stream, value.GetVisibilityByIndex(i).GetPlayerID());
        stream << value.GetVisibilityByIndex(i);
    }
    return stream;
}

// Linux XP2 RVA 0x2bc0fe0
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        GameCore::PlayerTypes player;
        EnumFromStream(stream, player);
        value.InitializeIndex(i, player);
        stream >> value.EditVisibilityByIndex(i);
    }
    value.InitializeCachedValues();
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc0fd0
const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetVisibilityByIndex(uint uiIndex) const {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}

// Linux XP2 RVA 0x2bc5230
const GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::GetAllVisibilityInstance() const {
    return *m_pkAllVisibility;
}

} // namespace GameCore::Map

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc1800
void Manager::Destroy() {
    m_aAllocatedPlayerVisibility.clear();
    m_uiPlayerCount = 0;
    m_iRevealedImprovementTypeLayerIndex = ~0u;
    m_iRevealedResourceTypeLayerIndex = ~0u;
    m_iRevealedRouteTypeLayerIndex = ~0u;
    m_bIsInitialized = false;
}

// Linux XP2 RVA 0x2bc18c0
const Instance & Manager::GetVisibility(PlayerTypes ePlayer) const {
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    if (ePlayer != PlayerTypes::NO_PLAYER && ePlayer < PlayerTypes::MAX_PLAYERS) {
        const int index = m_pPlayerToIndex[static_cast<int>(ePlayer)];
        if (index != -1) return *m_aAllocatedPlayerVisibility[index];
    }
    return *m_pkNoVisibility;
}

// Linux XP2 RVA 0x2bc1960
Instance & Manager::EditVisibility(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::OBSERVER_ID) return *m_pkAllVisibility;
    return *m_aAllocatedPlayerVisibility[m_pPlayerToIndex[static_cast<int>(ePlayer)]];
}

// Linux XP2 RVA 0x2bc5070
uint Manager::GetLayerCount() const {
    return GetVisibility(PlayerTypes::OBSERVER_ID).GetLayerCount();
}

// Linux XP2 RVA 0x2bc5090
uint Manager::GetLayerIndexID(uint uiIndex) const {
    return GetVisibility(PlayerTypes::OBSERVER_ID).GetLayerIndexID(uiIndex);
}

// Linux XP2 RVA 0x2bc36f0
const SharedVisibilityPlayerCount & Manager::GetOutgoingVisibility(PlayerTypes ePlayer) {
    static const SharedVisibilityPlayerCount ms_kEmpty;
    return IsValid(ePlayer) ? GetVisibility(ePlayer).GetOutgoingVisibility() : ms_kEmpty;
}

// Linux XP2 RVA 0x2bc4ea0
bool Manager::IsVisibleToAnyPlayer(int iPlotIndex) const {
    for (auto player : GameCore::Player::Manager::GetInstance().GetAliveIDs())
        if (GetVisibility(player).GetVisibilityCount(iPlotIndex) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2bc4ff0
bool Manager::IsVisibleToNonOwner(const Unit::Instance * pkUnit) const {
    for (auto player : GameCore::Player::Manager::GetInstance().GetAliveIDs())
        if (player != pkUnit->GetOwner() && GetVisibility(player).IsVisible(pkUnit)) return true;
    return false;
}

// Linux XP2 RVA 0x2bc4e10
bool Manager::IsVisibleToAnyHuman(int iPlotIndex) const {
    for (auto* player : GameCore::Player::Manager::GetInstance().GetAlive())
        if (player->IsHuman() && GetVisibility(player->GetID()).GetVisibilityCount(iPlotIndex) > 0) return true;
    return false;
}

// Linux XP2 RVA 0x2bc1880
ImprovementTypes Manager::GetRevealedImprovementType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedImprovementTypeLayerIndex);
    return static_cast<ImprovementTypes>(layer ? layer->GetCount(iPlotIndex) : -1);
}

// Linux XP2 RVA 0x2bc1910
bool Manager::SetRevealedImprovementType(PlayerTypes ePlayer, int iPlotIndex, ImprovementTypes eNewValue) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedImprovementTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewValue)) return false;
    *entry = static_cast<int16>(eNewValue);
    return true;
}

// Linux XP2 RVA 0x2bc1990
ResourceTypes Manager::GetRevealedResourceType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedResourceTypeLayerIndex);
    return static_cast<ResourceTypes>(layer ? layer->GetCount(iPlotIndex) : -1);
}

// Linux XP2 RVA 0x2bc19d0
bool Manager::SetRevealedResourceType(PlayerTypes ePlayer, int iPlotIndex, ResourceTypes eNewValue) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedResourceTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewValue)) return false;
    *entry = static_cast<int16>(eNewValue);
    return true;
}

// Linux XP2 RVA 0x2bc1a20
RouteTypes Manager::GetRevealedRouteType(PlayerTypes ePlayer, int iPlotIndex) const {
    const auto* layer = GetVisibility(ePlayer).GetLayerIndex(EXPLICIT, m_iRevealedRouteTypeLayerIndex);
    return static_cast<RouteTypes>(layer ? layer->GetCount(iPlotIndex) : -1);
}

// Linux XP2 RVA 0x2bc1a60
bool Manager::SetRevealedRouteType(PlayerTypes ePlayer, int iPlotIndex, RouteTypes eNewType) {
    auto* entry = EditVisibility(ePlayer).EditLayerIndexEntry(EXPLICIT, iPlotIndex, m_iRevealedRouteTypeLayerIndex);
    if (!entry || *entry == static_cast<int>(eNewType)) return false;
    *entry = static_cast<int16>(eNewType);
    return true;
}

// Linux XP2 RVA 0x2bc3030
bool Manager::SetGroupRevealed(VisibilityGroup eGroup, PlayerTypes ePlayer, int iPlotIndex, bool bNewValue) {
    auto& visibility = EditVisibility(ePlayer);
    const bool changed = visibility.IsRevealedToGroup(eGroup, iPlotIndex) != bNewValue;
    if (changed) visibility.SetGroupRevealed(eGroup, iPlotIndex, bNewValue);
    return changed;
}

// Linux XP2 RVA 0x2bc3080
bool Manager::ChangeGroupHiddenVisibilityCount(VisibilityGroup eGroup, PlayerTypes ePlayer, int iPlotIndex, HiddenVisibilityTypes eHiddenType, int iChange) {
    if (iChange != 0) {
        auto& kVisibility = EditVisibility(ePlayer);
        auto* pkLayerEntry = kVisibility.EditLayerEntry(
            eGroup, iPlotIndex, m_aHiddenTypeToLayerID[static_cast<int>(eHiddenType)]);
        if (pkLayerEntry) {
            const bool bOldHiddenVisible = *pkLayerEntry > 0;
            const int iNewCount = *pkLayerEntry + static_cast<int16>(iChange);
            *pkLayerEntry = iNewCount > 0 ? static_cast<int16>(iNewCount) : 0;
            if (bOldHiddenVisible != (iNewCount > 0)) return true;
        }
    }
    return false;
}

static void PropagateVisibilityChanges(GameCore::PlayerTypes ePlayer, int iPlotIndex,
                                GameCore::RevealedState eVisState,
                                VisibilityMask eVisibilityMask, bool bFirstReveal,
                                int iSourceCenter, int iSightRange,
                                GameCore::Player::ComponentID kOperator);

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x2bc14d0
Manager::Manager()
    : m_uiPlayerCount(0), m_pPlayerToIndex(nullptr),
      m_iRevealedImprovementTypeLayerIndex(~0u), m_iRevealedResourceTypeLayerIndex(~0u),
      m_iRevealedRouteTypeLayerIndex(~0u), m_bIsInitialized(false),
      m_bDisabledVisibilityUpdateMessages(false) {
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x2bc5250
GameCore::Map::Player::Visibility::Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2bc3f90
bool Manager::AddOutgoingVisibility(GameCore::PlayerTypes eFromPlayer,
                                   GameCore::PlayerTypes eToPlayer) {
    if (!IsValid(eToPlayer) || !IsValid(eFromPlayer)) return false;
    Instance & kToVisibility = EditVisibility(eToPlayer);
    Instance & kFromVisibility = EditVisibility(eFromPlayer);
    if (!kFromVisibility.AddOutgoingVisibility(eToPlayer) ||
        kFromVisibility.HasOutgoingVisibilityBlocker(eToPlayer)) return false;
    constexpr uint uiEvent = 0x5a9a0329;
    GameCore::Reporting::Event::BeginBlock(uiEvent);
    const GameCore::Player::ComponentID kNoOperator;
    const auto & kMap = GameCore::Map::GetInstance();
    const int iPlotCount = kMap.GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        bool bHiddenVisibilityChanged = false;
        bool bRevealedChanged = false;
        const bool bOldRevealed =
            kToVisibility.GetRevealedState(iPlotIndex) != GameCore::RevealedState::NOT_REVEALED;
        if (!bOldRevealed) {
            const auto eFromRevealed = kFromVisibility.GetRevealedState(iPlotIndex);
            if (eFromRevealed != GameCore::RevealedState::NOT_REVEALED) {
                kToVisibility.SetGroupRevealed(COMBINED, iPlotIndex, true);
                bRevealedChanged = true;
            }
        }
        const int iFromCount = kFromVisibility.GetGroupVisibilityCount(EXPLICIT, iPlotIndex);
        int iCurrentCount = kToVisibility.GetGroupVisibilityCount(COMBINED, iPlotIndex);
        const bool bOldVisible = iCurrentCount > 0;
        if (iFromCount > 0) {
            iCurrentCount += iFromCount;
            kToVisibility.SetGroupVisibilityCount(COMBINED, iPlotIndex, iCurrentCount);
        }
        if (bRevealedChanged) {
            auto * plot = GameCore::Map::EditInstance().EditPlotUnchecked(iPlotIndex);
            GameCore::Context::Globals::EditMap()->GetResourceBuilder().UpdateRevealedAt(plot, eToPlayer);
        }
        for (uint layerID : m_aHiddenTypeToLayerID) {
            auto & kToLayer = kToVisibility.EditLayer(COMBINED, layerID);
            auto & kFromLayer = kFromVisibility.EditLayer(EXPLICIT, layerID);
            const int16 iAddCount = kFromLayer.GetCount(iPlotIndex);
            if (iAddCount > 0) {
                if (kToLayer.GetCount(iPlotIndex) == 0) bHiddenVisibilityChanged = true;
                kToLayer.ChangeCount(iPlotIndex, iAddCount);
            }
        }
        if (bOldVisible != (iCurrentCount > 0)) {
            if (!AreVisibilityUpdateMessagesDisabled() &&
                eToPlayer == GameCore::Context::Globals::GetLocalObserver()) {
                PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                    GameCore::RevealedState::REVEALED_VISIBLE, VISIBILITY_MASK_ALL,
                    !bOldRevealed, -1, 0, kNoOperator);
            }
            ViewPlotContents(eToPlayer, iPlotIndex, -1, !bOldRevealed,
                GameCore::RevealedState::REVEALED_VISIBLE, kNoOperator);
        } else {
            if (bHiddenVisibilityChanged && !AreVisibilityUpdateMessagesDisabled() &&
                eToPlayer == GameCore::Context::Globals::GetLocalObserver()) {
                const auto eRevealedState = kToVisibility.GetRevealedState(iPlotIndex);
                PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                    eRevealedState, VISIBILITY_MASK_UNITS, false, -1, 0, kNoOperator);
            }
            if (bRevealedChanged && !bOldRevealed && iCurrentCount == 0) {
                const auto eRevealedState = kToVisibility.GetRevealedState(iPlotIndex);
                if (!AreVisibilityUpdateMessagesDisabled() &&
                    eToPlayer == GameCore::Context::Globals::GetLocalObserver()) {
                    PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                        eRevealedState, VISIBILITY_MASK_ALL, false, -1, 0, kNoOperator);
                }
                ViewPlotContents(eToPlayer, iPlotIndex, -1, !bOldRevealed, eRevealedState, kNoOperator);
            }
        }
    }
    GameCore::Reporting::Event::EndBlock(uiEvent);
    return false;
}

// Linux XP2 RVA 0x2bc43c0
bool Manager::RemoveOutgoingVisibility(GameCore::PlayerTypes eFromPlayer,
                                      GameCore::PlayerTypes eToPlayer) {
    if (!IsValid(eToPlayer) || !IsValid(eFromPlayer)) return false;
    Instance & kToVisibility = EditVisibility(eToPlayer);
    Instance & kFromVisibility = EditVisibility(eFromPlayer);
    if (!kFromVisibility.RemoveOutgoingVisibility(eToPlayer) ||
        kFromVisibility.HasOutgoingVisibilityBlocker(eToPlayer)) return false;
    constexpr uint uiEvent = 0x5a9a0329;
    GameCore::Reporting::Event::BeginBlock(uiEvent);
    const GameCore::Player::ComponentID kNoOperator;
    const auto & kMap = GameCore::Map::GetInstance();
    const int iPlotCount = kMap.GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const int iFromCount = kFromVisibility.GetGroupVisibilityCount(EXPLICIT, iPlotIndex);
        int iCurrentCount = kToVisibility.GetGroupVisibilityCount(COMBINED, iPlotIndex);
        const bool bOldVisible = iCurrentCount > 0;
        if (iFromCount > 0) {
            iCurrentCount -= iFromCount;
            if (iCurrentCount < 0) iCurrentCount = 0;
            kToVisibility.SetGroupVisibilityCount(COMBINED, iPlotIndex, iCurrentCount);
        }
        bool bHadDetection = false;
        for (uint layerID : m_aHiddenTypeToLayerID) {
            auto & kToLayer = kToVisibility.EditLayer(COMBINED, layerID);
            auto & kFromLayer = kFromVisibility.EditLayer(EXPLICIT, layerID);
            const int16 iRemoveCount = kFromLayer.GetCount(iPlotIndex);
            if (iRemoveCount > 0) {
                if (kToLayer.GetCount(iPlotIndex) > 0) bHadDetection = true;
                if (kToLayer.ChangeCount(iPlotIndex, -iRemoveCount) < 0)
                    kToLayer.SetCount(iPlotIndex, 0);
            }
        }
        if (bOldVisible != (iCurrentCount > 0)) {
            if (!AreVisibilityUpdateMessagesDisabled() &&
                eToPlayer == GameCore::Context::Globals::GetLocalObserver())
                PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                    kToVisibility.GetRevealedState(iPlotIndex), VISIBILITY_MASK_ALL,
                    false, -1, 0, kNoOperator);
        } else if (bHadDetection && !AreVisibilityUpdateMessagesDisabled() &&
                   eToPlayer == GameCore::Context::Globals::GetLocalObserver()) {
            PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                kToVisibility.GetRevealedState(iPlotIndex), VISIBILITY_MASK_UNITS,
                false, -1, 0, kNoOperator);
        }
    }
    GameCore::Reporting::Event::EndBlock(uiEvent);
    return false;
}

// Linux XP2 RVA 0x2bc4670
void Manager::RecalculateOutgoingVisibility() {
    const auto & kMap = GameCore::Map::GetInstance();
    const uint iPlotCount = kMap.GetPlotCount();
    for (auto ePlayer : GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs()) {
        if (!IsValid(ePlayer)) continue;
        Instance & kVisibility = EditVisibility(ePlayer);
        for (uint i = 0; i < kVisibility.GetLayerCount(); ++i)
            for (int iHiddenLayer = 0;
                 iHiddenLayer < static_cast<int>(GameCore::HiddenVisibilityTypes::NUM_HIDDEN_VISIBILITY_TYPES);
                 ++iHiddenLayer)
                kVisibility.AddLayer(COMBINED, m_aHiddenTypeToLayerID[iHiddenLayer]).Clear(0);
    }
    for (auto ePlayer : GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs()) {
        if (!IsValid(ePlayer)) continue;
        Instance & kFromVisibility = EditVisibility(ePlayer);
        const auto & kRecipients = kFromVisibility.GetOutgoingVisibility();
        for (const PlayerTypeCount kRecipient : kRecipients) {
            const GameCore::PlayerTypes eToPlayer = kRecipient.ePlayer;
            if (kFromVisibility.HasOutgoingVisibilityBlocker(eToPlayer)) continue;
            Instance & kToVisibility = EditVisibility(eToPlayer);
            for (uint iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
                kToVisibility.ChangeGroupVisibilityCount(COMBINED, iPlotIndex,
                    kFromVisibility.GetGroupVisibilityCount(EXPLICIT, iPlotIndex));
                for (int i = 0; i < static_cast<int>(GameCore::HiddenVisibilityTypes::NUM_HIDDEN_VISIBILITY_TYPES); ++i) {
                    auto & kToLayer = kToVisibility.EditLayer(COMBINED, m_aHiddenTypeToLayerID[i]);
                    auto & kFromLayer = kFromVisibility.EditLayer(EXPLICIT, m_aHiddenTypeToLayerID[i]);
                    kToLayer.ChangeCount(iPlotIndex, kFromLayer.GetCount(iPlotIndex));
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2bc30f0
VisibilityChangeResult Manager::ChangeVisibilityCount(
    GameCore::PlayerTypes ePlayer, int iPlotIndex, int iChange,
    GameCore::HiddenVisibilityTypes eCanSeeHiddenType,
    bool bInformExplorationTracking, bool bAlwaysSeeHidden,
    int iSourceCenter, int iSightRange,
    GameCore::Player::ComponentID kOperator) {
    VisibilityChangeResult eResult = VISIBILITY_CHANGE_NONE;
    if (!IsValid(ePlayer)) return eResult;
    Instance & kPlayerVis = EditVisibility(ePlayer);
    for (const PlayerTypeCount playerCount : GetOutgoingVisibility(ePlayer)) {
        const GameCore::PlayerTypes eLoopPlayerID = playerCount.ePlayer;
        if (kPlayerVis.HasOutgoingVisibilityBlocker(eLoopPlayerID)) continue;
        Instance & kVisibility = EditVisibility(eLoopPlayerID);
        if (eLoopPlayerID == ePlayer &&
            kVisibility.ChangeGroupVisibilityCount(EXPLICIT, iPlotIndex, iChange) < 0)
            kVisibility.SetGroupVisibilityCount(EXPLICIT, iPlotIndex, 0);
        const bool bOldVisible =
            kVisibility.GetGroupVisibilityCount(COMBINED, iPlotIndex) > 0;
        int iNewCount = kVisibility.ChangeGroupVisibilityCount(COMBINED, iPlotIndex, iChange);
        if (iNewCount < 0) {
            iNewCount = 0;
            kVisibility.SetGroupVisibilityCount(COMBINED, iPlotIndex, 0);
        }
        bool bHiddenVisibilityChanged = false;
        if (bAlwaysSeeHidden) {
            for (int i = 0; i < static_cast<int>(GameCore::HiddenVisibilityTypes::NUM_HIDDEN_VISIBILITY_TYPES); ++i) {
                if (eLoopPlayerID == ePlayer)
                    bHiddenVisibilityChanged |= ChangeGroupHiddenVisibilityCount(
                        EXPLICIT, eLoopPlayerID, iPlotIndex, GameCore::HiddenVisibilityTypes(i), iChange);
                bHiddenVisibilityChanged |= ChangeGroupHiddenVisibilityCount(
                    COMBINED, eLoopPlayerID, iPlotIndex, GameCore::HiddenVisibilityTypes(i), iChange);
            }
        } else if (eCanSeeHiddenType != GameCore::HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY) {
            if (eLoopPlayerID == ePlayer)
                bHiddenVisibilityChanged |= ChangeGroupHiddenVisibilityCount(
                    EXPLICIT, eLoopPlayerID, iPlotIndex, eCanSeeHiddenType, iChange);
            bHiddenVisibilityChanged |= ChangeGroupHiddenVisibilityCount(
                COMBINED, eLoopPlayerID, iPlotIndex, eCanSeeHiddenType, iChange);
        }
        const bool bOldRevealed = kVisibility.IsRevealed(iPlotIndex);
        if (iSourceCenter < 0) iSourceCenter = iPlotIndex;
        if (bOldVisible != (iNewCount > 0)) {
            if (iNewCount > 0) {
                eResult = VISIBILITY_CHANGE_TO_VISIBLE;
                if (!bOldRevealed) {
                    if (eLoopPlayerID == ePlayer)
                        SetGroupRevealed(EXPLICIT, eLoopPlayerID, iPlotIndex, true);
                    SetGroupRevealed(COMBINED, eLoopPlayerID, iPlotIndex, true);
                }
                auto * plot = GameCore::Context::Globals::EditMap()->EditPlotUnchecked(iPlotIndex);
                GameCore::Context::Globals::EditMap()->GetResourceBuilder().UpdateRevealedAt(plot, eLoopPlayerID);
                if (!AreVisibilityUpdateMessagesDisabled() &&
                    eLoopPlayerID == GameCore::Context::Globals::GetLocalObserver()) {
                    PropagateVisibilityChanges(eLoopPlayerID, iPlotIndex,
                        GameCore::RevealedState::REVEALED_VISIBLE, VISIBILITY_MASK_ALL,
                        !bOldRevealed, iSourceCenter, iSightRange, kOperator);
                }
                ViewPlotContents(eLoopPlayerID, iPlotIndex, iSourceCenter, !bOldRevealed,
                    GameCore::RevealedState::REVEALED_VISIBLE, kOperator);
            } else {
                eResult = VISIBILITY_CHANGE_TO_INVISIBLE;
                if (!AreVisibilityUpdateMessagesDisabled() &&
                    GameCore::Context::Globals::GetLocalObserver() == eLoopPlayerID) {
                    PropagateVisibilityChanges(eLoopPlayerID, iPlotIndex,
                        kVisibility.GetRevealedState(iPlotIndex), VISIBILITY_MASK_ALL,
                        false, iSourceCenter, iSightRange, kOperator);
                }
            }
        } else {
            if (bHiddenVisibilityChanged && !AreVisibilityUpdateMessagesDisabled() &&
                GameCore::Context::Globals::GetLocalObserver() == eLoopPlayerID) {
                const auto eRevealedState = kVisibility.GetRevealedState(iPlotIndex);
                PropagateVisibilityChanges(eLoopPlayerID, iPlotIndex, eRevealedState, VISIBILITY_MASK_UNITS,
                    !bOldRevealed, iSourceCenter, iSightRange, kOperator);
            }
            if (iNewCount == 0 && iChange == 0 && !bOldRevealed) {
                if (eLoopPlayerID == ePlayer)
                    SetGroupRevealed(EXPLICIT, eLoopPlayerID, iPlotIndex, true);
                SetGroupRevealed(COMBINED, eLoopPlayerID, iPlotIndex, true);
                const auto eRevealedState = kVisibility.GetRevealedState(iPlotIndex);
                if (!AreVisibilityUpdateMessagesDisabled() &&
                    GameCore::Context::Globals::GetLocalObserver() == eLoopPlayerID) {
                    PropagateVisibilityChanges(eLoopPlayerID, iPlotIndex, eRevealedState,
                        VISIBILITY_MASK_ALL, true, iSourceCenter, iSightRange, kOperator);
                }
                ViewPlotContents(eLoopPlayerID, iPlotIndex, -1, !bOldRevealed, eRevealedState, kOperator);
                eResult = VISIBILITY_CHANGE_TO_INVISIBLE;
            }
        }
        (void)bInformExplorationTracking;
    }
    return eResult;
}

// Linux XP2 RVA 0x2bc3790
void Manager::ViewPlotContents(GameCore::PlayerTypes eOwner, int iPlotIndex,
                               int iRevealedFromPlotIndex, bool bFirstRevealForOwner,
                               GameCore::RevealedState eRevealedState,
                               GameCore::Player::ComponentID kViewingObject) {
    auto & kPlayerVisibilityManager = GameCore::Context::Globals::EditPlayerVisibility();
    const auto * pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eOwner);
    const auto ePlotOwner = pkPlot->GetOwner();
    const GameCore::Unit::Instance * const pkViewingUnit =
        GameCore::Unit::CManager::GetUnit(kViewingObject);
    GameCore::Rules::Diplomacy::Get().ViewPlot(eOwner, pkPlot,
        iRevealedFromPlotIndex, bFirstRevealForOwner, eRevealedState, kViewingObject);
    if (eRevealedState == GameCore::RevealedState::REVEALED_VISIBLE) {
        const GameCore::Map::UnitContainer & kMapUnits = GameCore::Context::Globals::GetMap()->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
            const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                kMapUnits.GetUnitsByIndex(pkPlot->GetLocation(), iLayerIndex);
            GameCore::Map::ComponentIDFixedVector::const_iterator it;
            for (it = kPlotUnits.begin(); it != kPlotUnits.end(); ++it) {
                auto & kOwner = GameCore::Context::Globals::GetPlayer(it->GetOwner());
                if (kOwner.GetID() != eOwner) {
                    auto * pkUnit = kOwner.GetUnits().Find(it->GetID());
                    if (pkUnit) {
                        GameCore::Rules::Diplomacy::Get().ViewUnit(eOwner, pkUnit, pkPlot,
                            iRevealedFromPlotIndex, bFirstRevealForOwner, kViewingObject);
                        GameCore::Rules::Units::Get().ViewUnit(eOwner, pkUnit,
                            iRevealedFromPlotIndex, bFirstRevealForOwner);
                    }
                }
            }
        }
    }

    const auto eContinent = pkPlot->GetContinentType();
    if (eRevealedState == GameCore::RevealedState::REVEALED_VISIBLE &&
        eContinent != GameCore::ContinentTypes(-1) && !kPlayer.HasFoundContinent(eContinent)) {
        kPlayer.SetHasFoundContinent(eContinent, true);
        GameCore::Context::Globals::GetGame()->GetSignals().OnFindNewContinent.Dispatch(eOwner, eContinent);
        if (pkViewingUnit) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitFindNewContinent.Dispatch(
                pkViewingUnit, pkPlot->GetContinentType());
        }
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_DISCOVER_CONTINENT_MESSAGE");
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_DISCOVER_CONTINENT_SUMMARY");
        szSummary.PushArgument(GameCore::Definitions::GetContinentDefinitions()
            .At(static_cast<uint>(eContinent))->GetDescription());
        GameCore::Reporting::Notification::Send(eOwner,
            0x342afde6,
            pkPlot->GetLocation(), szMessage, szSummary);
    }

    if (pkPlot->IsGoodyNotify() && bFirstRevealForOwner &&
        eRevealedState != GameCore::RevealedState::NOT_REVEALED) {
        Localization::String szMessage = Localization::Lookup(
            "LOC_NOTIFICATION_DISCOVER_GOODY_HUT_MESSAGE");
        Localization::String szSummary = Localization::Lookup(
            "LOC_NOTIFICATION_DISCOVER_GOODY_HUT_SUMMARY");
        GameCore::Reporting::Notification::Send(eOwner,
            0xe5cc5a74,
            pkPlot->GetLocation(), szMessage, szSummary);
    }
    if (pkPlot->IsNaturalWonder() && bFirstRevealForOwner &&
        eRevealedState != GameCore::RevealedState::NOT_REVEALED) {
        if (!kPlayer.GetRevealedFeature(pkPlot->GetFeatureType())) {
            kPlayer.SetRevealedFeature(pkPlot->GetFeatureType(), true);
            GameCore::Context::Globals::GetGame()->GetSignals().OnFindWonder.Dispatch(
                eOwner, pkPlot->GetFeatureType(), pkPlot->GetLocation());
            if (pkViewingUnit) {
                GameCore::Context::Globals::GetGame()->GetSignals().OnUnitFindWonder.Dispatch(
                    pkViewingUnit, pkPlot->GetFeatureType(), pkPlot->GetLocation());
            }
            const auto & kFeatures = GameCore::Definitions::GetFeatureDefinitions();
            Localization::String szSummary;
            szSummary = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_NATURAL_WONDER_SUMMARY");
            szSummary.PushArgument(kFeatures.At(static_cast<uint>(pkPlot->GetFeatureType()))->GetName());
            Localization::String szMessage;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_NATURAL_WONDER_MESSAGE");
            GameCore::Reporting::Notification::Send(eOwner,
                0xb1c06f51,
                pkPlot->GetLocation(), szMessage, szSummary);
            if (kPlayer.GetReligion().GetNaturalWonderRelic() > 0) {
                auto * pkCapital = kPlayer.GetCities().GetCapitalCity();
                if (pkCapital) {
                    for (int i = 0; i < kPlayer.GetReligion().GetNaturalWonderRelic(); ++i)
                        kPlayer.EditReligion().CreateRelic(pkCapital->GetLocation(),
                            GameCore::RelicSource(0x28c7ddf5));
                }
            }
        }
    }

    if (!kPlayer.HasCircumnavigatedWorld() && bFirstRevealForOwner &&
        eRevealedState == GameCore::RevealedState::REVEALED_VISIBLE) {
        const Instance & kPlayerVis = GetVisibility(eOwner);
        bool bRevealedAllColumns = true;
        for (int iX = 0; iX < pkMap->GetGridWidth(); ++iX) {
            bool bRevealedThisColumn = false;
            for (int iY = 0; iY < pkMap->GetGridHeight(); ++iY) {
                if (kPlayerVis.IsRevealed(iX, iY)) {
                    bRevealedThisColumn = true;
                    break;
                }
            }
            if (!bRevealedThisColumn) {
                bRevealedAllColumns = false;
                break;
            }
        }
        if (bRevealedAllColumns) {
            kPlayer.SetHasCircumnavigatedWorld(true);
            GameCore::Context::Globals::GetGame()->GetSignals().OnWorldCircumnavigated.Dispatch(
                eOwner, pkPlot->GetLocation());
        }
    }
}

// Linux XP2 RVA 0x2bc1b20
static void PropagateVisibilityChanges(GameCore::PlayerTypes ePlayer, int iPlotIndex,
                                GameCore::RevealedState eVisState,
                                VisibilityMask eVisibilityMask, bool bFirstReveal,
                                int iSourceCenter, int iSightRange,
                                GameCore::Player::ComponentID kOperator) {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pRevealedPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    const GameCore::PlotCoord & kPlotLocation = pRevealedPlot->GetLocation();
    constexpr uint uiPlotEvent = 0x827289e6;
    GameCore::Reporting::Event::BeginBlock(uiPlotEvent);
    if (eVisibilityMask & VISIBILITY_MASK_PLOT) {
        GameCore::Reporting::Event::Send(uiPlotEvent,
            GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
            GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
            GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
            GameCore::Reporting::Value(0x38f292c8, iSightRange),
            GameCore::Reporting::Value(0x5b55a347, kOperator),
            GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(iPlotIndex)) {
            GameCore::Reporting::Event::Send(0x8cbda9f3,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xd6fcf3e4,
                    eVisState == GameCore::RevealedState::REVEALED_VISIBLE ? 2 : 0),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        }
    }
    if (eVisibilityMask & VISIBILITY_MASK_FEATURES) {
        if (pRevealedPlot->GetFeatureType() != GameCore::FeatureTypes(-1)) {
            GameCore::Reporting::Event::Send(0x878cd252,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
            if (eVisState != GameCore::RevealedState::NOT_REVEALED && bFirstReveal &&
                pRevealedPlot->IsNaturalWonder()) {
                GameCore::Player::Instance & kOwner =
                    GameCore::Context::Globals::GetPlayer(ePlayer);
                if (!kOwner.GetRevealedFeature(pRevealedPlot->GetFeatureType())) {
                    GameCore::Unit::Placement::CompleteMovement(kOperator);
                    GameCore::Reporting::Event::Send(
                        0x36c9b2b4,
                        GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                        GameCore::Reporting::Value(0xd6fcf3e4,
                            static_cast<int>(pRevealedPlot->GetFeatureType())),
                        GameCore::Reporting::Value(0xa1fbc372,
                            static_cast<int>(bFirstReveal)),
                        GameCore::Reporting::Value(0x5b55a347, kOperator),
                        GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
                }
            }
        }
    }
    if (eVisibilityMask & VISIBILITY_MASK_RESOURCES) {
        const auto eResource = GameCore::Context::Globals::GetPlayerVisibility().GetRevealedResourceType(
            ePlayer, iPlotIndex);
        if (eResource != GameCore::ResourceTypes(-1))
            GameCore::Reporting::Event::Send(0x9aea8529,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                GameCore::Reporting::Value(0x38f292c8, iSightRange),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
    }
    if (eVisibilityMask & VISIBILITY_MASK_IMPROVEMENTS) {
        if (pRevealedPlot->GetImprovementType() != GameCore::ImprovementTypes(-1))
            GameCore::Reporting::Event::Send(0xf391d7b3,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                GameCore::Reporting::Value(0x38f292c8, iSightRange),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        if (pRevealedPlot->GetRouteType() != GameCore::RouteTypes(-1))
            GameCore::Reporting::Event::Send(0x33d8725a,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                GameCore::Reporting::Value(0x38f292c8, iSightRange),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        const GameCore::Game::ParkData * pkPark =
            GameCore::Game::NationalParks::Get().GetAtLocation(kPlotLocation);
        if (pkPark)
            GameCore::Reporting::Event::Send(0xd5243371,
                GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                GameCore::Reporting::Value(0xf36f4928, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0x1c6a0a9e, pkPark->GetID()),
                GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                GameCore::Reporting::Value(0x38f292c8, iSightRange),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
    }
    if (eVisibilityMask & VISIBILITY_MASK_DISTRICTS) {
        if (pRevealedPlot->GetCityAttributes().GetDistrictType() !=
            GameCore::DistrictTypes(-1)) {
            const GameCore::Player::ComponentID kDistrict =
                GameCore::Context::Globals::GetMap()->GetCities().GetDistrict(kPlotLocation);
            GameCore::Reporting::Event::Send(0x28d6ebbe,
                GameCore::Reporting::Value(0xf343dc5a, kDistrict),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                GameCore::Reporting::Value(0x38f292c8, iSightRange),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        }
    }
    if (eVisibilityMask & VISIBILITY_MASK_BUILDINGS) {
        const GameCore::City::Instance * purchaseCity =
            GameCore::Context::Globals::GetMap()->GetCityPlots().GetPurchasedByCity(
                kPlotLocation);
        if (purchaseCity) {
            GameCore::City::BuildingTypeArray kBuildings;
            purchaseCity->GetBuildings().GetBuildingsAtLocation(iPlotIndex, kBuildings);
            for (uint iBuilding = 0;
                 iBuilding < purchaseCity->GetBuildings().GetNumBuildingsAtLocation(iPlotIndex);
                 ++iBuilding)
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(
                        0x037a1bee, static_cast<uint>(kBuildings.at(iBuilding))),
                    GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                    GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                    GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                    GameCore::Reporting::Value(0x38f292c8, iSightRange),
                    GameCore::Reporting::Value(0x5b55a347, kOperator),
                    GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
            GameCore::City::BuildingTypeArray kConstructions;
            const GameCore::City::BuildQueue & cityBuildQueue = purchaseCity->GetBuildQueue();
            cityBuildQueue.GetConstructionsAtLocation(iPlotIndex, kConstructions);
            for (uint iBuilding = 0; iBuilding < kConstructions.size(); ++iBuilding)
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(
                        0x037a1bee, static_cast<uint>(kConstructions.at(iBuilding))),
                    GameCore::Reporting::Value(0x8c468e3c, kPlotLocation),
                    GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                    GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                    GameCore::Reporting::Value(0x38f292c8, iSightRange),
                    GameCore::Reporting::Value(0x5b55a347, kOperator),
                    GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        }
    }
    if (eVisibilityMask & VISIBILITY_MASK_CITIES) {
        if (pRevealedPlot->IsCity()) {
            const GameCore::Player::ComponentID kCity =
                GameCore::Context::Globals::GetMap()->GetCities().GetCity(kPlotLocation);
            GameCore::Reporting::Event::Send(0x1d355e83,
                GameCore::Reporting::Value(0x23739f42, kCity),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(eVisState)),
                GameCore::Reporting::Value(0x5b55a347, kOperator),
                GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
        }
    }
    if (eVisibilityMask & VISIBILITY_MASK_UNITS) {
        const GameCore::Map::Player::Visibility::Instance & playerVisibility =
            GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
        const GameCore::Map::UnitContainer & kMapUnits =
            GameCore::Context::Globals::GetMap()->GetUnits();
        for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
            GameCore::Map::ComponentIDFixedVector vecUnits =
                kMapUnits.GetUnits(kPlotLocation.x, kPlotLocation.y, kMapUnits.GetLayerIndexID(iLayerIndex));
            for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = vecUnits.begin();
                 itr != vecUnits.end(); ++itr) {
                const GameCore::Unit::Instance * pUnit =
                    GameCore::Unit::CManager::GetUnit(itr);
                if (pUnit)
                    GameCore::Reporting::Event::Send(
                        0xc1300ee7,
                        GameCore::Reporting::Value(0xf0548bb7, *itr),
                        GameCore::Reporting::Value(0xd6fcf3e4,
                            static_cast<int>(playerVisibility.GetRevealedState(pUnit))),
                        GameCore::Reporting::Value(0xa1fbc372, iSourceCenter),
                        GameCore::Reporting::Value(0x38f292c8, iSightRange),
                        GameCore::Reporting::Value(0x5b55a347, kOperator),
                        GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)));
            }
        }
    }
    GameCore::Reporting::Event::EndBlock(uiPlotEvent);
}

// Linux XP2 RVA 0x2bc1180
void Manager::InitializeCachedValues() {
    m_pkNoVisibility.reset(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Visibility_Manager.cpp"),
        227, 0x33, 0) Instance());
    m_pkNoVisibility->Initialize(this, GameCore::PlayerTypes::NO_PLAYER,
        m_uiGridWidth, m_uiGridHeight, m_bWrapX, m_bWrapY);
    m_pkAllVisibility.reset(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Visibility_Manager.cpp"),
        231, 0x33, 0) Instance());
    m_pkAllVisibility->Initialize(this, GameCore::PlayerTypes::OBSERVER_ID,
        m_uiGridWidth, m_uiGridHeight, m_bWrapX, m_bWrapY);
    for (uint group = 0; group < 2; ++group) {
        if (group == 0) {
            m_pkAllVisibility->AddLayer(static_cast<VisibilityGroup>(group), 0xf7a356cf).Clear(-1);
            m_pkAllVisibility->AddLayer(static_cast<VisibilityGroup>(group), 0xd180288f).Clear(-1);
            m_pkAllVisibility->AddLayer(static_cast<VisibilityGroup>(group), 0xa8a6f95c).Clear(-1);
        }
        m_pkAllVisibility->AddLayer(static_cast<VisibilityGroup>(group), m_aHiddenTypeToLayerID[0]);
        for (uint i = 0; i < (m_uiGridWidth * m_uiGridHeight); ++i) {
            m_pkAllVisibility->SetGroupRevealed(static_cast<VisibilityGroup>(group), i, true);
            m_pkAllVisibility->SetGroupVisibilityCount(static_cast<VisibilityGroup>(group), i, 1);
        }
    }
    m_iRevealedImprovementTypeLayerIndex = m_pkAllVisibility->GetLayerIDIndex(0xf7a356cf);
    m_iRevealedResourceTypeLayerIndex = m_pkAllVisibility->GetLayerIDIndex(0xd180288f);
    m_iRevealedRouteTypeLayerIndex = m_pkAllVisibility->GetLayerIDIndex(0xa8a6f95c);
}

// Linux XP2 RVA 0x2bc1570
void Manager::Initialize(uint uiGridWidth, uint uiGridHeight, bool bWrapX, bool bWrapY) {
    m_bDisabledVisibilityUpdateMessages = false;
    m_uiGridWidth = uiGridWidth;
    m_uiGridHeight = uiGridHeight;
    m_bWrapX = bWrapX;
    m_bWrapY = bWrapY;
    {
        String::Buffer<256, String::ASCII> szLayerName;
        szLayerName.Format("%s%d", "VISIBILITY_LAYER_STEALTH", 1);
        m_aHiddenTypeToLayerID[0] = GameCore::Utilities::MakeHash(szLayerName.c_str());
    }
    m_bIsInitialized = true;
    const auto & playerIDs = GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs();
    auto it = playerIDs.begin();
    const auto itEnd = playerIDs.end();
    for (; it != itEnd; ++it)
        InitializePlayer(*it);
    InitializeCachedValues();
}

// Linux XP2 RVA 0x2bc1650
void Manager::InitializePlayer(GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return;
    auto & playerManager = GameCore::Player::Manager::Get();
    m_pPlayerToIndex = playerManager.GetPlayerToIndex();
    const int iIndex = m_pPlayerToIndex[static_cast<int>(ePlayer)];
    if (iIndex < 0) return;
    const std::size_t index = static_cast<std::size_t>(iIndex);
    if (index >= m_aAllocatedPlayerVisibility.size())
        m_aAllocatedPlayerVisibility.resize(index + 1);
    auto * instance = m_aAllocatedPlayerVisibility[index].get();
    if (!instance) {
        instance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Player_Visibility_Manager.cpp"),
            170, 0x33, 0) Instance();
        m_aAllocatedPlayerVisibility[index].reset(instance);
    }
    if (instance->Initialize(this, ePlayer, m_uiGridWidth, m_uiGridHeight, m_bWrapX, m_bWrapY)) {
        for (uint group = 0; group < 2; ++group) {
            if (group == 0) {
                instance->AddLayer(static_cast<VisibilityGroup>(group), 0xf7a356cf).Clear(-1);
                instance->AddLayer(static_cast<VisibilityGroup>(group), 0xd180288f).Clear(-1);
                instance->AddLayer(static_cast<VisibilityGroup>(group), 0xa8a6f95c).Clear(-1);
            }
            instance->AddLayer(static_cast<VisibilityGroup>(group), m_aHiddenTypeToLayerID[0]);
        }
    }
    m_uiPlayerCount = static_cast<uint>(playerManager.GetWasEverAliveIDs().size());
}

// Linux XP2 RVA 0x2bc1ab0
void Manager::RefreshVisibility(GameCore::PlayerTypes ePlayer, int iPlotIndex,
                                GameCore::RevealedState eVisState,
                                const VisibilityMask eVisibilityMask) {
    if (AreVisibilityUpdateMessagesDisabled() ||
        ePlayer != GameCore::Context::Globals::GetLocalObserver()) return;
    PropagateVisibilityChanges(ePlayer, iPlotIndex, eVisState, eVisibilityMask,
                               false, -1, 1, GameCore::Player::ComponentID());
}

// Linux XP2 RVA 0x2bc50b0
void Manager::ChangeRadiusVisibilityCount(GameCore::PlayerTypes ePlayer, int iCenterIndex,
                                          int iRadius, int iVisibilityChange) {
    if (iRadius < 0) return;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    const auto * pkCenter = pkMap->GetPlot(iCenterIndex);
    if (!pkCenter) return;
    pkMap->IterateNeighbors(pkCenter, static_cast<uint>(iRadius),
        // Linux XP2 RVA 0x2bc5330
        [this, ePlayer, iVisibilityChange](const GameCore::Map::Plot::Instance * pkPlot) {
            if (!pkPlot) return;
            ChangeVisibilityCount(ePlayer, pkPlot->GetIndex(), iVisibilityChange,
                GameCore::HiddenVisibilityTypes(-1), false, false, -1, 1,
                GameCore::Player::ComponentID());
        });
}

// Linux XP2 RVA 0x2bc5170
void Manager::RevealAllPlots(GameCore::PlayerTypes ePlayer) {
    const GameCore::Map::IInstance * pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return;
    const int iNumPlots = pkMap->GetPlotCount();
    for (int i = 0; i < iNumPlots; ++i) {
        pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(i);
        if (!pkPlot) continue;
        ChangeVisibilityCount(ePlayer, pkPlot->GetIndex(), 0,
            GameCore::HiddenVisibilityTypes(-1), false, false, -1, 1,
            GameCore::Player::ComponentID());
    }
}

// Linux XP2 RVA 0x2bc4950
bool Manager::AddOutgoingVisibilityBlocker(GameCore::PlayerTypes eFromPlayer,
                                           GameCore::PlayerTypes eToPlayer) {
    if (!IsValid(eToPlayer) || !IsValid(eFromPlayer)) return false;
    Instance & kFromVisibility = EditVisibility(eFromPlayer);
    Instance & kToVisibility = EditVisibility(eToPlayer);
    if (!kFromVisibility.AddOutgoingVisibilityBlocker(eToPlayer) ||
        !kFromVisibility.HasOutgoingVisibilityTo(eToPlayer)) return false;
    const GameCore::Player::ComponentID kNoOperator;
    const auto & kMap = GameCore::Map::GetInstance();
    const int iPlotCount = kMap.GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const int iFromCount = kFromVisibility.GetGroupVisibilityCount(EXPLICIT, iPlotIndex);
        int iCurrentCount = kToVisibility.GetGroupVisibilityCount(COMBINED, iPlotIndex);
        const bool bOldVisible = iCurrentCount > 0;
        if (iFromCount > 0) {
            iCurrentCount -= iFromCount;
            if (iCurrentCount < 0) iCurrentCount = 0;
            kToVisibility.SetGroupVisibilityCount(COMBINED, iPlotIndex, iCurrentCount);
        }
        if (bOldVisible != (iCurrentCount > 0) &&
            !AreVisibilityUpdateMessagesDisabled() &&
            eToPlayer == GameCore::Context::Globals::GetLocalObserver())
            PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                kToVisibility.GetRevealedState(iPlotIndex), VISIBILITY_MASK_ALL,
                false, -1, 0, kNoOperator);
    }
    return false;
}

// Linux XP2 RVA 0x2bc4ae0
bool Manager::RemoveOutgoingVisibilityBlocker(GameCore::PlayerTypes eFromPlayer,
                                              GameCore::PlayerTypes eToPlayer) {
    if (!IsValid(eToPlayer) || !IsValid(eFromPlayer)) return false;
    Instance & kToVisibility = EditVisibility(eToPlayer);
    Instance & kFromVisibility = EditVisibility(eFromPlayer);
    if (!kFromVisibility.RemoveOutgoingVisibilityBlocker(eToPlayer) ||
        !kFromVisibility.HasOutgoingVisibilityTo(eToPlayer)) return false;
    const GameCore::Player::ComponentID kNoOperator;
    const auto & kMap = GameCore::Map::GetInstance();
    const int iPlotCount = kMap.GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        bool bRevealedChanged = false;
        const bool bOldRevealed =
            kToVisibility.GetRevealedState(iPlotIndex) != GameCore::RevealedState::NOT_REVEALED;
        if (!bOldRevealed) {
            const auto eFromRevealed = kFromVisibility.GetRevealedState(iPlotIndex);
            if (eFromRevealed != GameCore::RevealedState::NOT_REVEALED) {
                kToVisibility.SetGroupRevealed(COMBINED, iPlotIndex, true);
                bRevealedChanged = true;
            }
        }
        const int iFromCount = kFromVisibility.GetGroupVisibilityCount(EXPLICIT, iPlotIndex);
        int iCurrentCount = kToVisibility.GetGroupVisibilityCount(COMBINED, iPlotIndex);
        const bool bOldVisible = iCurrentCount > 0;
        if (iFromCount > 0) {
            iCurrentCount += iFromCount;
            kToVisibility.SetGroupVisibilityCount(COMBINED, iPlotIndex, iCurrentCount);
        }
        if (bRevealedChanged) {
            auto * plot = GameCore::Map::EditInstance().EditPlotUnchecked(iPlotIndex);
            GameCore::Context::Globals::EditMap()->GetResourceBuilder().UpdateRevealedAt(plot, eToPlayer);
        }
        if ((iCurrentCount > 0) != bOldVisible) {
            if (!AreVisibilityUpdateMessagesDisabled() &&
                GameCore::Context::Globals::GetLocalObserver() == eToPlayer) {
                PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                    GameCore::RevealedState::REVEALED_VISIBLE, VISIBILITY_MASK_ALL,
                    !bOldRevealed, -1, 0, kNoOperator);
            }
            ViewPlotContents(eToPlayer, iPlotIndex, -1, !bOldRevealed,
                GameCore::RevealedState::REVEALED_VISIBLE, kNoOperator);
        } else if (!bRevealedChanged || bOldRevealed || iCurrentCount != 0) continue;
        const auto eRevealedState = kToVisibility.GetRevealedState(iPlotIndex);
        if (!AreVisibilityUpdateMessagesDisabled() &&
            GameCore::Context::Globals::GetLocalObserver() == eToPlayer) {
            PropagateVisibilityChanges(eToPlayer, iPlotIndex,
                eRevealedState, VISIBILITY_MASK_ALL, false, -1, 0, kNoOperator);
        }
        ViewPlotContents(eToPlayer, iPlotIndex, -1, !bOldRevealed, eRevealedState, kNoOperator);

    }
    return false;
}

// Linux XP2 RVA 0x2bc4f20
bool Manager::IsVisibleToPlayerOfCivLevel(int iPlotIndex,
                                          GameCore::CivilizationLevelTypes eLevel) const {
    for (auto * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        bool bLevelOkay = true;
        if (eLevel == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE &&
            pkPlayer->GetLevel() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE) {
            bLevelOkay = false;
        } else if (eLevel == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV &&
                   (pkPlayer->GetLevel() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE ||
                    pkPlayer->GetLevel() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE)) {
            bLevelOkay = false;
        }
        if (bLevelOkay && GetVisibility(pkPlayer->GetID()).GetVisibilityCount(iPlotIndex) > 0)
            return true;
    }
    return false;
}

Manager::~Manager() = default;
}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc1060
bool Manager::InitializeIndex(int iPlayerIndex, GameCore::PlayerTypes ePlayer) {
    if (!m_bIsInitialized) return false;
    if (iPlayerIndex >= 0) {
        const std::size_t index = static_cast<std::size_t>(iPlayerIndex);
        if (index >= m_aAllocatedPlayerVisibility.size())
            m_aAllocatedPlayerVisibility.resize(index + 1);
        auto * instance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Player_Visibility_Manager.cpp"),
            211, 0x33, 0) Instance();
        m_aAllocatedPlayerVisibility[index].reset(instance);
        return instance->Initialize(this, ePlayer, m_uiGridWidth, m_uiGridHeight, m_bWrapX, m_bWrapY);
    }
    return false;
}

} // namespace GameCore::Map::Player::Visibility

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc1170
GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditVisibilityByIndex(uint uiIndex) {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2bc13d0
void GameCore::Map::Player::Visibility::Manager::Validate() {
}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc48b0
const SharedVisibilityPlayerCount & Manager::GetOutgoingVisibilityBlockers(PlayerTypes ePlayer) {
    static const SharedVisibilityPlayerCount ms_kEmpty;
    return IsValid(ePlayer) ? GetVisibility(ePlayer).GetOutgoingVisibilityBlockers() : ms_kEmpty;
}

} // namespace GameCore::Map::Player::Visibility
