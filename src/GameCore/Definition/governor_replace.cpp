#include "GameCore/Definition/governor_replace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbfe0
void GovernorReplace::SetReplacesGovernorType(const char* replacesGovernorType) {
    m_ReplacesGovernorType = replacesGovernorType ? replacesGovernorType : "";
}

// Linux XP2 RVA 0x21fc000
void GovernorReplace::SetUniqueGovernorType(const char* uniqueGovernorType) {
    m_UniqueGovernorType = uniqueGovernorType ? uniqueGovernorType : "";
}

// Linux XP2 RVA 0x22373d0
GovernorReplace::GovernorReplace() = default;

// Linux XP2 RVA 0x227cae0
// Linux XP2 RVA 0x227cb10
GovernorReplace::~GovernorReplace() = default;

// Linux XP2 RVA 0x231c6c0
void GovernorReplace::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
