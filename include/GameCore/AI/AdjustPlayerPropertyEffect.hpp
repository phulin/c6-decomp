#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerPropertyData;
public:
    // XP2 declaration 0x20ca530
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20ca690
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustPlayerPropertyEffect::PlayerPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20deb80
    PlayerPropertyData();
    // XP2 declaration 0x20e1750
    virtual ~PlayerPropertyData();
    unsigned int m_key;  // 0x8
    int m_amount;  // 0xc
};

} // namespace GameCore::AI
