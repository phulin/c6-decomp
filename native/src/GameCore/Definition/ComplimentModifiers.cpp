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
    m_CommemorationType = commemorationType ? commemorationType : "";
}

// Linux XP2 RVA 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char * modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x231b530
void ComplimentModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
