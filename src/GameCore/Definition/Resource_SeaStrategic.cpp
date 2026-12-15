#include "GameCore/Definition/Resource_SeaStrategic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226ccd0
Resource_SeaStrategic::Resource_SeaStrategic() = default;

// Linux XP2 RVA 0x227fec0
Resource_SeaStrategic::~Resource_SeaStrategic() = default;

// Linux XP2 RVA 0x231df20
void Resource_SeaStrategic::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226cd20
    void Resource_SeaStrategic::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fedf0
    void Resource_SeaStrategic::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226cd30
    void Resource_SeaStrategic::SetDuel(std::int32_t duel) { m_Duel = duel; }

    // Linux XP2 RVA 0x226cd40
    void Resource_SeaStrategic::SetHuge(const std::optional<std::int32_t>& huge) { m_Huge = huge; }

    // Linux XP2 RVA 0x226cd50
    void Resource_SeaStrategic::SetLarge(const std::optional<std::int32_t>& large) { m_Large = large; }

    // Linux XP2 RVA 0x226cd60
    void Resource_SeaStrategic::SetMapArgument(std::int32_t mapArgument) { m_MapArgument = mapArgument; }

    // Linux XP2 RVA 0x226cd70
    void Resource_SeaStrategic::SetSmall(const std::optional<std::int32_t>& small_) { m_Small = small_; }

    // Linux XP2 RVA 0x226cd80
    void Resource_SeaStrategic::SetStandard(const std::optional<std::int32_t>& standard) { m_Standard = standard; }

    // Linux XP2 RVA 0x226cd90
    void Resource_SeaStrategic::SetTiny(const std::optional<std::int32_t>& tiny) { m_Tiny = tiny; }

}
