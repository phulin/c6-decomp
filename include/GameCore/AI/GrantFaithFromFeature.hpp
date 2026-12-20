#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantFaithFromFeature : public GameCore::AI::GameEffectAnalysis {
public:
    struct FaithData;
    // XP2 declaration 0x20d5830
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d5920
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantFaithFromFeature::FaithData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e00d0
    FaithData();
    // XP2 declaration 0x20e21a0
    ~FaithData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
