#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223d8f0
void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e1740
void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e1c70
uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x289c440
uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201190
void Improvement_YieldsOutsideTerritory::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231cc20
void Improvement_YieldsOutsideTerritory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cc50
const char * Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x223d8b0
Improvement_YieldsOutsideTerritory::Improvement_YieldsOutsideTerritory() = default;

// Linux XP2 RVA 0x227da70
// Linux XP2 RVA 0x227daa0
Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory() = default;

} // namespace GameCore::Definition
