#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class UnitAiInfo : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2323900
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22754e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2312870
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x216a5e0
    [[nodiscard]] std::uint32_t GetAiTypeHash() const { return m_AiTypeHash; }
    // Linux XP2 RVA 0x21c0ff0
    [[nodiscard]] const UnitAiType* GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }
    // Linux XP2 RVA 0x2324da0
    void SetUnitAiTypeReference(const UnitAiType* unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }

    // XP2 declaration 0x221c520
    void SetAiType(const char * aiType);
    // XP2 declaration 0x221c560
    void SetUnitType(const char * unitType);
    UnitAiInfo();
    virtual ~UnitAiInfo();
    // XP2 declaration 0x231eef0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2702be0
    const char * GetUnitType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AiTypeHash;  // 0x18
    std::string m_AiType;  // 0x20
    std::string m_UnitType;  // 0x28
    const UnitAiType* m_UnitAiTypeReference;  // 0x30
};

} // namespace GameCore::Definition
