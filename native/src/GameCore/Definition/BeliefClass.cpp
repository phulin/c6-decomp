#include "String/BasicT.inl"
#include "GameCore/Definition/BeliefClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2179680
uint32 GameCore::Definition::BeliefClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2223120
void GameCore::Definition::BeliefClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2223130
void GameCore::Definition::BeliefClass::SetAdoptionOrder(int32 adoptionOrder) {
    this->m_AdoptionOrder = adoptionOrder;
}

// Linux XP2 RVA 0x2223140
void GameCore::Definition::BeliefClass::SetMaxInReligion(int32 maxInReligion) {
    this->m_MaxInReligion = maxInReligion;
}

// Linux XP2 RVA 0x22840f0
int32 GameCore::Definition::BeliefClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22af090
void GameCore::Definition::BeliefClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22af5c0
uint32 GameCore::Definition::BeliefClass::GetTypeHash() const {
    return m_BeliefClassTypeHash;
}

// Linux XP2 RVA 0x2a17d70
int32 GameCore::Definition::BeliefClass::GetMaxInReligion() const {
    return m_MaxInReligion;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char * beliefClassType) {
    if (beliefClassType) {
        m_BeliefClassType = beliefClassType;
        m_BeliefClassTypeHash = GameCore::Utilities::MakeHash(beliefClassType);
    } else {
        m_BeliefClassType.Empty();
        m_BeliefClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eb1f0
void BeliefClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231aed0
void BeliefClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af00
const char * BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

// Linux XP2 RVA 0x22230c0
BeliefClass::BeliefClass() = default;

// Linux XP2 RVA 0x2278c20
// Linux XP2 RVA 0x2278c50
BeliefClass::~BeliefClass() = default;

} // namespace GameCore::Definition
