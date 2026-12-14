#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AiOperationType : public IProperties {
public:
    std::string m_OperationType{};

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Value{};

    // Linux XP2 RVA 0x21143b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22217f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a9280
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x206ddd0
    [[nodiscard]] std::int32_t GetValue() const { return m_Value; }
    // Linux XP2 RVA 0x2221800
    void SetValue(std::int32_t value) { m_Value = value; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x21143a0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20801f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_OperationTypeHash; }

    void SetOperationType(const char * operationType);
    // XP2 declaration 0x22217b0
    static void Construct();
    // XP2 declaration 0x22784c0
    // XP2 declaration 0x22784f0
    void Destruct();
    // XP2 declaration 0x231aaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
