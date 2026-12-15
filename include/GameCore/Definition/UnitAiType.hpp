#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class UnitAiType : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetAiTypeHash() const;
    [[nodiscard]] std::optional<bool> IsPriority() const;
    void SetIsPriority(const std::optional<bool>& priority);
    void SetTypeValue(const std::optional<std::int32_t>& typeValue);

    void SetAiType(const char * aiType);
    UnitAiType();
    virtual ~UnitAiType();
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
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
