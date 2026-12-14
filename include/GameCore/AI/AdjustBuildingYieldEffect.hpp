#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBuildingYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BuildingYieldData;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustBuildingYieldEffect::BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    BuildingYieldData();
    virtual ~BuildingYieldData();
private:
    friend class AdjustBuildingYieldEffect;
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    int m_amount;  // 0x10
};

} // namespace GameCore::AI
