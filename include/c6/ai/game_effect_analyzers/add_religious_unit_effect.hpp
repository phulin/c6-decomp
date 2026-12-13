#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousUnitEffect
namespace GameCore::AI {
class AddReligiousUnitEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bd9b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bda80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct UnitData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousUnitEffect::UnitData
namespace GameCore::AI {
struct AddReligiousUnitEffect::UnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd740
    UnitData();
    // XP2 declaration 0x20e0d10
    virtual ~UnitData();  // virtual slot 0
    GameCore::UnitTypes m_religiousUnit;  // offset 0x8
};
}
#endif // XP2 scaffold
