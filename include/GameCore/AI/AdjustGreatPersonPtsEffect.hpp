#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGreatPersonPtsEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct GreatPersonData;
    // XP2 declaration 0x20c6260
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20c6390
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGreatPersonPtsEffect::GreatPersonData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de6b0
    GreatPersonData();
    // XP2 declaration 0x20e14b0
    ~GreatPersonData() override;
    GameCore::GreatPersonClassTypes m_greatPerson;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
