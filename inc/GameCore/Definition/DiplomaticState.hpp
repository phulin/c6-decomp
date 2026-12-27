#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateActionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~DiplomaticState();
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
