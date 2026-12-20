#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustFaithDispersalEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct FaithDispersalData;
    // XP2 declaration 0x20c7ca0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c7d90
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustFaithDispersalEffect::FaithDispersalData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de9f0
    FaithDispersalData();
    // XP2 declaration 0x20e15f0
    ~FaithDispersalData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
