#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22777b0
void GameCore::Definition::Visibility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22777c0
void GameCore::Definition::Visibility::SetIsRevealAgendas(bool revealAgendas) {
    this->m_RevealAgendas = revealAgendas;
}

// Linux XP2 RVA 0x229c650
int32 GameCore::Definition::Visibility::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x23178b0
void GameCore::Definition::Visibility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2317de0
uint32 GameCore::Definition::Visibility::GetTypeHash() const {
    return m_VisibilityTypeHash;
}

// Linux XP2 RVA 0x29fba50
uint32 GameCore::Definition::Visibility::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221efb0
void Visibility::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f2c0
void Visibility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

// Linux XP2 RVA 0x2277750
Visibility::Visibility() = default;

// Linux XP2 RVA 0x2281cb0
// Linux XP2 RVA 0x2281ce0
Visibility::~Visibility() = default;

} // namespace GameCore::Definition
