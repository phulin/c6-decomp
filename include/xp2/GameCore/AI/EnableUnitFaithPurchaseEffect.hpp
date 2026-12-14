#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class EnableUnitFaithPurchaseEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class UnitTagData;
    // XP2 declaration 0x20d1a30
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d1b70
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class EnableUnitFaithPurchaseEffect::UnitTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df990
    UnitTagData();
    // XP2 declaration 0x20e1e40
    // XP2 declaration 0x20e1e70
    virtual ~UnitTagData();
private:
    String::Basic m_tag;  // 0x8
};

} // namespace xp2::GameCore::AI
