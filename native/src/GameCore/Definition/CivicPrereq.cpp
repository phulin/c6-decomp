#include "String/BasicT.inl"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"

// Linux XP2 RVA 0x2229570
void GameCore::Definition::CivicPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2288f60
int32 GameCore::Definition::CivicPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b6ee0
void GameCore::Definition::CivicPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef600
void CivicPrereq::SetCivic(const char * value) {
    if (value) {
        m_Civic = value;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x21ef620
void CivicPrereq::SetPrereqCivic(const char * value) {
    if (value) {
        m_PrereqCivic = value;
    } else {
        m_PrereqCivic.Empty();
    }
}

// Linux XP2 RVA 0x2289630
void CivicPrereq::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }

// Linux XP2 RVA 0x2289660
void CivicPrereq::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x231b310
void CivicPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}

// Linux XP2 RVA 0x2520100
const GameCore::Definition::Civic * CivicPrereq::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x2279c30
// Linux XP2 RVA 0x2279c60
CivicPrereq::~CivicPrereq() = default;

} // namespace GameCore::Definition
