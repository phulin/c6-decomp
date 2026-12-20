#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGreatPersonPtsPercentEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct GreatPersonData;
    // XP2 declaration 0x20c6460
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c6550
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGreatPersonPtsPercentEffect::GreatPersonData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de740
    GreatPersonData();
    // XP2 declaration 0x20e14d0
    ~GreatPersonData() override;
    GameCore::GreatPersonClassTypes m_greatPerson;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
