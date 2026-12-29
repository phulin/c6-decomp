#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BoostName; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BoostHandler final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_OperationNameHash;
    uint32 m_UniquenessTagHash;
    uint32 m_WinnowFunctionHash;
    ::String::Basic m_TechBoostType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BehaviorTree;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_HandlerId;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LuaScript;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_OperationName;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UniquenessTag;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_WinnowFunction;
    const GameCore::Definition::BoostName * m_BoostTypeReference;
public:
    // XP2 declaration 0x22243d0
    BoostHandler() = default;
    // XP2 declaration 0x2278dc0
    // XP2 declaration 0x2278e20
    BoostHandler(const GameCore::Definition::BoostHandler &);
    BoostHandler(GameCore::Definition::BoostHandler &&);
    GameCore::Definition::BoostHandler & operator=(const GameCore::Definition::BoostHandler &);
    GameCore::Definition::BoostHandler & operator=(GameCore::Definition::BoostHandler &&);
    // XP2 declaration 0x21136b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22244d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22afea0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2113a00
    const char * GetBehaviorTree() const;
    // XP2 declaration 0x21ec070
    void SetBehaviorTree(const char * behaviorTree);
    const char * GetHandlerId() const;
    // XP2 declaration 0x21ec0d0
    void SetHandlerId(const char * handlerId);
    const char * GetLuaScript() const;
    // XP2 declaration 0x21ec130
    void SetLuaScript(const char * luaScript);
    const char * GetOperationName() const;
    // XP2 declaration 0x2113a30
    uint32 GetOperationNameHash() const;
    // XP2 declaration 0x21ec190
    void SetOperationName(const char * operationName);
    const char * GetTechBoostType() const;
    // XP2 declaration 0x21ec210
    void SetTechBoostType(const char * techBoostType);
    const char * GetUniquenessTag() const;
    // XP2 declaration 0x2113a40
    uint32 GetUniquenessTagHash() const;
    // XP2 declaration 0x21ec230
    void SetUniquenessTag(const char * uniquenessTag);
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
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BoostHandler; }

namespace GameCore::Definition {

class BoostHandlerCollectionBuilder {
public:
    // XP2 declaration 0x21ec330
    static GameCore::Definition::BoostHandler * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::BoostHandler::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::BoostHandler::GetOperationNameHash() const {
    return m_OperationNameHash;
}
inline uint32 GameCore::Definition::BoostHandler::GetUniquenessTagHash() const {
    return m_UniquenessTagHash;
}
inline uint32 GameCore::Definition::BoostHandler::GetWinnowFunctionHash() const {
    return m_WinnowFunctionHash;
}
inline void GameCore::Definition::BoostHandler::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BoostHandler::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::BoostName * BoostHandler::GetBoostTypeReference() const { return m_BoostTypeReference; }
}
namespace GameCore::Definition {
inline const char * BoostHandler::GetBehaviorTree() const {
    return m_BehaviorTree.IsValid() ? m_BehaviorTree.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline void BoostHandler::SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference) { m_BoostTypeReference = boostTypeReference; }
}
namespace GameCore::Definition {
inline void BoostHandler::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ec560
void ResolveReferences_BoostHandlerBoostTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostHandlerCollection & boostHandler, const GameCore::Definition::BoostNameCollection & boostNameDefinitions);

} // namespace GameCore::Definition
