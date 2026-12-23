#include "Platform/Memory.hpp"
#include "GameCore/AI/NearCultureBorderRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef9e0
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        954, 0x33, 0) CultureBorderData;
    copy->m_rangeToBorder = static_cast<const CultureBorderData*>(data)->m_rangeToBorder;
    copy->m_numberNeeded = static_cast<const CultureBorderData*>(data)->m_numberNeeded;
    return copy;
}

} // namespace GameCore::AI
