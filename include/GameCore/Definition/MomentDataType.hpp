#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class MomentDataType : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetName(const std::optional<std::int32_t>& name);

    void SetMomentDataType(const char * momentDataType);
    MomentDataType();
    virtual ~MomentDataType();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
