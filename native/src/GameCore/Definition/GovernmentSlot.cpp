#include "String/BasicT.inl"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2036810
uint32 GameCore::Definition::GovernmentSlot::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x203b490
bool GameCore::Definition::GovernmentSlot::IsAllowsAnyPolicy() const {
    return m_AllowsAnyPolicy;
}

// Linux XP2 RVA 0x203c3e0
uint32 GameCore::Definition::GovernmentSlot::GetTypeHash() const {
    return m_GovernmentSlotTypeHash;
}

// Linux XP2 RVA 0x22363b0
void GameCore::Definition::GovernmentSlot::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22363c0
void GameCore::Definition::GovernmentSlot::SetIsAllowsAnyPolicy(bool allowsAnyPolicy) {
    this->m_AllowsAnyPolicy = allowsAnyPolicy;
}

// Linux XP2 RVA 0x2294ee0
int32 GameCore::Definition::GovernmentSlot::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d3030
void GameCore::Definition::GovernmentSlot::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e2de0
const char * GovernmentSlot::GetTypeName() const { return m_GovernmentSlotType.c_str(); }

// Linux XP2 RVA 0x21faf30
void GovernmentSlot::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
        m_GovernmentSlotTypeHash = GameCore::Utilities::MakeHash(governmentSlotType);
    } else {
        m_GovernmentSlotType.Empty();
        m_GovernmentSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21faf70
void GovernmentSlot::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231c430
void GovernmentSlot::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29c6000
const char * GovernmentSlot::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2236350
GovernmentSlot::GovernmentSlot() = default;

// Linux XP2 RVA 0x227c600
// Linux XP2 RVA 0x227c630
GovernmentSlot::~GovernmentSlot() = default;

} // namespace GameCore::Definition
