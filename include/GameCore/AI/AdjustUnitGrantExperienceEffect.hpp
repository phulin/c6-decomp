#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitGrantExperienceEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class XpData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitGrantExperienceEffect::XpData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    XpData();
    ~XpData() override;
private:
    friend class AdjustUnitGrantExperienceEffect;
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
