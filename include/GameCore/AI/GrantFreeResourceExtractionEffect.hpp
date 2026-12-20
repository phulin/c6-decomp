#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantFreeResourceExtractionEffect : public GameCore::AI::GameEffectAnalysis {
    struct FreeResourceExtractionData;
public:
    // XP2 declaration 0x20d51c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d52f0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct GrantFreeResourceExtractionEffect::FreeResourceExtractionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20e0050
    FreeResourceExtractionData();
    // XP2 declaration 0x20e2120
    virtual ~FreeResourceExtractionData();
    int m_amount;  // 0x8
    GameCore::ResourceTypes m_resource;  // 0xc
};

} // namespace GameCore::AI
