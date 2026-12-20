#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantAllTechBoostByEra : public GameEffectAnalysis {
    struct EraData;
public:
    // XP2 declaration 0x20d2da0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d2ec0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantAllTechBoostByEra::EraData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dfc90
    EraData();
    // XP2 declaration 0x20e1f40
    ~EraData() override;
    GameCore::EraTypes m_startEra;  // 0x8
    GameCore::EraTypes m_endEra;  // 0xc
};

} // namespace GameCore::AI
