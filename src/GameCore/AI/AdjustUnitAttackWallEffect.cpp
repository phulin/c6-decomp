#include "GameCore/AI/AdjustUnitAttackWallEffect.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdaa0
GameEffectAnalysis::AnalysisData* AdjustUnitAttackWallEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<AttackData>();
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data.release();
}

// Linux XP2 RVA 0x20cdb60
bool AdjustUnitAttackWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20defb0
AdjustUnitAttackWallEffect::AttackData::AttackData() = default;

// Linux XP2 RVA 0x20e1a00
AdjustUnitAttackWallEffect::AttackData::~AttackData() = default;

} // namespace GameCore::AI
