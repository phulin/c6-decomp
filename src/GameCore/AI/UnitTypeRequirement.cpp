#include "GameCore/AI/UnitTypeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f2260
GameRequirementAnalysis::DataPtr UnitTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("UnitType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<UnitTypeData>();
    data->m_unit = UnitTypes{-1};
    for (const auto& unit : Definitions::GetUnitDefinitions()) {
        if (found->second == unit->GetUnitType()) {
            data->m_unit = UnitTypes(int(unit->GetCollectionIndex()));
            break;
        }
    }
    return data.release();
}

// Linux XP2 RVA 0x20f23f0
bool UnitTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    return data && analysis.Unit && analysis.Unit->GetType() == int(static_cast<const UnitTypeData*>(data)->m_unit);
}

// Linux XP2 RVA 0x20f2420
GameRequirementAnalysis::DataPtr UnitTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<UnitTypeData>();
    copy->m_unit = static_cast<const UnitTypeData*>(data)->m_unit;
    return copy.release();
}

// Linux XP2 RVA 0x20f37e0
UnitTypeRequirement::UnitTypeData::UnitTypeData() = default;

// Linux XP2 RVA 0x20f3e60
UnitTypeRequirement::UnitTypeData::~UnitTypeData() = default;

} // namespace GameCore::AI
