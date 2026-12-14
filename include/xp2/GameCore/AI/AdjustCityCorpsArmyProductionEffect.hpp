#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustCityCorpsArmyProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class CorpsDiscountData;
    // XP2 declaration 0x20c0130
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c02d0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCityCorpsArmyProductionEffect::CorpsDiscountData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20ddbc0
    CorpsDiscountData();
    // XP2 declaration 0x20e0eb0
    virtual ~CorpsDiscountData();
private:
    GameCore::FixedPoint m_amount;  // 0x8
    GameCore::DomainTypes m_domain;  // 0xc
};

} // namespace xp2::GameCore::AI
