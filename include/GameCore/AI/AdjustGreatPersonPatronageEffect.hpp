#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGreatPersonPatronageEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct PatronageData;
    // XP2 declaration 0x20d3610
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d3740
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGreatPersonPatronageEffect::PatronageData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dfd80
    PatronageData();
    // XP2 declaration 0x20e1fa0
    ~PatronageData() override;
    GameCore::YieldTypes yieldType;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
