#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5450
GameEffectAnalysis::AnalysisData* AdjustDistrictPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2702, 0x33, 0) DistrictPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c5760
bool AdjustDistrictPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
