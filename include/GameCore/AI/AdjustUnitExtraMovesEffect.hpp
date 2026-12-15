#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitExtraMovesEffect : public GameEffectAnalysis {
public:
    class MoveData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitExtraMovesEffect::MoveData : public GameEffectAnalysis::AnalysisData {
public:
    MoveData();
    ~MoveData() override;
private:
    friend class AdjustUnitExtraMovesEffect;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
