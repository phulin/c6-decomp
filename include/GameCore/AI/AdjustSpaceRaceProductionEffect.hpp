#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustSpaceRaceProductionEffect : public GameEffectAnalysis {
    struct AdjustSpaceRaceData;
public:
    // XP2 declaration 0x20cc220
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20cc360
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dedd0
    AdjustSpaceRaceData();
    // XP2 declaration 0x20e18d0
    ~AdjustSpaceRaceData() override;
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
