#include "GameCore/Definition/CorporationName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1a30
void CorporationName::SetNameType(const char* nameType) {
    m_NameType = nameType ? nameType : "";
}

// Linux XP2 RVA 0x21f1a50
void CorporationName::SetTextKey(const char* textKey) {
    m_TextKey = textKey ? textKey : "";
}

// Linux XP2 RVA 0x222b4a0
CorporationName::CorporationName() = default;

// Linux XP2 RVA 0x227a420
// Linux XP2 RVA 0x227a450
CorporationName::~CorporationName() = default;

// XP2 pending 0x231b5d0
void CorporationName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b5d0: ret
    */
    xp2::unimplemented(0x231b5d0);
}

} // namespace GameCore::Definition
