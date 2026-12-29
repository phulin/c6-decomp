#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::Resource_Condition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline void GameCore::Definition::Resource_Condition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Resource_Condition::GetTypeHash() const {
    return m_ResourceTypeHash;
}
inline int32 GameCore::Definition::Resource_Condition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Resource_Condition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}
inline bool GameCore::Definition::Resource_Condition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

namespace GameCore::Definition {
inline void Resource_Condition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Resource_Condition::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231de00
inline const char * Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22119a0
void ResolveReferences_Resource_ConditionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConditionCollection & resource_Condition, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
