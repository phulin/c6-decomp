#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitAttackWallEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AttackData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitAttackWallEffect::AttackData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    AttackData();
    ~AttackData() override;
private:
    friend class AdjustUnitAttackWallEffect;
    bool m_enable;  // 0x8
};

} // namespace GameCore::AI
