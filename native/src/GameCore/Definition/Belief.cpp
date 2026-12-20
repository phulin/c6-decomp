#include "String/BasicT.inl"
#include "GameCore/Definition/Belief.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20e90f0
uint32 GameCore::Definition::Belief::GetTypeHash() const {
    return m_BeliefTypeHash;
}

// Linux XP2 RVA 0x20e9e70
uint32 GameCore::Definition::Belief::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2222fb0
void GameCore::Definition::Belief::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2284080
int32 GameCore::Definition::Belief::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ae880
void GameCore::Definition::Belief::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x29d4180
uint32 GameCore::Definition::Belief::GetBeliefClassTypeHash() const {
    return m_BeliefClassTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2179670
const GameCore::Definition::BeliefClass * Belief::GetBeliefClassTypeReference() const { return m_BeliefClassTypeReference; }

// Linux XP2 RVA 0x2179690
const char * Belief::GetBeliefType() const { return m_BeliefType.c_str(); }

// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char * beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? GameCore::Utilities::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char * beliefType) {
    m_BeliefType = beliefType ? beliefType : "";
    m_BeliefTypeHash = beliefType ? GameCore::Utilities::MakeHash(beliefType) : 0;
}

// Linux XP2 RVA 0x21eb060
void Belief::SetDescription(const char * description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21eb080
void Belief::SetName(const char * name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2284100
void Belief::SetBeliefClassTypeReference(const GameCore::Definition::BeliefClass * beliefClassTypeReference) { m_BeliefClassTypeReference = beliefClassTypeReference; }

// Linux XP2 RVA 0x231ae70
void Belief::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231aea0
const char * Belief::GetTypeName() const { return m_BeliefType.c_str(); }

// Linux XP2 RVA 0x242fbe0
const char * Belief::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2222f20
Belief::Belief() = default;

// Linux XP2 RVA 0x2278bc0
// Linux XP2 RVA 0x2278c00
Belief::~Belief() = default;

} // namespace GameCore::Definition
