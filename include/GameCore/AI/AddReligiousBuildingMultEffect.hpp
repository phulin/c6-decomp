#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AddReligiousBuildingMultEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct BuildingData;
    // XP2 declaration 0x20bd8c0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20bd990
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AddReligiousBuildingMultEffect::BuildingData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dd630
    BuildingData();
    // XP2 declaration 0x20e0cf0
    ~BuildingData() override;
    int m_amount;  // 0x8
    bool m_founderOnly;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace GameCore::AI
