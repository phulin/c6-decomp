#include "String/BasicT.inl"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226c4f0
void GameCore::Definition::Resource_Condition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226c500
void GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}

// Linux XP2 RVA 0x22fd4c0
void GameCore::Definition::Resource_Condition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22fd9f0
uint32 GameCore::Definition::Resource_Condition::GetTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x2320480
int32 GameCore::Definition::Resource_Condition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2b74840
uint32 GameCore::Definition::Resource_Condition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x2b74850
bool GameCore::Definition::Resource_Condition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215980
void Resource_Condition::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ddd0
void Resource_Condition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231de00
const char * Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x23204a0
void Resource_Condition::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x226c4b0
Resource_Condition::Resource_Condition() = default;

// Linux XP2 RVA 0x227fd80
// Linux XP2 RVA 0x227fdb0
Resource_Condition::~Resource_Condition() = default;

} // namespace GameCore::Definition
