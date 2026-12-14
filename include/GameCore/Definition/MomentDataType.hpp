#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class MomentDataType : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x223f370
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e6cc0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22e71f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MomentDataTypeHash; }
    // Linux XP2 RVA 0x223f380
    void SetName(const std::optional<std::int32_t>& name) { m_Name = name; }

    // XP2 declaration 0x2203030
    void SetMomentDataType(const char * momentDataType);
    MomentDataType();
    virtual ~MomentDataType();
    // XP2 declaration 0x231cfa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cfd0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MomentDataTypeHash;  // 0x18
    std::optional<std::int32_t> m_Name;  // 0x1c
    std::string m_MomentDataType;  // 0x28
};

} // namespace GameCore::Definition
