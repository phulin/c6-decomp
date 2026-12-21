#include "String/BasicT.inl"
#include "GameCore/Definition/CorporationName.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x222b500
void GameCore::Definition::CorporationName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b510
void GameCore::Definition::CorporationName::SetID(int32 iD) {
    this->m_ID = iD;
}

// Linux XP2 RVA 0x22bafa0
void GameCore::Definition::CorporationName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1a30
void CorporationName::SetNameType(const char * nameType) {
    if (nameType) {
        m_NameType = nameType;
    } else {
        m_NameType.Empty();
    }
}

// Linux XP2 RVA 0x21f1a50
void CorporationName::SetTextKey(const char * textKey) {
    if (textKey) {
        m_TextKey = textKey;
    } else {
        m_TextKey.Empty();
    }
}

// Linux XP2 RVA 0x231b5d0
void CorporationName::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222b4a0
CorporationName::CorporationName() = default;

// Linux XP2 RVA 0x227a420
// Linux XP2 RVA 0x227a450
CorporationName::~CorporationName() = default;

} // namespace GameCore::Definition
