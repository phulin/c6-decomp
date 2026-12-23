#include "Platform/Memory.hpp"
#include "GameCore/AI/CombatTypeMatchesRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef1d0
bool CombatTypeMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || analysis.Unit1 == static_cast<UnitTypes>(-1)) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (!row) return false;
    const auto type = unsigned(static_cast<const CombatTypeData*>(data)->m_combatType);
    if (type == Utilities::MakeHash("COMBAT_RANGED")) return row->GetRangedCombat() > 0;
    if (type == Utilities::MakeHash("COMBAT_BOMBARD")) return row->GetBombard() > 0;
    return type == Utilities::MakeHash("COMBAT_MELEE") && !row->GetRangedCombat() && !row->GetBombard();
}

// Linux XP2 RVA 0x20ef270
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        789, 0x33, 0) CombatTypeData;
    copy->m_combatType = static_cast<const CombatTypeData*>(data)->m_combatType;
    return copy;
}

} // namespace GameCore::AI
