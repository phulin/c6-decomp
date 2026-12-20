#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGovernmentSlotsAllPlayersEffect : public GameEffectAnalysis {
    struct GovernmentData;
public:
    // XP2 declaration 0x20c6690
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c67c0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGovernmentSlotsAllPlayersEffect::GovernmentData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de850
    GovernmentData();
    // XP2 declaration 0x20e14f0
    ~GovernmentData() override;
    int m_amount;  // 0x8
    GameCore::GovernmentSlotTypes m_slotType;  // 0xc
};

} // namespace GameCore::AI
