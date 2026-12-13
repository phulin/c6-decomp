#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::GrantCombatAdjacencyEffect
namespace GameCore::AI {
class GrantCombatAdjacencyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4e50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d4f20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct GrantAdjacencyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData
namespace GameCore::AI {
struct GrantCombatAdjacencyEffect::GrantAdjacencyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0010
    GrantAdjacencyData();
    // XP2 declaration 0x20e20e0
    virtual ~GrantAdjacencyData();  // virtual slot 0
    bool m_enable;  // offset 0x8
};
}
#endif // XP2 scaffold
