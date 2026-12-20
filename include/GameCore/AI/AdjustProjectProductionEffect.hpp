#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustProjectProductionEffect : public GameEffectAnalysis {
    struct ProjectProductionData;
public:
    // XP2 declaration 0x20cb460
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20cb5d0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustProjectProductionEffect::ProjectProductionData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20decb0
    ProjectProductionData();
    // XP2 declaration 0x20e1850
    ~ProjectProductionData() override;
    GameCore::FixedPoint m_amount;  // 0x8
    GameCore::ProjectTypes m_project;  // 0xc
};

} // namespace GameCore::AI
