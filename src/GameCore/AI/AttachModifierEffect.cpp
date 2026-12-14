#include "GameCore/AI/AttachModifierEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd430
GameEffectAnalysis::AnalysisData* AttachModifierEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto id = processor.GetStringValue("ModifierId", nullptr);
    if (id.empty()) return nullptr;
    auto data = std::make_unique<ModifierData>();
    auto* game = Context::Globals::GetGame();
    if (auto definition = game->effects->GetModifierSystem().GetModifierDefinition(id))
        game->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
            std::make_shared<Simulation::Modifiers::DefinitionRef>(definition), data->m_subModifier);
    return data.release();
}

// Linux XP2 RVA 0x20bd5d0
bool AttachModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData) return false;
    GameModifierAnalysis nested(analysis);
    const auto& modifier = static_cast<const ModifierData*>(baseData)->m_subModifier;
    if (!GameEffectAnalyzer::AnalyzeModifier(nested, modifier, changes)) return false;
    analysis.ExpectedBonusValue = nested.ExpectedBonusValue;
    return true;
}

// Linux XP2 RVA 0x20dd330
AttachModifierEffect::ModifierData::ModifierData() = default;

// Linux XP2 RVA 0x20e0c80
// Linux XP2 RVA 0x20e0cb0
AttachModifierEffect::ModifierData::~ModifierData() = default;

} // namespace GameCore::AI
