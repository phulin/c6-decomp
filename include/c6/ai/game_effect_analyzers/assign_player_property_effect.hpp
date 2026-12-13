#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AssignPlayerPropertyEffect
namespace GameCore::AI {
class AssignPlayerPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1110
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1340
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignPlayerPropertyEffect::PropertyData
namespace GameCore::AI {
struct AssignPlayerPropertyEffect::PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df7a0
    PropertyData();
    // XP2 declaration 0x20e1d60
    // XP2 declaration 0x20e1d90
    virtual ~PropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    String::Basic m_value;  // offset 0x10
    String::Basic m_removeValue;  // offset 0x18
};
}
#endif // XP2 scaffold
