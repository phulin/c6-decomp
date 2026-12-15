#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>

namespace GameCore::Definition {

class Resource_SeaStrategic : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetDuel(std::int32_t duel);
    void SetHuge(const std::optional<std::int32_t>& huge);
    void SetLarge(const std::optional<std::int32_t>& large);
    void SetMapArgument(std::int32_t mapArgument);
    void SetSmall(const std::optional<std::int32_t>& small_);
    void SetStandard(const std::optional<std::int32_t>& standard);
    void SetTiny(const std::optional<std::int32_t>& tiny);

    Resource_SeaStrategic();
    virtual ~Resource_SeaStrategic();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_Duel;  // 0x18
    std::int32_t m_MapArgument;  // 0x1c
    std::optional<std::int32_t> m_Huge;  // 0x20
    std::optional<std::int32_t> m_Large;  // 0x28
    std::optional<std::int32_t> m_Small;  // 0x30
    std::optional<std::int32_t> m_Standard;  // 0x38
    std::optional<std::int32_t> m_Tiny;  // 0x40
};

} // namespace GameCore::Definition
