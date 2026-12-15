#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CombatTypeMatchesRequirement : public GameRequirementAnalysis {
public:
    class CombatTypeData;
    DataPtr InitializeData(
        const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

class CombatTypeMatchesRequirement::CombatTypeData : public GameRequirementAnalysis::AnalysisData {
public:
    CombatTypeData();
    ~CombatTypeData() override;
private:
    friend class CombatTypeMatchesRequirement;
    GameCore::CombatTypes m_combatType;  // 0x8
};

} // namespace GameCore::AI
