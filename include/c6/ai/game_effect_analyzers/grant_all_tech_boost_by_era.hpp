#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantAllTechBoostByEra
namespace GameCore::AI {
class GrantAllTechBoostByEra : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d2da0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d2ec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct EraData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantAllTechBoostByEra::EraData
namespace GameCore::AI {
struct GrantAllTechBoostByEra::EraData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfc90
    EraData();
    // XP2 declaration 0x20e1f40
    virtual ~EraData();  // virtual slot 0
    GameCore::EraTypes m_startEra;  // offset 0x8
    GameCore::EraTypes m_endEra;  // offset 0xc
};
}
#endif // XP2 scaffold
