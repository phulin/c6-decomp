#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/NaturalWonderVolcano.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2dd1b80
IStream& operator>>(IStream& stream, GameCore::Map::Feature::FeatureYields& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    stream >> value.m_aExtraYields;
    return stream;
}

static const int Ice_CurrentVersion = 2;

// Linux XP2 RVA 0x2dd1bc0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Ice& value) {
    stream << Ice_CurrentVersion;
    stream << value.m_iPlotIndex;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eIceLossEvent), GameCore::Definitions::GetRandomEventDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2dd1c00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Ice& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    if (version == 1) {
        stream >> value.m_eIceLossEvent;
    } else {
        value.m_eIceLossEvent = static_cast<GameCore::RandomEventTypes>(
            ReadHashToIndex(stream, GameCore::Definitions::GetRandomEventDefinitions()));
    }
    return stream;
}

static const int Eruption_CurrentVersion = 7;

// Linux XP2 RVA 0x2dd1c60
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Eruption& value) {
    stream << Eruption_CurrentVersion;
    stream << value.m_iTurn;
    stream << value.m_iDuration;
    EnumToStream(stream, value.m_eSeverity);
    return stream;
}

// Linux XP2 RVA 0x2dd1cb0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Eruption& value) {
    int version;
    stream >> version;
    stream >> value.m_iTurn;
    ReadVersioned(stream, value.m_iDuration, version, 7, 0);
    EnumFromStream(stream, value.m_eSeverity);
    return stream;
}

static const int Volcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd1d20
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Volcano& value) {
    stream << Volcano_CurrentVersion;
    stream << value.m_eVolcano;
    stream << value.m_iPlotIndex;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTurnActive;
    stream << value.m_szCustomName;
    stream << value.m_aEruptions;
    stream << value.m_affectedPlots;
    stream << value.m_eruptionChanceBySeverity;
    stream << value.m_eruptionPeriodsBySeverity;
    return stream;
}

// Linux XP2 RVA 0x2dd1dc0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Volcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eVolcano;
    stream >> value.m_iPlotIndex;
    stream >> value.m_uiDiscoveringCivHash;
    stream >> value.m_iTurnActive;
    stream >> value.m_szCustomName;
    stream >> value.m_aEruptions;
    ReadVersioned(stream, value.m_affectedPlots, version, 3, value.m_affectedPlots);
    ReadVersioned(stream, value.m_eruptionChanceBySeverity, version, 3, value.m_eruptionChanceBySeverity);
    ReadVersioned(stream, value.m_eruptionPeriodsBySeverity, version, 3, value.m_eruptionPeriodsBySeverity);
    if (version < 3) value.StoreVolcanoData();
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2dd9a40
bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2150
int Volcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd2670
bool Volcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = event.m_iTurn + event.m_iDuration;
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dd1e90
void Volcano::StoreVolcanoData() {
    if (m_iPlotIndex == -1) return;

    const auto& map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(m_iPlotIndex);
    map->IterateNeighbors(plot, 1, [&affectedPlots = m_affectedPlots](const Map::Plot::Instance* neighbor) {
        affectedPlots.push_back(neighbor->GetIndex());
    });

    const auto& randomEvents = Game::RandomEvents::Get();
    const FixedPointT<8> expectedTurns(randomEvents.GetExpectedGameTurns());
    const auto realism = Context::Globals::GetConfiguration()->GetRealism();
    const auto& definitions = Definitions::GetRandomEventDefinitions();
    const auto end = definitions.end();
    auto it = definitions.begin();
    for (; end != it; ++it) {
        if (!*it || (*it)->GetEffectOperatorTypeHash() != 0x31fbdf53u) continue;
        const int severity = (*it)->GetSeverity();
        while (severity >= static_cast<int>(m_eruptionPeriodsBySeverity.size())) {
            m_eruptionPeriodsBySeverity.push_back(FixedPointT<8>(-1));
            m_eruptionChanceBySeverity.push_back(FixedPointT<8>(0));
        }
        const float frequency = randomEvents.GetFrequency(realism,
            static_cast<RandomEventTypes>((*it)->GetCollectionIndex()));
        if (!(frequency > 0.0f)) continue;
        m_eruptionPeriodsBySeverity[severity] = expectedTurns / FixedPointT<8>(frequency);
        m_eruptionChanceBySeverity[severity] = FixedPointT<8>(100) / m_eruptionPeriodsBySeverity[severity];
    }
}

// Linux XP2 RVA 0x2dd21a0
void Volcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, true),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

// Linux XP2 RVA 0x2dd2410
void Volcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;

    const Map::Instance& map = Map::GetInstance();
    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_iPlotIndex)),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_iPlotIndex))));

    for (int iPlotIndex : m_affectedPlots) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(iPlotIndex)),
            Reporting::Value(0x15808e44u, false),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(iPlotIndex))));
    }
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd8530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Volcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2dd9a80
bool GameCore::Map::Feature::NaturalWonderVolcano::IsNaturalWonder() const {
    return true;
}

// Linux XP2 RVA 0x2dd9a90
bool GameCore::Map::Feature::NaturalWonderVolcano::IsActive() const {
    return true;
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd26e0
int NaturalWonderVolcano::GetEruptions(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aEruptions)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd29e0
bool NaturalWonderVolcano::IsErupting(RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    if (!m_aEruptions.empty()) {
        const int turn = Game::GetInstance().GetCurrentGameTurn();
        const auto& event = m_aEruptions.back();
        const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
        if (end <= turn) return false;
        if (pSeverityOut) *pSeverityOut = event.m_eSeverity;
        if (piRemainingTurns) *piRemainingTurns = event.m_iTurn - turn + event.m_iDuration;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dd2730
void NaturalWonderVolcano::SetErupting(const Eruption& kEruption) {
    m_aEruptions.push_back(kEruption);
    if (Context::Globals::IsGenerating()) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, true),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

// Linux XP2 RVA 0x2dd2880
void NaturalWonderVolcano::DoTurn(int iCurrentTurn) {
    if (m_aEruptions.empty()) return;
    const auto& eruption = m_aEruptions.back();
    if (eruption.m_iTurn + eruption.m_iDuration != iCurrentTurn) return;
    const auto& map = Map::GetInstance();
    if (m_aPlotIndices.empty()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x280f6a6fu),
        Reporting::Value(0x8c468e3cu, map.GetPlotXY(m_aPlotIndices.front())),
        Reporting::Value(0x15808e44u, false),
        Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
            ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
            .GetRevealedState(m_aPlotIndices.front()))));
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd8580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::NaturalWonderVolcano & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"

#include <algorithm>

namespace GameCore {
extern int NUM_YIELD_TYPES;
}

namespace GameCore::Map::Feature {
const int Manager_CurrentVersion = 7;
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2("XP2_Map_Feature_Manager.cpp"),
        457, 0x33, 0) Manager(owner);
}

// Linux XP2 RVA 0x2dd2b10
void Manager::RegisterComponent(const char * pszComponentID,
                                GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2dd2c00
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Feature::Manager"),
                    AutoVariable::GetSyncManager()),
      m_aPlotExtraYields(AutoVariableString("m_aPlotExtraYields"), m_syncArchive),
      m_aVolcanoes(AutoVariableString("m_aVolcanoes"), m_syncArchive),
      m_aNaturalWonderVolcanoes(AutoVariableString("m_aNaturalWonderVolcanoes"), m_syncArchive),
      m_aVolcanoPlots(AutoVariableString("m_aVolcanoPlots"), m_syncArchive),
      m_aIcePlots(AutoVariableString("m_aIcePlots"), m_syncArchive),
      NW_VOLCANO_FLAG(0x80000000u),
      m_mVolcanoes(eastl::allocator("EASTL map")) {}

// Linux XP2 RVA 0x2dd2ec0
void Manager::Reset() {
    const int iPlotCount = GameCore::Map::GetInstance().GetPlotCount();
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> zeroYields;
    zeroYields.Initialize(0);
    m_aPlotExtraYields.edit().Initialize(iPlotCount, zeroYields);

    eastl::vector<int, eastl::allocator> emptyList;
    m_aVolcanoPlots.edit().Initialize(iPlotCount, emptyList);
    m_aVolcanoes.edit().clear();
    m_aNaturalWonderVolcanoes.edit().clear();
    m_aIcePlots.edit().clear();
    m_mVolcanoes.clear();
}

// Linux XP2 RVA 0x2dd2fd0
bool Manager::Read(Serialization::IStream & loadFrom, uint) {
    int iVersion;
    loadFrom >> iVersion;
    if (iVersion < 4) {
        const int iPlotCount = GameCore::Map::GetInstance().GetPlotCount();
        GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<
            GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> zeroYields;
        zeroYields.Initialize(0);
        m_aPlotExtraYields.edit().Initialize(iPlotCount, zeroYields);
        eastl::vector<int, eastl::allocator> emptyList;
        m_aVolcanoPlots.edit().Initialize(iPlotCount, emptyList);

        eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator> tempList;
        loadFrom >> tempList;
        for (const auto & featureYield : tempList) {
            auto & plotYieldList = m_aPlotExtraYields.edit()[featureYield.m_iPlotIndex];
            for (const auto & extraYield : featureYield.m_aExtraYields)
                plotYieldList[static_cast<int>(extraYield.m_eYield)] += extraYield.m_iAmount;
        }
    }
    Serialization::ReadVersioned(loadFrom, m_aPlotExtraYields, iVersion, 4, m_aPlotExtraYields);
    loadFrom >> m_aVolcanoes;
    Serialization::ReadVersioned(loadFrom, m_aNaturalWonderVolcanoes, iVersion, 2,
                                 m_aNaturalWonderVolcanoes);
    Serialization::ReadVersioned(loadFrom, m_aVolcanoPlots, iVersion, 5, m_aVolcanoPlots);
    Serialization::ReadVersioned(loadFrom, m_aIcePlots, iVersion, 6, m_aIcePlots);
    RebuildVolcanoMap();
    if (iVersion <= 6) {
        for (const auto & kPlot : m_aIcePlots.get()) {
            if (kPlot.m_eIceLossEvent == static_cast<RandomEventTypes>(-1)) continue;
            if (auto * pkPlot = GameCore::Map::EditInstance().EditPlot(kPlot.m_iPlotIndex))
                pkPlot->SetFeatureAsVolatile(true);
        }
    }
    CalculateSusceptibleTiles();
    return true;
}

// Linux XP2 RVA 0x2dd32b0
void Manager::RebuildVolcanoMap() {
    m_mVolcanoes.clear();
    uint uiIndex = 0;
    const auto & volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++uiIndex, ++it)
        m_mVolcanoes[(*it).m_iPlotIndex] = uiIndex;

    uint uiNaturalWonderIndex = 0;
    const auto & naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end();
         ++uiNaturalWonderIndex, ++it) {
        for (int iPlotIndex : (*it).m_aPlotIndices)
            m_mVolcanoes[iPlotIndex] = NW_VOLCANO_FLAG | uiNaturalWonderIndex;
    }
}

// Linux XP2 RVA 0x2dd33f0
void Manager::CalculateSusceptibleTiles() {
    m_VolcanoAdjacentTiles.clear();
    for (auto it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (!it->IsActive()) continue;
        const auto & plots = it->GetAffectedPlots();
        for (int iPlot : plots) m_VolcanoAdjacentTiles.push_back(iPlot);
    }
    for (auto it = m_aNaturalWonderVolcanoes.get().begin();
         it != m_aNaturalWonderVolcanoes.get().end(); ++it) {
        if (!it->IsActive()) continue;
        for (int iPlot : GetAffectedNaturalWonderPlots(it->m_eNaturalWonderVolcano))
            m_VolcanoAdjacentTiles.push_back(iPlot);
    }
}

// Linux XP2 RVA 0x2dd36f0
void Manager::AddPlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iAmount) {
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (iAmount > 0 && pkPlot) {
        if (GameCore::Context::Globals::GetLocalObserverVisibility().IsVisible(pkPlot->GetLocation())) {
            const GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * const pkCity =
                GameCore::City::CManager::GetCity(kPlotCity);
            Localization::String szString;
            switch (eYield) {
            case GameCore::YieldTypes::OLD_YIELD_FOOD:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_FOOD_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_PRODUCTION:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_PRODUCTION_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_GOLD:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_SCIENCE:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_SCIENCE_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_CULTURE:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_CULTURE_INCREASE_FLOATER"));
                break;
            case GameCore::YieldTypes::OLD_YIELD_FAITH:
                szString = static_cast<const Localization::String &>(
                    Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER"));
                break;
            default:
                break;
            }
            szString << iAmount;
            GameCore::Player::CityID kID;
            if (pkCity) kID = pkCity->GetComponentID();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(eYield)), kID,
                pkPlot->GetLocation(), szString);
        }
    }
    m_aPlotExtraYields.edit()[iPlotIndex][static_cast<int>(eYield)] += iAmount;
}

// Linux XP2 RVA 0x2dd39b0
int Manager::GetPlotYield(int iPlotIndex, GameCore::YieldTypes eYield) const {
    return m_aPlotExtraYields.get()[iPlotIndex][static_cast<int>(eYield)];
}

// Linux XP2 RVA 0x2dd39d0
void Manager::RemovePlotYield(int iPlotIndex, GameCore::YieldTypes eYield,
                              int iReductionAmount) {
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (iReductionAmount > 0 && pkPlot &&
        GameCore::Context::Globals::GetLocalObserverVisibility().IsVisible(pkPlot->GetLocation())) {
        const GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const pkCity = GameCore::City::CManager::GetCity(kPlotCity);
        Localization::String szString;
        switch (eYield) {
        case GameCore::YieldTypes::OLD_YIELD_FOOD:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_FOOD_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_PRODUCTION:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_PRODUCTION_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_GOLD:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_GOLD_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_SCIENCE:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_SCIENCE_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_CULTURE:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_CULTURE_DECREASE_FLOATER"));
            break;
        case GameCore::YieldTypes::OLD_YIELD_FAITH:
            szString = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_WORLD_FAITH_DECREASE_FLOATER"));
            break;
        default:
            break;
        }
        szString << iReductionAmount;
        GameCore::Player::CityID kID;
        if (pkCity) kID = pkCity->GetComponentID();
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(eYield)), kID,
            pkPlot->GetLocation(), szString);
    }
    m_aPlotExtraYields.edit()[iPlotIndex][static_cast<int>(eYield)] -= iReductionAmount;
}

// Linux XP2 RVA 0x2dd3c90
int Manager::ComputePlotYieldDrop(int iPlotIndex, GameCore::YieldTypes eYield,
                                  int iPercentChance) {
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (iPercentChance > 0 && pkPlot) {
        const int iExistingYield = m_aPlotExtraYields.get()[iPlotIndex][static_cast<int>(eYield)];
        if (iExistingYield > 0) {
            if (iPercentChance >= 101) iPercentChance = 100;
            const int iTotalChanceHundredths = iExistingYield * iPercentChance;
            const int iPossibleRemovalChance = iTotalChanceHundredths / 100;
            const int iRemainderChance =
                iTotalChanceHundredths - iPossibleRemovalChance * 100;
            const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(
                100, "Remove Fertility Chance");
            return iPossibleRemovalChance + (iRemainderChance > iDiceRoll);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2dd3d50
int Manager::DropAllYields(int iPlotIndex, int iPercentChance) {
    int iReturnValue = 0;
    for (int iI = 0; iI < GameCore::NUM_YIELD_TYPES; ++iI) {
        const int iDrop = ComputePlotYieldDrop(iPlotIndex,
            static_cast<GameCore::YieldTypes>(iI), iPercentChance);
        if (iDrop > 0) {
            RemovePlotYield(iPlotIndex, static_cast<GameCore::YieldTypes>(iI), iDrop);
            iReturnValue += iDrop;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2dd3dd0
void Manager::AddVolcano(int iPlotIndex) {
    Volcano newItem;
    newItem.m_iPlotIndex = iPlotIndex;
    newItem.m_uiDiscoveringCivHash = 0;
    newItem.m_iTurnActive = -1;
    newItem.m_eVolcano = static_cast<NamedVolcanoTypes>(-1);
    newItem.m_szCustomName = "";
    m_aVolcanoes.edit().push_back(newItem);
    m_mVolcanoes[iPlotIndex] = static_cast<uint>(m_aVolcanoes.get().size() - 1);
    m_aVolcanoes.edit().back().StoreVolcanoData();
}

// Linux XP2 RVA 0x2dd3f30
GameCore::NamedVolcanoTypes Manager::ChooseVolcanoName(
    GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedVolcanoTypes eReturnValue = static_cast<GameCore::NamedVolcanoTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1> aVolcanoCandidates;
    const auto & kVolcanoes = GameCore::Definitions::GetNamedVolcanoDefinitions();
    const auto & kVolcanoCivs = GameCore::Definitions::GetNamedVolcanoCivilizationDefinitions();
    for (const auto& kRecord : kVolcanoCivs) {
        const auto * civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
            kRecord->GetCivilizationType());
        if (!civilization || civilization->GetCivilizationTypeHash() !=
                static_cast<uint>(eDiscoveringCiv)) continue;
        if (!kRecord->GetNamedVolcanoReference()) continue;
        const GameCore::NamedVolcanoTypes eCandidate = static_cast<GameCore::NamedVolcanoTypes>(static_cast<int>(kRecord->GetNamedVolcanoReference()->GetCollectionIndex()));
        if (IsVolcanoInGame(eCandidate)) continue;
        aVolcanoCandidates.push_back(eCandidate, 1);
    }
    if (aVolcanoCandidates.size() == 0) {
        auto & playerManager = GameCore::Game::GetInstance().GetPlayerManager();
        const auto & wasEverAliveCivilizations = playerManager.GetWasEverAliveMajors();
        for (const auto& kRecord : kVolcanoes) {
            const GameCore::NamedVolcanoTypes eCandidate = static_cast<GameCore::NamedVolcanoTypes>(static_cast<int>(kRecord->GetCollectionIndex()));
            if (IsVolcanoInGame(eCandidate)) continue;
            bool bUsable = true;
            const auto & kCivs = kRecord->GetVolcanoCivilizations();
            for (const auto* kCiv : kCivs) {
                const auto * civDefinition = GameCore::Definitions::GetCivilizationDefinitions().Find(
                    kCiv->GetCivilizationType());
                if (civDefinition && civDefinition->GetCivilizationTypeHash() !=
                        static_cast<uint>(eDiscoveringCiv)) {
                    for (const auto& aliveCiv : wasEverAliveCivilizations) {
                        if (static_cast<uint>(aliveCiv->GetCivilizationType()) ==
                            civDefinition->GetCivilizationTypeHash()) {
                            bUsable = false;
                            break;
                        }
                    }
                }
                if (!bUsable) break;
            }
            if (bUsable) aVolcanoCandidates.push_back(eCandidate, 1);
        }
    }
    if (aVolcanoCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aVolcanoCandidates.ChooseAtRandom(&fcn, "Random Volcano");
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2dd4200
void Manager::SetVolcanoActive(bool bMustBeNamed) {
    const int iGameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const int iTotalVolcanoes = GetNumNormalVolcanoes(bMustBeNamed);
    const int iActiveVolcanoes = GetNumActiveVolcanoes();
    const int iInactiveVolcanoes = iTotalVolcanoes - iActiveVolcanoes;
    if (iInactiveVolcanoes <= 0) return;
    const int iDieRoll = GameCore::Game::GetInstance().GetRandNum(
        static_cast<unsigned short>(iInactiveVolcanoes), "Choose Active Volcano Roll");
    int iCount = 0;
    for (auto it = m_aVolcanoes.edit().begin();
         it != m_aVolcanoes.edit().end(); ++it) {
        if (it->IsActive()) continue;
        if (bMustBeNamed && it->m_eVolcano == static_cast<NamedVolcanoTypes>(-1)) continue;
        if (iCount++ < iDieRoll) continue;
        it->m_iTurnActive = iGameTurn;
        const GameCore::PlotCoord kLocation =
            GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xfc5eac6eu, 0x43086f87u),
            GameCore::Reporting::Value(0x8c468e3cu, kLocation),
            GameCore::Reporting::Value(0x15808e44u, true),
            GameCore::Reporting::Value(0xf36f4928u, static_cast<int>(
                GameCore::Context::Globals::GetMap()->GetPlayerVisibility()
                    .GetVisibility(GameCore::Context::Globals::GetLocalObserver())
                    .GetRevealedState(static_cast<uint>(it->m_iPlotIndex)))));

        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_ACTIVE_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_ACTIVE_SUMMARY"));
        szSummary << GetVolcanoName(it->m_iPlotIndex);
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0x83a55269u,
                kLocation, szMessage, szSummary);
        }
        break;
    }
}

// Linux XP2 RVA 0x2dd45d0
void Manager::SetVolcanoInactive(bool bMustBeNamed) {
    auto&& r_ = GameCore::Game::GetInstance();
    const int iGameTurn = r_.GetCurrentGameTurn();
    const int iTotalVolcanoes = GetNumNormalVolcanoes(bMustBeNamed);
    const int iActiveVolcanoes = GetNumActiveVolcanoes();
    if (iActiveVolcanoes <= 0) return;
    const int iDieRoll = r_.GetRandNum(
        static_cast<unsigned short>(iActiveVolcanoes), "Choose Inactive Volcano Roll");
    int iCount = 0;
    for (auto it = m_aVolcanoes.edit().begin();
         it != m_aVolcanoes.edit().end(); ++it) {
        if (bMustBeNamed && it->m_eVolcano == static_cast<NamedVolcanoTypes>(-1)) continue;
        if (!it->IsActive()) continue;
        if (iCount++ < iDieRoll) continue;
        it->m_iTurnActive = -1;
        const GameCore::PlotCoord kLocation =
            GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xfc5eac6eu, 0x43086f87u),
            GameCore::Reporting::Value(0x8c468e3cu, kLocation),
            GameCore::Reporting::Value(0x15808e44u, true),
            GameCore::Reporting::Value(0xf36f4928u, static_cast<int>(
                GameCore::Context::Globals::GetMap()->GetPlayerVisibility()
                    .GetVisibility(GameCore::Context::Globals::GetLocalObserver())
                    .GetRevealedState(static_cast<uint>(it->m_iPlotIndex)))));

        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_INACTIVE_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_VOLCANO_INACTIVE_SUMMARY"));
        szSummary << GetVolcanoName(it->m_iPlotIndex);
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xd387ec4du,
                kLocation, szMessage, szSummary);
        }
        break;
    }
    (void)iGameTurn;
    (void)iTotalVolcanoes;
}

// Linux XP2 RVA 0x2dd4d20
void Manager::EruptVolcano(GameCore::NamedVolcanoTypes eVolcano,
                           GameCore::RandomEventTypes eEvent,
                           int & iTilesDamaged, int & iPopLost, int & iUnitsLost) {
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (!pEvent) return;

    MarkErupted(eVolcano, pEvent->GetSeverity(), gameTurn);
    const auto & pEventDamages = pEvent->GetDamageCollection();
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    for (const auto * kDamage : pEventDamages) {
        const int iPercentChance = kDamage->GetPercentage();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pAdjacentPlot = pkMap->GetAdjacentPlot(
                kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (!pAdjacentPlot || pAdjacentPlot->IsImpassable()) continue;
            const GameCore::FeatureTypes eFeature = pAdjacentPlot->GetFeatureType();
            if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                const auto & pkFeatures = GameCore::Definitions::GetFeatureDefinitions();
                const auto & pkFeaturesXP2 = GameCore::Definitions::GetFeature_XP2Definitions();
                const auto * pFeature = pkFeatures.Find(static_cast<uint>(eFeature));
                if (pFeature) {
                    const auto * pFeature2 = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
                    if (pFeature2) {
                        if (!pFeature->IsRemovable() && !pFeature2->IsEruptable()) continue;
                    } else if (!pFeature->IsRemovable()) {
                        continue;
                    }
                }
            }
            const int iPlotIndex = pAdjacentPlot->GetIndex();
            RemoveBonusResource(iPlotIndex);
            const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(
                100, "Pillage Improvement Chance");
            if (iDiceRoll < iPercentChance)
                kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex,
                                          allDamageDealt);
        }
    }

    const GameCore::RealismSettingTypes eRealism =
        GameCore::Context::Globals::GetConfiguration()->GetRealism();
    const auto * pRealismSetting =
        GameCore::Definitions::GetRealismSettingDefinitions().At(static_cast<uint>(eRealism));
    if (pRealismSetting && pRealismSetting->IsExtraRange()) {
        for (int iDX = -2; iDX <= 2; ++iDX) {
            for (int iDY = -2; iDY <= 2; ++iDY) {
                const GameCore::Map::Plot::Instance * pkLoopPlot =
                    pkMap->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, 2);
                if (!pkLoopPlot || pkLoopPlot->IsImpassable() ||
                    pkMap->GetPlotDistance(kLocation, pkLoopPlot->GetLocation()) != 2) continue;
                for (const auto * kDamage : pEventDamages) {
                    const int iPercentChance = kDamage->GetPercentage() * kDamage->GetExtraRangePercentage() / 100;
                    const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(
                        100, "Extra Range Chance");
                    if (iDiceRoll < iPercentChance)
                        kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), pkLoopPlot->GetIndex(),
                                                  allDamageDealt);
                }
            }
        }
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<uint>(eEvent)),
        GameCore::Reporting::Value(0x8c468e3cu, kLocation),
        GameCore::Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()));
    allDamageDealt.SendSignal(eEvent);
    for (GameCore::PlayerTypes ePlayerID : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayerID);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayerID);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayerID);
    }
}

// Linux XP2 RVA 0x2dd71a0
void Manager::EruptVolcanoNaturalWonders(GameCore::FeatureTypes eFeature,
                                         GameCore::RandomEventTypes eEvent,
                                         int & iTilesDamaged, int & iPopLost,
                                         int & iUnitsLost) {
    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const int iSize = static_cast<int>(iPlots.size());
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    if (pEvent) {
        MarkEruptedNaturalWonder(eFeature, pEvent->GetSeverity(), gameTurn);
        for (int iI = 0; iI < iSize; ++iI) {
            const GameCore::PlotCoord kLocation = GameCore::Map::GetInstance().GetPlotXY(iPlots[iI]);
            if (kLocation.IsValid()) {
                const auto & pEventDamages = pEvent->GetDamageCollection();
                for (const auto * kDamage : pEventDamages) {
                    const int iPercentChance = kDamage->GetPercentage();
                    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                    for (uint iI = 0; iI < 6; ++iI) {
                        if (!pkMap->GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iI)) || pkMap->GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iI))->IsImpassable()) continue;
                        const GameCore::FeatureTypes eFeature = pkMap->GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iI))->GetFeatureType();
                        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                            const auto & pkFeatures = GameCore::Definitions::GetFeatureDefinitions();
                            const auto & pkFeaturesXP2 = GameCore::Definitions::GetFeature_XP2Definitions();
                            const auto * pFeature = pkFeatures.Find(static_cast<uint>(eFeature));
                            if (pFeature) {
                                const auto * pFeature2 = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
                                if (pFeature2) {
                                    if (!pFeature->IsRemovable() && !pFeature2->IsEruptable()) continue;
                                } else if (!pFeature->IsRemovable()) continue;
                            }
                        }
                        const int iPlotIndex = pkMap->GetAdjacentPlot(
                            kLocation, static_cast<GameCore::DirectionTypes>(iI))->GetIndex();
                        RemoveBonusResource(iPlotIndex);
                        const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                            100, "Pillage Improvement Chance");
                        if (iDiceRoll < iPercentChance)
                            kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex,
                                                      allDamageDealt);
                    }
                }
            }
        }
    }
    if (iPlots.size() > 0) {
        const auto & currentEvents = GameCore::Definitions::GetRandomEventDefinitions();
        const auto * pCurrentEvent = currentEvents.Find(static_cast<uint>(eEvent));
        const int iStartPlot = iPlots[0];
        const GameCore::PlotCoord kLocation = GameCore::Map::GetInstance().GetPlotXY(iStartPlot);
        // A natural wonder with plots requires a registered eruption event.
        if (kLocation.IsValid())
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<uint>(eEvent)),
                GameCore::Reporting::Value(0x8c468e3cu, kLocation),
                GameCore::Reporting::Value(0x5a38d38cu, pCurrentEvent->GetSeverity()));
    }
    allDamageDealt.SendSignal(eEvent);
    const auto & alivePlayers = GameCore::Player::Manager::GetInstance().GetAliveIDs();
    for (GameCore::PlayerTypes ePlayerID : alivePlayers) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayerID);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayerID);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayerID);
    }
}

// Linux XP2 RVA 0x2dd4990
int Manager::PopulatePossibleEvents(
    GameCore::RealismSettingTypes, GameCore::RandomEventTypes eEvent, float fOccurrences,
    GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    if (pRandomEvents.Find(static_cast<uint>(eEvent)) && pRandomEvents.Find(static_cast<uint>(eEvent))->GetEffectOperatorTypeHash() == 0x31fbdf53u && fOccurrences > 0.0f) {
        const int iSeverity = pRandomEvents.Find(static_cast<uint>(eEvent))->GetSeverity();
        const auto & volcanoes = m_aVolcanoes.get();
        for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
            if (it->IsActive() && it->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) {
                const int iPreviousOccurrences = it->GetEruptions(
                    static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
                const int iFirstTimeOccurrenceBoost =
                    GameCore::Context::Globals::GetParameters()->RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
                GameCore::Game::PossibleEvent kNewEvent;
                kNewEvent.m_eRandomEvent = eEvent;
                kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
                kNewEvent.m_eVolcano = it->m_eVolcano;
                kNewEvent.m_eNaturalWonderVolcano = static_cast<GameCore::FeatureTypes>(-1);
                kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
                pkEventList->push_back(kNewEvent);
                int iWeight = (iPreviousOccurrences > 0 ? 100 : iFirstTimeOccurrenceBoost + 100) *
                    static_cast<int>(fOccurrences * 10.0f) / 100;
                const int iThisClimateBoost = static_cast<int>(
                    static_cast<float>(iWeight) * static_cast<float>(pRandomEvents.Find(static_cast<uint>(eEvent))->GetChanceIncreasePerDegree()) *
                    GameCore::Game::Climate::Manager::Get().GetTemperatureChange()) / 100;
                iWeight += iThisClimateBoost;
                GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
                (void)pkMostRecentEvent;
                const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
                pkWeightedList->push_back(iEventIndex, iWeight);
                iWeightAllocated += iWeight;
                iClimateIncreasedWeight += iThisClimateBoost;
            }
        }
    }
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2dd4bd0
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    EruptVolcano(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iTilesDamaged, iPopLost, iUnitsLost);
    SpreadYields(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iFertilityAdded);
    SendNotification(kEvent.m_eVolcano, kEvent.m_eRandomEvent, iTilesDamaged, iPopLost,
                     iUnitsLost, iFertilityAdded);
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(kEvent.m_eVolcano);
    const int iPlotIndex = GameCore::Context::Globals::GetMap()->GetPlot(kLocation)->GetIndex();
    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    kThisTurnEvent.m_szName = GetVolcanoName(kEvent.m_eVolcano).toUTF8();
}

// Linux XP2 RVA 0x2dd5260
void Manager::SpreadYields(GameCore::NamedVolcanoTypes eVolcano,
                           GameCore::RandomEventTypes eEvent, int & iFertilityAdded) {
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    GameCore::Game::RandomEvents::Get();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    if (!pEvent) return;
    const auto & pEventYields = pEvent->GetYieldCollection();
    for (const auto * kYield : pEventYields) {
        const int iPercentChance = kYield->GetPercentage();
        const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
            kYield->GetYieldTypeHash());
        if (!pYieldRef) continue;
        const GameCore::YieldTypes eYield =
            static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
        const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
            kYield->GetFeatureTypeHash());
        if (!pFeatureRef) continue;
        const GameCore::FeatureTypes eResultingFeature =
            static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetAdjacentPlot(
                kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (!pkPlot || pkPlot->IsImpassable() || pkPlot->IsWater()) continue;
            const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
            if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                const auto * pFeature = GameCore::Definitions::GetFeatureDefinitions().Find(
                    static_cast<uint>(eFeature));
                if (!pFeature->IsRemovable() && eFeature != eResultingFeature) continue;
            }
            const int iDiceRoll = GameCore::Game::GetInstance().GetRandNum(
                100, "Fertility Gain Chance");
            if (iDiceRoll >= iPercentChance) continue;
            if (kYield->IsReplaceFeature() && eResultingFeature != pkPlot->GetFeatureType()) {
                auto & terrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                auto * editPlot =
                    GameCore::Context::Globals::EditMap()->EditPlot(pkPlot->GetLocation());
                terrainBuilder.SetFeatureType(editPlot, eResultingFeature,
                                               static_cast<GameCore::DirectionTypes>(-1));
            }
            AddPlotYield(pkPlot->GetIndex(), eYield, 1);
            ++iFertilityAdded;
        }
    }
}

// Linux XP2 RVA 0x2dd54e0
void Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano,
                               GameCore::RandomEventTypes eEvent, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    GameCore::Game::RandomEvents::Get();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const GameCore::Map::Feature::Volcano * pVolcano = GetVolcano(eVolcano);
    const GameCore::PlotCoord kLocation = GetVolcanoLocation(eVolcano);
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (!pEvent || !pVolcano) return;

    Localization::String szMessage;
    Localization::String szSummary;
    if (pEvent->GetSeverity() == 0) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xab83acadu,
                kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 1) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0xdc849c3bu,
                kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 2) {
        szMessage = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(Localization::Lookup(
            "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_SUMMARY"));
        szSummary << GetVolcanoName(eVolcano);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
            GameCore::Reporting::Notification::Send(
                kPlayer->GetID(), 0x458dcd81u,
                kLocation, szMessage, szSummary);
        }
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        logMessage.Reserve(128);
        logMessage.Format(
            "%d, ERUPTION, Severity=%d, %s, Volcano at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
            gameTurn, pEvent->GetSeverity(), GetVolcanoName(eVolcano).toUTF8(),
            kLocation.x, kLocation.y,
            iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2dd6ea0
int Manager::PopulatePossibleEventsNaturalWonders(
    GameCore::RealismSettingTypes, GameCore::RandomEventTypes eEvent, float fOccurrences,
    GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    GameCore::FeatureTypes eFeature, int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    const int iGameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pkEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const int iSeverity = pkEvent->GetSeverity();
    const auto & volcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eNaturalWonderVolcano == eFeature) {
            const int iPreviousOccurrences = it->GetEruptions(
                static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
            const int iFirstTimeOccurrenceBoost =
                GameCore::Context::Globals::GetParameters()->RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
            GameCore::Game::PossibleEvent kNewEvent;
            kNewEvent.m_eRandomEvent = eEvent;
            kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
            kNewEvent.m_eVolcano = static_cast<GameCore::NamedVolcanoTypes>(-1);
            kNewEvent.m_eNaturalWonderVolcano = it->m_eNaturalWonderVolcano;
            kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
            pkEventList->push_back(kNewEvent);
            int iWeight = (iPreviousOccurrences > 0 ? 100 : iFirstTimeOccurrenceBoost + 100) *
                static_cast<int>(fOccurrences * 10.0f) / 100;
            const int iThisClimateBoost = static_cast<int>(
                static_cast<float>(iWeight) * static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) *
                GameCore::Game::Climate::Manager::Get().GetTemperatureChange()) / 100;
            iWeight += iThisClimateBoost;
            GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
            (void)pkMostRecentEvent;
            const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
            pkWeightedList->push_back(iEventIndex, iWeight);
            iWeightAllocated += iWeight;
            iClimateIncreasedWeight += iThisClimateBoost;
        }
    }
    (void)iGameTurn;
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2dd70a0
void Manager::TriggerNaturalWonderEvent(GameCore::Game::PossibleEvent & kEvent,
                                        GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    EruptVolcanoNaturalWonders(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                               iTilesDamaged, iPopLost, iUnitsLost);
    SpreadNaturalWondersYields(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                               iFertilityAdded);
    SendNaturalWonderNotification(kEvent.m_eNaturalWonderVolcano, kEvent.m_eRandomEvent,
                                  iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
    const auto & plots = GetNaturalWonderVolcanoLocation(kEvent.m_eNaturalWonderVolcano);
    const int iPlotIndex = plots[0];
    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
        static_cast<uint>(kEvent.m_eNaturalWonderVolcano));
    kThisTurnEvent.m_szName = pFeatureRef->GetName();
}

// Linux XP2 RVA 0x2dd7620
void Manager::SpreadNaturalWondersYields(GameCore::FeatureTypes eFeature,
                                         GameCore::RandomEventTypes eEvent,
                                         int & iFertilityAdded) {
    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const int iSize = static_cast<int>(iPlots.size());
    for (int iI = 0; iI < iSize; ++iI) {
        const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
        const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
        const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
        if (!pEvent) continue;
        const auto & pEventYields = pEvent->GetYieldCollection();
        for (const auto * kYield : pEventYields) {
            const int iPercentChance = kYield->GetPercentage();
            const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
                kYield->GetYieldTypeHash());
            if (!pYieldRef) continue;
            const GameCore::YieldTypes eYield =
                static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
            const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
                kYield->GetFeatureTypeHash());
            if (!pFeatureRef) continue;
            const GameCore::FeatureTypes eResultingFeature =
                static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
            for (int iJ = 0; iJ < 6; ++iJ) {
                const GameCore::Map::Plot::Instance * pkPlot = kMap.GetAdjacentPlot(
                    kLocation, static_cast<GameCore::DirectionTypes>(iJ));
                if (!pkPlot || pkPlot->IsImpassable() || pkPlot->IsWater()) continue;
                const GameCore::FeatureTypes ePlotFeature = pkPlot->GetFeatureType();
                if (ePlotFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                    const auto * pFeature = GameCore::Definitions::GetFeatureDefinitions().Find(
                        static_cast<uint>(ePlotFeature));
                    if (!pFeature->IsRemovable() && ePlotFeature != eResultingFeature) continue;
                }
                const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                    100, "Pillage Improvement Chance");
                if (iDiceRoll >= iPercentChance) continue;
                if (kYield->IsReplaceFeature() && eResultingFeature != pkPlot->GetFeatureType()) {
                    auto & kBuilder =
                        GameCore::Map::EditInstance().GetTerrainBuilder();
                    auto * editPlot = GameCore::Map::EditInstance().EditPlot(pkPlot->GetLocation());
                    kBuilder.SetFeatureType(editPlot, eResultingFeature,
                                            static_cast<GameCore::DirectionTypes>(-1));
                }
                AddPlotYield(pkPlot->GetIndex(), eYield, 1);
                ++iFertilityAdded;
            }
        }
    }
}

// Linux XP2 RVA 0x2dd78e0
void Manager::SendNaturalWonderNotification(GameCore::FeatureTypes eFeature,
                                            GameCore::RandomEventTypes eEvent,
                                            int iTilesDamaged, int iPopLost, int iUnitsLost,
                                            int iFertilityAdded) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<uint>(eEvent));
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const int gameTurn = GameCore::Game::GetInstance().GetCurrentGameTurn();
    if (!pEvent) return;

    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const int iSize = static_cast<int>(iPlots.size());
    bool bNotification = false;
    for (int iI = 0; iI < iSize; ++iI) {
        if (!bNotification) {
            const GameCore::PlotCoord kLocation = kMap.GetPlotXY(iPlots[iI]);
            Localization::String szMessage;
            Localization::String szSummary;
            if (pEvent->GetSeverity() == 0) {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_MESSAGE"));
                szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV0_SUMMARY"));
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0xab83acadu,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            } else if (pEvent->GetSeverity() == 1) {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_MESSAGE"));
                szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV1_SUMMARY"));
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0xdc849c3bu,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            } else if (pEvent->GetSeverity() == 2) {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_MESSAGE"));
                szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_VOLCANO_ERUPTS_SEV2_SUMMARY"));
                const auto * pFeatureRef =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
                szSummary << pFeatureRef->GetName();
                szSummary << iTilesDamaged;
                szSummary << iPopLost;
                szSummary << iUnitsLost;
                szSummary << iFertilityAdded;
                for (GameCore::Player::Instance * const & kPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (!kPlayer->GetVisibility().IsRevealed(kLocation)) continue;
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0x458dcd81u,
                        kLocation, szMessage, szSummary);
                    bNotification = true;
                }
            }
            const auto * pFeatureRef =
                GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eFeature));
            GameCore::Interfaces::ILogFile1 * log =
                GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
            if (log) {
                ::String::Basic logMessage;
                logMessage.Reserve(128);
                logMessage.Format(
                    "%d, ERUPTION, Severity=%d, %s, Natural Wonder at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
                    gameTurn, pEvent->GetSeverity(), pFeatureRef->GetName(), kLocation.x,
                    kLocation.y, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
                log->Message(logMessage.c_str());
            }
        }
    }
}

// Linux XP2 RVA 0x2dd5f60
GameCore::Map::Feature::NamedVolcanoTypesVector Manager::GetVolcanosEffecting(
    int iPlotIndex) const {
    GameCore::Map::Feature::NamedVolcanoTypesVector volcanos;
    for (const auto & volcano : m_aVolcanoes.get()) {
        if (eastl::find(volcano.GetAffectedPlots().begin(), volcano.GetAffectedPlots().end(),
                        iPlotIndex) != volcano.GetAffectedPlots().end())
            volcanos.push_back(volcano.m_eVolcano);
    }
    return volcanos;
}

// Linux XP2 RVA 0x2dd6060
Localization::String Manager::GetVolcanoName(int iPlotIndex) const {
    Localization::String name;
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) {
        if (!site->IsNaturalWonder()) {
            const auto* volcano = static_cast<const Volcano*>(site);
            if (volcano->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) {
                if (volcano->m_szCustomName.GetLength() > 0) {
                    name = volcano->m_szCustomName.c_str();
                } else {
                    const auto& definitions = Definitions::GetNamedVolcanoDefinitions();
                    const auto* definition = definitions.Find(static_cast<uint>(volcano->m_eVolcano));
                    if (definition) name = Localization::Lookup(definition->GetName());
                }
            }
        } else {
            const auto* wonder = static_cast<const NaturalWonderVolcano*>(site);
            const auto* feature = Definitions::GetFeatureDefinitions().Find(
                static_cast<uint>(wonder->m_eNaturalWonderVolcano));
            if (feature) name = Localization::Lookup(feature->GetName());
        }
    }
    return name;
}

// Linux XP2 RVA 0x2dd61b0
Localization::String Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    Localization::String name;
    if (eVolcano != static_cast<NamedVolcanoTypes>(-1)) {
        const auto& volcanoes = m_aVolcanoes.get();
        for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
            if (it->m_eVolcano != eVolcano) continue;
            if (it->m_szCustomName.GetLength() > 0) {
                name = it->m_szCustomName.c_str();
            } else {
                const auto& definitions = Definitions::GetNamedVolcanoDefinitions();
                name = Localization::Lookup(definitions.Find(static_cast<uint>(it->m_eVolcano))->GetName());
            }
        }
    }
    return name;
}

// Linux XP2 RVA 0x2dd6300
GameCore::PlotCoord Manager::GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const {
    GameCore::PlotCoord kReturnValue;
    const auto & volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eVolcano != eVolcano) continue;
        kReturnValue = GameCore::Map::GetInstance().GetPlotXY(it->m_iPlotIndex);
        break;
    }
    return kReturnValue;
}

// Linux XP2 RVA 0x2dd6680
bool Manager::CanSufferEruption(int iPlotIndex) const {
    bool bCanSufferEruption = false;
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        if (pkPlot->IsImpassable() || GameCore::Map::River::Manager::Get().CanBeFlooded(pkPlot->GetIndex())) return false;
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkAdjPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjPlot && IsVolcano(pkAdjPlot->GetIndex())) {
                bCanSufferEruption = true;
                break;
            }
        }
    }
    return bCanSufferEruption;
}

// Linux XP2 RVA 0x2dd67e0
bool Manager::IsAffectedByEruption(int iPlotIndex,
                                   GameCore::RandomEventSeverityTypes * pSeverityOut,
                                   int * piRemainingTurns) const {
    const GameCore::Map::Feature::IVolcano * pkVolcano = GetVolcanoAt(iPlotIndex);
    if (pkVolcano) return pkVolcano->IsErupting(pSeverityOut, piRemainingTurns);

    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (!pkPlot || pkPlot->IsImpassable() ||
        GameCore::Map::River::Manager::Get().CanBeFlooded(iPlotIndex)) return false;
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    for (int iI = 0; iI < 6; ++iI) {
        const GameCore::Map::Plot::Instance * pkAdjPlot =
            kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
        if (pkAdjPlot) {
            const int iCheckPlotIndex = pkAdjPlot->GetIndex();
            if (!IsVolcano(iCheckPlotIndex)) continue;
            if (IsErupting(iCheckPlotIndex, pSeverityOut, piRemainingTurns)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dd68f0
void Manager::GetEruptionSusceptibleTiles(
    GameCore::PlayerTypes player,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & possibleLocations) const {
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Instance & vis = map.GetPlayerVisibility(player);
    possibleLocations.clear();
    for (const int iPlot : m_VolcanoAdjacentTiles) {
        if (!vis.IsRevealed(static_cast<uint>(iPlot))) continue;
        if (map.GetPlot(iPlot)->IsImpassable()) continue;
        possibleLocations.push_back(iPlot);
    }
}

// Linux XP2 RVA 0x2dd69a0
bool Manager::IsTileEruptionSusceptible(int iPlotIndex) const {
    bool bCanSufferEruption = false;
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        if (pkPlot->IsImpassable()) return false;
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::Map::Plot::Instance * pkAdjPlot =
                kMap.GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iI));
            if (!pkAdjPlot) continue;
            if (IsVolcano(pkAdjPlot->GetIndex()) &&
                GetVolcanoAt(pkAdjPlot->GetIndex())->IsActive()) {
                bCanSufferEruption = true;
                break;
            }
        }
    }
    return bCanSufferEruption;
}

// Linux XP2 RVA 0x2dd6a70
GameCore::FixedPoint Manager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    GameCore::FixedPoint inversePeriod(0);
    for (const auto & volcanoName : GetVolcanosEffecting(plotIndex)) {
        const Volcano * const volcano = GetVolcano(volcanoName);
        const auto & volcanoPeriods = volcano->GetEruptionPeriods();
        // XP2 expects a nonnegative minimum severity. The end iterator is valid.
        if (static_cast<int>(volcanoPeriods.size()) >= minSeverity) {
            for (auto period = volcanoPeriods.begin() + minSeverity; period < volcanoPeriods.end(); ++period)
                inversePeriod += GameCore::FixedPoint(100) / *period;
        }
    }
    return inversePeriod > GameCore::FixedPoint(0)
        ? GameCore::FixedPoint(100) / inversePeriod : GameCore::FixedPoint(-1);
}

// Linux XP2 RVA 0x2dd6cb0
GameCore::Map::Feature::PlotIndexVector Manager::GetAffectedNaturalWonderPlots(
    GameCore::FeatureTypes eFeature) {
    GameCore::Map::Feature::PlotIndexVector aReturnValue;
    const auto & iPlots = GetNaturalWonderVolcanoLocation(eFeature);
    const int iSize = static_cast<int>(iPlots.size());
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    for (int iI = 0; iI < iSize; ++iI) {
        for (int iJ = 0; iJ < 6; ++iJ) {
            const GameCore::Map::Plot::Instance * pAdjacentPlot =
                kMap.GetAdjacentPlot(kMap.GetPlotXY(iPlots[iI]), static_cast<GameCore::DirectionTypes>(iI));
            if (pAdjacentPlot && !pAdjacentPlot->IsImpassable() &&
                pAdjacentPlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1))
                aReturnValue.push_back(pAdjacentPlot->GetIndex());
        }
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2dd6dc0
void Manager::AddNaturalWonderVolcano(
    const GameCore::Map::Feature::PlotIndexVector & aPlotIndices,
    GameCore::FeatureTypes eFeature) {
    NaturalWonderVolcano newItem;
    newItem.m_eNaturalWonderVolcano = eFeature;
    newItem.m_aPlotIndices = aPlotIndices;
    m_aNaturalWonderVolcanoes.edit().push_back(newItem);
    const uint uiVolcanoIndex = static_cast<uint>(m_aNaturalWonderVolcanoes.get().size() - 1);
    const uint uiVolcanoFlag = NW_VOLCANO_FLAG;
    for (int iPlotIndex : aPlotIndices)
        m_mVolcanoes[iPlotIndex] = (uiVolcanoIndex | uiVolcanoFlag);
}

// Linux XP2 RVA 0x2dd7f90
const GameCore::Map::Feature::PlotIndexVector & Manager::GetNaturalWonderVolcanoLocation(
    GameCore::FeatureTypes eFeature) const {
    const auto & volcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->m_eNaturalWonderVolcano != eFeature || it->m_aPlotIndices.size() == 0) continue;
        return it->m_aPlotIndices;
    }
    static const GameCore::Map::Feature::PlotIndexVector kEmptyReturnValue;
    return kEmptyReturnValue;
}

// Linux XP2 RVA 0x2dd5c30
void Manager::MarkErupted(GameCore::NamedVolcanoTypes eVolcano, int iSeverity, int iTurn) {
    for (auto it = m_aVolcanoes.edit().begin();
         it != m_aVolcanoes.edit().end(); ++it) {
        if (it->m_eVolcano != eVolcano) continue;
        GameCore::Map::Feature::Eruption kEruption;
        kEruption.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
        kEruption.m_iTurn = iTurn;
        kEruption.m_iDuration = GetDefaultEruptionDuration(
            static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
        it->SetErupting(kEruption);
    }
}

// Linux XP2 RVA 0x2dd8060
void Manager::MarkEruptedNaturalWonder(GameCore::FeatureTypes eFeature, int iSeverity, int iTurn) {
    for (auto it = m_aNaturalWonderVolcanoes.edit().begin();
         it != m_aNaturalWonderVolcanoes.edit().end(); ++it) {
        if (it->m_eNaturalWonderVolcano != eFeature) continue;
        GameCore::Map::Feature::Eruption kEruption;
        kEruption.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
        kEruption.m_iTurn = iTurn;
        kEruption.m_iDuration = GetDefaultEruptionDuration(
            static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
        it->SetErupting(kEruption);
    }
}

// Linux XP2 RVA 0x2dd81f0
void Manager::MeltIce(GameCore::RandomEventTypes eIceLossEvent) {
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    GameCore::Map::Terrain::Builder & kBuilder =
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    const auto & icePlots = m_aIcePlots.get();
    for (const auto & kIcePlot : icePlots) {
        if (kIcePlot.m_eIceLossEvent != eIceLossEvent) continue;
        GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(kIcePlot.m_iPlotIndex);
        kBuilder.SetFeatureType(pkPlot, static_cast<GameCore::FeatureTypes>(-1),
                                static_cast<GameCore::DirectionTypes>(-1));
        GameCore::Reporting::Event::Send(0xda20b653u, pkPlot->GetLocation(), -1);
    }
}

// Linux XP2 RVA 0x2dd8310
void Manager::OnFeatureChanged(int iPlotIndex, GameCore::FeatureTypes eNewFeature,
                               GameCore::FeatureTypes) {
    if (eNewFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const auto * pkFeatureDef = GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eNewFeature));
    if (!pkFeatureDef) return;
    const auto * pDefinitionXP2 = GameCore::Definitions::GetFeature_XP2Definitions().Find(pkFeatureDef->GetTypeHash());
    if (!pDefinitionXP2 || pkFeatureDef->GetTiles() != 1 || !pDefinitionXP2->IsVolcano()) return;
    if (pkFeatureDef->IsNaturalWonder()) {
        eastl::vector<int, eastl::allocator> aPlotIndices;
        aPlotIndices.push_back(iPlotIndex);
        AddNaturalWonderVolcano(aPlotIndices, eNewFeature);
    } else {
        AddVolcano(iPlotIndex);
    }
}

// Linux XP2 RVA 0x2dd8400
void Manager::OnFeatureChanged(const eastl::vector<int, eastl::allocator> & aPlots,
                               GameCore::FeatureTypes eNewFeature,
                               GameCore::FeatureTypes) {
    if (eNewFeature == static_cast<GameCore::FeatureTypes>(-1)) return;
    const auto * pkFeatureDef = GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(eNewFeature));
    if (!pkFeatureDef) return;
    const auto * pDefinitionXP2 = GameCore::Definitions::GetFeature_XP2Definitions().Find(pkFeatureDef->GetTypeHash());
    if (!pDefinitionXP2 || !pDefinitionXP2->IsVolcano()) return;
    if (pkFeatureDef->IsNaturalWonder()) AddNaturalWonderVolcano(aPlots, eNewFeature);
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd2a50
const GameCore::Map::Feature::Manager & Feature::Manager::Get() {
    return *static_cast<const Feature::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ab0
GameCore::Map::Feature::Manager & Feature::Manager::Edit() {
    return *static_cast<Feature::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ea0
void Feature::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

// Linux XP2 RVA 0x2dd3610
void Feature::Manager::DoTurn() {
    UpdateVolcanoes();
    CalculateSusceptibleTiles();
}

// Linux XP2 RVA 0x2dd5dd0
bool Feature::Manager::IsVolcano(int iPlotIndex) const {
    return GetVolcanoAt(iPlotIndex) != nullptr;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd5e00
NamedVolcanoTypes Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    return uiIndex < m_aVolcanoes.get().size() ? m_aVolcanoes.get()[uiIndex].m_eVolcano : static_cast<NamedVolcanoTypes>(-1);
}

// Linux XP2 RVA 0x2dd5e50
NamedVolcanoTypes Manager::GetVolcanoType(int iPlotIndex) const {
    auto* site = GetVolcanoAt(iPlotIndex);
    if (!site || site->IsNaturalWonder()) return static_cast<NamedVolcanoTypes>(-1);
    return static_cast<const Volcano*>(site)->m_eVolcano;
}

// Linux XP2 RVA 0x2dd5ea0
const IVolcano * Manager::GetVolcanoAt(int iPlotIndex) const {
    auto it = m_mVolcanoes.find(iPlotIndex);
    if (it != m_mVolcanoes.end()) {
        const auto index = (*it).second & ~NW_VOLCANO_FLAG;
        if (!((*it).second & NW_VOLCANO_FLAG)) return &m_aVolcanoes.get()[index];
        return &m_aNaturalWonderVolcanoes.get()[index];
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dd63a0
int Manager::GetPercentVolcanoesActive() const {
    Game::GetInstance().GetCurrentGameTurn();
    uint active = 0, total = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        if (it->IsActive()) ++active;
        ++total;
    }
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    auto naturalWonder = naturalWonderVolcanoes.begin();
    if (naturalWonder != naturalWonderVolcanoes.end()) {
        do {
            if (naturalWonder->IsActive()) ++active;
            ++total;
            ++naturalWonder;
        } while (naturalWonder != naturalWonderVolcanoes.end());
        return active * 100 / total;
    }
    return total ? active * 100 / total : 100;
}

// Linux XP2 RVA 0x2dd6490
int Manager::GetNumActiveVolcanoes() const {
    Game::GetInstance().GetCurrentGameTurn();
    int count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) if (it->IsActive()) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd6510
int Manager::GetTotalVolcanoes() const {
    const int normal = GetNumNormalVolcanoes(false);
    return normal + GetNumNaturalWonderVolcanoes();
}

// Linux XP2 RVA 0x2dd6550
int Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    int count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (!bMustBeNamed || it->m_eVolcano != static_cast<NamedVolcanoTypes>(-1)) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd65d0
int Manager::GetNumEruptions() const {
    uint count = 0;
    for (auto it = m_aVolcanoes.get().begin(); it != m_aVolcanoes.get().end(); ++it) count += it->m_aEruptions.size();
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd8110
int Manager::GetNumNaturalWondersEruptions() const {
    uint count = 0;
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd6760
bool Manager::IsActive(int iPlotIndex) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) return site->IsActive();
    return false;
}

// Linux XP2 RVA 0x2dd6790
bool Manager::IsErupting(int iPlotIndex, RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    if (site) return site->IsErupting(pSeverityOut, piRemainingTurns);
    return false;
}

// Linux XP2 RVA 0x2dd82c0
RandomEventTypes Manager::GetIceLossEvent(int iPlotIndex) const {
    for (const auto& ice : m_aIcePlots.get())
        if (ice.m_iPlotIndex == iPlotIndex) return ice.m_eIceLossEvent;
    return static_cast<RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2dd3630
void Manager::UpdateVolcanoes() {
    const int turn = GetParent().GetGame()->GetCurrentGameTurn();
    for (auto& site : m_aVolcanoes.edit()) site.DoTurn(turn);
    for (auto& site : m_aNaturalWonderVolcanoes.edit()) site.DoTurn(turn);
}

// Linux XP2 RVA 0x2dd3eb0
void Manager::DiscoverVolcano(int iPlotIndex, CivilizationTypes eDiscoveringCiv) {
    for (auto it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (it->m_iPlotIndex != iPlotIndex) continue;
        if (it->m_uiDiscoveringCivHash) break;
        it->m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        it->m_eVolcano = ChooseVolcanoName(eDiscoveringCiv);
    }
}

// Linux XP2 RVA 0x2dd8170
void Manager::AddIce(int iPlotIndex, RandomEventTypes eIceLossEvent) {
    Ice ice;
    ice.m_iPlotIndex = iPlotIndex;
    ice.m_eIceLossEvent = eIceLossEvent;
    m_aIcePlots.edit().push_back(ice);
    if (ice.m_eIceLossEvent != static_cast<RandomEventTypes>(-1))
        if (auto* plot = Map::EditInstance().EditPlot(iPlotIndex)) plot->SetFeatureAsVolatile(true);
}

// Linux XP2 RVA 0x2dd35a0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_aPlotExtraYields;
    out << m_aVolcanoes;
    out << m_aNaturalWonderVolcanoes;
    out << m_aVolcanoPlots;
    out << m_aIcePlots;
    return true;
}

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Feature

#include "Reconstruction/inc/AutoVariableBodies.hpp"

// Linux XP2 RVA 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

static const int NaturalWonderVolcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd20b0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::NaturalWonderVolcano& value) {
    stream << NaturalWonderVolcano_CurrentVersion;
    stream << value.m_eNaturalWonderVolcano;
    stream << value.m_aPlotIndices;
    stream << value.m_aEruptions;
    return stream;
}

// Linux XP2 RVA 0x2dd2100
IStream& operator>>(IStream& stream, GameCore::Map::Feature::NaturalWonderVolcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eNaturalWonderVolcano;
    stream >> value.m_aPlotIndices;
    stream >> value.m_aEruptions;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2dd1b00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::ExtraYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2dd2eb0
void GameCore::Map::Feature::Manager::Uninitialize() {
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd5ce0
void Manager::RemoveBonusResource(int iPlotIndex) {
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(iPlotIndex);
    const GameCore::ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource == static_cast<GameCore::ResourceTypes>(-1)) return;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const auto * resource = kResources.At(static_cast<uint>(eResource));
    if (resource->GetResourceClassTypeHash() == 0xa3fcd07bu)
        kMap.GetResourceBuilder().SetResourceType(pkPlot, static_cast<GameCore::ResourceTypes>(-1), 0);
}

// Linux XP2 RVA 0x2dd5d50
const Volcano * Manager::GetVolcano(NamedVolcanoTypes volcano) const {
    const auto& sites = m_aVolcanoes.get();
    auto it = std::find_if(sites.begin(), sites.end(), [volcano](const Volcano& site) {
        return site.m_eVolcano == volcano;
    });
    return it != sites.end() ? &*it : nullptr;
}

// Linux XP2 RVA 0x2dd6c30
bool Manager::IsVolcanoInGame(NamedVolcanoTypes eVolcano) const {
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (it->m_eVolcano == eVolcano) return true;
    return false;
}

} // namespace GameCore::Map::Feature

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd6c90
int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == static_cast<RandomEventSeverityTypes>(2)) return 3;
    return eSeverity == static_cast<RandomEventSeverityTypes>(1) ? 2 : 1;
}

} // namespace GameCore::Map
