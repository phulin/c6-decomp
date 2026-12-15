#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustParadropEffect : public GameEffectAnalysis {
public:
    class ParadropData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustParadropEffect::ParadropData : public GameEffectAnalysis::AnalysisData {
public:
    ParadropData();
    ~ParadropData() override;
private:
    friend class AdjustParadropEffect;
    bool m_paradrop;  // 0x8
};

} // namespace GameCore::AI
