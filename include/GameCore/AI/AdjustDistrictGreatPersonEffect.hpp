#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDistrictGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct DistrictGppData;
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
    // DWARF: virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const;
    bool AnalyzeDefault(GameModifierAnalysis& analysis, const AnalysisData* baseData) const override;
};

struct AdjustDistrictGreatPersonEffect::DistrictGppData : public GameEffectAnalysis::AnalysisData {
    DistrictGppData();
    ~DistrictGppData() override;
    GameCore::GreatPersonClassTypes m_gppType;  // 0x8
    GameCore::PseudoYieldTypes m_gppYieldType;  // 0xc
    int m_amount;  // 0x10
};

} // namespace GameCore::AI
