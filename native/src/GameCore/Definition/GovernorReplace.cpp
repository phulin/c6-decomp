#include "String/BasicT.inl"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor.hpp"

// Linux XP2 RVA 0x2237430
void GameCore::Definition::GovernorReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2295ae0
int32 GameCore::Definition::GovernorReplace::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d74f0
void GameCore::Definition::GovernorReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b0d5c0
uint32 GameCore::Definition::GovernorReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbfe0
void GovernorReplace::SetReplacesGovernorType(const char * replacesGovernorType) {
    if (replacesGovernorType) {
        m_ReplacesGovernorType = replacesGovernorType;
    } else {
        m_ReplacesGovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fc000
void GovernorReplace::SetUniqueGovernorType(const char * uniqueGovernorType) {
    if (uniqueGovernorType) {
        m_UniqueGovernorType = uniqueGovernorType;
    } else {
        m_UniqueGovernorType.Empty();
    }
}

// Linux XP2 RVA 0x2295b00
void GovernorReplace::SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference) { m_BaseGovernorReference = baseGovernorReference; }

// Linux XP2 RVA 0x2295b30
void GovernorReplace::SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference) { m_ReplacementGovernorReference = replacementGovernorReference; }

// Linux XP2 RVA 0x231c6c0
void GovernorReplace::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b0d5b0
const GameCore::Definition::Governor * GovernorReplace::GetBaseGovernorReference() const { return m_BaseGovernorReference; }

// Linux XP2 RVA 0x22373d0
GovernorReplace::GovernorReplace() = default;

// Linux XP2 RVA 0x227cae0
// Linux XP2 RVA 0x227cb10
GovernorReplace::~GovernorReplace() = default;

} // namespace GameCore::Definition
