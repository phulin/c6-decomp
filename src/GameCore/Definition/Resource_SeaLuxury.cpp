#include "GameCore/Definition/Resource_SeaLuxury.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226cc00
Resource_SeaLuxury::Resource_SeaLuxury() = default;

// Linux XP2 RVA 0x227fea0
Resource_SeaLuxury::~Resource_SeaLuxury() = default;

// Linux XP2 RVA 0x231def0
void Resource_SeaLuxury::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226cc50
    void Resource_SeaLuxury::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22feaf0
    void Resource_SeaLuxury::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226cc60
    void Resource_SeaLuxury::SetDuel(std::int32_t duel) { m_Duel = duel; }

    // Linux XP2 RVA 0x226cc70
    void Resource_SeaLuxury::SetHuge(const std::optional<std::int32_t>& huge) { m_Huge = huge; }

    // Linux XP2 RVA 0x226cc80
    void Resource_SeaLuxury::SetLarge(const std::optional<std::int32_t>& large) { m_Large = large; }

    // Linux XP2 RVA 0x226cc90
    void Resource_SeaLuxury::SetMapArgument(std::int32_t mapArgument) { m_MapArgument = mapArgument; }

    // Linux XP2 RVA 0x226cca0
    void Resource_SeaLuxury::SetSmall(const std::optional<std::int32_t>& small_) { m_Small = small_; }

    // Linux XP2 RVA 0x226ccb0
    void Resource_SeaLuxury::SetStandard(const std::optional<std::int32_t>& standard) { m_Standard = standard; }

    // Linux XP2 RVA 0x226ccc0
    void Resource_SeaLuxury::SetTiny(const std::optional<std::int32_t>& tiny) { m_Tiny = tiny; }

}
