#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AssignCityPropertyEffect
namespace GameCore::AI {
class AssignCityPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d0a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d0c80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignCityPropertyEffect::PropertyData
namespace GameCore::AI {
struct AssignCityPropertyEffect::PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df680
    PropertyData();
    // XP2 declaration 0x20e1c70
    // XP2 declaration 0x20e1ca0
    virtual ~PropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    String::Basic m_value;  // offset 0x10
    String::Basic m_removeValue;  // offset 0x18
};
}
#endif // XP2 scaffold
