#include "GameCore/AI/UnitTypeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f2420
GameRequirementAnalysis::DataPtr UnitTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<UnitTypeData>();
    copy->m_unit = static_cast<const UnitTypeData*>(data)->m_unit;
    return copy.release();
}

// Linux XP2 RVA 0x20f23f0
bool UnitTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    return data && analysis.Unit && analysis.Unit->GetType() == static_cast<const UnitTypeData*>(data)->m_unit;
}

} // namespace GameCore::AI
