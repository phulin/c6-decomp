#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitPropertyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfb00
GameEffectAnalysis::AnalysisData* AdjustUnitPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5386, 0x33, 0) UnitPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20cfc60
bool AdjustUnitPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
