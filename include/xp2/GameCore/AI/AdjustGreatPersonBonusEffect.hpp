#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustGreatPersonBonusEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class GpBonusData;
    // XP2 declaration 0x20c86e0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c8880
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustGreatPersonBonusEffect::GpBonusData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dea70
    GpBonusData();
    // XP2 declaration 0x20e1670
    virtual ~GpBonusData();
private:
    GameCore::FixedPoint m_percentageBonus;  // 0x8
    GameCore::GovernmentBonusTypes m_bonusType;  // 0xc
};

} // namespace xp2::GameCore::AI
