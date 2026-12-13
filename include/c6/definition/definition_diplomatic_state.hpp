#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticState : public IProperties {
public:
    DefinitionReferenceCollection<DiplomaticStateAction> m_ValidActions{};

    // Linux XP2 RVA 0x208c4a0
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticStateAction>& GetValidActions() const { return m_ValidActions; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticState
    // XP2 declaration 0x222c9e0
    DiplomaticState();
    // XP2 declaration 0x227a860
    // XP2 declaration 0x227a8b0
    virtual ~DiplomaticState();  // virtual slot 0
    // No separate body
    DiplomaticState(const GameCore::Definition::DiplomaticState &);
    // No separate body
    DiplomaticState(GameCore::Definition::DiplomaticState &&);
    // No separate body
    GameCore::Definition::DiplomaticState & operator=(const GameCore::Definition::DiplomaticState &);
    // No separate body
    GameCore::Definition::DiplomaticState & operator=(GameCore::Definition::DiplomaticState &&);
    // XP2 declaration 0x228bd80
    int32 GetDatabaseRowId() const;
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
    // No separate body
    int32 GetRelationshipLevel() const;
    // XP2 declaration 0x222ca80
    void SetRelationshipLevel(int32 relationshipLevel);
    // XP2 declaration 0x2096fd0
    const char * GetStateType() const;
    // No separate body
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
    // XP2 declaration 0x228c930
    void SetValidActions(GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
    // XP2 declaration 0x231b8b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_StateTypeHash;  // offset 0x18
    int32 m_DiplomaticYieldBonus;  // offset 0x1c
    int32 m_RelationshipLevel;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
    String::Basic m_StateType;  // offset 0x30
    GameCore::Definition::DiplomaticStateActionReferenceCollection m_TransitionActionCollection;  // offset 0x38
    GameCore::Definition::DiplomaticStateTransitionReferenceCollection m_TransitionsOut;  // offset 0x50
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateCollectionBuilder
namespace GameCore::Definition {
class DiplomaticStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3480
    static GameCore::Definition::DiplomaticState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3580
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateTransitionActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> > {
public:
    // XP2 declaration 0x228c1f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c2a0
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateTransitionsOutPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionsOutPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition> > {
public:
    // XP2 declaration 0x228c590
    static const char * GetPropertySql();
    // XP2 declaration 0x228c620
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateValidActionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticStateValidActionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction> > {
public:
    // XP2 declaration 0x228c910
    static const char * GetPropertySql();
    // XP2 declaration 0x228c920
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};
}
#endif // XP2 scaffold
