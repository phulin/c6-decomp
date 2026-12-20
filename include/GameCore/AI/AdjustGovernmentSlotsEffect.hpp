#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGovernmentSlotsEffect : public GameEffectAnalysis {
    struct GovernmentData;
public:
    // XP2 declaration 0x20c7ec0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c7f90
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGovernmentSlotsEffect::GovernmentData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dea10
    GovernmentData();
    // XP2 declaration 0x20e1610
    ~GovernmentData() override;
    GameCore::GovernmentSlotTypes m_slotType;  // 0x8
};

} // namespace GameCore::AI
