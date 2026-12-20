#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerReligiousTourismEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct TourismData;
    // XP2 declaration 0x20c9ed0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c9fa0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustPlayerReligiousTourismEffect::TourismData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20deb20
    TourismData();
    // XP2 declaration 0x20e16f0
    ~TourismData() override;
    bool m_enable;  // 0x8
};

} // namespace GameCore::AI
