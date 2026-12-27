#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class AssignDistrictPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct PropertyData;
    struct PropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        ::String::Basic m_value;
        ::String::Basic m_removeValue;
    };
public:
    // XP2 declaration 0x20d0c90
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0ec0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
