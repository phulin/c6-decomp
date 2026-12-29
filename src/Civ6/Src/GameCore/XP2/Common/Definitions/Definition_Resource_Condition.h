#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource_Condition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResourceTypeHash;
    ::String::Basic m_ResourceType;
    bool m_UnlocksFromEffect : 1;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x226c4b0
    Resource_Condition() = default;
    // XP2 declaration 0x227fd80
    // XP2 declaration 0x227fdb0
    Resource_Condition(const GameCore::Definition::Resource_Condition &);
    Resource_Condition(GameCore::Definition::Resource_Condition &&);
    GameCore::Definition::Resource_Condition & operator=(const GameCore::Definition::Resource_Condition &);
    GameCore::Definition::Resource_Condition & operator=(GameCore::Definition::Resource_Condition &&);
    // XP2 declaration 0x2320480
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226c4f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fd4c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22fd9f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231de00
    const char * GetTypeName() const;
    const char * GetResourceType() const;
    // XP2 declaration 0x2b74840
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215980
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2b74850
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x226c500
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x23204a0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231ddd0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Condition; }

namespace GameCore::Definition {

class Resource_ConditionCollectionBuilder {
public:
    // XP2 declaration 0x22159c0
    static GameCore::Definition::Resource_Condition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215a60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215a70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
