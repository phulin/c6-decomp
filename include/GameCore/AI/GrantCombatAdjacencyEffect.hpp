#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantCombatAdjacencyEffect : public GameEffectAnalysis {
public:
    struct GrantAdjacencyData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantCombatAdjacencyEffect::GrantAdjacencyData : public GameEffectAnalysis::AnalysisData {
    GrantAdjacencyData();
    ~GrantAdjacencyData() override;
    bool m_enable;  // 0x8
};

} // namespace GameCore::AI
