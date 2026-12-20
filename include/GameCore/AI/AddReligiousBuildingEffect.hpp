#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AddReligiousBuildingEffect : public GameCore::AI::GameEffectAnalysis {
public:
    struct BuildingData;
    // XP2 declaration 0x20bd670
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    // XP2 declaration 0x20bd740
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AddReligiousBuildingEffect::BuildingData : GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dd520
    BuildingData();
    // XP2 declaration 0x20e0cd0
    ~BuildingData() override;
    GameCore::BuildingTypes m_religiousBuilding;  // 0x8
};

} // namespace GameCore::AI
