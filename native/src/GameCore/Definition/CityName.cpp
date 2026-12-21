#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CityName.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2228510
void GameCore::Definition::CityName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2228530
void GameCore::Definition::CityName::SetSortIndex(int32 sortIndex) {
    this->m_SortIndex = sortIndex;
}

// Linux XP2 RVA 0x2289b20
int32 GameCore::Definition::CityName::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b5ba0
void GameCore::Definition::CityName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eee20
void CityName::SetCityName(const char * cityName) {
    if (cityName) {
        m_CityName = cityName;
    } else {
        m_CityName.Empty();
    }
}

// Linux XP2 RVA 0x21eee40
void CityName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21eeea0
void CityName::SetContinentType(const char * continentType) {
    if (continentType) m_ContinentType = continentType;
    else m_ContinentType.Clear();
}

// Linux XP2 RVA 0x21eef00
void CityName::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x231b260
void CityName::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2228470
CityName::CityName() = default;

// Linux XP2 RVA 0x2279910
// Linux XP2 RVA 0x2279950
CityName::~CityName() = default;

// Linux XP2 RVA 0x2228520
void CityName::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}

} // namespace GameCore::Definition
