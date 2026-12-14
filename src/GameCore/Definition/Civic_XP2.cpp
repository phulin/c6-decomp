#include "GameCore/Definition/Civic_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22298e0
Civic_XP2::Civic_XP2() = default;

// Linux XP2 RVA 0x2279cd0
// Linux XP2 RVA 0x2279d00
Civic_XP2::~Civic_XP2() = default;

// Linux XP2 RVA 0x231b2d0
void Civic_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b300
const char* Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition
