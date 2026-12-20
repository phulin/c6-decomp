#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitSpyOperationTimeEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class OperationData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitSpyOperationTimeEffect::OperationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    OperationData();
    ~OperationData() override;
private:
    friend class AdjustUnitSpyOperationTimeEffect;
    GameCore::UnitOperationTypes opType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameCore::AI
