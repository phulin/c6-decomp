#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianTribe_UnitCondition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2222d70
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ad730
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x263d610
    [[nodiscard]] std::int32_t GetMaxPerTribe() const { return m_MaxPerTribe; }
    // Linux XP2 RVA 0x2222d80
    void SetMaxPerTribe(std::int32_t maxPerTribe) { m_MaxPerTribe = maxPerTribe; }
    // Linux XP2 RVA 0x263d580
    [[nodiscard]] std::uint32_t GetReplacesUnitTypeHash() const { return m_ReplacesUnitTypeHash; }
    // Linux XP2 RVA 0x263d530
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }
    // Linux XP2 RVA 0x263d540
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

    // XP2 declaration 0x21eacd0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x21ead50
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x21ead90
    void SetUnitType(const char * unitType);
    BarbarianTribe_UnitCondition();
    virtual ~BarbarianTribe_UnitCondition();
    // XP2 declaration 0x231ade0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x263d550
    const char * GetReplacesUnitType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_TribeTypeHash;  // 0x18
    std::uint32_t m_UnitTypeHash;  // 0x1c
    std::uint32_t m_ReplacesUnitTypeHash;  // 0x20
    std::int32_t m_MaxPerTribe;  // 0x24
    std::string m_TribeType;  // 0x28
    std::string m_UnitType;  // 0x30
    std::optional<std::string> m_ReplacesUnitType;  // 0x38
};

} // namespace GameCore::Definition
