#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustExtraUnitEffect
namespace GameCore::AI {
class AdjustExtraUnitEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20d4670
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20d47a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ExtraUnitData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData
namespace GameCore::AI {
struct AdjustExtraUnitEffect::ExtraUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dff60
    ExtraUnitData();
    // XP2 declaration 0x20e2060
    virtual ~ExtraUnitData();  // virtual slot 0
    int m_extraCopies;  // offset 0x8
    GameCore::UnitTypes m_unit;  // offset 0xc
};
}
#endif // XP2 scaffold
