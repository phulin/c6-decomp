#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class Resource_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetYieldChange(std::int32_t yieldChange);
    void SetYieldReference(const Yield* yieldReference);

    void SetResourceType(const char * resourceType);
    void SetYieldType(const char * yieldType);
    Resource_TradeRouteYield();
    virtual ~Resource_TradeRouteYield();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Yield* yield_reference() const;
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_YieldChange;  // 0x18
    std::string m_ResourceType;  // 0x20
    std::string m_YieldType;  // 0x28
    const Yield* m_YieldReference;  // 0x30
};

} // namespace GameCore::Definition
