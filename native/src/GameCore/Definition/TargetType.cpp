#include "String/BasicT.inl"
#include "GameCore/Definition/TargetType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2169a20
uint32 GameCore::Definition::TargetType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2169c40
uint32 GameCore::Definition::TargetType::GetTypeHash() const {
    return m_TargetTypeHash;
}

// Linux XP2 RVA 0x22709b0
void GameCore::Definition::TargetType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2309660
void GameCore::Definition::TargetType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x213d7a0
const char * TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}

// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char * targetType) {
    if (targetType) {
        m_TargetType = targetType;
        m_TargetTypeHash = GameCore::Utilities::MakeHash(targetType);
    } else {
        m_TargetType.Empty();
        m_TargetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e800
void TargetType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e830
const char * TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}

// Linux XP2 RVA 0x2270970
TargetType::TargetType() = default;

// Linux XP2 RVA 0x2280a10
// Linux XP2 RVA 0x2280a40
TargetType::~TargetType() = default;

} // namespace GameCore::Definition
