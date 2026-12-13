#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticStateAction : public IProperties {
public:
    bool m_TeamOnly{};
    const DiplomaticAction* m_DiplomaticActionReference{};

    // Linux XP2 RVA 0x208c4d0
    [[nodiscard]] const DiplomaticAction* GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }
    // Linux XP2 RVA 0x2ab7040
    [[nodiscard]] bool IsTeamOnly() const { return m_TeamOnly; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateAction
    // XP2 declaration 0x222ce20
    DiplomaticStateAction();
    // XP2 declaration 0x227a930
    // XP2 declaration 0x227a960
    virtual ~DiplomaticStateAction();  // virtual slot 0
    // No separate body
    DiplomaticStateAction(const GameCore::Definition::DiplomaticStateAction &);
    // No separate body
    DiplomaticStateAction(GameCore::Definition::DiplomaticStateAction &&);
    // No separate body
    GameCore::Definition::DiplomaticStateAction & operator=(const GameCore::Definition::DiplomaticStateAction &);
    // No separate body
    GameCore::Definition::DiplomaticStateAction & operator=(GameCore::Definition::DiplomaticStateAction &&);
    // XP2 declaration 0x228c2b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222ce60
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bfee0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2096bd0
    bool IsAiAllowed() const;
    // XP2 declaration 0x222ce70
    void SetIsAiAllowed(bool aiAllowed);
    // XP2 declaration 0x208c4e0
    int32 GetCost() const;
    // XP2 declaration 0x222ce80
    void SetCost(int32 cost);
    // No separate body
    int32 GetDiplomaticActionType() const;
    // XP2 declaration 0x222ce90
    void SetDiplomaticActionType(int32 diplomaticActionType);
    // No separate body
    int32 GetStateType() const;
    // XP2 declaration 0x222cea0
    void SetStateType(int32 stateType);
    // XP2 declaration 0x222ceb0
    void SetIsTeamOnly(bool teamOnly);
    // No separate body
    const char * GetTransitionToState() const;
    // XP2 declaration 0x21f35c0
    void SetTransitionToState(const char * transitionToState);
    // XP2 declaration 0x208c500
    int32 GetWorth() const;
    // XP2 declaration 0x222cec0
    void SetWorth(int32 worth);
    // XP2 declaration 0x228c980
    void SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
    // XP2 declaration 0x2096be0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228c9b0
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x231b8f0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Cost;  // offset 0x18
    int32 m_DiplomaticActionType;  // offset 0x1c
    int32 m_StateType;  // offset 0x20
    int32 m_Worth;  // offset 0x24
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TransitionToState;  // offset 0x28
    bool m_AiAllowed : 1;  // offset 0x38
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionCollectionBuilder
namespace GameCore::Definition {
class DiplomaticStateActionCollectionBuilder {
public:
    // XP2 declaration 0x21f3620
    static GameCore::Definition::DiplomaticStateAction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3780
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateActionDiplomaticActionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionDiplomaticActionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c940
    static const char * GetPropertySql();
    // XP2 declaration 0x228c970
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateActionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c990
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9a0
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference);
};
}
#endif // XP2 scaffold
