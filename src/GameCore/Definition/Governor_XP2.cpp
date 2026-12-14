#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc100
void Governor_XP2::SetGovernorType(const char* governorType) {
    m_GovernorType = governorType ? governorType : "";
    m_GovernorTypeHash = governorType ? GameCore::Utilities::MakeHash(governorType) : 0;
}

// Linux XP2 RVA 0x2237640
Governor_XP2::Governor_XP2() = default;

// Linux XP2 RVA 0x227cb30
// Linux XP2 RVA 0x227cb60
Governor_XP2::~Governor_XP2() = default;

// Linux XP2 RVA 0x231c500
void Governor_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c530
const char* Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

} // namespace GameCore::Definition
