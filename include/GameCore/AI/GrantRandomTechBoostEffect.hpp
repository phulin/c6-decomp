#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantRandomTechBoostEffect : public GameEffectAnalysis {
    struct BoostData;
public:
    // XP2 declaration 0x20d59c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d5b40
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantRandomTechBoostEffect::BoostData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e00f0
    BoostData();
    // XP2 declaration 0x20e21c0
    ~BoostData() override;
    int m_amount;  // 0x8
    GameCore::EraTypes m_startEra;  // 0xc
    GameCore::EraTypes m_endEra;  // 0x10
};

} // namespace GameCore::AI
