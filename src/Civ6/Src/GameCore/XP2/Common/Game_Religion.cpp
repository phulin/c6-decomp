#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include <algorithm>

namespace GameCore {

// XP2 instantiates std::remove<Enum*, int> for these scoped IDs. The
// comparisons at 0x2a186b0, 0x2a18760 and 0x2a18870 compare signed IDs.
static constexpr bool operator==(BeliefTypes id, int value) { return static_cast<int>(id) == value; }
static constexpr bool operator==(BuildingTypes id, int value) { return static_cast<int>(id) == value; }
static constexpr bool operator==(UnitTypes id, int value) { return static_cast<int>(id) == value; }

} // namespace GameCore

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2a15560
OStream& operator<<(OStream& stream, const GameCore::Game::ReligionData& value) {
    stream << CurrentVersion;
    stream << value.m_eReligion;
    stream << value.m_eFounder;
    stream << value.m_iTurnFounded;
    stream << value.m_kHolyCityCoord;
    stream << value.m_szCustomName;
    stream << value.m_Beliefs;
    stream << value.m_BuildingsEnabled;
    stream << value.m_UnitsEnabled;
    stream << value.m_iAnyoneCondemnsFavor;
    stream << value.m_bCondemnProhibited;
    stream << value.m_bAutoSpreadsToNewCities;
    stream << value.m_bAwardsEnvoy;
    stream << value.m_iAwardsEnvoyReligiousPressure;
    return stream;
}

// Linux XP2 RVA 0x2a17670
// Linux XP2 RVA 0x2a176c0
// Linux XP2 RVA 0x2a17710
template<class Container>
void RemoveNullTypes(Container& values) {
    values.erase(std::remove(values.begin(), values.end(), -1), values.end());
}

// Linux XP2 RVA 0x2a15630
IStream& operator>>(IStream& stream, GameCore::Game::ReligionData& value) {
    int version;
    stream >> version;
    stream >> value.m_eReligion;
    stream >> value.m_eFounder;
    stream >> value.m_iTurnFounded;
    stream >> value.m_kHolyCityCoord;
    stream >> value.m_szCustomName;
    stream >> value.m_Beliefs;
    stream >> value.m_BuildingsEnabled;
    RemoveNullTypes(value.m_Beliefs);
    RemoveNullTypes(value.m_BuildingsEnabled);
    if (version >= 2) {
        stream >> value.m_UnitsEnabled;
        RemoveNullTypes(value.m_UnitsEnabled);
    }
    ReadVersioned(stream, value.m_iAnyoneCondemnsFavor, version, 6, 0);
    ReadVersioned(stream, value.m_bCondemnProhibited, version, 7, false);
    ReadVersioned(stream, value.m_bAutoSpreadsToNewCities, version, 3, false);
    ReadVersioned(stream, value.m_bAwardsEnvoy, version, 4, false);
    ReadVersioned(stream, value.m_iAwardsEnvoyReligiousPressure, version, 5, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a157c0
OStream& operator<<(OStream& stream, const GameCore::Game::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_nextPantheonFounder;
    stream << value.m_iMinimumFaithForNextPantheon;
    stream << value.m_kReligions;
    return stream;
}

// Linux XP2 RVA 0x2a15820
IStream& operator>>(IStream& stream, GameCore::Game::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_nextPantheonFounder;
    stream >> value.m_iMinimumFaithForNextPantheon;
    stream >> value.m_kReligions;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15870
ReligionData::ReligionData() : m_eReligion(static_cast<ReligionTypes>(-1)), m_eFounder(PlayerTypes::NO_PLAYER), m_iTurnFounded(-1),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {}

// Linux XP2 RVA 0x2a159f0
String::Basic ReligionData::GetName() const {
    String::Basic name("No Religion");
    if (m_eReligion != ReligionTypes::NO_RELIGION &&
        static_cast<int>(m_eReligion) < static_cast<int>(Definitions::GetReligionDefinitions().GetCount())) {
        const auto& religion = Definitions::GetReligionDefinitions().At(static_cast<uint>(m_eReligion));
        if (religion->IsRequiresCustomName())
            name = m_szCustomName;
        else
            name = religion->GetName();
    }
    return name;
}

// Linux XP2 RVA 0x2a15b00
AutoVariableString ReligionData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eReligion = %i, m_eFounder = %i, m_iTurnFounded = %i, m_szCustomName = %s, m_iAnyoneCondemnsFavor = %i, m_bCondemnProhibited = %i, m_bAutoSpreadsToNewCities = %i, m_bAwardsEnvoy = %i, m_iAwardsEnvoyReligiousPressure = %i, m_Beliefs = {",
        m_eReligion, m_eFounder, m_iTurnFounded, m_szCustomName.c_str(), m_iAnyoneCondemnsFavor,
        m_bCondemnProhibited, m_bAutoSpreadsToNewCities, m_bAwardsEnvoy,
        m_iAwardsEnvoyReligiousPressure);
    for (auto it = m_Beliefs.begin(); it != m_Beliefs.end(); ++it) {
        if (it != m_Beliefs.begin()) text += ", ";
        text.append_sprintf("%i", *it);
    }
    text += "}";
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a17540
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ReligionData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.parts/BeliefClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"

#include <algorithm>

namespace GameCore::AI {
extern AiEvent AI_EVENT_FOUNDED_RELIGION;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15ff0
void Religion::Reset() {
    m_kReligions.edit().clear();
    m_iMinimumFaithForNextPantheon = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->RELIGION_PANTHEON_MIN_FAITH());
    m_nextPantheonFounder = -1;
}

// Linux XP2 RVA 0x2a16060
void Religion::Uninitialize() {
    m_kReligions.edit().clear();
    m_nextPantheonFounder = -1;
    m_iMinimumFaithForNextPantheon = 0x7fffffff;
}

// Linux XP2 RVA 0x2a16e70
bool Religion::HasBeenFounded(ReligionTypes type) const {
    auto religion = m_kReligions.get().begin();
    while (religion != m_kReligions.get().end()) {
        if (religion->m_eReligion == type) return true;
        ++religion;
    }
    return false;
}

uint Religion::ms_uiComponentIndex = ~0u;
uint Religion::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a15cf0
Religion * Religion::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Religion.cpp"),
        216, 51, 0) Religion();
}

// Linux XP2 RVA 0x2a15d60
Religion::Religion()
    : m_syncArchive(*this, AutoVariableString("Game::Religion"), AutoVariable::GetSyncManager()),
      m_kReligions(AutoVariableString("m_kReligions"), m_syncArchive),
      m_iMinimumFaithForNextPantheon(AutoVariableString("m_iMinimumFaithForNextPantheon"), m_syncArchive, 0x7fffffff, false),
      m_nextPantheonFounder(AutoVariableString("m_nextPantheonFounder"), m_syncArchive, -1, false) {
    Player::ComponentID componentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_RELIGION);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2a15fa0
void Religion::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Religion::Reset();
    const char * header = "Game Turn, Player, Action, Belief, City";
    Context::Globals::GetLogging()->SetLogFileName(0xe0537466u, L"Game_Religion.csv", 0, header);
    Context::Globals::GetLogging()->SetTypeEnabled(0xe0537466u, true);
}

// Linux XP2 RVA 0x2a16230
void Religion::FoundPantheon(PlayerTypes ePlayer, BeliefTypes eBelief) {
    const auto beliefIndex = Types::GetIndex(eBelief);
    if (ePlayer == PlayerTypes(-1) || beliefIndex == BeliefTypes(-1) ||
        IsInSomePantheon(static_cast<BeliefTypes>(beliefIndex))) return;

    auto & player = Context::Globals::EditPlayer(ePlayer);
    if (player.GetReligion().GetPantheon() != BeliefTypes(-1)) return;

    const auto belief = static_cast<BeliefTypes>(beliefIndex);
    player.EditReligion().SetPantheon(belief);
    auto * game = Context::Globals::GetGame();
    game->GetSignals().OnBeliefAddedToPantheon.Dispatch(ePlayer, ReligionTypes(0), belief);

    player.EditReligion().ChangeFaithBalance(-GetMinimumFaithNextPantheon());

    auto * signals = &game->GetSignals();
    auto & cities = player.EditCities();
    auto city = decltype(cities.Begin())();
    city = cities.Begin();
    while (city != cities.End()) {
        signals->OnCityChangesPantheon.Dispatch(&*city, BeliefTypes(-1), belief);
        city++;
    }

    Reporting::Event::Send(0x565abe26u, static_cast<int>(ePlayer), static_cast<int>(belief));
    game->GetSignals().OnPantheonFounded.Dispatch(ePlayer, belief);
    if (auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u)) {
        if (log->IsEnabled()) {
            const auto * definition = Definitions::GetBeliefDefinitions().At(static_cast<std::uint32_t>(beliefIndex));
            if (definition) {
                log->Message("%d, %d, Found Pantheon, %s, N/A",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), ePlayer,
                    definition->GetBeliefType());
            }
        }
    }
    UpdatePlayerCities(ePlayer);
}

// Linux XP2 RVA 0x2a16480
bool Religion::IsInSomePantheon(BeliefTypes eBelief) const {
    for (auto* player : Player::Manager::GetInstance().GetWasEverAlive()) {
        const BeliefTypes pantheon = player->GetReligion().GetPantheon();
        if (pantheon != BeliefTypes(-1) && pantheon == eBelief) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a164f0
void Religion::UpdatePlayerCities(PlayerTypes ePlayer) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u);
    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto city = player.GetCities().Begin();
    while (city != player.GetCities().End()) {
        Reporting::Event::Send(0x51c84cbau,
            city.operator->()->GetComponentID(), 0);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, Adopt Pantheon, N/A, %s",
                Context::Globals::GetGame()->GetCurrentGameTurn(), ePlayer,
                city.operator->()->GetName());
        }
        ++city;
    }
}

// Linux XP2 RVA 0x2a16650
void Religion::FoundReligion(PlayerTypes ePlayer, ReligionTypes eReligion, const char * szCustomName) {
    eReligion = Types::GetIndex(eReligion);
    if (ePlayer == PlayerTypes(-1) || eReligion == ReligionTypes(-1)) return;

    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto * game = Context::Globals::GetGame();
    if (player.GetReligion().HasCreatedReligion()) return;

    const auto * holyCity = player.GetReligion().GetHolyCity();
    ReligionData data;
    data.m_eFounder = ePlayer;
    data.m_eReligion = eReligion;
    if (holyCity) data.m_kHolyCityCoord = holyCity->GetLocation();
    if (szCustomName) {
        String::Basic customName(szCustomName);
        data.SetCustomName(customName);
    }
    data.m_iTurnFounded = game->GetCurrentGameTurn();
    m_kReligions.edit().push_back(data);

    auto & cities = player.EditCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        if (city->GetReligion().HasHolySite())
            city->EditReligion().DoReligionFounded(eReligion);
    }

    Reporting::Event::Send(0x314df199u, static_cast<int>(ePlayer),
        static_cast<int>(eReligion));
    game->GetSignals().OnReligionFounded.Dispatch(ePlayer, eReligion);
    player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_FOUNDED_RELIGION, nullptr);
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u);
    if (log && log->IsEnabled()) {
        log->Message("%d, %d, Found Religion, %s, N/A",
            Context::Globals::GetGame()->GetCurrentGameTurn(), ePlayer,
            Definitions::GetReligionDefinitions().At(static_cast<uint>(eReligion))->GetReligionType());
    }
}

// Linux XP2 RVA 0x2a16910
void Religion::AddBelief(PlayerTypes ePlayer, BeliefTypes eBelief) {
    const auto beliefIndex = Types::GetIndex(eBelief);
    if (beliefIndex == BeliefTypes(-1)) return;
    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto * religion = GetReligionCreatedByPlayer(ePlayer);
    if (!religion || religion->HasBelief(static_cast<BeliefTypes>(beliefIndex))) return;

    religion->m_Beliefs.push_back(beliefIndex);
    auto * game = Context::Globals::GetGame();
    game->GetSignals().OnBeliefAddedToReligion.Dispatch(ePlayer, religion->m_eReligion, beliefIndex);
    Reporting::Event::Send(0x486d648eu, static_cast<int>(ePlayer),
        static_cast<int>(beliefIndex));
    if (auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u)) {
        if (log->IsEnabled()) {
            log->Message("%d, %d, Add belief to %s, %s, N/A",
                Context::Globals::GetGame()->GetCurrentGameTurn(), ePlayer, religion->GetName().c_str(),
                Definitions::GetBeliefDefinitions().At(static_cast<uint>(beliefIndex))->GetBeliefType());
        }
    }
    UpdateCitiesInReligion(religion->m_eReligion);
    player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_FOUNDED_RELIGION, nullptr);
}

// Linux XP2 RVA 0x2a16ab0
ReligionData * Religion::GetReligionCreatedByPlayer(PlayerTypes ePlayer) {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto & religion = m_kReligions.edit().at(i);
        if (religion.m_eFounder == ePlayer) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16b20
void Religion::UpdateCitiesInReligion(ReligionTypes eReligion) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u);
    const auto & players = Player::Manager::GetInstance().GetAlive();
    for (auto * currentPlayer : players) {
        auto city = currentPlayer->GetCities().Begin();
        while (city != currentPlayer->GetCities().End()) {
            Reporting::Event::Send(0x51c84cbau,
                city.operator->()->GetComponentID(), static_cast<int>(eReligion));
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, Adopt Religion, N/A, %s",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), currentPlayer->GetID(),
                    city.operator->()->GetName());
            }
            ++city;
        }
    }
}

// Linux XP2 RVA 0x2a16cc0
void Religion::AddBuilding(ReligionTypes eReligion, BuildingTypes eBuilding) {
    if (auto * religion = GetReligion(eReligion)) religion->m_BuildingsEnabled.push_back(eBuilding);
}

// Linux XP2 RVA 0x2a16d60
void Religion::AddUnit(ReligionTypes eReligion, UnitTypes eUnit) {
    if (auto * religion = GetReligion(eReligion)) religion->m_UnitsEnabled.push_back(eUnit);
}

// Linux XP2 RVA 0x2a16ed0
bool Religion::HasBeliefEachType(ReligionTypes, PlayerTypes ePlayer) const {
    const auto & classes = Definitions::GetBeliefClassDefinitions();
    const int earned = Context::Globals::GetPlayer(ePlayer).GetReligion().GetNumBeliefsEarned();
    return earned + 1 >= static_cast<int>(classes.GetCount());
}

// Linux XP2 RVA 0x2a16f10
bool Religion::IsInSomeReligion(BeliefTypes eBelief) const {
    for (auto it = m_kReligions.get().begin(); it != m_kReligions.get().end(); ++it) {
        if (std::find(it->m_Beliefs.begin(), it->m_Beliefs.end(), eBelief) != it->m_Beliefs.end())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16fa0
bool Religion::IsNewTypeForReligion(BeliefTypes eBelief, ReligionTypes eReligion) const {
    const auto * belief = Definitions::GetBeliefDefinitions().At(static_cast<std::uint32_t>(eBelief));
    if (!belief) return false;
    return !HasBeliefOfClass(belief->GetBeliefClassTypeHash(), eReligion);
}

// Linux XP2 RVA 0x2a16fe0
bool Religion::HasBeliefOfClass(unsigned int uiClassHash, ReligionTypes eReligion) const {
    const auto & definitions = Definitions::GetBeliefDefinitions();
    for (auto it = m_kReligions.get().begin(); it != m_kReligions.get().end(); ++it) {
        if (it->m_eReligion != eReligion) {
            continue;
        }
        for (const auto belief : it->m_Beliefs) {
            const auto * beliefReference = definitions.At(static_cast<std::uint32_t>(belief));
            if (beliefReference && beliefReference->GetBeliefClassTypeHash() == uiClassHash) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a171f0
bool Religion::IsEnabledByThisReligion(ReligionTypes eReligion, BuildingTypes eBuilding) const {
    for (auto it = m_kReligions.get().begin(); it != m_kReligions.get().end(); ++it) {
        if (it->m_eReligion == eReligion &&
            std::find(it->m_BuildingsEnabled.begin(), it->m_BuildingsEnabled.end(), eBuilding) !=
                it->m_BuildingsEnabled.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a17290
bool Religion::IsEnabledByThisReligion(ReligionTypes eReligion, UnitTypes eUnit) const {
    for (auto it = m_kReligions.get().begin(); it != m_kReligions.get().end(); ++it) {
        if (it->m_eReligion == eReligion &&
            std::find(it->m_UnitsEnabled.begin(), it->m_UnitsEnabled.end(), eUnit) !=
                it->m_UnitsEnabled.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a17330
void Religion::UpdateNextReligionForCities() {
    const auto & players = Player::Manager::GetInstance().EditAlive();
    for (auto * player : players) {
        auto & cities = player->EditCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            city.operator->()->EditReligion().RecomputeNextReligion();
        }
    }
}

// Linux XP2 RVA 0x2a173f0
void Religion::MarkNearbyCitiesDirty(PlotCoord kLocation) {
    const int distance = Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_CITY_DISTANCE();
    const auto & map = Map::Get();
    const auto & players = Player::Manager::GetInstance().EditAlive();
    for (auto * player : players) {
        auto & cities = player->EditCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            if (map.GetPlotDistance(kLocation, city.operator->()->GetLocation()) < distance + distance)
                city.operator->()->EditReligion().SetNextReligionDirty();
        }
    }
}

// Linux XP2 RVA 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    const auto& classes = GameCore::Definitions::GetBeliefClassDefinitions();
    const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(std::uint32_t(eBelief));
    if (!belief) return false;
    return GetNumBeliefsOfClass(belief->GetBeliefClassTypeHash(), eReligion) >= classes.At(belief->GetBeliefClassTypeReference()->GetCollectionIndex())->GetMaxInReligion() && true;
}

// Linux XP2 RVA 0x2a15c30
const GameCore::Game::Religion & Religion::Get() {
    return *static_cast<const Religion*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c50
GameCore::Game::Religion & Religion::Edit() {
    return *static_cast<Religion*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c70
void Religion::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a16cf0
GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.edit().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16e00
const GameCore::Game::ReligionData * Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eFounder == ePlayer) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16d90
const GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a160c0
void Religion::DoTurn() {
    const int previous = m_nextPantheonFounder.get();
    m_nextPantheonFounder = -1;
    FixedPoint best(0);
    const auto& players = Player::Manager::GetInstance().GetAliveMajors();
    const auto end = players.end();
    auto player = players.begin();
    while (player != end) {
        const auto& religion = (*player)->GetReligion();
        if (religion.HasCreatedPantheon() || static_cast<int>((*player)->GetID()) == previous) {
            ++player;
            continue;
        }
        const auto faith = religion.GetFaithBalance();
        if (m_nextPantheonFounder == -1 || faith > best) {
            m_nextPantheonFounder = static_cast<int>((*player)->GetID());
            best = faith;
        }
        ++player;
    }
    if (m_nextPantheonFounder == -1 && previous != -1 &&
        !Context::Globals::GetPlayer(static_cast<PlayerTypes>(previous)).GetReligion().HasCreatedPantheon())
        m_nextPantheonFounder = previous;
}

// Linux XP2 RVA 0x2a17120
int Religion::GetNumBeliefsOfClass(unsigned hash, ReligionTypes type) const {
    int count = 0;
    const auto& definitions = Definitions::GetBeliefDefinitions();
    auto row = m_kReligions.get().begin();
    while (row != m_kReligions.get().end()) {
        if (row->m_eReligion == type) {
            for (auto index : row->m_Beliefs) {
                const auto* belief = definitions.At(static_cast<unsigned>(index));
                if (belief && belief->GetBeliefClassTypeHash() == hash) ++count;
            }
        }
        ++row;
    }
    return count;
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {
Religion::~Religion() = default;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15a90
void ReligionData::SetCustomName(String::Basic szName) {
    m_szCustomName = szName;
}

// Linux XP2 RVA 0x2a15aa0
int ReligionData::HasBelief(GameCore::BeliefTypes eBelief) const {
    const auto index = Types::GetIndex(eBelief);
    for (auto belief : m_Beliefs)
        if (belief == index) return 1;
    return 0;
}

} // namespace GameCore::Game
