#include "Platform/Memory.hpp"
#include "GameCore/AI/CityDistrictProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd1c0
GameEffectAnalysis::AnalysisData* CityDistrictProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const FixedPoint multiplier{float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f};
    if (multiplier != FixedPoint{0}) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            316, 0x33, 0) DistrictProductionData;
        data->m_multiplier = multiplier;
    }
    return data;
}

} // namespace GameCore::AI
