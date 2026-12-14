#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustPlayerYieldPerGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class YieldChangeData;
    // XP2 declaration 0x20d7c80
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d7e30
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0300
    YieldChangeData();
    // XP2 declaration 0x20e2320
    virtual ~YieldChangeData();
private:
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::ResourceTypes m_resource;  // 0x10
    GameCore::GreatPersonClassTypes m_gpType;  // 0x14
};

} // namespace xp2::GameCore::AI
