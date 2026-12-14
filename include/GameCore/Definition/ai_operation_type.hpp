#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AiOperationType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x21143a0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20801f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_OperationTypeHash; }

public:
    // XP2 declaration 0x206ddd0
    int32_t GetValue() const;
    // XP2 declaration 0x21143b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21e8bf0
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x22217b0
    static void Construct();
    // XP2 declaration 0x22217f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221800
    void SetValue(int32_t value);
    // XP2 declaration 0x22784c0
    // XP2 declaration 0x22784f0
    void Destruct();
    // XP2 declaration 0x22a9280
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ab20
    const char * GetTypeName() const;
};
}
