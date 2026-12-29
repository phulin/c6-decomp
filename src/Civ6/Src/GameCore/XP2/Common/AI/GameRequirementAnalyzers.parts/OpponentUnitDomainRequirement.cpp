#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/OpponentUnitDomainRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efe70
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    UnitDomainData* data = nullptr;
    const auto domainIt = arguments.find("UnitDomain");
    if (domainIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1073, 0x33, 0) UnitDomainData;
        data->m_domainHash = Utilities::MakeHash(domainIt->second.c_str());
    }
    return data;
}

// Linux XP2 RVA 0x20eff50
bool OpponentUnitDomainRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (data) {
        const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
        return row->GetDomainHash() == static_cast<const UnitDomainData*>(data)->m_domainHash;
    }
    return false;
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
