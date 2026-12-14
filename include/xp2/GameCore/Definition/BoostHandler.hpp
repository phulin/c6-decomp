#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BoostHandler : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21136a0
    const GameCore::Definition::BoostName * GetBoostTypeReference() const;
    // XP2 declaration 0x21136b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2113a00
    const char * GetBehaviorTree() const;
    // XP2 declaration 0x2113a30
    uint32_t GetOperationNameHash() const;
    // XP2 declaration 0x2113a40
    uint32_t GetUniquenessTagHash() const;
    // XP2 declaration 0x2113a50
    uint32_t GetWinnowFunctionHash() const;
    // XP2 declaration 0x21ec070
    void SetBehaviorTree(const char * behaviorTree);
    // XP2 declaration 0x21ec0d0
    void SetHandlerId(const char * handlerId);
    // XP2 declaration 0x21ec130
    void SetLuaScript(const char * luaScript);
    // XP2 declaration 0x21ec190
    void SetOperationName(const char * operationName);
    // XP2 declaration 0x21ec210
    void SetTechBoostType(const char * techBoostType);
    // XP2 declaration 0x21ec230
    void SetUniquenessTag(const char * uniquenessTag);
    // XP2 declaration 0x21ec2b0
    void SetWinnowFunction(const char * winnowFunction);
    // XP2 declaration 0x22243d0
    BoostHandler();
    // XP2 declaration 0x22244d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278dc0
    // XP2 declaration 0x2278e20
    virtual ~BoostHandler();
    // XP2 declaration 0x22845a0
    void SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference);
    // XP2 declaration 0x22afea0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231af30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_OperationNameHash;  // 0x18
    uint32_t m_UniquenessTagHash;  // 0x1c
    uint32_t m_WinnowFunctionHash;  // 0x20
    String::Basic m_TechBoostType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BehaviorTree;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_HandlerId;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_LuaScript;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_OperationName;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_UniquenessTag;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_WinnowFunction;  // 0x80
    const GameCore::Definition::BoostName * m_BoostTypeReference;  // 0x90
};

} // namespace xp2::GameCore::Definition
