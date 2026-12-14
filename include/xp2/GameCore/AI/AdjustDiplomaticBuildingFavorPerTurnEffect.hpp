#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustDiplomaticBuildingFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BuildingFavorPerTurnData;
    // XP2 declaration 0x20c71b0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c72e0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de8d0
    BuildingFavorPerTurnData();
    // XP2 declaration 0x20e1570
    virtual ~BuildingFavorPerTurnData();
private:
    int m_amount;  // 0x8
    GameCore::BuildingTypes m_building;  // 0xc
};

} // namespace xp2::GameCore::AI
