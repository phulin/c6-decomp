#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PlayerDiploInitParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/HistoricalEvent.auto.inl"

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream& stream,
                    const eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);
template<class Key, class Value>
IStream& operator>>(IStream& stream,
                    eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);

static const int CurrentVersion = 13;

// Linux XP2 RVA 0x2ada390
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomacyBlackboard& value) {
    stream << CurrentVersion;
    stream << value.m_fixedPointArrays;
    stream << value.m_uintArrays;
    stream << value.m_boolArrays;
    stream << value.m_diplomaticModifiers;
    stream << value.m_warmongerScratchPlayer;
    stream << value.m_warmongerScratchValue;
    stream << value.m_warmongerScalingMultiplier;
    stream << value.m_aiOneSidedTradeValue;
    stream << value.m_aiBrokenPromises;
    stream << value.m_aiKeptPromises;
    stream << value.m_aiNoPromises;
    stream << value.m_aiFirstImpressions;
    stream << value.m_aiBrokenPromiseTurn;
    stream << value.m_aiBrokenPledges;
    stream << value.m_aiKeptPledges;
    stream << value.m_aiNoPledges;
    return stream;
}

// Linux XP2 RVA 0x2ada4a0
IStream& operator>>(IStream& stream, GameCore::Player::DiplomacyBlackboard& value) {
    int version;
    stream >> version;
    stream >> value.m_fixedPointArrays;
    stream >> value.m_uintArrays;
    stream >> value.m_boolArrays;
    stream >> value.m_diplomaticModifiers;
    ReadVersioned(stream, value.m_warmongerScratchPlayer, version, 3,
                  GameCore::PlayerTypes(-1));
    ReadVersioned(stream, value.m_warmongerScratchValue, version, 3, FixedPointT<8>(0));
    ReadVersioned(stream, value.m_warmongerScalingMultiplier, version, 4, FixedPointT<8>(1));

    if (version <= 8) {
        Types::StaticArray<int, 64> obsolete;
        ReadVersioned(stream, obsolete, version, 5, obsolete);
        ReadVersioned(stream, obsolete, version, 5, obsolete);
        ReadVersioned(stream, obsolete, version, 8, obsolete);
    }
    ReadVersioned(stream, value.m_aiOneSidedTradeValue, version, 5,
                  value.m_aiOneSidedTradeValue);
    ReadVersioned(stream, value.m_aiBrokenPromises, version, 6, value.m_aiBrokenPromises);
    ReadVersioned(stream, value.m_aiKeptPromises, version, 7, value.m_aiKeptPromises);
    ReadVersioned(stream, value.m_aiNoPromises, version, 7, value.m_aiNoPromises);
    ReadVersioned(stream, value.m_aiFirstImpressions, version, 13, value.m_aiFirstImpressions);

    if (version <= 12) {
        for (std::uint64_t i = 0; i < 64; ++i) {
            value.m_aiFirstImpressions[i] =
                GameCore::Context::Globals::GetGame()->GetRandNum(100, "Random Diplomatic Value");
        }
    }

    if (version <= 11) {
        Types::StaticArray<bool, 64> obsolete;
        ReadVersioned(stream, obsolete, version, 11, obsolete);
    } else {
        ReadVersioned(stream, value.m_aiBrokenPromiseTurn, version, 12,
                      value.m_aiBrokenPromiseTurn);
    }
    ReadVersioned(stream, value.m_aiBrokenPledges, version, 10, value.m_aiBrokenPledges);
    ReadVersioned(stream, value.m_aiKeptPledges, version, 10, value.m_aiKeptPledges);
    ReadVersioned(stream, value.m_aiNoPledges, version, 10, value.m_aiNoPledges);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2ada980
AutoVariableString DiplomacyBlackboard::toString() const {
    AutoVariableString text;
    text.reserve(0x2000);
    text.sprintf("Warmonger %d=%3.2f, multiplier = %3.2f, ",
        m_warmongerScratchPlayer, m_warmongerScratchValue.AsFloat(),
        m_warmongerScalingMultiplier.AsFloat());
    for (const auto & modifiers : m_diplomaticModifiers) {
        text.append_sprintf("Player %d mods: ", 0);
        for (const auto & modifier : modifiers) text.append_sprintf("MOD %d %s", modifier.first, modifier.second.toString().c_str());
    }
    for (const auto & entry : m_fixedPointArrays) {
        text.append_sprintf("FP %d: ", entry.first);
        text << entry.second;
    }
    for (const auto & entry : m_uintArrays) {
        text.append_sprintf("int %d: ", entry.first);
        text << entry.second;
    }
    for (const auto & entry : m_boolArrays) {
        text.append_sprintf("bool %d: ", entry.first);
        text << entry.second;
    }
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Player %d promises: %d broken, %d kept, %d refused, %d turn broken, %d extra Trade ", static_cast<int>(player),
            m_aiBrokenPromises[player], m_aiKeptPromises[player], m_aiNoPromises[player],
            m_aiBrokenPromiseTurn[player], m_aiOneSidedTradeValue[player]);
        text.append_sprintf("Player %d pledges: %d broken, %d kept, %d refused, ", static_cast<int>(player),
            m_aiBrokenPledges[player], m_aiKeptPledges[player], m_aiNoPledges[player]);
    }
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ada930
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomacyBlackboard & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"

namespace Serialization {

// Linux XP2 RVA 0x2ada7c0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticModifierTracker& value) {
    stream << CurrentVersion;
    stream << value.m_isActive;
    stream << value.m_currentValue;
    stream << value.m_initialValue;
    stream << value.m_maxValue;
    stream << value.m_increment;
    stream << value.m_incrementTurns;
    stream << value.m_cooldownTurns;
    stream << value.m_accumulationTurnCount;
    stream << value.m_reduction;
    stream << value.m_modifierName;
    EnumToStream(stream, value.m_visibility);
    return stream;
}

// Linux XP2 RVA 0x2ada870
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticModifierTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_isActive;
    stream >> value.m_currentValue;
    stream >> value.m_initialValue;
    stream >> value.m_maxValue;
    stream >> value.m_increment;
    stream >> value.m_incrementTurns;
    stream >> value.m_cooldownTurns;
    stream >> value.m_accumulationTurnCount;
    stream >> value.m_reduction;
    ReadVersioned(stream, value.m_modifierName, version, 2, "Unknown");
    EnumFromStream(stream, value.m_visibility);
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2adaf80
bool DiplomaticModifierTracker::Initialize(FixedPoint value, FixedPoint max, FixedPoint accumulateAmount,
                                           int accumulateTurns, int cooldownTurns, FixedPoint reduction,
                                           const char* modifierName, DiplomaticVisibilityTypes visibility) {
    m_initialValue = value;
    m_maxValue = max;
    m_increment = accumulateAmount;
    m_incrementTurns = accumulateTurns;
    m_reduction = reduction;
    m_cooldownTurns = cooldownTurns;
    m_modifierName = modifierName;
    m_visibility = visibility;
    if (m_increment * m_maxValue < FixedPoint(0)) m_increment *= FixedPoint(-1);
    if (m_reduction * value > FixedPoint(0)) m_reduction *= FixedPoint(-1);
    if (m_isActive && m_incrementTurns <= 1) {
        m_increment = m_maxValue - m_currentValue;
        Update();
    }
    if (m_currentValue.Abs() > m_maxValue.Abs()) m_currentValue = m_maxValue;
    return true;
}

// Linux XP2 RVA 0x2adb110
void DiplomaticModifierTracker::Update() {
    m_accumulationTurnCount = int(unsigned(m_accumulationTurnCount) + 1);
    if (m_isActive) {
        if (m_accumulationTurnCount >= m_incrementTurns && m_currentValue != m_maxValue) {
            m_accumulationTurnCount = 0;
            m_currentValue += m_increment;
            if (m_increment == FixedPoint(0) || m_maxValue == FixedPoint(0)) m_currentValue = m_maxValue;
            else if (m_maxValue > FixedPoint(0))
                m_currentValue = m_currentValue < m_maxValue ? m_currentValue : m_maxValue;
            else
                m_currentValue = m_currentValue > m_maxValue ? m_currentValue : m_maxValue;
        }
    }
    if (!m_isActive && m_currentValue != FixedPoint(0) && m_accumulationTurnCount >= m_cooldownTurns) {
        m_accumulationTurnCount = 0;
        const auto previous = m_currentValue;
        if (m_currentValue != FixedPoint(0)) {
            if (m_currentValue * m_reduction > FixedPoint(0)) m_currentValue -= m_reduction;
            else m_currentValue += m_reduction;
            if (m_currentValue * previous < FixedPoint(0)) m_currentValue = 0;
        }
    }
}

static GameCore::FixedPoint ms_EmptyFixedPoint;
static unsigned int ms_EmptyUint;
static bool ms_EmptyBool;

// Linux XP2 RVA 0x2adb3c0
DiplomacyBlackboard::DiplomacyBlackboard() = default;

// Linux XP2 RVA 0x2adb4b0
void DiplomacyBlackboard::Initialize(GameCore::Player::Instance * pPlayer, const GameCore::Player::PlayerDiploInitParameters & kParams) {
    m_pPlayer = pPlayer;
    m_diplomaticModifiers.resize(64);
    m_warmongerScratchPlayer = GameCore::PlayerTypes(-1);
    m_warmongerScratchValue = 0;
    m_warmongerScalingMultiplier = 1;
    for (unsigned int i = 0; i < 64; ++i) {
        m_aiOneSidedTradeValue[i] = 0;
        m_aiBrokenPromises[i] = 0;
        m_aiKeptPromises[i] = 0;
        m_aiNoPromises[i] = 0;
        if (!kParams.m_bSerialization && !kParams.m_bIsScratch) {
            m_aiFirstImpressions[i] = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Random Diplomatic Value");
        }
        m_aiBrokenPromiseTurn[i] = -1;
        m_aiBrokenPledges[i] = 0;
        m_aiKeptPledges[i] = 0;
        m_aiNoPledges[i] = 0;
    }
    m_fixedPointArrays.clear();
    m_uintArrays.clear();
    m_boolArrays.clear();

    String::Basic header("Game Turn, Player, Opponent, Modifier, Change, Value, Max, Accum Amt, Accum Turns, Cooldown Turns, Reduction");
    String::Basic * headerPtr = &header;
    GameCore::Context::Globals::GetLogging()->SetLogFileName(0x17fd77bcu, L"DiplomacyModifiers.csv", 0, headerPtr->c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(0x17fd77bcu, true);
}

// Linux XP2 RVA 0x2adb910
void DiplomacyBlackboard::LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f, %6.1f, %6.1f, %d, %d, %6.1f",
                     turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Activate", value.AsFloat(), max.AsFloat(),
                     accumulateAmount.AsFloat(), accumulateTurns, cooldownTurns, reduction.AsFloat());
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adbb90
void DiplomacyBlackboard::LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d,  %d, %s, %s", turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Deactivate");
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adbe10
void DiplomacyBlackboard::LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue) {
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x17fd77bcu);
    if (log && log->IsEnabled()) {
        int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        String::Basic event("");
        event.Format("%d, %d, %d, %s, %s, %6.1f", turn, ePlayer, eOpponent, Localization::Lookup(name.c_str()).toUTF8(), "Update", newValue.AsFloat());
        log->Message(event.c_str());
    }
}

// Linux XP2 RVA 0x2adb740
void DiplomacyBlackboard::Activate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction, const char * modifierName, GameCore::DiplomaticVisibilityTypes visibility) {
    auto & modifier = m_diplomaticModifiers[static_cast<size_t>(opponent)][modifierId];
    GameCore::FixedPoint curValue = modifier.Value();
    modifier.Initialize(value, max, accumulateAmount, accumulateTurns, cooldownTurns, reduction, modifierName, visibility);
    if (!modifier.IsActive() || value != curValue) {
        modifier.Activate();
        LogModifierActivation(GetPlayer().GetID(), opponent, modifier.GetName(), modifier.Value(), max, accumulateAmount, accumulateTurns, cooldownTurns, reduction);
    }
}

// Linux XP2 RVA 0x2adbab0
void DiplomacyBlackboard::Deactivate(GameCore::PlayerTypes opponent, GameCore::IDType modifierId) {
    auto & modifier = m_diplomaticModifiers[static_cast<size_t>(opponent)][modifierId];
    if (modifier.IsActive()) {
        modifier.Deactivate();
        if (modifier.Value() != GameCore::FixedPoint(0)) {
            LogModifierDeactivation(GetPlayer().GetID(), opponent, modifier.GetName());
        }
    }
}

// Linux XP2 RVA 0x2adbcb0
void DiplomacyBlackboard::Update() {
    for (int iI = 0; iI < 64; ++iI) {
        for (auto & c6b2 : m_diplomaticModifiers[static_cast<size_t>(iI)]) { auto& modifierId = c6b2.first; (void)modifierId; auto& modifier = c6b2.second; (void)modifier;
            GameCore::FixedPoint curValue = modifier.Value();
            modifier.Update();
            GameCore::FixedPoint newValue = modifier.Value();
            if (newValue != curValue) {
                LogModifierUpdate(GetPlayer().GetID(), GameCore::PlayerTypes(iI), modifier.GetName(), newValue);
            }
        }
    }
}

// Linux XP2 RVA 0x2adbf40
GameCore::FixedPoint DiplomacyBlackboard::GetDiplomaticModifier(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis) const {
    GameCore::FixedPoint mod(0);
    const auto & modifiers = m_diplomaticModifiers[static_cast<size_t>(opponent)];
    for (const auto & modifier : modifiers) {
        if (vis == GameCore::DiplomaticVisibilityTypes(-1) || modifier.second.Visibility() <= vis) {
            mod += modifier.second.Value();
        }
    }
    return mod;
}

// Linux XP2 RVA 0x2adc020
void DiplomacyBlackboard::ChangeOneSidedTradeValueTo(GameCore::PlayerTypes ePlayer, int iDelta) {
    int iMaxValue = 10 * GameCore::Context::Globals::GetParameters()->DIPLOMACY_MAXIMUM_LOPSIDED_DEAL_MODIFIER();
    m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] += iDelta;
    if (m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] > iMaxValue) {
        m_aiOneSidedTradeValue[static_cast<size_t>(ePlayer)] = iMaxValue;
    }
}

// Linux XP2 RVA 0x2adc090
GameCore::FixedPoint DiplomacyBlackboard::GetDiplomaticModifierFrom(GameCore::PlayerTypes opponent, GameCore::DiplomaticVisibilityTypes vis, GameCore::IDType modifierId) const {
    GameCore::FixedPoint mod(0);
    const auto & modifiers = m_diplomaticModifiers[static_cast<size_t>(opponent)];
    for (const auto & modifier : modifiers) {
        if (modifierId == modifier.first && (vis == GameCore::DiplomaticVisibilityTypes(-1) || modifier.second.Visibility() <= vis)) {
            mod += modifier.second.Value();
        }
    }
    return mod;
}

// Linux XP2 RVA 0x2adc180
void DiplomacyBlackboard::ChangeBrokenPromisesOn(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_aiBrokenPromises[static_cast<size_t>(ePlayer)] += iDelta;
    m_aiBrokenPromiseTurn[static_cast<size_t>(ePlayer)] = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2adc1d0
template <>
GameCore::FixedPoint & DiplomacyBlackboard::Get<GameCore::FixedPoint>(uint32 id, uint32 tag, int index) {
    std::int64_t hashId = GetId(id, tag);
    if (m_fixedPointArrays.find(hashId) == m_fixedPointArrays.end()) {
        GameCore::FixedPoint defValue(0);
        m_fixedPointArrays[hashId].fill(defValue);
    }
    const std::int64_t secondId = GetId(id, tag);
    return m_fixedPointArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc290
template <>
const GameCore::FixedPoint & DiplomacyBlackboard::Get<GameCore::FixedPoint>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_fixedPointArrays.find(GetId(id, tag));
    if (arrayIt != m_fixedPointArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyFixedPoint;
}

// Linux XP2 RVA 0x2adc300
template <>
void DiplomacyBlackboard::Set<GameCore::FixedPoint>(uint32 id, uint32 tag, int index, GameCore::FixedPoint & value) {
    std::int64_t hashId = GetId(id, tag);
    auto arrayIt = m_fixedPointArrays.find(hashId);
    if (arrayIt == m_fixedPointArrays.end()) {
        GameCore::FixedPoint defValue(0);
        m_fixedPointArrays[hashId].fill(defValue);
    }
    const std::int64_t secondId = GetId(id, tag);
    m_fixedPointArrays[secondId][static_cast<size_t>(index)] = value;
}

// Linux XP2 RVA 0x2adc3d0
template <>
unsigned int & DiplomacyBlackboard::Get<unsigned int>(uint32 id, uint32 tag, int index) {
    std::int64_t hashId = GetId(id, tag);
    if (m_uintArrays.find(hashId) == m_uintArrays.end()) {
        unsigned int defValue = 0;
        m_uintArrays[hashId].fill(defValue);
    }
    const std::int64_t secondId = GetId(id, tag);
    return m_uintArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc490
template <>
const unsigned int & DiplomacyBlackboard::Get<unsigned int>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_uintArrays.find(GetId(id, tag));
    if (arrayIt != m_uintArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyUint;
}

// Linux XP2 RVA 0x2adc500
template <>
void DiplomacyBlackboard::Set<unsigned int>(uint32 id, uint32 tag, int index, unsigned int & value) {
    std::int64_t hashId = GetId(id, tag);
    auto arrayIt = m_uintArrays.find(hashId);
    if (arrayIt == m_uintArrays.end()) {
        unsigned int defValue = 0;
        m_uintArrays[hashId].fill(defValue);
    }
    unsigned int newValue = value;
    const std::int64_t secondId = GetId(id, tag);
    m_uintArrays[secondId][static_cast<size_t>(index)] = newValue;
}

// Linux XP2 RVA 0x2adc5d0
template <>
bool & DiplomacyBlackboard::Get<bool>(uint32 id, uint32 tag, int index) {
    std::int64_t hashId = GetId(id, tag);
    if (m_boolArrays.find(hashId) == m_boolArrays.end()) {
        bool defValue = false;
        m_boolArrays[hashId].fill(defValue);
    }
    const std::int64_t secondId = GetId(id, tag);
    return m_boolArrays[secondId][static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2adc690
template <>
const bool & DiplomacyBlackboard::Get<bool>(uint32 id, uint32 tag, int index) const {
    auto arrayIt = m_boolArrays.find(GetId(id, tag));
    if (arrayIt != m_boolArrays.end()) {
        return arrayIt->second[static_cast<size_t>(index)];
    }
    return ms_EmptyBool;
}

// Linux XP2 RVA 0x2adc700
template <>
void DiplomacyBlackboard::Set<bool>(uint32 id, uint32 tag, int index, bool & value) {
    std::int64_t hashId = GetId(id, tag);
    auto arrayIt = m_boolArrays.find(hashId);
    if (arrayIt == m_boolArrays.end()) {
        bool defValue = false;
        m_boolArrays[hashId].fill(defValue);
    }
    bool newValue = value;
    const std::int64_t secondId = GetId(id, tag);
    m_boolArrays[secondId][static_cast<size_t>(index)] = newValue;
}

// Linux XP2 RVA 0x2adb730
void DiplomacyBlackboard::Uninitialize() {
    m_diplomaticModifiers.clear();
}

// Linux XP2 RVA 0x2adcf60
int64 DiplomacyBlackboard::GetId(uint32 id, uint32 tag) const {
    return static_cast<int64>((static_cast<uint64>(id) << 32) | tag);
}

} // namespace GameCore::Player

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Emergency::Instance&);
IStream& operator>>(IStream&, GameCore::Emergency::Instance&);
OStream& operator<<(OStream&, const GameCore::Emergency::EmergencySignal&);
IStream& operator>>(IStream&, GameCore::Emergency::EmergencySignal&);
OStream& operator<<(OStream&, const GameCore::Player::OldPromiseData_Do_Not_Use&);
IStream& operator>>(IStream&, GameCore::Player::OldPromiseData_Do_Not_Use&);
OStream& operator<<(OStream&, const GameCore::PromiseTypes&);
IStream& operator>>(IStream&, GameCore::PromiseTypes&);
OStream& operator<<(OStream&, const GameCore::Barbarian::Instance::ClanPlayerStats&);
IStream& operator>>(IStream&, GameCore::Barbarian::Instance::ClanPlayerStats&);
OStream& operator<<(OStream&, const GameCore::Barbarian::UniqueUnitClaimData&);
IStream& operator>>(IStream&, GameCore::Barbarian::UniqueUnitClaimData&);
OStream& operator<<(OStream&, const GameCore::BeliefTypes&);
IStream& operator>>(IStream&, GameCore::BeliefTypes&);
OStream& operator<<(OStream&, const GameCore::BuildingTypes&);
IStream& operator>>(IStream&, GameCore::BuildingTypes&);
OStream& operator<<(OStream&, const GameCore::CommemorationTypes&);
IStream& operator>>(IStream&, GameCore::CommemorationTypes&);
OStream& operator<<(OStream&, const GameCore::DiscussionTypes&);
IStream& operator>>(IStream&, GameCore::DiscussionTypes&);
OStream& operator<<(OStream&, const GameCore::Game::Fallout::NuclearReactors&);
IStream& operator>>(IStream&, GameCore::Game::Fallout::NuclearReactors&);
OStream& operator<<(OStream&, const GameCore::Game::HistoricalEvent&);
IStream& operator>>(IStream&, GameCore::Game::HistoricalEvent&);
OStream& operator<<(OStream&, const GameCore::Governor::GrievenceScoreModifier&);
IStream& operator>>(IStream&, GameCore::Governor::GrievenceScoreModifier&);
OStream& operator<<(OStream&, const GameCore::GovernorTypes&);
IStream& operator>>(IStream&, GameCore::GovernorTypes&);
OStream& operator<<(OStream&, const GameCore::Player::ComponentID&);
IStream& operator>>(IStream&, GameCore::Player::ComponentID&);
OStream& operator<<(OStream&, const GameCore::Player::DiplomaticModifierTracker&);
IStream& operator>>(IStream&, GameCore::Player::DiplomaticModifierTracker&);
OStream& operator<<(OStream&, const GameCore::Player::IncursionData&);
IStream& operator>>(IStream&, GameCore::Player::IncursionData&);
OStream& operator<<(OStream&, const GameCore::Player::TouristCount&);
IStream& operator>>(IStream&, GameCore::Player::TouristCount&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::PlotCoord&);
IStream& operator>>(IStream&, GameCore::PlotCoord&);
OStream& operator<<(OStream&, const GameCore::Unit::EspionageBonus&);
IStream& operator>>(IStream&, GameCore::Unit::EspionageBonus&);
OStream& operator<<(OStream&, const GameCore::Unit::EspionageTimeReduction&);
IStream& operator>>(IStream&, GameCore::Unit::EspionageTimeReduction&);
OStream& operator<<(OStream&, const GameCore::Unit::InitiationYieldPopulation&);
IStream& operator>>(IStream&, GameCore::Unit::InitiationYieldPopulation&);
} // namespace Serialization

// Linux XP2 RVA 0x2829050
template Serialization::OStream& Serialization::operator<< <GameCore::Barbarian::Instance::ClanPlayerStats>(Serialization::OStream&, eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator> const&);
// Linux XP2 RVA 0x263ccc0
template Serialization::OStream& Serialization::operator<< <GameCore::Barbarian::UniqueUnitClaimData>(Serialization::OStream&, eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator> const&);
// Linux XP2 RVA 0x2a17590
template Serialization::OStream& Serialization::operator<< <GameCore::BeliefTypes>(Serialization::OStream&, eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2a175f0
template Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes>(Serialization::OStream&, eastl::vector<GameCore::BuildingTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x299d300
template Serialization::OStream& Serialization::operator<< <GameCore::CommemorationTypes>(Serialization::OStream&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2c4ec10
template Serialization::OStream& Serialization::operator<< <GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x29aa720
template Serialization::OStream& Serialization::operator<< <GameCore::Game::Fallout::NuclearReactors>(Serialization::OStream&, eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator> const&);
// Linux XP2 RVA 0x2a13260
template Serialization::OStream& Serialization::operator<< <GameCore::Game::HistoricalEvent>(Serialization::OStream&, eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator> const&);
// Linux XP2 RVA 0x2118c10
template Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes>(Serialization::OStream&, eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2828f90
template Serialization::OStream& Serialization::operator<< <GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2ab5210
template Serialization::OStream& Serialization::operator<< <GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2a7de60
template Serialization::OStream& Serialization::operator<< <GameCore::Player::TouristCount>(Serialization::OStream&, eastl::vector<GameCore::Player::TouristCount, eastl::allocator> const&);
// Linux XP2 RVA 0x2dce4b0
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes>(Serialization::OStream&, eastl::vector<GameCore::PlayerTypes, eastl::allocator> const&);
// Linux XP2 RVA 0x2de9850
template Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator> const&);
// Linux XP2 RVA 0x2c167a0
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::EspionageBonus>(Serialization::OStream&, eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator> const&);
// Linux XP2 RVA 0x2c16800
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::EspionageTimeReduction>(Serialization::OStream&, eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator> const&);
// Linux XP2 RVA 0x2c442d0
template Serialization::OStream& Serialization::operator<< <GameCore::Unit::InitiationYieldPopulation>(Serialization::OStream&, eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc7c0
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc880
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<bool, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<bool, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2adc820
template Serialization::OStream& Serialization::operator<< <std::int64_t, Types::StaticArray<unsigned int, 64ul> >(Serialization::OStream&, eastl::map<std::int64_t, Types::StaticArray<unsigned int, 64ul>, eastl::less<std::int64_t>, eastl::allocator> const&);
// Linux XP2 RVA 0x2addc70
template Serialization::OStream& Serialization::operator<< <unsigned int, GameCore::Player::DiplomaticModifierTracker>(Serialization::OStream&, eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator> const&);
// Linux XP2 RVA 0x2d1fe70
template Serialization::OStream& Serialization::operator<< <unsigned int>(Serialization::OStream&, eastl::vector<unsigned int, eastl::allocator> const&);
// Linux XP2 RVA 0x282a820
template Serialization::IStream& Serialization::operator>><GameCore::Barbarian::Instance::ClanPlayerStats>(Serialization::IStream&, eastl::vector<GameCore::Barbarian::Instance::ClanPlayerStats, eastl::allocator>&);
// Linux XP2 RVA 0x263e470
template Serialization::IStream& Serialization::operator>><GameCore::Barbarian::UniqueUnitClaimData>(Serialization::IStream&, eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>&);
// Linux XP2 RVA 0x2a17650
template Serialization::IStream& Serialization::operator>><GameCore::BeliefTypes>(Serialization::IStream&, eastl::vector<GameCore::BeliefTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2a17660
template Serialization::IStream& Serialization::operator>><GameCore::BuildingTypes>(Serialization::IStream&, eastl::vector<GameCore::BuildingTypes, eastl::allocator>&);
// Linux XP2 RVA 0x299e7b0
template Serialization::IStream& Serialization::operator>><GameCore::CommemorationTypes>(Serialization::IStream&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2c510c0
template Serialization::IStream& Serialization::operator>><GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x29aa7c0
template Serialization::IStream& Serialization::operator>><GameCore::Game::Fallout::NuclearReactors>(Serialization::IStream&, eastl::vector<GameCore::Game::Fallout::NuclearReactors, eastl::allocator>&);
// Linux XP2 RVA 0x2a13d60
template Serialization::IStream& Serialization::operator>><GameCore::Game::HistoricalEvent>(Serialization::IStream&, eastl::vector<GameCore::Game::HistoricalEvent, eastl::allocator>&);
// Linux XP2 RVA 0x2a38800
template Serialization::IStream& Serialization::operator>><GameCore::Governor::GrievenceScoreModifier>(Serialization::IStream&, eastl::vector<GameCore::Governor::GrievenceScoreModifier, eastl::allocator>&);
// Linux XP2 RVA 0x2119960
template Serialization::IStream& Serialization::operator>><GameCore::GovernorTypes>(Serialization::IStream&, eastl::vector<GameCore::GovernorTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2829130
template Serialization::IStream& Serialization::operator>><GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2ab5270
template Serialization::IStream& Serialization::operator>><GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2a7dec0
template Serialization::IStream& Serialization::operator>><GameCore::Player::TouristCount>(Serialization::IStream&, eastl::vector<GameCore::Player::TouristCount, eastl::allocator>&);
// Linux XP2 RVA 0x2938620
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2dce510
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes>(Serialization::IStream&, eastl::vector<GameCore::PlayerTypes, eastl::allocator>&);
// Linux XP2 RVA 0x2de98c0
template Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, eastl::vector<GameCore::PlotCoord, eastl::allocator>&);
// Linux XP2 RVA 0x2c16860
template Serialization::IStream& Serialization::operator>><GameCore::Unit::EspionageBonus>(Serialization::IStream&, eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>&);
// Linux XP2 RVA 0x2c172c0
template Serialization::IStream& Serialization::operator>><GameCore::Unit::EspionageTimeReduction>(Serialization::IStream&, eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>&);
// Linux XP2 RVA 0x2c44530
template Serialization::IStream& Serialization::operator>><GameCore::Unit::InitiationYieldPopulation>(Serialization::IStream&, eastl::vector<GameCore::Unit::InitiationYieldPopulation, eastl::allocator>&);
// Linux XP2 RVA 0x2adc940
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2adc960
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<bool, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<bool, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2adc950
template Serialization::IStream& Serialization::operator>><std::int64_t, Types::StaticArray<unsigned int, 64ul> >(Serialization::IStream&, eastl::map<std::int64_t, Types::StaticArray<unsigned int, 64ul>, eastl::less<std::int64_t>, eastl::allocator>&);
// Linux XP2 RVA 0x2b981b0
template Serialization::IStream& Serialization::operator>><short>(Serialization::IStream&, eastl::vector<short, eastl::allocator>&);
// Linux XP2 RVA 0x2adeaf0
template Serialization::IStream& Serialization::operator>><unsigned int, GameCore::Player::DiplomaticModifierTracker>(Serialization::IStream&, eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>&);
// Linux XP2 RVA 0x2c026b0
template Serialization::IStream& Serialization::operator>><unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >(Serialization::IStream&, Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 128u, 51u, 0u> >&);
// Linux XP2 RVA 0x2d1fce0
template Serialization::IStream& Serialization::operator>><unsigned int>(Serialization::IStream&, eastl::vector<unsigned int, eastl::allocator>&);
// Linux XP2 RVA 0x28290b0
template Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 1>(Serialization::OStream&, GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> const&);
// Linux XP2 RVA 0x2938690
template Serialization::OStream& Serialization::operator<< <GameCore::Emergency::EmergencySignal>(Serialization::OStream&, eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator> const&);
// Linux XP2 RVA 0x2938630
template Serialization::OStream& Serialization::operator<< <GameCore::Emergency::Instance>(Serialization::OStream&, eastl::list<GameCore::Emergency::Instance, eastl::allocator> const&);
// Linux XP2 RVA 0x282b5d0
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, 1>(Serialization::IStream&, GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>&);
// Linux XP2 RVA 0x2abc770
template Serialization::IStream& Serialization::operator>><GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator> >(Serialization::IStream&, eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::OldPromiseData_Do_Not_Use, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>&);
// Linux XP2 RVA 0x293a210
template Serialization::IStream& Serialization::operator>><GameCore::Emergency::EmergencySignal>(Serialization::IStream&, eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator>&);
// Linux XP2 RVA 0x2939c20
template Serialization::IStream& Serialization::operator>><GameCore::Emergency::Instance>(Serialization::IStream&, eastl::list<GameCore::Emergency::Instance, eastl::allocator>&);
// Linux XP2 RVA 0x2a42ae0
template Serialization::OStream& Serialization::operator<< <unsigned short>(Serialization::OStream&, eastl::vector<unsigned short, eastl::allocator> const&);
// Linux XP2 RVA 0x2a42b40
template Serialization::IStream& Serialization::operator>><unsigned short>(Serialization::IStream&, eastl::vector<unsigned short, eastl::allocator>&);

namespace GameCore::Player {

// Linux XP2 RVA 0x2adae60
AutoVariableString DiplomaticModifierTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("%s %s active, %3.2f current",
        m_modifierName.c_str(), (m_isActive ? "is" : "not"), m_currentValue.AsFloat());
    return text;
}

// Linux XP2 RVA 0x2adb2f0
void DiplomaticModifierTracker::Activate() {
    if (m_isActive) return;
    m_isActive = true;
    m_accumulationTurnCount = 0;
    if (m_initialValue > FixedPoint(0))
        m_currentValue = m_currentValue > m_initialValue ? m_currentValue : m_initialValue;
    else if (m_initialValue < FixedPoint(0))
        m_currentValue = m_currentValue < m_initialValue ? m_currentValue : m_initialValue;
}

// Linux XP2 RVA 0x2adb390
void DiplomaticModifierTracker::Deactivate() {
    if (!m_isActive) return;
    m_isActive = false;
    m_accumulationTurnCount = 0;
    if (m_cooldownTurns <= 0) m_currentValue = 0;
}

} // namespace GameCore::Player
