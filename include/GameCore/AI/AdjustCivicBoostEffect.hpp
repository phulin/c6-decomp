#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCivicBoostEffect : public GameEffectAnalysis {
    struct ExtraBoostData;
public:
    // XP2 declaration 0x20c4b20
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c4c10
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCivicBoostEffect::ExtraBoostData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de3d0
    ExtraBoostData();
    // XP2 declaration 0x20e1330
    ~ExtraBoostData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
