#include "Platform/Memory.hpp"
#include "GameCore/AI/EnableUnitFaithPurchaseEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/EnableUnitFaithPurchaseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1a30
GameCore::AI::GameEffectAnalysis::AnalysisData * EnableUnitFaithPurchaseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto tag = processor.GetStringValue("Tag", nullptr);
    if (tag.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5910, 0x33, 0) UnitTagData;
    data->m_tag = tag.c_str();
    return data;
}

// Linux XP2 RVA 0x20d1b70
bool EnableUnitFaithPurchaseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(1));
    return true;
}

} // namespace GameCore::AI
