#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200150
void Improvement_MODE::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x223c050
Improvement_MODE::Improvement_MODE() = default;

// Linux XP2 RVA 0x227d720
// Linux XP2 RVA 0x227d750
Improvement_MODE::~Improvement_MODE() = default;

// Linux XP2 RVA 0x231cab0
void Improvement_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cae0
const char* Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
