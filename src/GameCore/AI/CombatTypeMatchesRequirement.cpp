#include "GameCore/AI/CombatTypeMatchesRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef0f0
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("CombatType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<CombatTypeData>();
    data->m_combatType = CombatTypes(Utilities::MakeHash(found->second.c_str()));
    return data.release();
}

// Linux XP2 RVA 0x20ef1d0
bool CombatTypeMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || analysis.Unit1 == UnitTypes{-1}) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (!row) return false;
    const auto type = unsigned(static_cast<const CombatTypeData*>(data)->m_combatType);
    if (type == Utilities::MakeHash("COMBAT_RANGED")) return row->GetRangedCombat() > 0;
    if (type == Utilities::MakeHash("COMBAT_BOMBARD")) return row->GetBombard() > 0;
    return type == Utilities::MakeHash("COMBAT_MELEE") && !row->GetRangedCombat() && !row->GetBombard();
}

// Linux XP2 RVA 0x20ef270
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<CombatTypeData>();
    copy->m_combatType = static_cast<const CombatTypeData*>(data)->m_combatType;
    return copy.release();
}

// Linux XP2 RVA 0x20f3330
CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData() = default;

// Linux XP2 RVA 0x20f3a40
CombatTypeMatchesRequirement::CombatTypeData::~CombatTypeData() = default;

} // namespace GameCore::AI
