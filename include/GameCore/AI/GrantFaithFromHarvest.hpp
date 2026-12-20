#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantFaithFromHarvest : public GameCore::AI::GameEffectAnalysis {
public:
    struct FaithData;
    // XP2 declaration 0x20d56a0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d5790
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantFaithFromHarvest::FaithData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e00b0
    FaithData();
    // XP2 declaration 0x20e2180
    ~FaithData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
