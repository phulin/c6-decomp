#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChange
namespace GameCore::Definition {
class CongressAiChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222af80
    CongressAiChange();
    // XP2 declaration 0x227a370
    // XP2 declaration 0x227a3b0
    virtual ~CongressAiChange();  // virtual slot 0
    // No separate body
    CongressAiChange(const GameCore::Definition::CongressAiChange &);
    // No separate body
    CongressAiChange(GameCore::Definition::CongressAiChange &&);
    // No separate body
    GameCore::Definition::CongressAiChange & operator=(const GameCore::Definition::CongressAiChange &);
    // No separate body
    GameCore::Definition::CongressAiChange & operator=(GameCore::Definition::CongressAiChange &&);
    // XP2 declaration 0x228bb10
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b010
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba470
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDiscussionType() const;
    // XP2 declaration 0x21f0b90
    void SetDiscussionType(const char * discussionType);
    // No separate body
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21f0bf0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // No separate body
    const char * GetResolutionType() const;
    // XP2 declaration 0x21f0c50
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x203bbe0
    int32 GetValue() const;
    // XP2 declaration 0x222b020
    void SetValue(int32 value);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f0cb0
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Discussion * GetDiscussionReference() const;
    // XP2 declaration 0x228bb30
    void SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference);
    // XP2 declaration 0x203bbd0
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x228bb60
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // No separate body
    const GameCore::Definition::Resolution * GetResolutionReference() const;
    // XP2 declaration 0x228bb90
    void SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228bbc0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231b540
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Value;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_DiscussionType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PseudoYieldType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ResolutionType;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_YieldType;  // offset 0x50
    const GameCore::Definition::Discussion * m_DiscussionReference;  // offset 0x60
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // offset 0x68
    const GameCore::Definition::Resolution * m_ResolutionReference;  // offset 0x70
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x78
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChangeCollectionBuilder
namespace GameCore::Definition {
class CongressAiChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f0d10
    static GameCore::Definition::CongressAiChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0e90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0ea0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder
namespace GameCore::Definition {
class CongressAiChangeDiscussionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeDiscussionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bae0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb20
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Discussion * discussionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class CongressAiChangePseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangePseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb40
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb50
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder
namespace GameCore::Definition {
class CongressAiChangeResolutionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeResolutionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bb70
    static const char * GetPropertySql();
    // XP2 declaration 0x228bb80
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class CongressAiChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CongressAiChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bba0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bbb0
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
