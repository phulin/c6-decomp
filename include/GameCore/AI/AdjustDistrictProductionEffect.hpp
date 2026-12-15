#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct DistrictProductionData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustDistrictProductionEffect::DistrictProductionData : public GameEffectAnalysis::AnalysisData {
    DistrictProductionData();
    ~DistrictProductionData() override;
    GameCore::DistrictTypes DistrictType;  // 0x8
    int ProductionModifier;  // 0xc
};

} // namespace GameCore::AI
