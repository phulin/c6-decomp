#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitMovement : public GameEffectAnalysis {
public:
    class MoveData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitMovement::MoveData : public GameEffectAnalysis::AnalysisData {
public:
    MoveData();
    ~MoveData() override;
private:
    friend class AdjustUnitMovement;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
