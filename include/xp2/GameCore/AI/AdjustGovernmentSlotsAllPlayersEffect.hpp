#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustGovernmentSlotsAllPlayersEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class GovernmentData;
    // XP2 declaration 0x20c6690
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c67c0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustGovernmentSlotsAllPlayersEffect::GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de850
    GovernmentData();
    // XP2 declaration 0x20e14f0
    virtual ~GovernmentData();
private:
    int m_amount;  // 0x8
    GameCore::GovernmentSlotTypes m_slotType;  // 0xc
};

} // namespace xp2::GameCore::AI
