#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityEntertainmentEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c06b0
GameEffectAnalysis::AnalysisData* AdjustCityEntertainmentEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    EntertainmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5018, 0x33, 0) EntertainmentData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c07a0
bool AdjustCityEntertainmentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;

    const int amount = static_cast<const EntertainmentData*>(baseData)->m_amount;
    const auto value = ValueManager::AmenityValue(
        *analysis.Player, *analysis.City, amount, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityExtraAccumulationEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0830
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityExtraAccumulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAccumulationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1254, 0x33, 0) CityAccumulationData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0920
bool AdjustCityExtraAccumulationEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * const data = static_cast<const CityAccumulationData *>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;

    const City::Resources & cityResources = analysis.City->GetResources();
    for (auto * const & resource : Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceClassTypeHash() != 0xc163880au) continue;

        if (cityResources.CountLocalResourceTypes(
                static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) <= 0) continue;

        const int iBonus = cityResources.CountLocalResourceTypes(
            static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, static_cast<ResourceTypes>(resource->GetCollectionIndex()), iBonus,
            FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0a90
GameEffectAnalysis::AnalysisData* AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    LuxuryDiversityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2597, 0x33, 0) LuxuryDiversityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0b80
bool AdjustCityExtraAmenityForLuxuryDiversityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;

    const auto* data = static_cast<const LuxuryDiversityData*>(baseData);
    const auto amount = data->m_amount * analysis.City->GetResources().CountLocalResources(
        static_cast<GameCore::ResourceClassTypes>(GameCore::Utilities::MakeHash("RESOURCECLASS_LUXURY")));
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityFreePowerEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityFreePowerEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FreePowerData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1330, 0x33, 0) FreePowerData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0d40
bool AdjustCityFreePowerEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (analysis.City) {
        const auto value = ValueManager::PowerValue(*analysis.Player, *analysis.City,
            static_cast<const FreePowerData*>(baseData)->m_amount, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
        return true;
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityGreatPersonEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0de0
GameEffectAnalysis::AnalysisData* AdjustCityGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1361, 0x33, 0) GreatPersonData;
        // XP2 applies the percentage conversion twice before Q8 assignment.
        data->m_percentIncrease = amount * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c0f30
bool AdjustCityGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;
    for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
        if (!row->GetPseudoYieldReference()) continue;
        const auto collectionIndex = row->GetPseudoYieldReference()->GetCollectionIndex();
        if (collectionIndex == UINT32_MAX) continue;
        const auto yield = PseudoYieldTypes(int(collectionIndex));
        const auto currentYield = analysis.City->GetCityBuildAI().GetCityPseudoYield(yield);
        const auto delta = currentYield * static_cast<const GreatPersonData*>(baseData)->m_percentIncrease;
        // Each valid class replaces the score, including any earlier bonus.
        analysis.ExpectedBonusValue = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                delta, yield, analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityGrowthEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c10a0
GameEffectAnalysis::AnalysisData* AdjustCityGrowthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityGrowthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1399, 0x33, 0) CityGrowthData;
        data->m_multiplier = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c11e0
bool AdjustCityGrowthEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityGrowthData*>(baseData);
    if (!data) return false;

    const int STANDARD_SURPLUS_FOOD = 2;
    if (analysis.City) {
        analysis.Yield = static_cast<YieldTypes>(-1);
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                analysis.City->GetGrowth().GetFoodSurplus() * data->m_multiplier,
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    } else {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                data->m_multiplier * FixedPoint{STANDARD_SURPLUS_FOOD},
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityIgnoreStrategicsEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    IgnoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4041, 0x33, 0) IgnoreData;
    data->m_shouldIgnore = amount;
    return data;
}

// Linux XP2 RVA 0x20c13d0
bool AdjustCityIgnoreStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    for (const auto& resource : Definitions::GetResourceDefinitions()) {
        if (!Definition::Utility::IsResourceStrategic(
                static_cast<ResourceTypes>(resource->GetCollectionIndex())))
            continue;

        if (ValueManager::GainResourceValue(
                *analysis.Player,
                static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                1, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon) >
            FixedPoint{0}) {
            const auto currentProduction =
                analysis.City->GetCityBuildAI().GetCityYield(GameCore::YIELD_PRODUCTION);
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    currentProduction, GameCore::YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityInnerDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1590
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityInnerDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    InnerDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4299, 0x33, 0) InnerDefenseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1680
bool AdjustCityInnerDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges &) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().GetAttackStrength(false) > FixedPointT<8>(0) &&
        analysis.City->GetDistrict().GetDefenseStrength(false).AsInt() > 0) {
        analysis.ExpectedBonusValue += static_cast<const InnerDefenseData *>(baseData)->m_amount;
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityOuterDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1720
GameEffectAnalysis::AnalysisData* AdjustCityOuterDefenseEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    OuterDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5214, 0x33, 0) OuterDefenseData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1810
bool AdjustCityOuterDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().HasWalls()) {
        analysis.ExpectedBonusValue += static_cast<const OuterDefenseData*>(baseData)->m_multiplier;
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityPopulationEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1860
GameEffectAnalysis::AnalysisData* AdjustCityPopulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityPopData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3984, 0x33, 0) CityPopData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1950
bool AdjustCityPopulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityPopData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    int foodNeeded = 0;
    for (int extraPop = 0; extraPop < data->m_amount; ++extraPop) {
        foodNeeded += Rules::Economic::Get().GetGrowthThreshold(analysis.City->GetPopulation() + extraPop);
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{foodNeeded}, GameCore::YIELD_FOOD, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
