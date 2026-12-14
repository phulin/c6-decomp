#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>

namespace GameCore::Definition {

class Resource_SeaLuxury : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x226cc50
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22feaf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226cc60
    void SetDuel(std::int32_t duel) { m_Duel = duel; }
    // Linux XP2 RVA 0x226cc70
    void SetHuge(const std::optional<std::int32_t>& huge) { m_Huge = huge; }
    // Linux XP2 RVA 0x226cc80
    void SetLarge(const std::optional<std::int32_t>& large) { m_Large = large; }
    // Linux XP2 RVA 0x226cc90
    void SetMapArgument(std::int32_t mapArgument) { m_MapArgument = mapArgument; }
    // Linux XP2 RVA 0x226cca0
    void SetSmall(const std::optional<std::int32_t>& small_) { m_Small = small_; }
    // Linux XP2 RVA 0x226ccb0
    void SetStandard(const std::optional<std::int32_t>& standard) { m_Standard = standard; }
    // Linux XP2 RVA 0x226ccc0
    void SetTiny(const std::optional<std::int32_t>& tiny) { m_Tiny = tiny; }

    Resource_SeaLuxury();
    virtual ~Resource_SeaLuxury();
    // XP2 declaration 0x231def0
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
