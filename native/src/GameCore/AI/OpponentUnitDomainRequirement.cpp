#include "Platform/Memory.hpp"
#include "GameCore/AI/OpponentUnitDomainRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eff50
bool OpponentUnitDomainRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    return row && row->GetDomainHash() == static_cast<const UnitDomainData*>(data)->m_domainHash;
}

// Linux XP2 RVA 0x20eff90
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1092, 0x33, 0) UnitDomainData;
    copy->m_domainHash = static_cast<const UnitDomainData*>(data)->m_domainHash;
    return copy;
}

} // namespace GameCore::AI
