#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBlockUnitEntryEffect
namespace GameCore::AI {
class AdjustBlockUnitEntryEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c3d80
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c3e50
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BlockUnitEntryData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData
namespace GameCore::AI {
struct AdjustBlockUnitEntryEffect::BlockUnitEntryData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de310
    BlockUnitEntryData();
    // XP2 declaration 0x20e12b0
    virtual ~BlockUnitEntryData();  // virtual slot 0
    GameCore::UnitTypes m_unit;  // offset 0x8
};
}
#endif // XP2 scaffold
