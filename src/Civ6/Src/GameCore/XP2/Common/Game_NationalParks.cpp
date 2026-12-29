#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2a048f0
OStream& operator<<(OStream& stream, const GameCore::Game::ParkData& value) {
    stream << CurrentVersion;
    stream << value.m_eFounder;
    stream << value.m_iTurnFounded;
    stream << value.m_aPlotIndices;
    stream << value.m_szName;
    return stream;
}

// Linux XP2 RVA 0x2a04950
IStream& operator>>(IStream& stream, GameCore::Game::ParkData& value) {
    int version;
    stream >> version;
    stream >> value.m_eFounder;
    stream >> value.m_iTurnFounded;
    stream >> value.m_aPlotIndices;
    stream >> value.m_szName;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a049b0
OStream& operator<<(OStream& stream, const GameCore::Game::NationalParks& value) {
    stream << CurrentVersion;
    stream << value.m_kParks;
    return stream;
}

// Linux XP2 RVA 0x2a049f0
IStream& operator>>(IStream& stream, GameCore::Game::NationalParks& value) {
    int version;
    stream >> version;
    stream >> value.m_kParks;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04b60
NationalParkID ParkData::GetID() const {
    const unsigned int plotCount = m_aPlotIndices.size();
    const PlayerTypes founder = m_eFounder;
    unsigned int plotID = 0;
    if (plotCount != 0)
        plotID = static_cast<unsigned int>(m_aPlotIndices[0]);
    return NationalParkID(founder, plotID);
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a07440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ParkData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/NationalParks.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include <EASTL/sort.h>

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04e30
void NationalParks::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a04e50
void NationalParks::Uninitialize() {
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a04e70
void NationalParks::Reset() {
    m_kParks.edit().clear();
}

// Linux XP2 RVA 0x2a06410
bool NationalParks::IsNationalPark(PlotCoord location) const {
    return FindPark(location) != nullptr;
}

// Linux XP2 RVA 0x2a06670
const ParkData* NationalParks::FindPark(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const int index = Context::Globals::GetMap()->GetPlotIndex(location);
    if (index < 0) return nullptr;
    for (const auto& park : m_kParks.get()) {
        const auto& plots = park.m_aPlotIndices;
        if (eastl::find(plots.begin(), plots.end(), index) != plots.end()) return &park;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a067f0
const ParkData* NationalParks::GetAtLocation(PlotCoord location) const {
    return FindPark(location);
}

uint NationalParks::ms_uiComponentIndex = ~0u;
uint NationalParks::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a04bb0
const GameCore::Game::NationalParks & NationalParks::Get() {
    return *static_cast<const NationalParks*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bd0
GameCore::Game::NationalParks & NationalParks::Edit() {
    return *static_cast<NationalParks*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bf0
void NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a04c70
NationalParks * NationalParks::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_NationalParks.cpp"),
        132, 51, 0) NationalParks();
}

// Linux XP2 RVA 0x2a04ce0
NationalParks::NationalParks()
    : m_syncArchive(*this, AutoVariableString("Game::NationalParks"), AutoVariable::GetSyncManager()),
      m_kParks(AutoVariableString("m_kParks"), m_syncArchive) {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_NATIONALPARKS).GetBits());
}

// Linux XP2 RVA 0x2a04ea0
void NationalParks::DesignatePark(PlayerTypes ePlayer, PlotCoord kBaseTile) {
    Map::Instance * pkMap = Context::Globals::EditMap();
    const Map::Plot::Instance * pkPlot = pkMap->GetPlot(kBaseTile);
    if (pkPlot) {
        const Map::Plot::Instance * nwPlot =
            pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(5));
        if (nwPlot) {
            const Map::Plot::Instance * nePlot =
                pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(0));
            if (nePlot) {
                const Map::Plot::Instance * topPlot =
                    pkMap->GetAdjacentPlot(nwPlot->GetLocation(), static_cast<DirectionTypes>(0));
                if (topPlot) {
                    ParkData kPark;
                    kPark.m_eFounder = ePlayer;
                    kPark.m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();

                    FeatureTypes eNaturalWonder = FeatureTypes::NO_FEATURE;
                    if (pkPlot->IsNaturalWonder()) eNaturalWonder = pkPlot->GetFeatureType();
                    if (nwPlot->IsNaturalWonder()) eNaturalWonder = nwPlot->GetFeatureType();
                    if (nePlot->IsNaturalWonder()) eNaturalWonder = nePlot->GetFeatureType();
                    if (topPlot->IsNaturalWonder()) eNaturalWonder = topPlot->GetFeatureType();

                    String::Basic tempName;
                    if (eNaturalWonder != FeatureTypes::NO_FEATURE) {
                        const Definition::FeatureReference feature =
                            Definitions::GetFeatureDefinitions().At(static_cast<uint>(eNaturalWonder));
                        tempName = feature->GetName();
                    } else {
                        tempName = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity())->GetName();
                    }

                    Localization::String locString = Localization::Lookup("LOC_NATIONAL_PARK_NAME");
                    locString << tempName.c_str();
                    kPark.m_szName = locString.toUTF8();

                    kPark.m_aPlotIndices.clear();
                    kPark.m_aPlotIndices.push_back(pkPlot->GetIndex());
                    kPark.m_aPlotIndices.push_back(nwPlot->GetIndex());
                    kPark.m_aPlotIndices.push_back(nePlot->GetIndex());
                    kPark.m_aPlotIndices.push_back(topPlot->GetIndex());
                    m_kParks.edit().push_back(kPark);

                    Context::Globals::GetGame()->GetSignals().OnNationalParkConstructed.Dispatch(ePlayer, kBaseTile);
                    RestoreVisualState(&m_kParks.get().back());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2a051f0
bool NationalParks::RestoreVisualState(const ParkData * pkPark) {
    if (!pkPark || pkPark->m_aPlotIndices.size() == 0) return true;
    const PlotCoord kBaseTile = Map::GetInstance().GetPlotXY(pkPark->m_aPlotIndices[0]);
    if (kBaseTile.IsValid()) {
        const Map::Player::Visibility::Manager & kVisManager = Map::GetInstance().GetPlayerVisibility();
        if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            Reporting::Event::Send(0xbe698d56,
                Reporting::Value(0x8c468e3c, kBaseTile),
                Reporting::Value(0xf06a2af2, static_cast<int>(pkPark->m_eFounder)),
                Reporting::Value(0x1c6a0a9e, pkPark->GetID()));
            RestoreVisibility(pkPark);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a05350
void NationalParks::RemoveParks(City::Instance * pkCity) {
    Map::Instance * pkMap = Context::Globals::EditMap();
    for (ParkData & kPark : m_kParks.edit()) {
        int iFirstPlot = kPark.m_aPlotIndices[0];
        const Map::Plot::Instance * pkPlot = pkMap->GetPlot(iFirstPlot);
        if (pkPlot->GetCityAttributes().GetOwningCity() == pkCity->GetComponentID()) {
            Reporting::Event::Send(0x83aca6da,
                Reporting::Value(0x8c468e3c, pkPlot->GetLocation()),
                Reporting::Value(0xf06a2af2, static_cast<int>(pkCity->GetOwner())),
                Reporting::Value(0x1c6a0a9e, kPark.GetID()));
        }
    }

    ParkList kTempParks = m_kParks.edit();
    ParkList kRemovedParks;
    m_kParks.edit().clear();
    for (ParkData & kPark : kTempParks) {
        int iFirstPlot = kPark.m_aPlotIndices[0];
        const Map::Plot::Instance * pkPlot = pkMap->GetPlot(iFirstPlot);
        if (pkPlot->GetCityAttributes().GetOwningCity() == pkCity->GetComponentID())
            kRemovedParks.push_back(kPark);
        else
            m_kParks.edit().push_back(kPark);
    }

    for (ParkData & kPark : kRemovedParks) {
        int iFirstPlot = kPark.m_aPlotIndices[0];
        const Map::Plot::Instance * pkPlot = pkMap->GetPlot(iFirstPlot);
        PlayerTypes eOwner = pkPlot->GetOwner();
        PlotCoord kLocation = pkPlot->GetLocation();
        Reporting::Event::Send(0x6359a82c,
            Reporting::Value(0x8c468e3c, kLocation),
            Reporting::Value(0xf06a2af2, static_cast<int>(eOwner)),
            Reporting::Value(0x1c6a0a9e, kPark.GetID()));
        Context::Globals::GetGame()->GetSignals().OnNationalParkDestroyed.Dispatch(eOwner, kLocation);
    }
}

// Linux XP2 RVA 0x2a057e0
void NationalParks::RemovePark(int iPlot) {
    bool bFound = false;
    for (ParkData & kPark : m_kParks.edit()) {
        for (int pkPlotIndex : kPark.m_aPlotIndices) {
            if (pkPlotIndex == iPlot) {
                const Map::Plot::Instance * pPlot = Context::Globals::EditMap()->GetPlot(iPlot);
                Reporting::Event::Send(0x83aca6da,
                    Reporting::Value(0x8c468e3c, pPlot->GetLocation()),
                    Reporting::Value(0xf06a2af2, static_cast<int>(pPlot->GetOwner())),
                    Reporting::Value(0x1c6a0a9e, kPark.GetID()));
                bFound = true;
            }
        }
    }
    if (!bFound) {
        return;
    }

    ParkList kTempParks = m_kParks.edit();
    ParkList kRemovedParks;
    m_kParks.edit().clear();
    for (ParkData & kPark : kTempParks) {
        bool bInPlotList = false;
        for (int iPlotIndex : kPark.m_aPlotIndices) {
            if (iPlotIndex == iPlot) {
                kRemovedParks.push_back(kPark);
                bInPlotList = true;
                break;
            }
        }
        if (!bInPlotList)
            m_kParks.edit().push_back(kPark);
    }

    for (ParkData & kPark : kRemovedParks) {
        int iFirstPlot = kPark.m_aPlotIndices[0];
        const Map::Plot::Instance * pkPlot = Context::Globals::EditMap()->GetPlot(iFirstPlot);
        PlayerTypes eOwner = pkPlot->GetOwner();
        PlotCoord kLocation = pkPlot->GetLocation();
        Reporting::Event::Send(0x6359a82c,
            Reporting::Value(0x8c468e3c, kLocation),
            Reporting::Value(0xf06a2af2, static_cast<int>(eOwner)),
            Reporting::Value(0x1c6a0a9e, kPark.GetID()));
        Context::Globals::GetGame()->GetSignals().OnNationalParkDestroyed.Dispatch(eOwner, kLocation);
    }
}

// Linux XP2 RVA 0x2a05c20
NationalParks::PlotArray NationalParks::GetPossibleParks(PlayerTypes ePlayer) const {
    struct PotentialPark {
        int iPlotIndex;
        int iAppeal;
    };

    Map::Instance * pkMap = Context::Globals::EditMap();
    eastl::vector<int> aReturnValue;
    eastl::vector<PotentialPark> aResults;
    for (int iIndex = 0; iIndex < pkMap->GetPlotCount(); ++iIndex) {
        const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(iIndex);
        if (!pkPlot || !IsValidParkTile(pkPlot, ePlayer)) continue;

        const Map::Plot::Instance * nwPlot =
            pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(5));
        const Map::Plot::Instance * nePlot =
            pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(0));
        const Map::Plot::Instance * topPlot =
            nwPlot ? pkMap->GetAdjacentPlot(nwPlot->GetLocation(), static_cast<DirectionTypes>(0)) : nullptr;
        if (IsValidParkTile(nwPlot, ePlayer) && IsValidParkTile(nePlot, ePlayer) ||
            !IsValidParkTile(topPlot, ePlayer)) {
            uint baseTileCity = pkPlot->GetCityAttributes().GetOwningCity().GetID();
            uint nwTileCity = nwPlot->GetCityAttributes().GetOwningCity().GetID();
            uint neTileCity = nePlot->GetCityAttributes().GetOwningCity().GetID();
            uint topTileCity = topPlot->GetCityAttributes().GetOwningCity().GetID();
            if (baseTileCity != nwTileCity || baseTileCity != neTileCity || baseTileCity != topTileCity)
                continue;
            if (!HasPassableTile(pkPlot->GetIndex())) continue;

            PotentialPark kPark;
            kPark.iPlotIndex = iIndex;
            kPark.iAppeal = pkPlot->GetAppeal() + nwPlot->GetAppeal() +
                nePlot->GetAppeal() + topPlot->GetAppeal();
            aResults.push_back(kPark);
        }
    }

    eastl::sort(aResults.begin(), aResults.end(),
        [](const PotentialPark & kLeft, const PotentialPark & kRight) {
            return kLeft.iAppeal > kRight.iAppeal;
        });

    for (PotentialPark & kPossiblePark : aResults) {
        bool bOverlap = false;
        for (int & iFinalParkIndex : aReturnValue) {
    auto&& r_ = pkMap->GetPlot(iFinalParkIndex);
            if (pkMap->GetPlot(kPossiblePark.iPlotIndex)->GetX() == r_->GetX()) {
                int iYdiff = pkMap->GetPlot(kPossiblePark.iPlotIndex)->GetY() - r_->GetY();
                if (iYdiff == -2 || iYdiff == 2) bOverlap = true;
            }
            if (!bOverlap && pkMap->GetPlotDistance(kPossiblePark.iPlotIndex, iFinalParkIndex) < 2)
                bOverlap = true;
        }
        if (!bOverlap) aReturnValue.push_back(kPossiblePark.iPlotIndex);
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2a06030
bool NationalParks::IsValidParkTile(const Map::Plot::Instance * pkPlot, PlayerTypes ePlayer) const {
    if (!pkPlot) return false;
    if (pkPlot->GetOwner() != ePlayer ||
        pkPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT ||
        pkPlot->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT) return false;
    if (!pkPlot->IsMountain() && !pkPlot->IsNaturalWonder() && pkPlot->GetAppeal() < 2) return false;
    return !IsNationalPark(pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2a060d0
bool NationalParks::HasPassableTile(int iBasePlotIndex) const {
    Map::Instance * pkMap = Context::Globals::EditMap();
    const Map::Plot::Instance * pkPlot = pkMap->GetPlot(iBasePlotIndex);
    if (!pkPlot) return false;
    const Map::Plot::Instance * nwPlot =
        pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(5));
    if (!nwPlot) return false;
    const Map::Plot::Instance * nePlot =
        pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(0));
    if (!nePlot) return false;
    const Map::Plot::Instance * topPlot =
        pkMap->GetAdjacentPlot(nwPlot->GetLocation(), static_cast<DirectionTypes>(0));
    if (!topPlot) return false;
    if (!pkPlot->IsImpassable()) return true;
    if (!nwPlot->IsImpassable()) return true;
    if (!nePlot->IsImpassable()) return true;
    return !topPlot->IsImpassable();
}

// Linux XP2 RVA 0x2a06230
NationalParks::PlotArray NationalParks::GetPossibleParkTiles(PlayerTypes ePlayer) const {
    PlotArray aReturnValue;
    Map::Instance * pkMap = Context::Globals::EditMap();
    PlotArray aPossibleParks = GetPossibleParks(ePlayer);
    for (const int & iParkIndex : aPossibleParks) {
        if (!pkMap->GetPlot(iParkIndex)) continue;
        const Map::Plot::Instance * nwPlot =
            pkMap->GetAdjacentPlot(pkMap->GetPlot(iParkIndex)->GetLocation(), static_cast<DirectionTypes>(5));
        const Map::Plot::Instance * nePlot =
            pkMap->GetAdjacentPlot(pkMap->GetPlot(iParkIndex)->GetLocation(), static_cast<DirectionTypes>(0));
        if (!nwPlot || !nePlot) continue;
        const Map::Plot::Instance * topPlot =
            pkMap->GetAdjacentPlot(nwPlot->GetLocation(), static_cast<DirectionTypes>(0));
        if (!topPlot) continue;
        aReturnValue.push_back(pkMap->GetPlot(iParkIndex)->GetIndex());
        aReturnValue.push_back(nwPlot->GetIndex());
        aReturnValue.push_back(nePlot->GetIndex());
        aReturnValue.push_back(topPlot->GetIndex());
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2a06440
const Map::Plot::Instance * NationalParks::GetAssociatedBaseTile(
    const Map::Plot::Instance * pkPlot, PlayerTypes ePlayer) const {
    Map::Instance * pkMap = Context::Globals::EditMap();
    PlotArray aPossibleTiles = GetPossibleParkTiles(ePlayer);
    if (eastl::find(aPossibleTiles.begin(), aPossibleTiles.end(), pkPlot->GetIndex()) == aPossibleTiles.end())
        return nullptr;

    PlotArray aPossibleParks = GetPossibleParks(ePlayer);
    for (int iBaseIndex : aPossibleParks) {
        if (iBaseIndex == pkPlot->GetIndex()) return pkPlot;
        if (pkMap->GetPlotDistance(pkPlot->GetIndex(), iBaseIndex) == 1) {
            const Map::Plot::Instance * pkAdjacent =
                pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(2));
            if (pkAdjacent && pkAdjacent->GetIndex() == iBaseIndex) return pkMap->GetPlot(iBaseIndex);
            pkAdjacent = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(3));
            if (pkAdjacent && pkAdjacent->GetIndex() == iBaseIndex) return pkMap->GetPlot(iBaseIndex);
        }
        if (pkPlot->GetX() == pkMap->GetPlot(iBaseIndex)->GetX() &&
            pkPlot->GetY() == pkMap->GetPlot(iBaseIndex)->GetY() + 2)
            return pkMap->GetPlot(iBaseIndex);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a06730
const ParkData * NationalParks::FindParkID(NationalParkID kID) const {
    if (!kID.IsValid()) return nullptr;
    for (const ParkData & kPark : m_kParks.get()) {
        if (kPark.GetID() == kID) return &kPark;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a067b0
uint NationalParks::GetCount() const {
    return static_cast<uint>(m_kParks.get().size());
}

// Linux XP2 RVA 0x2a067c0
const ParkData * NationalParks::GetAtIndex(uint uiIndex) const {
    return uiIndex < m_kParks.get().size() ? &m_kParks.get()[uiIndex] : nullptr;
}

// Linux XP2 RVA 0x2a06820
Localization::String NationalParks::GetNationalParkName(PlotCoord kLocation) const {
    const ParkData * pkPark = FindPark(kLocation);
    if (pkPark) return Localization::String(pkPark->m_szName.c_str());
    return Localization::String("");
}

// Linux XP2 RVA 0x2a06880
int NationalParks::GetParkTourismForCity(const City::Instance * pkCity) const {
    int iReturnValue = 0;
    for (const ParkData & kPark : m_kParks.get()) {
        const Map::Plot::Instance * pkPlot =
            Context::Globals::GetMap()->GetPlot(kPark.m_aPlotIndices[0]);
        if (pkPlot->GetCityAttributes().GetOwningCity().GetOwner() == pkCity->GetOwner() &&
            pkPlot->GetCityAttributes().GetOwningCity().GetID() == pkCity->GetID())
            iReturnValue += GetTourismFromPark(kPark);
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a06990
int NationalParks::GetTourismFromPark(const ParkData & kPark) const {
    int iReturnValue = 0;
    for (const int & iPlotIndex : kPark.m_aPlotIndices) {
        const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
        if (pkPlot) iReturnValue += pkPlot->GetAppeal();
    }
    if (kPark.m_eFounder != PlayerTypes::NO_PLAYER && iReturnValue > 0)
        iReturnValue *= Context::Globals::GetPlayer(kPark.m_eFounder)
            .GetCulture().GetTourismNationalParksModifier().AsInt();
    return iReturnValue;
}

// Linux XP2 RVA 0x2a06a30
void NationalParks::RecordTourismFromParks(PlayerTypes ePlayer) {
    Player::Culture & kPlayerCulture = Context::Globals::EditPlayer(ePlayer).EditCulture();
    for (const ParkData & kPark : m_kParks.get()) {
        const Map::Plot::Instance * pkPlot =
            Context::Globals::GetMap()->GetPlot(kPark.m_aPlotIndices[0]);
        if (pkPlot && pkPlot->GetCityAttributes().GetOwningCity().GetOwner() == ePlayer)
            kPlayerCulture.AddTourismAtPlot(kPark.m_aPlotIndices[0], GetTourismFromPark(kPark));
    }
}

// Linux XP2 RVA 0x2a06b10
void NationalParks::ComputeParkAmenitiesForPlayer(PlayerTypes ePlayer) {
    Player::Cities & kPlayerCities = Context::Globals::GetPlayer(ePlayer).EditCities();
    for (RecycledIDContainer<City::Instance, 8, 16>::iterator city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
        city.operator->()->EditGrowth().ChangeAmenitiesFromNationalParks(
            -city.operator->()->GetGrowth().GetAmenitiesFromNationalParks());
    }

    for (const ParkData & kPark : m_kParks.get()) {
        const int iPlot0Index = kPark.m_aPlotIndices[0];
        const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot0Index);
        if (!pkPlot || pkPlot->GetCityAttributes().GetPlayer() != ePlayer) continue;
        City::Instance * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!pkCity) continue;
        pkCity->EditGrowth().ChangeAmenitiesFromNationalParks(
            Context::Globals::GetParameters()->NATIONAL_PARK_AMENITIES_OWNING_CITY());
        ApplyNationalParkAmenityToNearbyCities(ePlayer, pkPlot, pkCity);
    }
}

// Linux XP2 RVA 0x2a06cc0
void NationalParks::ApplyNationalParkAmenityToNearbyCities(
    PlayerTypes ePlayer, const Map::Plot::Instance * parkPlot, const City::Instance * parkCity) {
    const Map::Instance * pkMap = Context::Globals::GetMap();
    Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    int iNumCities = Context::Globals::GetParameters()->NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES();
    eastl::vector<Player::ComponentID> aClosestCities;
    for (RecycledIDContainer<City::Instance, 8, 16>::const_iterator city = kPlayer.GetCities().Begin(); city != kPlayer.GetCities().End(); ++city) {
        if (city->GetID() != parkCity->GetID()) {
            aClosestCities.push_back(city->GetComponentID());
        }
    }
    eastl::sort(aClosestCities.begin(), aClosestCities.end(),
        [pkMap, parkPlot](const Player::ComponentID & kLeft, const Player::ComponentID & kRight) {
            int aDist;
            {
                const Map::Instance & leftMap = *pkMap;
                const PlotCoord kLeftParkLocation = parkPlot->GetLocation();
                const City::Instance * pkLeftCity = City::CManager::GetCity(kLeft);
                aDist = leftMap.GetPlotDistance(kLeftParkLocation, pkLeftCity->GetLocation());
            }
            int bDist;
            {
                const Map::Instance & rightMap = *pkMap;
                const PlotCoord kRightParkLocation = parkPlot->GetLocation();
                const City::Instance * pkRightCity = City::CManager::GetCity(kRight);
                bDist = rightMap.GetPlotDistance(kRightParkLocation, pkRightCity->GetLocation());
            }
            return aDist < bDist;
        });

    int iNumAwarded = 0;
    for (Player::ComponentID & kCityID : aClosestCities) {
        City::Instance * pkCity = City::CManager::EditCity(kCityID);
        if (pkCity) {
            pkCity->EditGrowth().ChangeAmenitiesFromNationalParks(1);
            ++iNumAwarded;
            if (iNumAwarded >= iNumCities) break;
        }
    }
}

// Linux XP2 RVA 0x2a06e60
bool NationalParks::RestoreVisibility(const ParkData * pkPark) {
    if (pkPark) {
        const Map::Player::Visibility::Manager & kVisManager = Map::GetInstance().GetPlayerVisibility();
        if (kVisManager.AreVisibilityUpdateMessagesDisabled()) return true;

        const PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
        const Map::Player::Visibility::Instance & kPlayerVis = kVisManager.GetVisibility(ePlayer);
        for (int plotIndex : pkPark->m_aPlotIndices) {
            const PlotCoord kLocation = Map::GetInstance().GetPlotXY(plotIndex);
            Reporting::Event::Send(0xd5243371,
                Reporting::Value(0xf36f4928, static_cast<int>(kPlayerVis.GetRevealedState(kLocation))),
                Reporting::Value(0x8c468e3c, kLocation),
                Reporting::Value(0x1c6a0a9e, pkPark->GetID()));
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x2a07090
int NationalParks::GetTourismFromParkAt(int plotIndex) const {
    const Map::Plot::Instance * pkPlot = Context::Globals::EditMap()->GetPlot(plotIndex);
    int iReturnValue = pkPlot->GetAppeal();

    const Map::Plot::Instance * nwPlot =
        Context::Globals::EditMap()->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(5));
    if (nwPlot) iReturnValue += nwPlot->GetAppeal();
    const Map::Plot::Instance * nePlot =
        Context::Globals::EditMap()->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<DirectionTypes>(0));
    if (nePlot) iReturnValue += nePlot->GetAppeal();
    if (nwPlot) {
        const Map::Plot::Instance * topPlot =
            Context::Globals::EditMap()->GetAdjacentPlot(nwPlot->GetLocation(), static_cast<DirectionTypes>(0));
        if (topPlot) iReturnValue += topPlot->GetAppeal();
    }

    if (pkPlot->GetOwner() != PlayerTypes::NO_PLAYER) {
        Player::Instance & kPlayer = Context::Globals::GetPlayer(pkPlot->GetOwner());
        const City::Instance * city = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city && city->GetCulture().GetNationalParkTourismModifier() > 0) {
            const int iModifier = 100 + city->GetCulture().GetNationalParkTourismModifier();
            iReturnValue = iReturnValue * iModifier / 100;
        }
        const Player::Culture & kPlayerCulture =
            Context::Globals::GetPlayer(pkPlot->GetOwner()).GetCulture();
        FixedPointT<8u> xReturn = FixedPointT<8u>(iReturnValue) *
            kPlayerCulture.GetTourismNationalParksModifier();
        iReturnValue = xReturn.AsInt();
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a07260
void NationalParks::GetCitiesToReceiveExtraAmeneties(
    PlayerTypes ePlayer, const Map::Plot::Instance * parkPlot, const City::Instance * parkCity,
    ::Types::Vector<City::Instance *, ::Types::LinearAlloc::Default<1, 0> > & cities) const {
    const Map::Instance * pkMap = Context::Globals::GetMap();
    Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    int iNumCities = Context::Globals::GetParameters()->NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES();
    cities.clear();
    cities.reserve(iNumCities);

    eastl::vector<Player::ComponentID> aClosestCities;
    for (RecycledIDContainer<City::Instance, 8, 16>::const_iterator city = kPlayer.GetCities().Begin(); city != kPlayer.GetCities().End(); ++city) {
        if (city->GetID() != parkCity->GetID()) {
            aClosestCities.push_back(city->GetComponentID());
        }
    }
    eastl::sort(aClosestCities.begin(), aClosestCities.end(),
        [pkMap, parkPlot](const Player::ComponentID & kLeft, const Player::ComponentID & kRight) {
            int aDist;
            {
                const Map::Instance & leftMap = *pkMap;
                const PlotCoord kLeftParkLocation = parkPlot->GetLocation();
                const City::Instance * pkLeftCity = City::CManager::GetCity(kLeft);
                aDist = leftMap.GetPlotDistance(kLeftParkLocation, pkLeftCity->GetLocation());
            }
            int bDist;
            {
                const Map::Instance & rightMap = *pkMap;
                const PlotCoord kRightParkLocation = parkPlot->GetLocation();
                const City::Instance * pkRightCity = City::CManager::GetCity(kRight);
                bDist = rightMap.GetPlotDistance(kRightParkLocation, pkRightCity->GetLocation());
            }
            return aDist < bDist;
        });

    int iNumAwarded = 0;
    for (Player::ComponentID & kCityID : aClosestCities) {
        City::Instance * pkCity = City::CManager::EditCity(kCityID);
        if (pkCity) {
            cities.push_back(pkCity);
            ++iNumAwarded;
            if (iNumAwarded >= iNumCities) break;
        }
    }
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a06ff0
bool GameCore::Game::NationalParks::RestoreVisualState(Component::VisualStateSequence sequence) {
    if (sequence == Component::VisualStateSequence::PrePlayer) {
        for (const auto& park : m_kParks.get())
            RestoreVisualState(&park);
    }
    return true;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04ae0
AutoVariableString ParkData::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x200);
    returnVal.sprintf("m_eFounder = %i, m_iTurnFounded = %i, m_szName = %s",
                      m_eFounder, m_iTurnFounded, m_szName.c_str());
    return returnVal;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a04e90
void GameCore::Game::NationalParks::DoTurn() {
}
