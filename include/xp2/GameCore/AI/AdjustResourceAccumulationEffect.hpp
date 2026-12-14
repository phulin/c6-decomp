#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustResourceAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class PlayerResourceAccumulationtData;
    // XP2 declaration 0x20d6c60
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6d90
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0200
    PlayerResourceAccumulationtData();
    // XP2 declaration 0x20e22a0
    virtual ~PlayerResourceAccumulationtData();
private:
    int m_amount;  // 0x8
    GameCore::ResourceTypes eResource;  // 0xc
};

} // namespace xp2::GameCore::AI
