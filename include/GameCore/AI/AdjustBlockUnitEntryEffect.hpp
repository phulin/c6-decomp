#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBlockUnitEntryEffect : public GameCore::AI::GameEffectAnalysis {
    struct BlockUnitEntryData;
public:
    // XP2 declaration 0x20c3d80
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3e50
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustBlockUnitEntryEffect::BlockUnitEntryData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20de310
    BlockUnitEntryData();
    // XP2 declaration 0x20e12b0
    virtual ~BlockUnitEntryData();
    GameCore::UnitTypes m_unit;  // 0x8
};

} // namespace GameCore::AI
