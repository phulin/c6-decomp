#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticState final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_StateTypeHash;
    int32 m_DiplomaticYieldBonus;
    int32 m_RelationshipLevel;
    ::String::Basic m_Name;
    ::String::Basic m_StateType;
    GameCore::Definition::DiplomaticStateActionReferenceCollection m_TransitionActionCollection;
    GameCore::Definition::DiplomaticStateTransitionReferenceCollection m_TransitionsOut;
    GameCore::Definition::DiplomaticStateActionReferenceCollection m_ValidActions;
public:
    // XP2 declaration 0x222c9e0
    DiplomaticState() = default;
    // XP2 declaration 0x227a860
    // XP2 declaration 0x227a8b0
    DiplomaticState(const GameCore::Definition::DiplomaticState &);
    DiplomaticState(GameCore::Definition::DiplomaticState &&);
    GameCore::Definition::DiplomaticState & operator=(const GameCore::Definition::DiplomaticState &);
    GameCore::Definition::DiplomaticState & operator=(GameCore::Definition::DiplomaticState &&);
    // XP2 declaration 0x228bd80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222ca60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2096ab0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bf6f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2097f50
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b8e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2096fe0
    int32 GetDiplomaticYieldBonus() const;
    // XP2 declaration 0x222ca70
    void SetDiplomaticYieldBonus(int32 diplomaticYieldBonus);
    // XP2 declaration 0x295c680
    const char * GetName() const;
    // XP2 declaration 0x21f3420
    void SetName(const char * name);
    int32 GetRelationshipLevel() const;
    // XP2 declaration 0x222ca80
    void SetRelationshipLevel(int32 relationshipLevel);
    // XP2 declaration 0x2096fd0
    const char * GetStateType() const;
    uint32 GetStateTypeHash() const;
    // XP2 declaration 0x21f3440
    void SetStateType(const char * stateType);
    // XP2 declaration 0x2096c70
    const GameCore::Definition::DiplomaticStateActionReferenceCollection & GetTransitionActionCollection() const;
    // XP2 declaration 0x228c4f0
    void SetTransitionActionCollection(GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
    // XP2 declaration 0x2097080
    const GameCore::Definition::DiplomaticStateTransitionReferenceCollection & GetTransitionsOut() const;
    // XP2 declaration 0x228c870
    void SetTransitionsOut(GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
    // XP2 declaration 0x208c4a0
    const GameCore::Definition::DiplomaticStateActionReferenceCollection & GetValidActions() const;
    // XP2 declaration 0x228c930
    void SetValidActions(GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
    // XP2 declaration 0x231b8b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticState; }

namespace GameCore::Definition {

class DiplomaticStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3480
    static GameCore::Definition::DiplomaticState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3580
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2096c70
inline const DiplomaticStateActionReferenceCollection & DiplomaticState::GetTransitionActionCollection() const {
    return m_TransitionActionCollection;
}

// Linux XP2 RVA 0x208c4a0
inline const DiplomaticStateActionReferenceCollection & DiplomaticState::GetValidActions() const {
    return m_ValidActions;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::DiplomaticState::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::DiplomaticState::GetDiplomaticYieldBonus() const {
    return m_DiplomaticYieldBonus;
}
inline uint32 GameCore::Definition::DiplomaticState::GetTypeHash() const {
    return m_StateTypeHash;
}
inline void GameCore::Definition::DiplomaticState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int32 diplomaticYieldBonus) {
    this->m_DiplomaticYieldBonus = diplomaticYieldBonus;
}
inline void GameCore::Definition::DiplomaticState::SetRelationshipLevel(int32 relationshipLevel) {
    this->m_RelationshipLevel = relationshipLevel;
}
inline int32 GameCore::Definition::DiplomaticState::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetStateType() const {
    return m_StateType.c_str();
}
}

namespace GameCore::Definition {
inline void DiplomaticState::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetTypeName() const {
    return m_StateType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetTransitionActionCollection(DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    m_TransitionActionCollection = std::move(transitionActionCollection);
}
}
namespace GameCore::Definition {
inline const DiplomaticStateTransitionReferenceCollection & DiplomaticState::GetTransitionsOut() const {
    return m_TransitionsOut;
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetTransitionsOut(DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    m_TransitionsOut = std::move(transitionsOut);
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetValidActions(DiplomaticStateActionReferenceCollection && validActions) {
    m_ValidActions = std::move(validActions);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f3590
void ResolveReferences_DiplomaticStateTransitionActionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & diplomaticState, const GameCore::Definition::DiplomaticStateActionCollection & diplomaticStateActionDefinitions);
// XP2 declaration 0x21f35a0
void ResolveReferences_DiplomaticStateTransitionsOut(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & diplomaticState, const GameCore::Definition::DiplomaticStateTransitionCollection & diplomaticStateTransitionDefinitions);
// XP2 declaration 0x21f35b0
void ResolveReferences_DiplomaticStateValidActions(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticStateCollection & diplomaticState, const GameCore::Definition::DiplomaticStateActionCollection & diplomaticStateActionDefinitions);

} // namespace GameCore::Definition
