#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPillageImprovementModEffect : public GameEffectAnalysis {
public:
    class PillageModData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustPillageImprovementModEffect::PillageModData : public GameEffectAnalysis::AnalysisData {
public:
    PillageModData();
    ~PillageModData() override;
private:
    friend class AdjustPillageImprovementModEffect;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
