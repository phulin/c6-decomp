#include "String/BasicT.inl"
#include "GameCore/Definition/SavingType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210d550
uint32 GameCore::Definition::SavingType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226dc00
void GameCore::Definition::SavingType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x23020d0
void GameCore::Definition::SavingType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23025f0
uint32 GameCore::Definition::SavingType::GetTypeHash() const {
    return m_SavingTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char * savingType) {
    if (savingType) {
        m_SavingType = savingType;
        m_SavingTypeHash = GameCore::Utilities::MakeHash(savingType);
    } else {
        m_SavingType.Empty();
        m_SavingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e1c0
void SavingType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e1f0
const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

// Linux XP2 RVA 0x226dbc0
SavingType::SavingType() = default;

// Linux XP2 RVA 0x2280170
// Linux XP2 RVA 0x22801a0
SavingType::~SavingType() = default;

} // namespace GameCore::Definition
