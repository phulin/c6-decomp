#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Resource_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_ResourceType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x226cf90
    Resource_YieldChange() = default;
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    Resource_YieldChange(const GameCore::Definition::Resource_YieldChange &);
    Resource_YieldChange(GameCore::Definition::Resource_YieldChange &&);
    GameCore::Definition::Resource_YieldChange & operator=(const GameCore::Definition::Resource_YieldChange &);
    GameCore::Definition::Resource_YieldChange & operator=(GameCore::Definition::Resource_YieldChange &&);
    // XP2 declaration 0x2320190
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226cff0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff6f0
    void SetCollectionIndex(uint32 index);
    const char * GetResourceType() const;
    // XP2 declaration 0x2216720
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21d6850
    int32 GetYieldChange() const;
    // XP2 declaration 0x226d000
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2216740
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21d6860
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23205d0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231dfb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_YieldChange; }

namespace GameCore::Definition {

class Resource_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2216760
    static GameCore::Definition::Resource_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Resource_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline void GameCore::Definition::Resource_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline void GameCore::Definition::Resource_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Resource_YieldChange::GetYieldReference() const { return m_YieldReference; }
}

namespace GameCore::Definition {
inline void Resource_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211a00
void ResolveReferences_Resource_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_YieldChangeCollection & resource_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
