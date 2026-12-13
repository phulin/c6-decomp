#pragma once

#include "c6/definition/definition_i_properties.hpp"

// GameCore::Definition::DiplomaticStateTransition
namespace GameCore::Definition {
class DiplomaticStateTransition : public GameCore::Definition::IProperties {
public:
#if 0 // XP2 scaffold
    // XP2 declaration 0x222d0d0
    DiplomaticStateTransition();
    // XP2 declaration 0x227a980
    // XP2 declaration 0x227a9c0
    virtual ~DiplomaticStateTransition();  // virtual slot 0
    // No separate body
    DiplomaticStateTransition(const GameCore::Definition::DiplomaticStateTransition &);
    // No separate body
    DiplomaticStateTransition(GameCore::Definition::DiplomaticStateTransition &&);
    // No separate body
    GameCore::Definition::DiplomaticStateTransition & operator=(const GameCore::Definition::DiplomaticStateTransition &);
    // No separate body
    GameCore::Definition::DiplomaticStateTransition & operator=(GameCore::Definition::DiplomaticStateTransition &&);
    // XP2 declaration 0x228c630
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222d190
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20971e0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c01e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2096b50
    const char * GetAllowTransitionCheck() const;
    // XP2 declaration 0x2096b80
    uint32 GetAllowTransitionCheckHash() const;
    // XP2 declaration 0x21f37b0
    void SetAllowTransitionCheck(const char * allowTransitionCheck);
    // XP2 declaration 0x2096b00
    GameCore::Optional<int> GetAllowTransitionMax() const;
    // XP2 declaration 0x222d1a0
    void SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax);
    // XP2 declaration 0x2096b20
    GameCore::Optional<int> GetAllowTransitionMin() const;
    // XP2 declaration 0x222d1b0
    void SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin);
    // No separate body
    const char * GetBaseState() const;
    // XP2 declaration 0x21f3830
    void SetBaseState(const char * baseState);
    // XP2 declaration 0x2096b90
    const char * GetOnTransitionAction() const;
    // XP2 declaration 0x2096bc0
    uint32 GetOnTransitionActionHash() const;
    // XP2 declaration 0x21f3850
    void SetOnTransitionAction(const char * onTransitionAction);
    // XP2 declaration 0x2096ac0
    GameCore::Optional<int> GetRequireTransitionMax() const;
    // XP2 declaration 0x222d1c0
    void SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax);
    // XP2 declaration 0x2096ae0
    GameCore::Optional<int> GetRequireTransitionMin() const;
    // XP2 declaration 0x222d1d0
    void SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin);
    // XP2 declaration 0x2096b40
    int32 GetThrottleTurns() const;
    // XP2 declaration 0x222d1e0
    void SetThrottleTurns(int32 throttleTurns);
    // XP2 declaration 0x2096a90
    const char * GetTransitionState() const;
    // XP2 declaration 0x21f38d0
    void SetTransitionState(const char * transitionState);
    // No separate body
    const GameCore::Definition::DiplomaticState * GetBaseStateReference() const;
    // XP2 declaration 0x228ca00
    void SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference);
    // XP2 declaration 0x2096aa0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228ca30
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x231b900
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AllowTransitionCheckHash;  // offset 0x18
    uint32 m_OnTransitionActionHash;  // offset 0x1c
    int32 m_ThrottleTurns;  // offset 0x20
    GameCore::Optional<int> m_AllowTransitionMax;  // offset 0x24
    GameCore::Optional<int> m_AllowTransitionMin;  // offset 0x2c
    GameCore::Optional<int> m_RequireTransitionMax;  // offset 0x34
    GameCore::Optional<int> m_RequireTransitionMin;  // offset 0x3c
    String::Basic m_BaseState;  // offset 0x48
    String::Basic m_TransitionState;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AllowTransitionCheck;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_OnTransitionAction;  // offset 0x68
    const GameCore::Definition::DiplomaticState * m_BaseStateReference;  // offset 0x78
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;  // offset 0x80
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateTransitionBaseStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9f0
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionCollectionBuilder
namespace GameCore::Definition {
class DiplomaticStateTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f38f0
    static GameCore::Definition::DiplomaticStateTransition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3bd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticStateTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ca10
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca20
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};
}
#endif // XP2 scaffold
