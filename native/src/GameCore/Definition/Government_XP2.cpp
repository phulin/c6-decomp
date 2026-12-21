#include "String/BasicT.inl"
#include "GameCore/Definition/Government_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d5bf0
int32 GameCore::Definition::Government_XP2::GetFavor() const {
    return m_Favor;
}

// Linux XP2 RVA 0x21d6fc0
uint32 GameCore::Definition::Government_XP2::GetTypeHash() const {
    return m_GovernmentTypeHash;
}

// Linux XP2 RVA 0x2236830
void GameCore::Definition::Government_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2236840
void GameCore::Definition::Government_XP2::SetFavor(int32 favor) {
    this->m_Favor = favor;
}

// Linux XP2 RVA 0x22d1fe0
void GameCore::Definition::Government_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb2e0
void Government_XP2::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c370
void Government_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

// Linux XP2 RVA 0x22367f0
Government_XP2::Government_XP2() = default;

// Linux XP2 RVA 0x227c6f0
// Linux XP2 RVA 0x227c720
Government_XP2::~Government_XP2() = default;

} // namespace GameCore::Definition
