#include "String/BasicT.inl"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"

// Linux XP2 RVA 0x2230280
void GameCore::Definition::District_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228d610
int32 GameCore::Definition::District_Adjacency::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c3350
void GameCore::Definition::District_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5820
const GameCore::Definition::Adjacency_YieldChange * District_Adjacency::GetYieldChangeReference() const { return m_YieldChangeReference; }

// Linux XP2 RVA 0x21f5460
void District_Adjacency::SetDistrictType(const char * type) {
    if (type) {
        m_DistrictType = type;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5480
void District_Adjacency::SetYieldChangeId(const char * id) {
    if (id) {
        m_YieldChangeId = id;
    } else {
        m_YieldChangeId.Empty();
    }
}

// Linux XP2 RVA 0x228faa0
void District_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * change) {
    m_YieldChangeReference = change;
}

// Linux XP2 RVA 0x231ba60
void District_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2230220
District_Adjacency::District_Adjacency() = default;

// Linux XP2 RVA 0x227b0f0
// Linux XP2 RVA 0x227b120
District_Adjacency::~District_Adjacency() = default;

} // namespace GameCore::Definition
