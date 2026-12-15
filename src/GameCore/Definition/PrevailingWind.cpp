#include "GameCore/Definition/PrevailingWind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205c70
void PrevailingWind::SetDirectionType(const char* directionType) {
    m_DirectionType = directionType ? directionType : "";
}

// Linux XP2 RVA 0x2241f40
PrevailingWind::PrevailingWind() = default;

// Linux XP2 RVA 0x227ea40
// Linux XP2 RVA 0x227ea70
PrevailingWind::~PrevailingWind() = default;

// Linux XP2 RVA 0x231d550
void PrevailingWind::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2241f80
    void PrevailingWind::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f0e30
    void PrevailingWind::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2241f90
    void PrevailingWind::SetMaximumLatitude(std::int32_t maximumLatitude) { m_MaximumLatitude = maximumLatitude; }

    // Linux XP2 RVA 0x2241fa0
    void PrevailingWind::SetMinimumLatitude(std::int32_t minimumLatitude) { m_MinimumLatitude = minimumLatitude; }

    // Linux XP2 RVA 0x2241fb0
    void PrevailingWind::SetWeight(std::int32_t weight) { m_Weight = weight; }

    // Linux XP2 RVA 0x2974800
    [[nodiscard]] const char* PrevailingWind::GetDirectionType() const { return m_DirectionType.c_str(); }

    // Linux XP2 RVA 0x2974820
    [[nodiscard]] std::int32_t PrevailingWind::GetMaximumLatitude() const { return m_MaximumLatitude; }

    // Linux XP2 RVA 0x2974810
    [[nodiscard]] std::int32_t PrevailingWind::GetMinimumLatitude() const { return m_MinimumLatitude; }

    // Linux XP2 RVA 0x2974830
    [[nodiscard]] std::int32_t PrevailingWind::GetWeight() const { return m_Weight; }

}
