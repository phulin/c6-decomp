#include "String/BasicT.inl"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x21d6850
int32 GameCore::Definition::Resource_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x226cff0
void GameCore::Definition::Resource_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226d000
void GameCore::Definition::Resource_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x22ff6f0
void GameCore::Definition::Resource_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2320190
int32 GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6860
const GameCore::Definition::Yield * Resource_YieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2216720
void Resource_YieldChange::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2216740
void Resource_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x231dfb0
void Resource_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x23205d0
void Resource_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x226cf90
Resource_YieldChange::Resource_YieldChange() = default;

// Linux XP2 RVA 0x227ff80
// Linux XP2 RVA 0x227ffb0
Resource_YieldChange::~Resource_YieldChange() = default;

} // namespace GameCore::Definition
