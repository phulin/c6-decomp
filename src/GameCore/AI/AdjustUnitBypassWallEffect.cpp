#include "GameCore/AI/AdjustUnitBypassWallEffect.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd2d0
GameEffectAnalysis::AnalysisData* AdjustUnitBypassWallEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<BypassData>();
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data.release();
}

// Linux XP2 RVA 0x20cd390
bool AdjustUnitBypassWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20def00
AdjustUnitBypassWallEffect::BypassData::BypassData() = default;

// Linux XP2 RVA 0x20e1990
AdjustUnitBypassWallEffect::BypassData::~BypassData() = default;

} // namespace GameCore::AI
