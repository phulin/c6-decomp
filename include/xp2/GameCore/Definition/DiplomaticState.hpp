#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticState : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2096ab0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2096c70
    const GameCore::Definition::DiplomaticStateActionReferenceCollection & GetTransitionActionCollection() const;
    // XP2 declaration 0x2096fd0
    const char * GetStateType() const;
    // XP2 declaration 0x2096fe0
    int32_t GetDiplomaticYieldBonus() const;
    // XP2 declaration 0x2097080
    const GameCore::Definition::DiplomaticStateTransitionReferenceCollection & GetTransitionsOut() const;
    // XP2 declaration 0x2097f50
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x21f3420
    void SetName(const char * name);
    // XP2 declaration 0x21f3440
    void SetStateType(const char * stateType);
    // XP2 declaration 0x222c9e0
    DiplomaticState();
    // XP2 declaration 0x222ca60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222ca70
    void SetDiplomaticYieldBonus(int32_t diplomaticYieldBonus);
    // XP2 declaration 0x222ca80
    void SetRelationshipLevel(int32_t relationshipLevel);
    // XP2 declaration 0x227a860
    // XP2 declaration 0x227a8b0
    virtual ~DiplomaticState();
    // XP2 declaration 0x228bd80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228c4f0
    void SetTransitionActionCollection(GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
    // XP2 declaration 0x228c870
    void SetTransitionsOut(GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
    // XP2 declaration 0x228c930
    void SetValidActions(GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
    // XP2 declaration 0x22bf6f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b8b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b8e0
    const char * GetTypeName() const;
    // XP2 declaration 0x295c680
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_StateTypeHash;  // 0x18
    int32_t m_DiplomaticYieldBonus;  // 0x1c
    int32_t m_RelationshipLevel;  // 0x20
    String::Basic m_Name;  // 0x28
    String::Basic m_StateType;  // 0x30
    GameCore::Definition::DiplomaticStateActionReferenceCollection m_TransitionActionCollection;  // 0x38
    GameCore::Definition::DiplomaticStateTransitionReferenceCollection m_TransitionsOut;  // 0x50
    GameCore::Definition::DiplomaticStateActionReferenceCollection m_ValidActions;  // 0x68
};

} // namespace xp2::GameCore::Definition
