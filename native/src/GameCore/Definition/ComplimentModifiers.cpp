#include "String/BasicT.inl"
#include "GameCore/Definition/ComplimentModifiers.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x222af70
void GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228b7a0
int32 GameCore::Definition::ComplimentModifiers::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ba170
void GameCore::Definition::ComplimentModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0a90
void ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}

// Linux XP2 RVA 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x231b530
void ComplimentModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222af10
ComplimentModifiers::ComplimentModifiers() = default;

// Linux XP2 RVA 0x227a320
// Linux XP2 RVA 0x227a350
ComplimentModifiers::~ComplimentModifiers() = default;

} // namespace GameCore::Definition
