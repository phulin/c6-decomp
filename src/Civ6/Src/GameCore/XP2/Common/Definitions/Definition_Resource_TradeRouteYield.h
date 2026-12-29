#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource_TradeRouteYield final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_ResourceType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x226cda0
    Resource_TradeRouteYield() = default;
    // XP2 declaration 0x227fee0
    // XP2 declaration 0x227ff10
    Resource_TradeRouteYield(const GameCore::Definition::Resource_TradeRouteYield &);
    Resource_TradeRouteYield(GameCore::Definition::Resource_TradeRouteYield &&);
    GameCore::Definition::Resource_TradeRouteYield & operator=(const GameCore::Definition::Resource_TradeRouteYield &);
    GameCore::Definition::Resource_TradeRouteYield & operator=(GameCore::Definition::Resource_TradeRouteYield &&);
    // XP2 declaration 0x231fde0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ce00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff0f0
    void SetCollectionIndex(uint32 index);
    const char * GetResourceType() const;
    // XP2 declaration 0x2216500
    void SetResourceType(const char * resourceType);
    int32 GetYieldChange() const;
    // XP2 declaration 0x226ce10
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2216520
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23205a0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231df50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_TradeRouteYield; }

namespace GameCore::Definition {

class Resource_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x2216540
    static GameCore::Definition::Resource_TradeRouteYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216600
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216610
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
inline void GameCore::Definition::Resource_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_TradeRouteYield::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline void GameCore::Definition::Resource_TradeRouteYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void Resource_TradeRouteYield::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Resource_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Resource_TradeRouteYield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_TradeRouteYields";
}
}
namespace GameCore::Definition {
inline const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_TradeRouteYields ORDER BY rowid";
}
}
