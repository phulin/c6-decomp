#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class PlayerSuzerainFavorMultiplierEffect : public GameEffectAnalysis {
public:
    struct SuzerainFavorMultiplierFavorData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData : public GameEffectAnalysis::AnalysisData {
    SuzerainFavorMultiplierFavorData();
    ~SuzerainFavorMultiplierFavorData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
