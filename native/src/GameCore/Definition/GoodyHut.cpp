#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GoodyHut.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2235810
void GameCore::Definition::GoodyHut::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2235820
void GameCore::Definition::GoodyHut::SetIsShowMoment(bool showMoment) {
    this->m_ShowMoment = showMoment;
}

// Linux XP2 RVA 0x2235830
void GameCore::Definition::GoodyHut::SetWeight(int32 weight) {
    this->m_Weight = weight;
}

// Linux XP2 RVA 0x22945f0
int32 GameCore::Definition::GoodyHut::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22cf410
void GameCore::Definition::GoodyHut::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22cf940
uint32 GameCore::Definition::GoodyHut::GetTypeHash() const {
    return m_GoodyHutTypeHash;
}

// Linux XP2 RVA 0x29eb690
bool GameCore::Definition::GoodyHut::IsShowMoment() const {
    return m_ShowMoment;
}

// Linux XP2 RVA 0x2b07a20
int32 GameCore::Definition::GoodyHut::GetWeight() const {
    return m_Weight;
}

// Linux XP2 RVA 0x2b07e30
uint32 GameCore::Definition::GoodyHut::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char * goodyHutType) {
    if (goodyHutType) {
        m_GoodyHutType = goodyHutType;
        m_GoodyHutTypeHash = GameCore::Utilities::MakeHash(goodyHutType);
    } else {
        m_GoodyHutType.Empty();
        m_GoodyHutTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fa120
void GoodyHut::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2294610
void GoodyHut::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x231c1a0
void GoodyHut::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c1d0
const char * GoodyHut::GetTypeName() const {
    return m_GoodyHutType.c_str();
}

// Linux XP2 RVA 0x2b07a10
const GameCore::Definition::Improvement * GoodyHut::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x22357a0
GoodyHut::GoodyHut() = default;

// Linux XP2 RVA 0x227c320
// Linux XP2 RVA 0x227c360
GoodyHut::~GoodyHut() = default;

// Linux XP2 RVA 0x2b07a30
const GoodyHutSubTypeReferenceCollection & GoodyHut::GetSubTypeGoodyHutCollection() const {
    return m_SubTypeGoodyHutCollection;
}

// Linux XP2 RVA 0x2294900
void GoodyHut::SetSubTypeGoodyHutCollection(GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    m_SubTypeGoodyHutCollection = std::move(subTypeGoodyHutCollection);
}

} // namespace GameCore::Definition
