#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDiplomaticBuildingFavorPerTurnEffect : public GameEffectAnalysis {
public:
    struct BuildingFavorPerTurnData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData : public GameEffectAnalysis::AnalysisData {
    BuildingFavorPerTurnData();
    ~BuildingFavorPerTurnData() override;
    int m_amount;  // 0x8
    BuildingTypes m_building;  // 0xc
};

} // namespace GameCore::AI
