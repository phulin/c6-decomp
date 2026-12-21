#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GovernmentTier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2236420
void GameCore::Definition::GovernmentTier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2236430
void GameCore::Definition::GovernmentTier::SetSorting(int32 sorting) {
    this->m_Sorting = sorting;
}

// Linux XP2 RVA 0x2284450
int32 GameCore::Definition::GovernmentTier::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d3840
void GameCore::Definition::GovernmentTier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d3d70
uint32 GameCore::Definition::GovernmentTier::GetTypeHash() const {
    return m_TierTypeHash;
}

// Linux XP2 RVA 0x2849d00
uint32 GameCore::Definition::GovernmentTier::GetTierTypeHash() const {
    return m_TierTypeHash;
}

// Linux XP2 RVA 0x285fc50
int32 GameCore::Definition::GovernmentTier::GetSorting() const {
    return m_Sorting;
}

// Linux XP2 RVA 0x2a80930
uint32 GameCore::Definition::GovernmentTier::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char * tierType) {
    if (tierType) {
        m_TierType = tierType;
        m_TierTypeHash = GameCore::Utilities::MakeHash(tierType);
    } else {
        m_TierType.Empty();
        m_TierTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c460
void GovernmentTier::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c490
const char * GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

// Linux XP2 RVA 0x22363d0
GovernmentTier::GovernmentTier() = default;

// Linux XP2 RVA 0x227c650
// Linux XP2 RVA 0x227c680
GovernmentTier::~GovernmentTier() = default;

// Linux XP2 RVA 0x2a81540
const GovernmentReferenceCollection & GovernmentTier::GetGovernmentsOfTier() const {
    return m_GovernmentsOfTier;
}

// Linux XP2 RVA 0x2294e10
void GovernmentTier::SetGovernmentsOfTier(GovernmentReferenceCollection && governmentsOfTier) {
    m_GovernmentsOfTier = std::move(governmentsOfTier);
}

} // namespace GameCore::Definition
