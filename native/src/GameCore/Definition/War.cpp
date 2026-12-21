#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/War.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2277a60
void GameCore::Definition::War::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2319130
void GameCore::Definition::War::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2319660
uint32 GameCore::Definition::War::GetTypeHash() const {
    return m_WarTypeHash;
}

// Linux XP2 RVA 0x295d020
uint32 GameCore::Definition::War::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2c6db10
uint32 GameCore::Definition::War::GetWarTypeHash() const {
    return m_WarTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f5b0
void War::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221f610
void War::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221f670
void War::SetWarType(const char * warType) {
    if (warType) {
        m_WarType = warType;
        m_WarTypeHash = GameCore::Utilities::MakeHash(warType);
    } else {
        m_WarType.Empty();
        m_WarTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f3e0
void War::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f410
const char * War::GetTypeName() const {
    return m_WarType.c_str();
}

// Linux XP2 RVA 0x22779e0
War::War() = default;

// Linux XP2 RVA 0x2281df0
// Linux XP2 RVA 0x2281e30
War::~War() = default;

} // namespace GameCore::Definition
