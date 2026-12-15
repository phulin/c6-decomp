#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustMoveAndAttackEffect : public GameEffectAnalysis {
public:
    class AttackData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustMoveAndAttackEffect::AttackData : public GameEffectAnalysis::AnalysisData {
public:
    AttackData();
    ~AttackData() override;
private:
    friend class AdjustMoveAndAttackEffect;
    bool m_enable;  // 0x8
};

} // namespace GameCore::AI
