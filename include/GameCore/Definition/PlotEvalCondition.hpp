#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class PlotEvalCondition : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetGoodValue() const;
    void SetGoodValue(std::int32_t goodValue);
    [[nodiscard]] std::int32_t GetPoorValue() const;
    void SetPoorValue(std::int32_t poorValue);
    void SetValue(std::int32_t value);

    const char * GetPoorTooltipString() const;
    const char * GetGoodTooltipString() const;
    void SetConditionType(const char * conditionType);
    void SetGoodTooltipString(const char * goodTooltipString);
    void SetPoorTooltipString(const char * poorTooltipString);
    PlotEvalCondition();
    virtual ~PlotEvalCondition();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ConditionTypeHash;  // 0x18
    std::int32_t m_GoodValue;  // 0x1c
    std::int32_t m_PoorValue;  // 0x20
    std::int32_t m_Value;  // 0x24
    std::string m_ConditionType;  // 0x28
    std::optional<std::string> m_GoodTooltipString;  // 0x30
    std::optional<std::string> m_PoorTooltipString;  // 0x40
};

} // namespace GameCore::Definition
