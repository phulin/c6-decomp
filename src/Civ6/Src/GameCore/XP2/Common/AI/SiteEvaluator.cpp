#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace Serialization {

// Linux XP2 RVA 0x2191a70
OStream& operator<<(OStream& saveTo, const GameCore::AI::SiteEvaluationJob& readFrom) {
    const int version = 1;
    saveTo << version;
    EnumToStream(saveTo, readFrom.m_playerId);
    saveTo << readFrom.m_scanSize;
    saveTo << readFrom.m_regionId;
    saveTo << readFrom.m_settleSpot;
    saveTo << readFrom.m_results;
    saveTo << readFrom.m_hasGoodSpot;
    saveTo << readFrom.m_completed;
    return saveTo;
}

// Linux XP2 RVA 0x2191af0
IStream& operator>>(IStream& loadFrom, GameCore::AI::SiteEvaluationJob& writeTo) {
    int version;
    loadFrom >> version;
    EnumFromStream(loadFrom, writeTo.m_playerId);
    loadFrom >> writeTo.m_scanSize;
    loadFrom >> writeTo.m_regionId;
    loadFrom >> writeTo.m_settleSpot;
    loadFrom >> writeTo.m_results;
    loadFrom >> writeTo.m_hasGoodSpot;
    loadFrom >> writeTo.m_completed;
    writeTo.m_planner = &GameCore::Player::Manager::GetInstance().GetPlayer(writeTo.m_playerId)
                             .GetGrandStrategicAI().GetCityPlanner();
    return loadFrom;
}

// Linux XP2 RVA 0x2191b90
OStream& operator<<(OStream& stream, const GameCore::AI::PlotEvaluation& value) {
    const int version = 5;
    stream << version;
    stream << value.Location;
    stream << value.MyNearestCity;
    stream << value.NearestEnemyCity;
    stream << value.Danger;
    stream << value.CulturalPressure;
    stream << value.IsCoastal;
    stream << value.HasFreshWater;
    stream << value.IsValid;
    stream << value.NewResourcesInInnerRing;
    stream << value.PlotScore;
    stream << value.InnerRingYield;
    stream << value.FullCityYield;
    stream << value.NumTerrains;
    WriteIndexHashArray(stream, value.NumResourcesInnerRing.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.NumResources.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.NumFeatures.data(),
                        GameCore::Definitions::GetFeatureDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2191cd0
IStream& operator>>(IStream& stream, GameCore::AI::PlotEvaluation& value) {
    int version;
    stream >> version;
    stream >> value.Location;
    stream >> value.MyNearestCity;
    stream >> value.NearestEnemyCity;
    ReadVersioned(stream, value.Danger, version, 3, 0);
    ReadVersioned(stream, value.CulturalPressure, version, 5, 0);
    stream >> value.IsCoastal;
    stream >> value.HasFreshWater;
    stream >> value.IsValid;
    stream >> value.NewResourcesInInnerRing;
    stream >> value.PlotScore;
    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.InnerRingYield, true);
    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.FullCityYield, true);
    ReadVersioned(stream, value.NumTerrains, version, 4, decltype(value.NumTerrains)(0));
    if (version <= 3) {
        const int OLD_NUM_TERRAIN_TYPES = 18;
        int temp[OLD_NUM_TERRAIN_TYPES];
        ReadArray(stream, temp, OLD_NUM_TERRAIN_TYPES);
    }
    const unsigned int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
    const unsigned int numFeatures = GameCore::Definitions::GetFeatureDefinitions().GetCount();
    value.NumResourcesInnerRing.assign(numResources, 0);
    value.NumResources.assign(numResources, 0);
    value.NumFeatures.assign(numFeatures, 0);
    ReadIndexHashArray(stream, value.NumResourcesInnerRing.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArray(stream, value.NumResources.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    ReadIndexHashArrayVersioned(stream, value.NumFeatures.data(),
                                GameCore::Definitions::GetFeatureDefinitions(), version, 2, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2191fa0
AutoVariableString CitySiteEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Condition %d, Threshold %d, Value %d, Yields: ",
        Condition, ThresholdValue, Value);
    AutoVariable::toStringVec(text, YieldValues);
    text.append("Resources: ");
    AutoVariable::toStringVec(text, ResourceValues);
    text.append("Features: ");
    AutoVariable::toStringVec(text, FeatureValues);
    text.append("Resource classes: ");
    AutoVariable::toStringVec(text, ResourceClassValues);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2191f50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySiteEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::AI {

// Linux XP2 RVA 0x2192370
void PlotEvaluation::Initialize() {
    const auto resources = Definitions::GetResourceDefinitions().GetCount();
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    NumResourcesInnerRing.assign(resources, 0);
    NumResources.assign(resources, 0);
    NumFeatures.assign(features, 0);
    Reset();
}

// Linux XP2 RVA 0x2192400
void PlotEvaluation::Reset() {
    Location.SetInvalid();
    Continent = static_cast<ContinentTypes>(-1);
    InnerRingYield.Reset(0);
    FullCityYield.Reset(0);
    NumTerrains.Reset(0);
    NewResourcesInInnerRing = 0;
    MyNearestCity = NearestEnemyCity = Danger = CulturalPressure = 0;
    IsCoastal = HasFreshWater = IsValid = false;
    std::fill(NumResourcesInnerRing.begin(), NumResourcesInnerRing.end(), 0);
    std::fill(NumResources.begin(), NumResources.end(), 0);
    std::fill(NumFeatures.begin(), NumFeatures.end(), 0);
}

// Linux XP2 RVA 0x21920b0
AutoVariableString PlotEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Plot %d, %d, Continent %d, Nearest City %d, enemy %d, danger %d, pressure %d, %s coastal, %s freshwater, %s valid, %d new resources, Score %d, Inner ring yield: ",
        Location.x, Location.y, Continent, MyNearestCity, NearestEnemyCity, Danger,
        CulturalPressure, (IsCoastal ? "Is" : "Not"), (HasFreshWater ? "Is" : "Not"),
        (IsValid ? "Is" : "Not"), PlotScore.AsInt(), NewResourcesInInnerRing);
    for (int yield = 0; yield < NUM_YIELD_TYPES; ++yield) {
        text << InnerRingYield[yield];
        text << FullCityYield[yield];
    }
    for (uint terrain = 0; terrain < NumTerrains.get().size(); ++terrain) text << NumTerrains[terrain];
    text << NumResourcesInnerRing;
    text << NumResources;
    text << NumFeatures;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2192060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PlotEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
extern CitySiteConditions YIELD_TOTAL;
extern CitySiteConditions YIELD_INNER;
extern CitySiteConditions SPECIFIC_RESOURCE;
extern CitySiteConditions SPECIFIC_FEATURE;
extern CitySiteConditions RESOURCE_CLASS;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2192520
CitySiteEvaluation::CitySiteEvaluation() : ThresholdValue(0), Value(0) {
    ResourceValues.assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    FeatureValues.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
    YieldValues.assign(Definitions::GetYieldDefinitions().GetCount(), 0);
    ResourceClassValues.assign(3, 0);
}

// Linux XP2 RVA 0x2192660
void CitySiteEvaluation::AddSubValue(int value, const ::String::Basic & subType) {
    if (Condition == YIELD_TOTAL || Condition == YIELD_INNER) {
        if (const auto* yield = Definitions::GetYieldDefinitions().Find(
                Utilities::MakeHash(subType.c_str())))
            YieldValues[yield->GetCollectionIndex()] += value;
        return;
    }
    if (Condition == SPECIFIC_RESOURCE) {
        if (const auto* resource = Definitions::GetResourceDefinitions().Find(
                Utilities::MakeHash(subType.c_str())))
            ResourceValues[resource->GetCollectionIndex()] += value;
        return;
    }
    if (Condition == SPECIFIC_FEATURE) {
        const auto& features = Definitions::GetFeatureDefinitions();
        const auto* matchedFeature = features.Find(Utilities::MakeHash(subType.c_str()));
        if (!matchedFeature) return;
        if (matchedFeature->IsNaturalWonder()) {
            const auto& allFeatures = Definitions::GetFeatureDefinitions();
            for (const auto& feature : allFeatures) {
                if (feature->IsNaturalWonder())
                    FeatureValues[matchedFeature->GetCollectionIndex()] += value;
            }
        } else {
            FeatureValues[matchedFeature->GetCollectionIndex()] += value;
        }
        return;
    }
    if (Condition == RESOURCE_CLASS) {
        const auto hash = Utilities::MakeHash(subType.c_str());
        if (hash == Utilities::MakeHash("RESOURCECLASS_BONUS")) ResourceClassValues[0] += value;
        else if (hash == Utilities::MakeHash("RESOURCECLASS_LUXURY")) ResourceClassValues[1] += value;
        else if (hash == Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) ResourceClassValues[2] += value;
    }
}

} // namespace GameCore::AI

namespace GameCore { extern int NUM_YIELD_TYPES; }

// Linux XP2 RVA 0x21922a0
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::AI::SiteEvaluationJob& readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2192860
SiteEvaluationJob::SiteEvaluationJob()
    : m_playerId(PlayerTypes(-1)), m_scanSize(0), m_regionId(static_cast<IDType>(-1)), m_completed(false),
      m_planner(nullptr) {}

// Linux XP2 RVA 0x21928d0
// Linux XP2 RVA 0x2192930
SiteEvaluationJob::~SiteEvaluationJob() {
    Reset();
}

// Linux XP2 RVA 0x2192960
void SiteEvaluationJob::Initialize(PlayerTypes owner, IDType regionId) {
    m_playerId = owner;
    const Map::Region::Instance* region = Context::Globals::GetMap()->GetRegions().Get(regionId);
    const auto resources = Definitions::GetResourceDefinitions().GetCount();
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    if (region && region->GetPlotCount() != m_scanSize) {
        Reset();
        m_scanSize = region->GetPlotCount();
        m_results.resize(m_scanSize);
        for (PlotEvaluation& evaluation : m_results) {
            evaluation.NumResourcesInnerRing.assign(resources, 0);
            evaluation.NumResources.assign(resources, 0);
            evaluation.NumFeatures.assign(features, 0);
        }
    }

    m_regionId = regionId;
    m_hasGoodSpot = false;
    m_planner = &Context::Globals::GetPlayer(owner).GetGrandStrategicAI().GetCityPlanner();
    for (PlotEvaluation& evaluation : m_results) evaluation.Reset();
}

// Linux XP2 RVA 0x2192b10
void SiteEvaluationJob::Execute(const uint32 threadId) {
    if (m_regionId != static_cast<IDType>(-1)) {
        const Map::IInstance* map = Context::Globals::GetMap();
        int numPlots = 0;
        for (int i = 0; i < map->GetPlotCount(); ++i) {
            const Map::Plot::Instance* plot = map->GetPlotUnchecked(i);
            if (plot && plot->GetRegion() && plot->GetRegion()->GetID() == m_regionId)
                EvaluatePlot(plot, m_results[numPlots++]);
        }
        for (int i = 0; i < numPlots; ++i)
            m_results[i].PlotScore = m_planner->ScorePlot(m_results[i], nullptr).Value();
    }

    // Linux XP2 RVA 0x2193ac0
    std::stable_sort(m_results.begin(), m_results.end(),
                     [](const PlotEvaluation& a, const PlotEvaluation& b) { return a.PlotScore > b.PlotScore; });
    if (m_results[0].IsValid && m_results[0].PlotScore >= FixedPoint(0)) {
        m_hasGoodSpot = true;
        m_settleSpot = m_results[0].Location;
    }
    m_completed = true;
}

// Linux XP2 RVA 0x2192d40
bool SiteEvaluationJob::EvaluatePlot(const Map::Plot::Instance* plot, PlotEvaluation& eval) const {
    eval.Reset();
    eval.Location = plot->GetLocation();
    eval.IsValid = true;
    if (eval.NumResources.size() == 0) return false;

    const Player::Instance& player = Context::Globals::GetPlayer(m_playerId);
    const auto& visibility = Context::Globals::GetPlayerVisibility(player.GetID());
    if (!plot || !visibility.IsRevealed(plot->GetLocation()) || !CanFoundCity(plot)) {
        eval.IsValid = false;
        return false;
    }

    if (plot->IsCoastalLand(-1)) eval.IsCoastal = true;
    if (plot->IsFreshWater()) eval.HasFreshWater = true;
    std::fill(eval.NumResourcesInnerRing.begin(), eval.NumResourcesInnerRing.end(), 0);
    std::fill(eval.NumResources.begin(), eval.NumResources.end(), 0);
    std::fill(eval.NumFeatures.begin(), eval.NumFeatures.end(), 0);

    const Map::IInstance* map = Context::Globals::GetMap();
    for (const City::Instance& city : player.GetCities().GetList())
        eval.MyNearestCity = map->GetPlotDistance(city.GetLocation(), plot->GetLocation());

    const int SCAN_RANGE = 5;
    for (int dx = -SCAN_RANGE; dx <= SCAN_RANGE; ++dx) {
        for (int dy = -SCAN_RANGE; dy <= SCAN_RANGE; ++dy) {
            const Map::Plot::Instance* cell =
                map->GetPlotFromDeltaWithRangeCheck(plot->GetLocation(), dx, dy, SCAN_RANGE);
            if (!cell || !visibility.IsRevealed(cell->GetLocation())) continue;
            const int distance = map->GetPlotDistance(plot->GetLocation(), cell->GetLocation());
            if (distance > SCAN_RANGE) continue;

            ++eval.NumTerrains[static_cast<int>(cell->GetTerrainType())];
            if (cell->GetOwner() != PlayerTypes(-1) && cell->GetOwner() != m_playerId) {
                if (cell->IsCity()) eval.NearestEnemyCity = std::min(distance, eval.NearestEnemyCity);
                continue;
            }
            if (distance == 0 || distance > Context::Globals::GetParameters()->CITY_MIN_RANGE()) continue;

            for (int yield = 0; yield < NUM_YIELD_TYPES; ++yield) {
                const int amount = CalculatePotentialYield(cell, static_cast<YieldTypes>(yield));
                eval.FullCityYield[yield] += amount;
                if (distance == 1) eval.InnerRingYield[yield] += amount;
            }

            const ResourceTypes resource = player.GetResources().GetVisibleResource(cell->GetResourceType());
            if (resource != ResourceTypes(-1)) {
                eval.NumResources[static_cast<int>(resource)] += cell->GetResourceCount();
                if (distance == 1) {
                    if (player.GetResources().GetResourceAmount(
                            resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) == 0)
                        ++eval.NewResourcesInInnerRing;
                    eval.NumResourcesInnerRing[static_cast<int>(resource)] += cell->GetResourceCount();
                }
            }

            const FeatureTypes feature = cell->GetFeatureType();
            if (distance <= 2 && feature != FeatureTypes(-1)) ++eval.NumFeatures[static_cast<int>(feature)];
        }
    }
    return true;
}

// Linux XP2 RVA 0x2193240
bool SiteEvaluationJob::CanFoundCity(const Map::Plot::Instance* plot) const {
    if (!plot) return false;
    return City::Placement::IsValidFoundLocation(m_playerId, plot->GetLocation());
}

// Linux XP2 RVA 0x2193280
int SiteEvaluationJob::CalculatePotentialYield(const Map::Plot::Instance* plot, YieldTypes yield) const {
    return plot->GetYield(yield, Context::Globals::GetPlayer(m_playerId).GetID(), true);
}

// Linux XP2 RVA 0x21932b0
int SiteEvaluationJob::GetBestImprovementFor(YieldTypes yield, const PlotCoord& coord, TerrainTypes terrain,
                                             FeatureTypes feature, ResourceTypes resource) const {
    int best = 0;
    const auto& improvementYields = Context::Globals::GetMap()->GetImprovementYields();
    if (resource != ResourceTypes(-1)) {
        for (const auto& improvement :
             Definitions::GetResourceDefinitions().At(static_cast<uint>(resource))->GetImprovementCollection()) {
            const auto type = static_cast<ImprovementTypes>(
                improvement->GetImprovementReference()->GetCollectionIndex());
            best = std::max(improvementYields.GetYieldFrom(type, yield, coord), best);
        }
    } else {
        for (const auto& improvement :
             Definitions::GetTerrainDefinitions().At(static_cast<uint>(terrain))->GetImprovementCollection()) {
            const auto type = static_cast<ImprovementTypes>(
                improvement->GetImprovementReference()->GetCollectionIndex());
            best = std::max(improvementYields.GetYieldFrom(type, yield, coord), best);
        }
    }
    return best;
}

// Linux XP2 RVA 0x21933d0
void SiteEvaluationJob::Log() const {
    const auto logId = Utilities::MakeHash("PLAYER_SETTLEMENT_ANALYSIS_LOG_ID");
    if (!Context::Globals::GetLogging()->GetTypeLevel(logId)) return;
    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(logId)) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        AutoVariableString innerYields;
        AutoVariableString totalYields;
        ::String::Basic terrains;
        ::String::Basic resourcesInner;
        ::String::Basic resourcesTotal;
        ::String::Basic features;
        terrains.Reserve(18 * 4);
        resourcesInner.Reserve(Definitions::GetResourceDefinitions().GetCount() * 4);
        resourcesTotal.Reserve(Definitions::GetResourceDefinitions().GetCount() * 4);
        features.Reserve(Definitions::GetFeatureDefinitions().GetCount() * 4);

        ::String::Basic item;
        for (const PlotEvaluation& evaluation : m_results) {
            innerYields << evaluation.InnerRingYield;
            totalYields << evaluation.FullCityYield;
            terrains.Empty();
            for (uint i = 0; i < 18; ++i) {
                item.Format("%d-", evaluation.NumTerrains[i]);
                terrains += item;
            }
            resourcesInner.Empty();
            resourcesTotal.Empty();
            for (uint i = 0; i < Definitions::GetResourceDefinitions().GetCount(); ++i) {
                item.Format("%d-", evaluation.NumResourcesInnerRing[i]);
                resourcesInner += item;
                item.Format("%d-", evaluation.NumResources[i]);
                resourcesTotal += item;
            }
            features.Empty();
            for (uint i = 0; i < Definitions::GetFeatureDefinitions().GetCount(); ++i) {
                item.Format("%d-", evaluation.NumFeatures[i]);
                features += item;
            }
            log->Message("%d, %d, %d, %d-%d, %s, %s, %s, %d, %d, %s, %s, %s, %d, %s, %s, %s", turn, m_playerId,
                         m_regionId, evaluation.Location.x, evaluation.Location.y, innerYields.c_str(),
                         totalYields.c_str(), terrains.c_str(), evaluation.MyNearestCity,
                         evaluation.NearestEnemyCity, evaluation.IsCoastal ? "True" : "False",
                         evaluation.HasFreshWater ? "True" : "False", evaluation.IsValid ? "True" : "False",
                         evaluation.NewResourcesInInnerRing, resourcesInner.c_str(), resourcesTotal.c_str(),
                         features.c_str());
        }
    }
}

// Linux XP2 RVA 0x21922f0
AutoVariableString SiteEvaluationJob::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Player %d, Region %d, %s good spot %d %d", m_playerId, m_regionId,
                 m_hasGoodSpot ? "Has" : "Does not have", m_settleSpot.x, m_settleSpot.y);
    return text;
}

// Linux XP2 RVA 0x2192900
void SiteEvaluationJob::Reset() {
    m_results.clear();
    m_scanSize = 0;
    m_regionId = static_cast<IDType>(-1);
    m_hasGoodSpot = false;
    m_completed = false;
}

// Linux XP2 RVA 0x2192950
void SiteEvaluationJob::ResetTurn() {
    m_hasGoodSpot = false;
    m_completed = false;
}

} // namespace GameCore::AI
