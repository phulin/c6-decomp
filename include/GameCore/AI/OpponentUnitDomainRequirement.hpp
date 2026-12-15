#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class OpponentUnitDomainRequirement : public GameRequirementAnalysis {
public:
    class UnitDomainData;
    DataPtr InitializeData(
        const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

class OpponentUnitDomainRequirement::UnitDomainData : public GameRequirementAnalysis::AnalysisData {
public:
    UnitDomainData();
    ~UnitDomainData() override;
private:
    friend class OpponentUnitDomainRequirement;
    unsigned int m_domainHash;  // 0x8
};

} // namespace GameCore::AI
