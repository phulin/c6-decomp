#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class UnitAiType : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2324d90
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2275650
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x214f220
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2312b80
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x21a6270
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AiTypeHash; }
    // Linux XP2 RVA 0x2159a40
    [[nodiscard]] std::uint32_t GetAiTypeHash() const { return m_AiTypeHash; }
    // Linux XP2 RVA 0x21c1410
    [[nodiscard]] std::optional<bool> IsPriority() const { return m_Priority; }
    // Linux XP2 RVA 0x2275660
    void SetIsPriority(const std::optional<bool>& priority) { m_Priority = priority; }
    // Linux XP2 RVA 0x2275670
    void SetTypeValue(const std::optional<std::int32_t>& typeValue) { m_TypeValue = typeValue; }

    // XP2 declaration 0x221c640
    void SetAiType(const char * aiType);
    UnitAiType();
    virtual ~UnitAiType();
    // XP2 declaration 0x231ef20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ef50
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AiTypeHash;  // 0x18
    std::optional<std::int32_t> m_TypeValue;  // 0x1c
    std::string m_AiType;  // 0x28
    std::optional<bool> m_Priority;  // 0x30
};

} // namespace GameCore::Definition
