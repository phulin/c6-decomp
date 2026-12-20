#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitBypassWallEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BypassData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitBypassWallEffect::BypassData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    BypassData();
    ~BypassData() override;
private:
    friend class AdjustUnitBypassWallEffect;
    bool m_enable;  // 0x8
};

} // namespace GameCore::AI
