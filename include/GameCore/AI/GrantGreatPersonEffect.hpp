#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct GrantGreatPersonData;
    // XP2 declaration 0x20d4fd0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20d50a0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantGreatPersonEffect::GrantGreatPersonData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e0030
    GrantGreatPersonData();
    // XP2 declaration 0x20e2100
    ~GrantGreatPersonData() override;
    GameCore::GreatPersonClassTypes m_gpClass;  // 0x8
};

} // namespace GameCore::AI
