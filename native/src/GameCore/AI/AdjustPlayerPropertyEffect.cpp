#include "GameCore/AI/AdjustPlayerPropertyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca530
GameEffectAnalysis::AnalysisData* AdjustPlayerPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto data = std::make_unique<PlayerPropertyData>();
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data.release();
}

// Linux XP2 RVA 0x20ca690
bool AdjustPlayerPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI
