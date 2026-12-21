#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MomentDataType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223f370
void GameCore::Definition::MomentDataType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e6cc0
void GameCore::Definition::MomentDataType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e71f0
uint32 GameCore::Definition::MomentDataType::GetTypeHash() const {
    return m_MomentDataTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
        m_MomentDataTypeHash = GameCore::Utilities::MakeHash(momentDataType);
    } else {
        m_MomentDataType.Empty();
        m_MomentDataTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231cfa0
void MomentDataType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

// Linux XP2 RVA 0x223f320
MomentDataType::MomentDataType() = default;

// Linux XP2 RVA 0x227e030
// Linux XP2 RVA 0x227e060
MomentDataType::~MomentDataType() = default;

// Linux XP2 RVA 0x223f380
void MomentDataType::SetName(const GameCore::Optional<int> & name) {
    m_Name = name;
}

} // namespace GameCore::Definition
