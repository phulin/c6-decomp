#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustNumberStolenTechsEffect : public GameEffectAnalysis {
    struct SpyBonusData;
public:
    // XP2 declaration 0x20d91d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d92c0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustNumberStolenTechsEffect::SpyBonusData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e06f0
    SpyBonusData();
    // XP2 declaration 0x20e28f0
    ~SpyBonusData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
