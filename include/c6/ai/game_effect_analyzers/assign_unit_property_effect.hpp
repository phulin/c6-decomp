#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AssignUnitPropertyEffect
namespace GameCore::AI {
class AssignUnitPropertyEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d1350
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d1580
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct PropertyData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignUnitPropertyEffect::PropertyData
namespace GameCore::AI {
struct AssignUnitPropertyEffect::PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20df800
    PropertyData();
    // XP2 declaration 0x20e1db0
    // XP2 declaration 0x20e1de0
    virtual ~PropertyData();  // virtual slot 0
    uint m_key;  // offset 0x8
    String::Basic m_value;  // offset 0x10
    String::Basic m_removeValue;  // offset 0x18
};
}
#endif // XP2 scaffold
