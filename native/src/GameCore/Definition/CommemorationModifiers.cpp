#include "String/BasicT.inl"
#include "GameCore/Definition/CommemorationModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x222a980
void GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228b420
int32 GameCore::Definition::CommemorationModifiers::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b9650
void GameCore::Definition::CommemorationModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}

// Linux XP2 RVA 0x21f04b0
void CommemorationModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x231b4c0
void CommemorationModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222a920
CommemorationModifiers::CommemorationModifiers() = default;

// Linux XP2 RVA 0x227a1b0
// Linux XP2 RVA 0x227a1e0
CommemorationModifiers::~CommemorationModifiers() = default;

} // namespace GameCore::Definition
