#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustDistrictGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictGppData;
    struct DistrictGppData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_gppType;
        GameCore::PseudoYieldTypes m_gppYieldType;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c51a0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c52f0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20c53a0
    virtual bool AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const;
};

} // namespace GameCore::AI
