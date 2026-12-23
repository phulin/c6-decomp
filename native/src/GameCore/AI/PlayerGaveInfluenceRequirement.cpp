#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0860
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::clone(DataPtr data) const {
    if (!data) return nullptr;
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1286, 0x33, 0) InfluenceTypeData;
    copy->m_requiredAmount = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
    return copy;
}

} // namespace GameCore::AI
