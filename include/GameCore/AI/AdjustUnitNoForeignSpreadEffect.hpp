#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitNoForeignSpreadEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct ForeignSpreadData;
    // XP2 declaration 0x20da5d0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20da6a0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustUnitNoForeignSpreadEffect::ForeignSpreadData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e08e0
    ForeignSpreadData();
    // XP2 declaration 0x20e29f0
    ~ForeignSpreadData() override;
    bool m_noSpread;  // 0x8
};

} // namespace GameCore::AI
