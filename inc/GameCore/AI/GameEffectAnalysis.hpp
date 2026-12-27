#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameEffects/ArgumentList.hpp"

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

struct GameModifierAnalysis;

// XP2 GameEffects.h. The enclosing DIE lacks a definition. Its 210
// derived records agree on slots 0 and 1. Pure status and public
// access follow include/GameCore/AI/GameEffectAnalysis.hpp. Derived
// types name AnalysisData directly, ruling out the default private
// access printed for the declaration-only outer class.
class GameEffectAnalysis {
public:
    struct AnalysisData {
        // XP2 declaration 0x20df110
        AnalysisData() = default;
        // XP2 declaration 0x20e0c40
        // XP2 declaration 0x20e2340
        virtual ~AnalysisData();
    };

    virtual AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const = 0;
    virtual bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                         AiMapChanges& changes) const = 0;
    // XP2 declaration 0x20e0c00
    virtual bool AnalyzeDefault(GameModifierAnalysis& analysis, const AnalysisData* data) const;
};

static_assert(sizeof(GameEffectAnalysis::AnalysisData) == 8);

} // namespace GameCore::AI

