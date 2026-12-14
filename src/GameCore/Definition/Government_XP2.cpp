#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb2e0
void Government_XP2::SetGovernmentType(const char* governmentType) {
    m_GovernmentType = governmentType ? governmentType : "";
    m_GovernmentTypeHash = governmentType ? GameCore::Utilities::MakeHash(governmentType) : 0;
}

// Linux XP2 RVA 0x22367f0
Government_XP2::Government_XP2() = default;

// Linux XP2 RVA 0x227c6f0
// Linux XP2 RVA 0x227c720
Government_XP2::~Government_XP2() = default;

// Linux XP2 RVA 0x231c370
void Government_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c3a0
const char* Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

} // namespace GameCore::Definition
