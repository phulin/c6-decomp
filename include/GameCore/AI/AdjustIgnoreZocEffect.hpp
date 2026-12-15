#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustIgnoreZocEffect : public GameEffectAnalysis {
public:
    class IgnoreData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustIgnoreZocEffect::IgnoreData : public GameEffectAnalysis::AnalysisData {
public:
    IgnoreData();
    ~IgnoreData() override;
private:
    friend class AdjustIgnoreZocEffect;
    bool m_ignore;  // 0x8
};

} // namespace GameCore::AI
