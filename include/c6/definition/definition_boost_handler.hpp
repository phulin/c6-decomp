#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BoostHandler
namespace GameCore::Definition {
class BoostHandler : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22243d0
    BoostHandler();
    // XP2 declaration 0x2278dc0
    // XP2 declaration 0x2278e20
    virtual ~BoostHandler();  // virtual slot 0
    // No separate body
    BoostHandler(const GameCore::Definition::BoostHandler &);
    // No separate body
    BoostHandler(GameCore::Definition::BoostHandler &&);
    // No separate body
    GameCore::Definition::BoostHandler & operator=(const GameCore::Definition::BoostHandler &);
    // No separate body
    GameCore::Definition::BoostHandler & operator=(GameCore::Definition::BoostHandler &&);
    // XP2 declaration 0x21136b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22244d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22afea0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2113a00
    const char * GetBehaviorTree() const;
    // XP2 declaration 0x21ec070
    void SetBehaviorTree(const char * behaviorTree);
    // No separate body
    const char * GetHandlerId() const;
    // XP2 declaration 0x21ec0d0
    void SetHandlerId(const char * handlerId);
    // No separate body
    const char * GetLuaScript() const;
    // XP2 declaration 0x21ec130
    void SetLuaScript(const char * luaScript);
    // No separate body
    const char * GetOperationName() const;
    // XP2 declaration 0x2113a30
    uint32 GetOperationNameHash() const;
    // XP2 declaration 0x21ec190
    void SetOperationName(const char * operationName);
    // No separate body
    const char * GetTechBoostType() const;
    // XP2 declaration 0x21ec210
    void SetTechBoostType(const char * techBoostType);
    // No separate body
    const char * GetUniquenessTag() const;
    // XP2 declaration 0x2113a40
    uint32 GetUniquenessTagHash() const;
    // XP2 declaration 0x21ec230
    void SetUniquenessTag(const char * uniquenessTag);
    // No separate body
    const char * GetWinnowFunction() const;
    // XP2 declaration 0x2113a50
    uint32 GetWinnowFunctionHash() const;
    // XP2 declaration 0x21ec2b0
    void SetWinnowFunction(const char * winnowFunction);
    // XP2 declaration 0x21136a0
    const GameCore::Definition::BoostName * GetBoostTypeReference() const;
    // XP2 declaration 0x22845a0
    void SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference);
    // XP2 declaration 0x231af30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_OperationNameHash;  // offset 0x18
    uint32 m_UniquenessTagHash;  // offset 0x1c
    uint32 m_WinnowFunctionHash;  // offset 0x20
    String::Basic m_TechBoostType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_BehaviorTree;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_HandlerId;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LuaScript;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_OperationName;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_UniquenessTag;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_WinnowFunction;  // offset 0x80
    const GameCore::Definition::BoostName * m_BoostTypeReference;  // offset 0x90
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder
namespace GameCore::Definition {
class BoostHandlerBoostTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284560
    static const char * GetPropertySql();
    // XP2 declaration 0x2284590
    static void AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BoostHandlerCollectionBuilder
namespace GameCore::Definition {
class BoostHandlerCollectionBuilder {
public:
    // XP2 declaration 0x21ec330
    static GameCore::Definition::BoostHandler * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec550
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
