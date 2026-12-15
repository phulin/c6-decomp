#include "GameCore/AI/UnitTagRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f2030
GameRequirementAnalysis::DataPtr UnitTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("Tag");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<UnitTagData>();
    data->m_tag = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20f2140
bool UnitTagRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.Unit) return false;
    const auto* unit = Definitions::GetUnitDefinitions().At(analysis.Unit->GetType());
    if (!unit) return false;
    const auto* tags = Context::Globals::GetTags();
    return tags && tags->HasTag(unit->GetTypeHash(), static_cast<const UnitTagData*>(data)->m_tag.c_str());
}

// Linux XP2 RVA 0x20f21d0
GameRequirementAnalysis::DataPtr UnitTagRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<UnitTagData>();
    copy->m_tag = static_cast<const UnitTagData*>(data)->m_tag;
    return copy.release();
}

// Linux XP2 RVA 0x20f37a0
UnitTagRequirement::UnitTagData::UnitTagData() = default;

// Linux XP2 RVA 0x20f3e10
// Linux XP2 RVA 0x20f3e40
UnitTagRequirement::UnitTagData::~UnitTagData() = default;

} // namespace GameCore::AI
