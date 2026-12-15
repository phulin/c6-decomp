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

// Linux XP2 RVA 0x231b5d0
void CorporationName::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222b500
    void CorporationName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bafa0
    void CorporationName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222b510
    void CorporationName::SetID(std::int32_t iD) { m_ID = iD; }

}
