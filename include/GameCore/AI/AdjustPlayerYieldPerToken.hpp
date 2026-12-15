#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerYieldPerToken : public GameCore::AI::GameEffectAnalysis {
public:
    struct PlayerYieldData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustPlayerYieldPerToken::PlayerYieldData : public GameEffectAnalysis::AnalysisData {
    PlayerYieldData();
    ~PlayerYieldData() override;
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
