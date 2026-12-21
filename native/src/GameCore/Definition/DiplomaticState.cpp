#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticState.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2096ab0
uint32 GameCore::Definition::DiplomaticState::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2096fe0
int32 GameCore::Definition::DiplomaticState::GetDiplomaticYieldBonus() const {
    return m_DiplomaticYieldBonus;
}

// Linux XP2 RVA 0x2097f50
uint32 GameCore::Definition::DiplomaticState::GetTypeHash() const {
    return m_StateTypeHash;
}

// Linux XP2 RVA 0x222ca60
void GameCore::Definition::DiplomaticState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222ca70
void GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int32 diplomaticYieldBonus) {
    this->m_DiplomaticYieldBonus = diplomaticYieldBonus;
}

// Linux XP2 RVA 0x222ca80
void GameCore::Definition::DiplomaticState::SetRelationshipLevel(int32 relationshipLevel) {
    this->m_RelationshipLevel = relationshipLevel;
}

// Linux XP2 RVA 0x228bd80
int32 GameCore::Definition::DiplomaticState::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22bf6f0
void GameCore::Definition::DiplomaticState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096fd0
const char * DiplomaticState::GetStateType() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x21f3420
void DiplomaticState::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21f3440
void DiplomaticState::SetStateType(const char * stateType) {
    if (stateType) {
        m_StateType = stateType;
        m_StateTypeHash = GameCore::Utilities::MakeHash(stateType);
    } else {
        m_StateType.Empty();
        m_StateTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231b8b0
void DiplomaticState::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b8e0
const char * DiplomaticState::GetTypeName() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x295c680
const char * DiplomaticState::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x222c9e0
DiplomaticState::DiplomaticState() = default;

// Linux XP2 RVA 0x227a860
// Linux XP2 RVA 0x227a8b0
DiplomaticState::~DiplomaticState() = default;

// Linux XP2 RVA 0x2096c70
const DiplomaticStateActionReferenceCollection & DiplomaticState::GetTransitionActionCollection() const {
    return m_TransitionActionCollection;
}

// Linux XP2 RVA 0x228c4f0
void DiplomaticState::SetTransitionActionCollection(DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    m_TransitionActionCollection = std::move(transitionActionCollection);
}

// Linux XP2 RVA 0x2097080
const DiplomaticStateTransitionReferenceCollection & DiplomaticState::GetTransitionsOut() const {
    return m_TransitionsOut;
}

// Linux XP2 RVA 0x228c870
void DiplomaticState::SetTransitionsOut(DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    m_TransitionsOut = std::move(transitionsOut);
}

// Linux XP2 RVA 0x208c4a0
const DiplomaticStateActionReferenceCollection & DiplomaticState::GetValidActions() const {
    return m_ValidActions;
}

// Linux XP2 RVA 0x228c930
void DiplomaticState::SetValidActions(DiplomaticStateActionReferenceCollection && validActions) {
    m_ValidActions = std::move(validActions);
}

} // namespace GameCore::Definition
