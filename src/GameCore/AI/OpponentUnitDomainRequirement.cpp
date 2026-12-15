#include "GameCore/AI/OpponentUnitDomainRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efe70
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("UnitDomain");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<UnitDomainData>();
    data->m_domainHash = Utilities::MakeHash(found->second.c_str());
    return data.release();
}

// Linux XP2 RVA 0x20eff50
bool OpponentUnitDomainRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    return row && row->GetDomainHash() == static_cast<const UnitDomainData*>(data)->m_domainHash;
}

// Linux XP2 RVA 0x20eff90
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<UnitDomainData>();
    copy->m_domainHash = static_cast<const UnitDomainData*>(data)->m_domainHash;
    return copy.release();
}

// Linux XP2 RVA 0x20f3450
OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData() = default;

// Linux XP2 RVA 0x20f3b10
OpponentUnitDomainRequirement::UnitDomainData::~UnitDomainData() = default;

} // namespace GameCore::AI
