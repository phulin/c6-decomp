#include "Platform/Memory.hpp"
#include "GameCore/AI/UnitTagRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f21d0
GameRequirementAnalysis::DataPtr UnitTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1791, 0x33, 0) UnitTagData;
    copy->m_tag = static_cast<const UnitTagData*>(data)->m_tag;
    return copy;
}

} // namespace GameCore::AI
