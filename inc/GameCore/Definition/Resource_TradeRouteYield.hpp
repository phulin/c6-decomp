#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Resource_TradeRouteYield();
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
