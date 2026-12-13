#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AssignGamePropertyEffect
namespace GameCore::AI {
class AssignGamePropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d0ed0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1100
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignGamePropertyEffect::PropertyData
namespace GameCore::AI {
struct AssignGamePropertyEffect::PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df740
    PropertyData();
    // XP2 declaration 0x20e1d10
    // XP2 declaration 0x20e1d40
    virtual ~PropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    String::Basic m_value;  // offset 0x10
    String::Basic m_removeValue;  // offset 0x18
};
}
#endif // XP2 scaffold
