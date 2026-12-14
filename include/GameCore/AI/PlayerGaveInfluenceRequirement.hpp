#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class PlayerGaveInfluenceRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class InfluenceTypeData;
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

class PlayerGaveInfluenceRequirement::InfluenceTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    InfluenceTypeData();
    virtual ~InfluenceTypeData();
private:
    friend class PlayerGaveInfluenceRequirement;
    int m_requiredAmount;  // 0x8
};

} // namespace GameCore::AI
