#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1a30
GameEffectAnalysis::AnalysisData* EnableUnitFaithPurchaseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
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
    Simulation::YieldAnalysis::Accumulate(analysis, 1);
    return true;
}

// Linux XP2 RVA 0x20df990
EnableUnitFaithPurchaseEffect::UnitTagData::UnitTagData() = default;

// Linux XP2 RVA 0x20e1e40
// Linux XP2 RVA 0x20e1e70
EnableUnitFaithPurchaseEffect::UnitTagData::~UnitTagData() = default;

} // namespace GameCore::AI
