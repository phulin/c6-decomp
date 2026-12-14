#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char* goodyHutType) {
    m_GoodyHutType = goodyHutType ? goodyHutType : "";
    m_GoodyHutTypeHash = goodyHutType ? GameCore::Utilities::MakeHash(goodyHutType) : 0;
}

// Linux XP2 RVA 0x21fa120
void GoodyHut::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x22357a0
GoodyHut::GoodyHut() = default;

// Linux XP2 RVA 0x227c320
// Linux XP2 RVA 0x227c360
GoodyHut::~GoodyHut() = default;

// Linux XP2 RVA 0x231c1a0
void GoodyHut::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c1d0
const char* GoodyHut::GetTypeName() const {
    return m_GoodyHutType.c_str();
}

} // namespace GameCore::Definition
