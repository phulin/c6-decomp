#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityProductionBuilding.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1a40
GameEffectAnalysis::AnalysisData* AdjustCityProductionBuilding::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1587, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1b30
bool AdjustCityProductionBuilding::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.5f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityProductionDistrict.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1c00
GameEffectAnalysis::AnalysisData* AdjustCityProductionDistrict::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1617, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1cf0
bool AdjustCityProductionDistrict::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.25f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityProductionUnit.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1dc0
GameEffectAnalysis::AnalysisData* AdjustCityProductionUnit::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6514, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1eb0
bool AdjustCityProductionUnit::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.5f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1f80
GameEffectAnalysis::AnalysisData* AdjustCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1690, 0x33, 0) CityPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c20e0
bool AdjustCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityRangeStrikeEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c20f0
GameEffectAnalysis::AnalysisData* AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityRangeStrikeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1716, 0x33, 0) CityRangeStrikeData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c21e0
bool AdjustCityRangeStrikeEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityRangeStrikeData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    if (analysis.City->GetDistrict().GetAttackStrength(false).AsInt() > 0) {
        analysis.ExpectedBonusValue +=
            analysis.City->GetDistrict().GetAttackStrength(false).AsInt() * data->m_multiplier / 100;
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/AdjustCityReligiousPressureEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2280
GameEffectAnalysis::AnalysisData* AdjustCityReligiousPressureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityReligionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4346, 0x33, 0) CityReligionData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c23c0
bool AdjustCityReligiousPressureEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* const data = static_cast<const CityReligionData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    if (analysis.Player->GetReligiousAI().GetFavoredReligion() == GameCore::ReligionTypes(-1))
        return true;
    if (analysis.City->GetReligion().GetMajorityReligion() !=
        analysis.Player->GetReligiousAI().GetFavoredReligion()) return true;

    analysis.ExpectedBonusValue +=
        (data->m_amount * analysis.City->GetReligion().GetPressureFromCity()).AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCitySiegeProtectionEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2490
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySiegeProtectionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySiegeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1784, 0x33, 0) CitySiegeData;
    data->m_protect = amount;
    return data;
}

// Linux XP2 RVA 0x20c2560
bool AdjustCitySiegeProtectionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City) {
        const auto* const cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase()
            .GetKnownCity(analysis.City->GetComponentID());
        if (cityKnowledge) {
            if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.2f}).AsInt());
            } else {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f}).AsInt());
            }
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCitySpyDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySpyDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1824, 0x33, 0) CitySpyData;
        data->m_amount = float(amount) * 0.01f;
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c2780
bool AdjustCitySpyDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const int count = analysis.City->GetDistricts().GetNumDistricts(true, true, false, true, false);
    // The native 0.001f coefficient quantizes to zero in Q8.
    const auto value = ValueManager::CityValue(*known, analysis.Player) *
                       FixedPoint{count} * FixedPoint{0.001f};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
