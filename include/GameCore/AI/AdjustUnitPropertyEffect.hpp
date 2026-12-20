#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitPropertyData;
public:
    // XP2 declaration 0x20cfb00
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfc60
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustUnitPropertyEffect::UnitPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20df380
    UnitPropertyData();
    // XP2 declaration 0x20e1b80
    virtual ~UnitPropertyData();
    unsigned int m_key;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
