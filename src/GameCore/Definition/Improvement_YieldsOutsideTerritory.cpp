#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201190
void Improvement_YieldsOutsideTerritory::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x223d8b0
Improvement_YieldsOutsideTerritory::Improvement_YieldsOutsideTerritory() = default;

// Linux XP2 RVA 0x227da70
// Linux XP2 RVA 0x227daa0
Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory() = default;

// Linux XP2 RVA 0x231cc20
void Improvement_YieldsOutsideTerritory::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cc50
const char* Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
