#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustDistrictCreationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class DistrictCreationData;
    // XP2 declaration 0x20c6df0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7020
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustDistrictCreationEffect::DistrictCreationData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8b0
    DistrictCreationData();
    // XP2 declaration 0x20e1550
    virtual ~DistrictCreationData();
private:
    GameCore::YieldTypes m_yield;  // 0x8
    GameCore::DistrictTypes m_district;  // 0xc
    int m_amount;  // 0x10
    bool m_yieldFromAppeal;  // 0x14
    bool m_replaceImprovement;  // 0x15
    GameCore::ImprovementTypes m_improvement;  // 0x18
};

} // namespace xp2::GameCore::AI
