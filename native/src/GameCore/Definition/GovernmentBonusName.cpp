#include "String/BasicT.inl"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2236340
void GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d2800
void GameCore::Definition::GovernmentBonusName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d2d30
uint32 GameCore::Definition::GovernmentBonusName::GetTypeHash() const {
    return m_GovernmentBonusTypeHash;
}

// Linux XP2 RVA 0x295c9c0
uint32 GameCore::Definition::GovernmentBonusName::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae50
void GovernmentBonusName::SetGovernmentBonusType(const char * governmentBonusType) {
    if (governmentBonusType) {
        m_GovernmentBonusType = governmentBonusType;
        m_GovernmentBonusTypeHash = GameCore::Utilities::MakeHash(governmentBonusType);
    } else {
        m_GovernmentBonusType.Empty();
        m_GovernmentBonusTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c3d0
void GovernmentBonusName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c400
const char * GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}

// Linux XP2 RVA 0x2236300
GovernmentBonusName::GovernmentBonusName() = default;

// Linux XP2 RVA 0x227c5b0
// Linux XP2 RVA 0x227c5e0
GovernmentBonusName::~GovernmentBonusName() = default;

} // namespace GameCore::Definition
