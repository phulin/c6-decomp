#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AddReligiousBuildingMultEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BuildingData;
    // XP2 declaration 0x20bd8c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd990
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AddReligiousBuildingMultEffect::BuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd630
    BuildingData();
    // XP2 declaration 0x20e0cf0
    virtual ~BuildingData();
private:
    int m_amount;  // 0x8
    bool m_founderOnly;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace xp2::GameCore::AI
