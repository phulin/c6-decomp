#include "GameCore/Definition/CityName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eee20
void CityName::SetCityName(const char* cityName) {
    m_CityName = cityName ? cityName : "";
}

// Linux XP2 RVA 0x21eee40
void CityName::SetCivilizationType(const char* civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.reset();
}

// Linux XP2 RVA 0x21eeea0
void CityName::SetContinentType(const char* continentType) {
    if (continentType) m_ContinentType = continentType;
    else m_ContinentType.reset();
}

// Linux XP2 RVA 0x21eef00
void CityName::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x2228470
CityName::CityName() = default;

// Linux XP2 RVA 0x2279910
// Linux XP2 RVA 0x2279950
CityName::~CityName() = default;

// Linux XP2 RVA 0x231b260
void CityName::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2289b20
    [[nodiscard]] std::int32_t CityName::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2228510
    void CityName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b5ba0
    void CityName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2228520
    void CityName::SetID(const std::optional<std::int32_t>& iD) { m_ID = iD; }

    // Linux XP2 RVA 0x2228530
    void CityName::SetSortIndex(std::int32_t sortIndex) { m_SortIndex = sortIndex; }

}
