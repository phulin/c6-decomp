#include "String/BasicT.inl"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2236cc0
void GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d58b0
void GameCore::Definition::GovernorModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb840
void GovernorModifiers::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fb860
void GovernorModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x231c5c0
void GovernorModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2236c60
GovernorModifiers::GovernorModifiers() = default;

// Linux XP2 RVA 0x227c8a0
// Linux XP2 RVA 0x227c8d0
GovernorModifiers::~GovernorModifiers() = default;

} // namespace GameCore::Definition
