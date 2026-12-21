#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239350
void GameCore::Definition::GreatWork_ImprovementType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d9070
void GameCore::Definition::GreatWork_ImprovementType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d95a0
uint32 GameCore::Definition::GreatWork_ImprovementType::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

// Linux XP2 RVA 0x264cd90
uint32 GameCore::Definition::GreatWork_ImprovementType::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Clear();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21fdde0
void GreatWork_ImprovementType::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Clear();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x231c7a0
void GreatWork_ImprovementType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

// Linux XP2 RVA 0x22392d0
GreatWork_ImprovementType::GreatWork_ImprovementType() = default;

// Linux XP2 RVA 0x227cf90
// Linux XP2 RVA 0x227cfd0
GreatWork_ImprovementType::~GreatWork_ImprovementType() = default;

} // namespace GameCore::Definition
