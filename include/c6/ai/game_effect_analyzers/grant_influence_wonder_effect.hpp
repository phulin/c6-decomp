#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceWonderEffect
namespace GameCore::AI {
class GrantInfluenceWonderEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d49c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4ab0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantInfluenceData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData
namespace GameCore::AI {
struct GrantInfluenceWonderEffect::GrantInfluenceData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dffa0
    GrantInfluenceData();
    // XP2 declaration 0x20e20a0
    virtual ~GrantInfluenceData();  // virtual slot 0
    int m_amount;  // offset 0x8
};
}
#endif // XP2 scaffold
