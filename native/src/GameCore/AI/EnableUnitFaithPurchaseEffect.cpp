#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1a30
GameCore::AI::GameEffectAnalysis::AnalysisData * EnableUnitFaithPurchaseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto tag = processor.GetStringValue("Tag", nullptr);
    if (tag.empty()) return nullptr;
    auto data = std::make_unique<UnitTagData>();
    data->m_tag = tag.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20d1b70
bool EnableUnitFaithPurchaseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(1));
    return true;
}

} // namespace GameCore::AI
