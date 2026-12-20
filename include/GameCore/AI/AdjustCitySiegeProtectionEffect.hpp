#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCitySiegeProtectionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct CitySiegeData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCitySiegeProtectionEffect::CitySiegeData : public GameEffectAnalysis::AnalysisData {
    CitySiegeData();
    ~CitySiegeData() override;
    bool m_protect;  // 0x8
};

} // namespace GameCore::AI
