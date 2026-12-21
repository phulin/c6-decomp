#include "String/BasicT.inl"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2237680
void GameCore::Definition::Governor_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2237690
void GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool assignToMajor) {
    this->m_AssignToMajor = assignToMajor;
}

// Linux XP2 RVA 0x22d4880
void GameCore::Definition::Governor_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d4db0
uint32 GameCore::Definition::Governor_XP2::GetTypeHash() const {
    return m_GovernorTypeHash;
}

// Linux XP2 RVA 0x2b0d840
bool GameCore::Definition::Governor_XP2::IsAssignToMajor() const {
    return m_AssignToMajor;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc100
void Governor_XP2::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
        m_GovernorTypeHash = GameCore::Utilities::MakeHash(governorType);
    } else {
        m_GovernorType.Empty();
        m_GovernorTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c500
void Governor_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c530
const char * Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

// Linux XP2 RVA 0x2237640
Governor_XP2::Governor_XP2() = default;

// Linux XP2 RVA 0x227cb30
// Linux XP2 RVA 0x227cb60
Governor_XP2::~Governor_XP2() = default;

} // namespace GameCore::Definition
